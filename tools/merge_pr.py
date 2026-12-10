#!/usr/bin/env python3
"""Merges a pull request in one step for the orchestrator (SMB-M87/Kinetra#287).

Usage:
  merge_pr.py --repo OWNER/NAME --pr N --sha HEAD_SHA
              [--session ID --written N --read N --usd X [--role worker] [--at TIME]]
              [--dry-run]

It checks that the pull request is open, that its head is still HEAD_SHA, that GitHub reports no
conflict and that every check run on that head finished as success, neutral or skipped (at least
one). With usage numbers, it replaces the last ``Effort: counted by the orchestrator at the merge``
in the description with the effort line and its hidden usage block (docs/github.md#the-effort-line).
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
import subprocess
import sys
from typing import Callable

PLACEHOLDER = "Effort: counted by the orchestrator at the merge"
GOOD = {"success", "neutral", "skipped"}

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
    """The effort line of docs/github.md#the-effort-line, without "this post"."""
    return (f"Effort: {written / 1000:.1f}k tokens written (≈ {round(written / 650)} pages) · "
            f"{read / 1e6:.1f}M read · ${usd:.2f} at {at:%Y-%m} prices, {at:%H:%M} UTC")


def usage_block(session: str, role: str, written: int, read: int, usd: float, at: dt.datetime) -> str:
    data = {"kind": "post", "session": session, "role": role, "written": written, "read": read,
            "usd": usd, "at": at.strftime("%Y-%m-%dT%H:%M:%SZ")}
    return f"<!-- kinetra-usage {json.dumps(data, separators=(',', ':'))} -->"


def fill_effort(body: str, line: str, block: str) -> str | None:
    """The body with its last placeholder replaced by line and block; None without a placeholder."""
    at = body.rfind(PLACEHOLDER)
    if at < 0:
        return None
    return body[:at] + line + "\n" + block + body[at + len(PLACEHOLDER):]


def failed_checks(runs: list[dict]) -> list[str]:
    """Check runs that are not finished well, as "name: state"; one entry when there are none."""
    if not runs:
        return ["no check runs on the head"]
    bad = []
    for run in runs:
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


def merge(args: argparse.Namespace, api: Api = gh_api) -> tuple[bool, str]:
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
    bad = failed_checks(check_runs(api, args.repo, args.sha))
    if bad:
        return False, f"not merged {name}: checks {', '.join(bad)}"

    if args.session:
        at = args.at or dt.datetime.now(dt.timezone.utc)
        body = fill_effort(pull.get("body") or "", effort_line(args.written, args.read, args.usd, at),
                           usage_block(args.session, args.role, args.written, args.read, args.usd, at))
        if body is None:
            return False, f"not merged {name}: no '{PLACEHOLDER}' in the description"
        if not args.dry_run:
            api("PATCH", f"repos/{args.repo}/pulls/{args.pr}", {"body": body})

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
    parser.add_argument("--role", default="worker", choices=["worker", "orchestrator"])
    parser.add_argument("--written", type=int, help="output_tokens")
    parser.add_argument("--read", type=int, help="input + cache_read + cache_write tokens")
    parser.add_argument("--usd", type=float, help="cost_usd")
    parser.add_argument("--at", type=parse_time, help="UTC time of the get_session call")
    parser.add_argument("--dry-run", action="store_true")
    args = parser.parse_args(argv)
    if "/" not in args.repo:
        parser.error("--repo must be OWNER/NAME")
    if args.session and None in (args.written, args.read, args.usd):
        parser.error("--session needs --written, --read and --usd")
    return args


def main(argv: list[str] | None = None, api: Api = gh_api) -> int:
    args = parse_args(sys.argv[1:] if argv is None else argv)
    try:
        merged, line = merge(args, api)
    except RuntimeError as error:
        merged, line = False, f"not merged {args.repo}#{args.pr}: {error}"
    print(line)
    return 0 if merged else 1


if __name__ == "__main__":
    sys.exit(main())
