#!/usr/bin/env python3
"""Merges a pull request in one step for the orchestrator (SMB-M87/Kinetra#287).

Usage:
  merge_pr.py --repo OWNER/NAME --pr N --sha HEAD_SHA
              [--session ID --written N --read N --usd X [--role worker|manager] [--model FAMILY] [--step-model FAMILY] [--at TIME]]
              [--wait SECONDS] [--after-main [--main-wait SECONDS]] [--dry-run]
  merge_pr.py --repo OWNER/NAME --report-main SHA [--main-wait SECONDS]

It checks that the pull request is open, that its head is still HEAD_SHA, that GitHub reports no
conflict and that every check run on that head finished as success, neutral or skipped (at least
one). Each check is judged by its newest run of that name (highest id), as GitHub's required
checks are: an older failed or cancelled run of the same name does not count. A re-run gets a
higher id, so a failed re-run is the newest run and still refuses; what clears a red ``record``
such as SMB-M87/Kinetra#535's is the effort-line edit below, which starts a newer ``record`` run
(SMB-M87/Kinetra#538). Without that edit (no ``--session``, or the line already filled) it refuses.
It refuses while the watch's issue of a red ``main`` is open in the repository (SMB-M87/Kinetra#429):
an open issue by github-actions[bot] titled one of WATCH_TITLES. Three pull requests still merge:
the repair, whose description closes that issue; a docs-only one, where CI's ``changes`` job
passed and skipped every ``linux`` and ``windows`` job; and a pointer-only one, which changes only
POINTER. Neither of the last two can make ``main`` redder.
A train step, a pull request into ``integration/*``, skips the builds too, and its gate is named
TRAIN_STEP instead of GATE (SMB-M87/Kinetra#741). It merges into its integration branch on its
light checks, once one of the two gates is there, and never counts as docs-only. After a move to
another base, such as ``main``, its head still has no build, so it is refused until a run for that
base has given it GATE; from then on the old TRAIN_STEP does not count, and neither does
the full run on the train's own branch, whose gate is TRAIN_BRANCH (SMB-M87/Kinetra#955): GATE
read that run, or a run of the merge with the base replaced it. Until that run has its gate, its
unfinished jobs still refuse. Into ``main`` every pull
request needs GATE on its head, because an admin can bypass the ruleset that requires it. With usage numbers, it replaces the last ``Effort: counted by the orchestrator at the merge``
in the description with the effort line and its hidden usage block (https://github.com/SMB-M87/Kinetra/wiki/Work-usage#the-effort-line).
``--step-model`` adds the family of the model a step subagent built the pull request with
(SMB-M87/Kinetra#560).
That edit starts a new ``record`` run on the same head (SMB-M87/Kinetra#361); ``docs-check`` does
not listen to an edit. So a red ``record`` before the edit does not refuse: it waits up to ``--wait``
seconds (default 120) for the new run to finish and decides on it. A description that already
carries this session's usage block is left as it is, so after a timeout a later call merges
once that run is green.
Then it merges with a merge commit, pinned to HEAD_SHA, and prints one line:

  merged OWNER/NAME#N at <merge sha>
  not merged OWNER/NAME#N: <reason>

``--after-main`` is for a merge into ``main`` that must wait for ``main``'s own CI
(SMB-M87/Kinetra#974). Once the pull request itself passes, it waits until every check run on the
head of ``main`` has ended, reading that head again at every look, and then asks the pull request's
questions once more before it merges; it does both again after the wait for ``record``, in which
``main`` can move. A head without GATE has not ended: seconds after a merge it
has no check runs, or only those of the small workflows. It merges nothing when a check of ``main``
is red (its newest run ended as anything but success, neutral or skipped) or when ``--main-wait``
seconds (default 7200) run out. So the repair of a red ``main`` merges without this option.

``--report-main SHA`` merges nothing: it waits the same way for one commit of ``main`` and prints
the tally by conclusion, each red check with its link, each check still unfinished when the wait
ran out, and the watch's open issues. Exit status: 0 all ended well, 1 a red check or the wait ran
out; an open watch issue alone does not change it. The watch runs after GATE, so its issue can open
just after the report; the red checks are there either way.

The numbers come from ``get_session`` with the worker's session id: written = output_tokens,
read = input + cache_read + cache_write tokens, usd = cost_usd, and ``--at`` the time of that
call (default: now, UTC).

It talks to GitHub through ``gh api``, so it works where gh works. ``--dry-run`` reads and checks
but writes nothing; with ``--after-main`` it waits too. Exit status: 0 merged (or would merge), 1 not merged, 2 invalid arguments.
"""

