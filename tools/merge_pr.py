#!/usr/bin/env python3
"""Merges a pull request in one step for the orchestrator (SMB-M87/Kinetra#287).

Usage:
  merge_pr.py --repo OWNER/NAME --pr N --sha HEAD_SHA
              [--session ID --written N --read N --usd X [--role worker] [--model FAMILY] [--at TIME]]
              [--wait SECONDS] [--dry-run]

It checks that the pull request is open, that its head is still HEAD_SHA, that GitHub reports no
conflict and that every check run on that head finished as success, neutral or skipped (at least
one); a cancelled run does not count when a run of the same name finished well after it.
It refuses while the watch's issue of a red ``main`` is open in the repository (SMB-M87/Kinetra#429):
an open issue by github-actions[bot] titled one of WATCH_TITLES. Three pull requests still merge:
the repair, whose description closes that issue; a docs-only one, where CI's ``changes`` job
passed and skipped every ``linux`` and ``windows`` job; and a pointer-only one, which changes only
POINTER. Neither of the last two can make ``main`` redder. With usage numbers, it replaces the last ``Effort: counted by the orchestrator at the merge``
in the description with the effort line and its hidden usage block (https://github.com/SMB-M87/Kinetra/wiki/Work-github#the-effort-line).
That edit starts a new ``record`` run on the same head (SMB-M87/Kinetra#361), so it then waits up to
``--wait`` seconds (default 120) for that run to finish and checks again. A description that already
carries this session's usage block is left as it is, so after a timeout a later call merges
once that run is green.
Then it merges with a merge commit, pinned to HEAD_SHA, and prints one line:

  merged OWNER/NAME#N at <merge sha>
  not merged OWNER/NAME#N: <reason>

The numbers come from ``get_session`` with the worker's session id: written = output_tokens,
read = input + cache_read + cache_write tokens, usd = cost_usd, and ``--at`` the time of that
call (default: now, UTC).

It talks to GitHub through ``gh api``, so it works where gh works. ``--dry-run`` reads and checks
but writes nothing. Exit status: 0 merged (or would merge), 1 not merged, 2 invalid arguments.
"""

from __future__ import annotations

import argparse
import datetime as dt
import json
import re
import subprocess
import sys
import time
from typing import Callable

PLACEHOLDER = "Effort: counted by the orchestrator at the merge"
GOOD = {"success", "neutral", "skipped"}
RECORD = "record"
POLL = 10
# The titles of the issue that the watch of main opens in Kinetra-Lab (tools/ci/windows_watch.py);
# the older one stays until no open issue carries it.
WATCH_TITLES = ("CI red on main", "Windows red on main")
# The bot that GITHUB_TOKEN writes as, URL-encoded for the query.
BOT = "github-actions%5Bbot%5D"
# The engine's pointer in Kinetra-Lab: a pull request that changes only it builds nothing new.
POINTER = "external/Kinetra"
# The build jobs that CI's changes job skips for a docs-only pull request.
BUILDS = ("linux", "windows")

Api = Callable[..., object]


def gh_api(method: str, path: str, fields: dict | None = None) -> object:
    """One REST call through gh; the JSON answer, or None for an empty one."""
    cmd = ["gh", "api", "-X", method, path]
    for key, value in (fields or {}).items():
        cmd += ["-f", f"{key}={value}"]
    done = subprocess.run(cmd, capture_output=True, text=True)
    if done.returncode != 0:
        lines = (done.stderr or done.stdout).strip().splitlines()
        raise RuntimeError(lines[-1] if lines else f"gh api {path} failed")
    return json.loads(done.stdout) if done.stdout.strip() else None


def effort_line(written: int, read: int, usd: float, at: dt.datetime) -> str:
    """The effort line of https://github.com/SMB-M87/Kinetra/wiki/Work-github#the-effort-line, without "this post"."""
    return (f"Effort: {written / 1000:.1f}k tokens written (≈ {round(written / 650)} pages) · "
            f"{read / 1e6:.1f}M read · ${usd:.2f} at {at:%Y-%m} prices, {at:%H:%M} UTC")


def usage_block(session: str, role: str, written: int, read: int, usd: float, at: dt.datetime,
                model: str | None = None) -> str:
    data = {"kind": "post", "session": session, "role": role, "written": written, "read": read,
            "usd": usd, **({"model": model} if model else {}), "at": at.strftime("%Y-%m-%dT%H:%M:%SZ")}
    return f"<!-- kinetra-usage {json.dumps(data, separators=(',', ':'))} -->"


def fill_effort(body: str, line: str, block: str) -> str | None:
    """The body with its last placeholder replaced by line and block; None without a placeholder."""
    at = body.rfind(PLACEHOLDER)
    if at < 0:
        return None
    return body[:at] + line + "\n" + block + body[at + len(PLACEHOLDER):]


