#!/usr/bin/env python3
"""Lets a merge train's pull request read the full CI run of its branch instead of running it again
(SMB-M87/Kinetra#955). A push to `integration/**` starts that run after every merged step.

    train_run.py find --repo OWNER/NAME --branch integration/x --sha HEAD [--pr N --paired-lab]
    train_run.py wait --repo OWNER/NAME --run RUN_ID

`find` names the run of ci.yml that the push of this head started, as `train_run=<id>` on stdout
and in $GITHUB_OUTPUT, or nothing when the pull request must build: no run turned up within
APPEARS seconds, it was cancelled, it started more than FRESH seconds ago, or, with `--paired-lab`, a Lab pull request belongs to this
Kinetra pull request or to the step that the push merged, so the run of the push may have built
another Lab than this pull request would. Every failure to read GitHub means building.
What remains: Lab's main may have moved, or a Lab pull request may have been closed or unlinked,
in the time since the run started, at most FRESH seconds. The caller checks first that the merge commit holds the same files as the head.

`wait` follows the run to its end. Exit codes: 0 it succeeded, 1 it did not or it could not be read.
Reads the REST API with $GITHUB_TOKEN when set. See
https://github.com/SMB-M87/Kinetra/wiki/Work-workflow-lab#merge-trains.
"""

from __future__ import annotations

import argparse
import datetime as dt
import os
import sys
import time
from typing import Callable

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from lab_ref import github_api, resolve  # noqa: E402

WORKFLOW = "ci.yml"
STOPPED = ("cancelled", "skipped", "stale", "startup_failure")
FRESH = 3600
APPEARS = 60
LOOK_AGAIN = 10
POLL = 60
MISSES = 5

Api = Callable[[str], object]
Sleep = Callable[[float], None]


def started(run: dict) -> float:
    try:
        return dt.datetime.fromisoformat(str(run.get("created_at")).replace("Z", "+00:00")).timestamp()
    except ValueError:
        return 0


def run_of_push(api: Api, repo: str, branch: str, sha: str, now: float) -> int | None:
    answer = api(f"repos/{repo}/actions/workflows/{WORKFLOW}/runs?event=push&head_sha={sha}&per_page=100")
    runs = answer.get("workflow_runs", []) if isinstance(answer, dict) else []
    usable = [run for run in runs
              if run.get("event") == "push" and run.get("head_sha") == sha and run.get("head_branch") == branch
              and now - started(run) <= FRESH
              and not (run.get("status") == "completed" and run.get("conclusion") in STOPPED)]
    return max((int(run["id"]) for run in usable), default=None)


def find(api: Api, repo: str, branch: str, sha: str, paired_pr: int | None, note: Callable[[str], None],
         sleep: Sleep = time.sleep, clock: Callable[[], float] = time.time) -> int | None:
    try:
        if paired_pr is not None:
            unread: list[str] = []
            pairs = [resolve(api, pr, commit, unread.append)["pull"] for pr, commit in ((paired_pr, None), (None, sha))]
            if any(pairs) or any(line.startswith("::warning") for line in unread):
                note("A Lab pull request belongs to this one or to the last step, or that could not be read: "
                     "this run builds.")
                return None
        waited = 0
        while True:
            run = run_of_push(api, repo, branch, sha, clock())
            if run is not None:
                note(f"::notice title=The train's run is read::The push to {branch} at {sha[:7]} runs the full CI in "
                     f"https://github.com/{repo}/actions/runs/{run}; this run waits for it instead of building again.")
                return run
            if waited >= APPEARS:
                note(f"No run of a push to {branch} at {sha[:7]} that started within the hour: this run builds.")
                return None
            sleep(LOOK_AGAIN)
            waited += LOOK_AGAIN
    except Exception as error:  # noqa: BLE001
        note(f"::warning title=The train's run not read::{error}; this run builds.")
        return None


def wait(api: Api, repo: str, run: int, note: Callable[[str], None], sleep: Sleep = time.sleep) -> bool:
    url = f"https://github.com/{repo}/actions/runs/{run}"
    misses = 0
    while True:
        try:
            answer = api(f"repos/{repo}/actions/runs/{run}")
            if not isinstance(answer, dict):
                raise RuntimeError("expected one run")
            misses = 0
        except Exception as error:  # noqa: BLE001
            misses += 1
            if misses >= MISSES:
                note(f"::error title=The train's run not read::{error} ({url}). Re-run this job.")
                return False
            sleep(POLL)
            continue
        if answer.get("status") == "completed":
            conclusion = answer.get("conclusion")
            if conclusion == "success":
                note(f"The train's run succeeded: {url}")
                return True
            note(f"::error title=The train's run is red::It ended as {conclusion}: {url}. "
                 "Repair the branch, or re-run that run's failed jobs and then this job.")
            return False
        sleep(POLL)


def main(argv: list[str] | None = None, api: Api = github_api, sleep: Sleep = time.sleep) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    commands = parser.add_subparsers(dest="command", required=True)
    finder = commands.add_parser("find")
    finder.add_argument("--repo", required=True)
    finder.add_argument("--branch", required=True)
    finder.add_argument("--sha", required=True)
    finder.add_argument("--pr", type=int)
    finder.add_argument("--paired-lab", action="store_true")
    waiter = commands.add_parser("wait")
    waiter.add_argument("--repo", required=True)
    waiter.add_argument("--run", type=int, required=True)
    args = parser.parse_args(argv)
    if args.command == "wait":
        return 0 if wait(api, args.repo, args.run, print, sleep) else 1
    if args.paired_lab and args.pr is None:
        parser.error("--paired-lab needs --pr")
    run = find(api, args.repo, args.branch, args.sha, args.pr if args.paired_lab else None, print, sleep)
    line = f"train_run={run or ''}"
    print(line)
    output = os.environ.get("GITHUB_OUTPUT")
    if output:
        with open(output, "a", encoding="utf-8") as out:
            out.write(line + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