from __future__ import annotations

import argparse
import datetime as dt
import json
import re
import subprocess
import sys
import time
from collections import Counter
from typing import Callable

PLACEHOLDER = "Effort: counted by the orchestrator at the merge"
GOOD = {"success", "neutral", "skipped"}
RESTARTED = ("record",)
POLL = 10
MAIN_POLL = 60
MAIN_WAIT = 7200.0
API_TRIES = 3
WATCH_TITLES = ("CI red on main", "Windows red on main")
BOT = "github-actions%5Bbot%5D"
POINTER = "external/Kinetra"
BUILDS = ("linux", "windows")
MAIN = "main"
TRAINS = "integration/"
GATE = "checks"
TRAIN_STEP = "checks (train step)"
TRAIN_BRANCH = "checks (train)"

Api = Callable[..., object]


def gh_api(method: str, path: str, fields: dict | None = None) -> object:
    cmd = ["gh", "api", "-X", method, path]
    for key, value in (fields or {}).items():
        cmd += ["-f", f"{key}={value}"]
    done = subprocess.run(cmd, capture_output=True, text=True)
    if done.returncode != 0:
        lines = (done.stderr or done.stdout).strip().splitlines()
        raise RuntimeError(lines[-1] if lines else f"gh api {path} failed")
    return json.loads(done.stdout) if done.stdout.strip() else None


def effort_line(written: int, read: int, usd: float, at: dt.datetime) -> str:
    return (f"Effort: {written / 1000:.1f}k tokens written (≈ {round(written / 650)} pages) · "
            f"{read / 1e6:.1f}M read · ${usd:.2f} at {at:%Y-%m} prices, {at:%H:%M} UTC")


def usage_block(session: str, role: str, written: int, read: int, usd: float, at: dt.datetime,
                model: str | None = None, step_model: str | None = None) -> str:
    data = {"kind": "post", "session": session, "role": role, "written": written, "read": read,
            "usd": usd, **({"model": model} if model else {}), **({"step_model": step_model} if step_model else {}),
            "at": at.strftime("%Y-%m-%dT%H:%M:%SZ")}
    return f"<!-- kinetra-usage {json.dumps(data, separators=(',', ':'))} -->"


def fill_effort(body: str, line: str, block: str) -> str | None:
    at = body.rfind(PLACEHOLDER)
    if at < 0:
        return None
    return body[:at] + line + "\n" + block + body[at + len(PLACEHOLDER):]


def newest(runs: list[dict]) -> list[dict]:
    latest: dict[str, tuple[tuple[int, int], dict]] = {}
    for index, run in enumerate(runs):
        key = (run.get("id") or 0, index)
        name = str(run.get("name"))
        if name not in latest or key > latest[name][0]:
            latest[name] = (key, run)
    return [run for _, run in latest.values()]


def failed_checks(runs: list[dict], skip: tuple[str, ...] = ()) -> list[str]:
    if not runs:
        return ["no check runs on the head"]
    bad = []
    for run in newest(runs):
        if run.get("name") in skip:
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
    issues = api("GET", f"repos/{repo}/issues?state=open&creator={BOT}&per_page=100")
    return sorted(int(issue["number"]) for issue in issues or []
                  if isinstance(issue, dict) and issue.get("title") in WATCH_TITLES
                  and "pull_request" not in issue)


def closes(body: str, repo: str, number: int) -> bool:
    name = re.escape(repo)
    ref = rf"(?:(?:{name})?#|https://github\.com/{name}/issues/){number}(?!\d)"
    return re.search(rf"\b(?:close[sd]?|fix(?:e[sd])?|resolve[sd]?):?\s+{ref}", body, re.IGNORECASE) is not None