def finished_order(run: dict) -> tuple[str, int]:
    """Sorts runs of one name by when they finished; the id, which grows, breaks a tie."""
    return run.get("completed_at") or "", run.get("id") or 0


def superseded(run: dict, runs: list[dict]) -> bool:
    """A cancelled run that a run of the same name finished well after (SMB-M87/Kinetra#380).

    Two events close together each start a record run, and the workflow's concurrency group
    cancels the older one; the head then lists both, so the cancelled twin does not count."""
    if run.get("status") != "completed" or run.get("conclusion") != "cancelled":
        return False
    return any(other is not run and other.get("name") == run.get("name")
               and other.get("status") == "completed" and other.get("conclusion") in GOOD
               and finished_order(other) > finished_order(run) for other in runs)


def failed_checks(runs: list[dict]) -> list[str]:
    """Check runs that are not finished well, as "name: state"; one entry when there are none.

    A cancelled run does not count when a run of the same name finished well after it."""
    if not runs:
        return ["no check runs on the head"]
    bad = []
    for run in runs:
        if superseded(run, runs):
            continue
        if run.get("status") != "completed":
            bad.append(f"{run.get('name')}: {run.get('status')}")
        elif run.get("conclusion") not in GOOD:
            bad.append(f"{run.get('name')}: {run.get('conclusion')}")
    return bad


def check_runs(api: Api, repo: str, sha: str) -> list[dict]:
    runs: list[dict] = []
    page = 1
    while True:
        answer = api("GET", f"repos/{repo}/commits/{sha}/check-runs?per_page=100&page={page}")
        batch = answer.get("check_runs", []) if isinstance(answer, dict) else []
        runs += batch
        if len(batch) < 100:
            return runs
        page += 1


def watch_issues(api: Api, repo: str) -> list[int]:
    """The open issues of the watch of a red main, by number."""
    issues = api("GET", f"repos/{repo}/issues?state=open&creator={BOT}&per_page=100")
    return sorted(int(issue["number"]) for issue in issues or []
                  if isinstance(issue, dict) and issue.get("title") in WATCH_TITLES
                  and "pull_request" not in issue)


def closes(body: str, repo: str, number: int) -> bool:
    """Whether the description closes the issue with a closing keyword, as GitHub reads it: by
    ``#N``, ``OWNER/NAME#N`` or the issue's URL."""
    name = re.escape(repo)
    ref = rf"(?:(?:{name})?#|https://github\.com/{name}/issues/){number}(?!\d)"
    return re.search(rf"\b(?:close[sd]?|fix(?:e[sd])?|resolve[sd]?):?\s+{ref}", body, re.IGNORECASE) is not None


def is_build(name: str) -> bool:
    return any(name == job or name.startswith(job + " (") for job in BUILDS)


def docs_only(runs: list[dict]) -> bool:
    """CI's changes job passed and skipped every build job: the pull request changes no code."""
    builds = [run for run in runs if is_build(str(run.get("name", "")))]
    return (any(run.get("name") == "changes" and run.get("conclusion") == "success" for run in runs)
            and bool(builds) and all(run.get("conclusion") == "skipped" for run in builds))


def changed_files(api: Api, repo: str, pr: int) -> list[str]:
    files: list[str] = []
    page = 1
    while True:
        batch = api("GET", f"repos/{repo}/pulls/{pr}/files?per_page=100&page={page}")
        batch = batch if isinstance(batch, list) else []
        files += [str(entry.get("filename", "")) for entry in batch]
        if len(batch) < 100:
            return files
        page += 1


def red_main(api: Api, repo: str, pr: int, body: str, runs: list[dict]) -> str | None:
    """Why main's red state blocks this merge; None when it does not."""
    open_ = watch_issues(api, repo)
    if not open_ or any(closes(body, repo, number) for number in open_):
        return None
    if docs_only(runs):
        return None
    files = changed_files(api, repo, pr)
    if files and all(name == POINTER for name in files):
        return None
    return f"main is red, #{open_[0]} is open; merge its repair first"


def record_ids(runs: list[dict]) -> set:
    return {run.get("id") for run in runs if run.get("name") == RECORD}


def wait_for_record(api: Api, repo: str, sha: str, before: set, wait: float,
                    sleep: Callable[[float], None]) -> list[dict]:
    """The check runs once the record run started by our own edit has finished.

    GitHub lists the latest run per name, so that run is a record run whose id was not there
    before the edit. Polls every POLL seconds for at most wait seconds. When no new run shows up,
    the edit started none and the current runs stand."""
    waited = 0.0
    while True:
        runs = check_runs(api, repo, sha)
        fresh = [run for run in runs if run.get("name") == RECORD and run.get("id") not in before]
        if fresh and all(run.get("status") == "completed" for run in fresh):
            return runs
        if waited >= wait:
            return runs
        step = min(POLL, wait - waited)
        sleep(step)
        waited += step