def is_build(name: str) -> bool:
    return any(name == job or name.startswith(job + " (") for job in BUILDS)


def has_run(runs: list[dict], name: str) -> bool:
    return any(run.get("name") == name for run in runs)


def only_train_step(runs: list[dict]) -> bool:
    return has_run(runs, TRAIN_STEP) and not has_run(runs, GATE)


def gate_problem(base: str, runs: list[dict]) -> str | None:
    if base.startswith(TRAINS):
        if has_run(runs, TRAIN_STEP) or has_run(runs, GATE):
            return None
        return f"no '{TRAIN_STEP}' on the head yet"
    if only_train_step(runs):
        return ("CI ran only the light checks of a train step on this head, not the builds; "
                f"merge {base} into the branch and push")
    if base == MAIN and not has_run(runs, GATE):
        return f"no '{GATE}' on the head yet"
    return None


def superseded(base: str, runs: list[dict]) -> tuple[str, ...]:
    return (TRAIN_STEP, TRAIN_BRANCH) if not base.startswith(TRAINS) and has_run(runs, GATE) else ()


def suite_of(run: dict) -> int | None:
    return (run.get("check_suite") or {}).get("id")


def counted(base: str, runs: list[dict]) -> list[dict]:
    if base.startswith(TRAINS) or not has_run(runs, GATE):
        return runs
    trains = {suite_of(run) for run in runs if run.get("name") == TRAIN_BRANCH} - {None}
    return [run for run in runs if suite_of(run) not in trains]


def docs_only(runs: list[dict]) -> bool:
    if only_train_step(runs):
        return False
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
    open_ = watch_issues(api, repo)
    if not open_ or any(closes(body, repo, number) for number in open_):
        return None
    if docs_only(runs):
        return None
    files = changed_files(api, repo, pr)
    if files and all(name == POINTER for name in files):
        return None
    return f"main is red, #{open_[0]} is open; merge its repair first"


def restarted_ids(runs: list[dict]) -> set:
    return {run.get("id") for run in runs if run.get("name") in RESTARTED}


def wait_for_restart(api: Api, repo: str, sha: str, before: set, wait: float,
                     sleep: Callable[[float], None]) -> list[dict]:
    waited = 0.0
    while True:
        runs = check_runs(api, repo, sha)
        fresh = [run for run in runs if run.get("name") in RESTARTED and run.get("id") not in before]
        latest = [run for run in newest(runs) if run.get("name") in RESTARTED]
        if fresh and all(run.get("status") == "completed" for run in latest):
            return runs
        if waited >= wait:
            return runs
        step = min(POLL, wait - waited)
        sleep(step)
        waited += step


def head_of_main(api: Api, repo: str) -> str:
    answer = api("GET", f"repos/{repo}/commits/{MAIN}")
    sha = answer.get("sha") if isinstance(answer, dict) else None
    if not sha:
        raise RuntimeError(f"no head of {MAIN}")
    return str(sha)


def unfinished(runs: list[dict]) -> list[dict]:
    return [run for run in runs if run.get("status") != "completed"]


def red(runs: list[dict]) -> list[dict]:
    return [run for run in newest(runs) if run.get("status") == "completed" and run.get("conclusion") not in GOOD]


def main_pending(runs: list[dict]) -> str | None:
    if not runs:
        return "no check runs yet"
    open_ = unfinished(runs)
    if open_:
        return ", ".join(f"{run.get('name')}: {run.get('status')}" for run in open_)
    return None if has_run(runs, GATE) else f"no '{GATE}' yet"


def linked(run: dict) -> str:
    return f"{run.get('name')}: {run.get('conclusion')} {run.get('details_url') or run.get('html_url') or ''}".rstrip()


def wait_for_main(api: Api, repo: str, sha: str | None, wait: float, sleep: Callable[[float], None],
                  stop_on_red: bool) -> tuple[str, list[dict], str | None]:
    waited = 0.0
    errors = 0
    while True:
        try:
            commit = sha or head_of_main(api, repo)
            runs = check_runs(api, repo, commit)
            pending = main_pending(runs)
            errors = 0
            if pending is None or waited >= wait or (stop_on_red and red(runs)):
                return commit, runs, pending
        except RuntimeError:
            errors += 1
            if errors >= API_TRIES or waited >= wait:
                raise
        step = min(MAIN_POLL, wait - waited)
        sleep(step)
        waited += step


def main_refusal(args: argparse.Namespace, api: Api, sleep: Callable[[float], None]) -> str | None:
    commit, runs, pending = wait_for_main(api, args.repo, None, args.main_wait, sleep, stop_on_red=True)
    bad = red(runs)
    if bad:
        return f"{MAIN} {commit[:12]} is red, {', '.join(linked(run) for run in bad)}"
    if pending:
        return f"{MAIN} {commit[:12]} did not finish in {args.main_wait:g} s, {pending}"
    return None


def report_main(args: argparse.Namespace, api: Api = gh_api,
                sleep: Callable[[float], None] = time.sleep) -> tuple[bool, str]:
    commit, runs, pending = wait_for_main(api, args.repo, args.report_main, args.main_wait, sleep, stop_on_red=False)
    open_ = unfinished(runs)
    ended = [run for run in newest(runs) if run.get("status") == "completed"]
    tally = Counter(str(run.get("conclusion")) for run in ended) + Counter(str(run.get("status")) for run in open_)
    counts = " ".join(f"{state}={count}" for state, count in sorted(tally.items())) or "no check runs"
    bad = red(runs)
    lines = [f"{MAIN} of {args.repo} at {commit[:12]}: {counts}"]
    lines += [f"red {linked(run)}" for run in bad]
    if pending:
        lines.append(f"did not finish in {args.main_wait:g} s, {pending}")
    try:
        lines += [f"watch issue open: https://github.com/{args.repo}/issues/{number}"
                  for number in watch_issues(api, args.repo)]
    except RuntimeError as error:
        lines.append(f"watch issues not read: {error}")
    return not bad and pending is None, "\n".join(lines)


def examine(args: argparse.Namespace, api: Api) -> tuple[str | None, dict, list[dict]]:
    pull = api("GET", f"repos/{args.repo}/pulls/{args.pr}")
    if not isinstance(pull, dict):
        return "no pull request", {}, []
    if pull.get("merged"):
        return "already merged", pull, []
    if pull.get("state") != "open":
        return str(pull.get("state")), pull, []
    head = pull.get("head", {}).get("sha", "")
    if head != args.sha:
        return f"head is {head[:12]}, not {args.sha[:12]}", pull, []
    if pull.get("mergeable_state") == "dirty" or pull.get("mergeable") is False:
        return "conflict with the base", pull, []
    runs = check_runs(api, args.repo, args.sha)
    edits = bool(args.session) and not is_filled(args, pull) and not args.dry_run
    base = base_of(pull)
    bad = failed_checks(counted(base, runs), superseded(base, runs) + (RESTARTED if edits else ()))
    if bad:
        return f"checks {', '.join(bad)}", pull, runs
    problem = gate_problem(base, runs) or red_main(api, args.repo, args.pr, pull.get("body") or "", runs)
    return problem, pull, runs


def is_filled(args: argparse.Namespace, pull: dict) -> bool:
    return bool(args.session) and f'"session":"{args.session}"' in (pull.get("body") or "")


def base_of(pull: dict) -> str:
    return (pull.get("base") or {}).get("ref") or ""


def examine_after_main(args: argparse.Namespace, api: Api,
                       sleep: Callable[[float], None]) -> tuple[str | None, dict, list[dict]]:
    problem = main_refusal(args, api, sleep)
    if problem:
        return problem, {}, []
    problem, pull, runs = examine(args, api)
    if problem is None and base_of(pull) != MAIN:
        problem = f"the base moved to {base_of(pull)}"
    return problem, pull, runs