def merge(args: argparse.Namespace, api: Api = gh_api,
          sleep: Callable[[float], None] = time.sleep) -> tuple[bool, str]:
    """Checks and merges; (merged, the one line to print)."""
    name = f"{args.repo}#{args.pr}"
    pull = api("GET", f"repos/{args.repo}/pulls/{args.pr}")
    if not isinstance(pull, dict):
        return False, f"not merged {name}: no pull request"
    if pull.get("merged"):
        return False, f"not merged {name}: already merged"
    if pull.get("state") != "open":
        return False, f"not merged {name}: {pull.get('state')}"
    head = pull.get("head", {}).get("sha", "")
    if head != args.sha:
        return False, f"not merged {name}: head is {head[:12]}, not {args.sha[:12]}"
    if pull.get("mergeable_state") == "dirty" or pull.get("mergeable") is False:
        return False, f"not merged {name}: conflict with the base"
    runs = check_runs(api, args.repo, args.sha)
    bad = failed_checks(runs)
    if bad:
        return False, f"not merged {name}: checks {', '.join(bad)}"
    current = pull.get("body") or ""
    blocked = red_main(api, args.repo, args.pr, current, runs)
    if blocked:
        return False, f"not merged {name}: {blocked}"

    filled = f'"session":"{args.session}"' in current if args.session else False
    if args.session and not filled:
        at = args.at or dt.datetime.now(dt.timezone.utc)
        body = fill_effort(current, effort_line(args.written, args.read, args.usd, at),
                           usage_block(args.session, args.role, args.written, args.read, args.usd, at, args.model))
        if body is None:
            return False, f"not merged {name}: no '{PLACEHOLDER}' in the description"
        if not args.dry_run:
            api("PATCH", f"repos/{args.repo}/pulls/{args.pr}", {"body": body})
            runs = wait_for_record(api, args.repo, args.sha, record_ids(runs), args.wait, sleep)
            bad = failed_checks(runs)
            if bad:
                return False, f"not merged {name}: after the effort line, checks {', '.join(bad)}"

    if args.dry_run:
        return True, f"would merge {name} at head {args.sha[:12]}"
    answer = api("PUT", f"repos/{args.repo}/pulls/{args.pr}/merge", {"merge_method": "merge", "sha": args.sha})
    commit = answer.get("sha", "") if isinstance(answer, dict) else ""
    return True, f"merged {name} at {commit}"


def parse_time(text: str) -> dt.datetime:
    moment = dt.datetime.fromisoformat(text.replace("Z", "+00:00"))
    return (moment if moment.tzinfo else moment.replace(tzinfo=dt.timezone.utc)).astimezone(dt.timezone.utc)


def parse_args(argv: list[str]) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__.split("\n", 1)[0])
    parser.add_argument("--repo", required=True, help="OWNER/NAME")
    parser.add_argument("--pr", required=True, type=int)
    parser.add_argument("--sha", required=True, help="the head sha the checks passed on")
    parser.add_argument("--session", help="the worker's session id; fills the effort line")
    parser.add_argument("--role", default="worker", choices=["worker", "orchestrator", "tester", "reviewer", "writer"])
    parser.add_argument("--model", help="the session's model family, e.g. opus (the session's configured_model)")
    parser.add_argument("--written", type=int, help="output_tokens")
    parser.add_argument("--read", type=int, help="input + cache_read + cache_write tokens")
    parser.add_argument("--usd", type=float, help="cost_usd")
    parser.add_argument("--at", type=parse_time, help="UTC time of the get_session call")
    parser.add_argument("--wait", type=float, default=120.0,
                        help="seconds to wait for the record run the effort line starts")
    parser.add_argument("--dry-run", action="store_true")
    args = parser.parse_args(argv)
    if "/" not in args.repo:
        parser.error("--repo must be OWNER/NAME")
    if args.wait < 0:
        parser.error("--wait must not be negative")
    if args.session and None in (args.written, args.read, args.usd):
        parser.error("--session needs --written, --read and --usd")
    return args


def main(argv: list[str] | None = None, api: Api = gh_api,
         sleep: Callable[[float], None] = time.sleep) -> int:
    args = parse_args(sys.argv[1:] if argv is None else argv)
    try:
        merged, line = merge(args, api, sleep)
    except RuntimeError as error:
        merged, line = False, f"not merged {args.repo}#{args.pr}: {error}"
    print(line)
    return 0 if merged else 1


if __name__ == "__main__":
    sys.exit(main())