def merge(args: argparse.Namespace, api: Api = gh_api,
          sleep: Callable[[float], None] = time.sleep) -> tuple[bool, str]:
    name = f"{args.repo}#{args.pr}"
    problem, pull, runs = examine(args, api)
    if problem is None and args.after_main:
        if base_of(pull) != MAIN:
            problem = f"--after-main is for a merge into {MAIN}, the base is {base_of(pull)}"
        else:
            problem, pull, runs = examine_after_main(args, api, sleep)
    if problem:
        return False, f"not merged {name}: {problem}"
    base = base_of(pull)
    current = pull.get("body") or ""
    filled = is_filled(args, pull)

    if args.session and not filled:
        at = args.at or dt.datetime.now(dt.timezone.utc)
        body = fill_effort(current, effort_line(args.written, args.read, args.usd, at),
                           usage_block(args.session, args.role, args.written, args.read, args.usd, at, args.model,
                                       args.step_model))
        if body is None:
            return False, f"not merged {name}: no '{PLACEHOLDER}' in the description"
        if not args.dry_run:
            api("PATCH", f"repos/{args.repo}/pulls/{args.pr}", {"body": body})
            runs = wait_for_restart(api, args.repo, args.sha, restarted_ids(runs), args.wait, sleep)
            bad = failed_checks(counted(base, runs), superseded(base, runs))
            if bad:
                return False, f"not merged {name}: after the effort line, checks {', '.join(bad)}"
            if args.after_main:
                problem, _, _ = examine_after_main(args, api, sleep)
                if problem:
                    return False, f"not merged {name}: after the effort line, {problem}"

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
    parser.add_argument("--pr", type=int)
    parser.add_argument("--sha", help="the head sha the checks passed on")
    parser.add_argument("--session", help="the worker's session id; fills the effort line")
    parser.add_argument("--role", default="worker", choices=["worker", "manager", "orchestrator", "tester", "reviewer", "writer"])
    parser.add_argument("--model", help="the session's model family, e.g. opus (the session's configured_model)")
    parser.add_argument("--step-model", help="the family of the model a step subagent built the pull request with, "
                        "when it differs from the session's, e.g. sonnet")
    parser.add_argument("--written", type=int, help="output_tokens")
    parser.add_argument("--read", type=int, help="input + cache_read + cache_write tokens")
    parser.add_argument("--usd", type=float, help="cost_usd")
    parser.add_argument("--at", type=parse_time, help="UTC time of the get_session call")
    parser.add_argument("--wait", type=float, default=120.0,
                        help="seconds to wait for the record run the effort line starts")
    parser.add_argument("--after-main", action="store_true",
                        help="merge only after every check on the head of main has ended well")
    parser.add_argument("--report-main", metavar="SHA",
                        help="merge nothing; wait for main's checks on this commit and report them")
    parser.add_argument("--main-wait", type=float, default=MAIN_WAIT,
                        help="seconds to wait for main's checks (default %(default)g)")
    parser.add_argument("--dry-run", action="store_true")
    args = parser.parse_args(argv)
    if "/" not in args.repo:
        parser.error("--repo must be OWNER/NAME")
    if args.wait < 0:
        parser.error("--wait must not be negative")
    if args.main_wait < 0:
        parser.error("--main-wait must not be negative")
    if args.report_main is not None:
        if not args.report_main:
            parser.error("--report-main needs a sha")
        if args.pr is not None or args.sha or args.session or args.after_main:
            parser.error("--report-main merges nothing: leave out --pr, --sha, --session and --after-main")
    elif args.pr is None or not args.sha:
        parser.error("a merge needs --pr and --sha")
    if args.session and None in (args.written, args.read, args.usd):
        parser.error("--session needs --written, --read and --usd")
    return args


def main(argv: list[str] | None = None, api: Api = gh_api,
         sleep: Callable[[float], None] = time.sleep) -> int:
    args = parse_args(sys.argv[1:] if argv is None else argv)
    subject = f"no report on {MAIN} of {args.repo}" if args.report_main else f"not merged {args.repo}#{args.pr}"
    try:
        good, text = (report_main if args.report_main else merge)(args, api, sleep)
    except RuntimeError as error:
        good, text = False, f"{subject}: {error}"
    print(text)
    return 0 if good else 1


if __name__ == "__main__":
    sys.exit(main())
