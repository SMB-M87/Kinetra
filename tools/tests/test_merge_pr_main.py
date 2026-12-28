from __future__ import annotations

import contextlib
import io
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import merge_pr as mp  # noqa: E402
import test_merge_pr as tm  # noqa: E402

REPO = tm.REPO
SHA = tm.SHA
MAIN_SHA = "c" * 40
LATER_SHA = "d" * 40


def check(id_: int, name: str, ends: str) -> dict:
    link = {"id": id_, "name": name, "details_url": f"https://ci.example/{id_}"}
    if ends in ("queued", "in_progress"):
        return {**link, "status": ends, "conclusion": None}
    return {**link, "status": "completed", "conclusion": ends}


SMALL = [check(20, "sync", "success")]
RUNNING = [check(20, "sync", "success"), check(21, "linux", "in_progress")]
GREEN = [check(20, "sync", "success"), check(21, "linux", "success"), check(22, "train", "skipped"),
         check(23, "checks", "success")]
RED = [check(20, "sync", "success"), check(21, "linux", "failure"), check(23, "checks", "failure")]


class FakeMain(tm.FakeGitHub):
    def __init__(self, looks: list, heads: list[str] | None = None, **rest):
        super().__init__(**{"pull": {"base": {"ref": "main"}}, **rest})
        self.looks = looks
        self.heads = heads or [MAIN_SHA]
        self.asked: list[str] = []

    def __call__(self, method: str, path: str, fields: dict | None = None) -> object:
        if method == "GET" and path.endswith("/commits/main"):
            return {"sha": self.heads.pop(0) if len(self.heads) > 1 else self.heads[0]}
        if method == "GET" and "/check-runs" in path and SHA not in path:
            self.asked.append(path.split("/commits/")[1].split("/")[0])
            look = self.looks.pop(0) if len(self.looks) > 1 else self.looks[0]
            if isinstance(look, Exception):
                raise look
            return {"check_runs": [dict(run) for run in look]}
        return super().__call__(method, path, fields)


class PagedMain(FakeMain):
    def __call__(self, method: str, path: str, fields: dict | None = None) -> object:
        if method == "GET" and "/check-runs" in path and SHA not in path:
            page = int(path.rsplit("page=", 1)[1])
            runs = self.looks[0][(page - 1) * 100:page * 100]
            if len(runs) < 100 and len(self.looks) > 1:
                self.looks.pop(0)
            return {"check_runs": [dict(run) for run in runs]}
        return super().__call__(method, path, fields)


class MainMovesAtTheEffortLine(FakeMain):
    def __call__(self, method: str, path: str, fields: dict | None = None) -> object:
        if method == "PATCH":
            self.heads, self.looks = [LATER_SHA], [RUNNING]
        return super().__call__(method, path, fields)


class NoIssues(FakeMain):
    def __call__(self, method: str, path: str, fields: dict | None = None) -> object:
        if method == "GET" and "/issues?" in path:
            raise RuntimeError("HTTP 502")
        return super().__call__(method, path, fields)


def report(fake: tm.FakeGitHub, *extra: str, naps: list[float] | None = None) -> tuple[int, list[str]]:
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        code = mp.main(["--repo", REPO, "--report-main", MAIN_SHA, *extra], api=fake,
                       sleep=(naps if naps is not None else []).append)
    return code, out.getvalue().strip().split("\n")


class AfterMain(unittest.TestCase):
    def refused(self, fake: FakeMain, *extra: str, naps: list[float] | None = None) -> str:
        code, line = tm.run(fake, *tm.USAGE, "--after-main", *extra, naps=naps)
        self.assertEqual((code, fake.writes()), (1, []))
        self.assertNotIn("\n", line)
        return line

    def test_it_waits_through_no_checks_the_small_workflows_and_a_running_check(self):
        fake, naps = FakeMain([[], SMALL, RUNNING, GREEN]), []
        self.assertEqual(tm.run(fake, "--after-main", naps=naps), (0, f"merged {REPO}#7 at {'b' * 40}"))
        self.assertEqual(naps, [mp.MAIN_POLL] * 3)

    def test_each_kind_of_red_check_refuses_at_once_with_its_link(self):
        for ends in ("failure", "timed_out", "cancelled"):
            naps: list[float] = []
            line = self.refused(FakeMain([[check(21, "linux", ends), check(22, "web", "in_progress")]]), naps=naps)
            self.assertEqual(line, f"not merged {REPO}#7: main {MAIN_SHA[:12]} is red, linux: {ends} https://ci.example/21")
            self.assertEqual(naps, [])

    def test_the_wait_that_runs_out_names_what_is_missing(self):
        for look, missing in (([], "no check runs yet"), (SMALL, "no 'checks' yet"), (RUNNING, "linux: in_progress")):
            naps: list[float] = []
            line = self.refused(FakeMain([look]), "--main-wait", "90", naps=naps)
            self.assertEqual(line, f"not merged {REPO}#7: main {MAIN_SHA[:12]} did not finish in 90 s, {missing}")
            self.assertEqual(naps, [60, 30])

    def test_a_newer_run_of_the_same_check_replaces_a_cancelled_one(self):
        fake = FakeMain([[check(19, "sync", "cancelled"), *GREEN]])
        self.assertEqual(tm.run(fake, "--after-main")[0], 0)

    def test_it_follows_a_main_that_moves_during_the_wait(self):
        fake = FakeMain([RUNNING, [], GREEN], heads=[MAIN_SHA, LATER_SHA])
        self.assertEqual(tm.run(fake, "--after-main")[0], 0)
        self.assertEqual(fake.asked, [MAIN_SHA, LATER_SHA, LATER_SHA])

    def test_a_pull_request_that_changed_during_the_wait_is_not_merged(self):
        fake = FakeMain([RUNNING, GREEN])

        def push(_seconds: float) -> None:
            fake.pull["head"] = {"sha": LATER_SHA}
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            code = mp.main(["--repo", REPO, "--pr", "7", "--sha", SHA, "--after-main"], api=fake, sleep=push)
        self.assertEqual((code, fake.writes()), (1, []))
        self.assertIn(f"head is {LATER_SHA[:12]}", out.getvalue())

    def test_a_pull_request_that_cannot_merge_does_not_wait(self):
        fake = FakeMain([RUNNING], pull={"base": {"ref": "main"}, "mergeable": False})
        self.assertIn("conflict", self.refused(fake))
        self.assertEqual(fake.asked, [])

    def test_another_base_is_refused(self):
        fake = FakeMain([GREEN], pull={"base": {"ref": "integration/x"}})
        self.assertIn("--after-main is for a merge into main", self.refused(fake))

    def test_a_short_api_fault_is_waited_out_and_a_lasting_one_is_not(self):
        fault = RuntimeError("HTTP 502")
        self.assertEqual(tm.run(FakeMain([fault, fault, GREEN]), "--after-main")[0], 0)
        self.assertEqual(self.refused(FakeMain([fault])), f"not merged {REPO}#7: HTTP 502")

    def test_the_effort_line_is_filled_after_the_wait(self):
        fake = FakeMain([RUNNING, GREEN], record_after=0)
        self.assertEqual(tm.run(fake, *tm.USAGE, "--after-main")[0], 0)
        self.assertEqual(fake.writes(), ["PATCH", "PUT"])

    def test_a_dry_run_waits_and_writes_nothing(self):
        fake, naps = FakeMain([RUNNING, GREEN]), []
        self.assertEqual(tm.run(fake, "--after-main", "--dry-run", naps=naps)[0], 0)
        self.assertEqual((fake.writes(), naps), ([], [mp.MAIN_POLL]))

    def test_without_the_option_main_is_not_asked(self):
        fake = FakeMain([RED])
        self.assertEqual(tm.run(fake)[0], 0)
        self.assertEqual(fake.asked, [])

    def test_a_check_past_the_first_hundred_still_counts(self):
        many = [check(100 + number, f"job {number}", "success") for number in range(97)]
        page_two = check(300, "windows", "in_progress")
        fake = PagedMain([[*GREEN[1:], *many, page_two], [*GREEN[1:], *many, check(300, "windows", "failure")]])
        naps: list[float] = []
        self.assertIn("is red, windows: failure", self.refused(fake, naps=naps))
        self.assertEqual(naps, [mp.MAIN_POLL])

    def test_an_older_run_that_still_runs_is_waited_for(self):
        fake, naps = FakeMain([[check(19, "sync", "in_progress"), *GREEN], GREEN]), []
        self.assertEqual(tm.run(fake, "--after-main", naps=naps)[0], 0)
        self.assertEqual(naps, [mp.MAIN_POLL])

    def test_a_failed_check_that_runs_again_is_waited_for(self):
        again = [check(21, "linux", "failure"), check(23, "checks", "success"), check(31, "linux", "in_progress")]
        fake, naps = FakeMain([again, [*again[:2], check(31, "linux", "success")]]), []
        self.assertEqual(tm.run(fake, "--after-main", naps=naps)[0], 0)
        self.assertEqual(naps, [mp.MAIN_POLL])

    def test_neutral_ends_well_and_a_check_that_wants_action_does_not(self):
        self.assertEqual(tm.run(FakeMain([[*GREEN, check(24, "lint", "neutral")]]), "--after-main")[0], 0)
        self.assertIn("is red, lint: action_required", self.refused(FakeMain([[*GREEN, check(24, "lint", "action_required")]])))

    def test_a_check_that_ends_at_the_last_look_still_merges(self):
        fake, naps = FakeMain([RUNNING, RUNNING, GREEN]), []
        self.assertEqual(tm.run(fake, "--after-main", "--main-wait", "90", naps=naps)[0], 0)
        self.assertEqual(naps, [60, 30])

    def test_a_watch_issue_opened_during_the_wait_refuses(self):
        fake = FakeMain([RUNNING, GREEN])

        def open_issue(_seconds: float) -> None:
            fake.issues.append({"number": 12, "title": "Windows red on main"})
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            code = mp.main(["--repo", REPO, "--pr", "7", "--sha", SHA, "--after-main"], api=fake, sleep=open_issue)
        self.assertEqual((code, fake.writes()), (1, []))
        self.assertIn("main is red, #12 is open", out.getvalue())

    def test_a_merge_by_someone_else_while_the_record_check_runs_is_waited_for(self):
        fake = MainMovesAtTheEffortLine([GREEN], record_after=1)
        code, line = tm.run(fake, *tm.USAGE, "--after-main", "--main-wait", "90")
        self.assertNotIn("PUT", fake.writes(), "merged while the new head of main still ran its checks")
        self.assertEqual(code, 1)
        self.assertIn(LATER_SHA[:12], line)


class ReportMain(unittest.TestCase):
    def test_a_fault_on_the_watch_issue_keeps_the_tally_and_the_red_checks(self):
        code, lines = report(NoIssues([RED]))
        self.assertEqual(code, 1)
        self.assertEqual(lines[:3], [f"main of {REPO} at {MAIN_SHA[:12]}: failure=2 success=1",
                                     "red linux: failure https://ci.example/21",
                                     "red checks: failure https://ci.example/23"])

    def test_a_green_commit_after_an_empty_list(self):
        fake, naps = FakeMain([[], RUNNING, GREEN]), []
        self.assertEqual(report(fake, naps=naps), (0, [f"main of {REPO} at {MAIN_SHA[:12]}: skipped=1 success=3"]))
        self.assertEqual((naps, fake.writes(), set(fake.asked)), ([mp.MAIN_POLL] * 2, [], {MAIN_SHA}))

    def test_red_checks_and_the_watch_issue_have_their_links(self):
        fake = FakeMain([[check(21, "linux", "failure"), check(24, "web", "in_progress")], RED],
                        issues=[{"number": 12, "title": "CI red on main"}])
        self.assertEqual(report(fake), (1, [
            f"main of {REPO} at {MAIN_SHA[:12]}: failure=2 success=1",
            "red linux: failure https://ci.example/21", "red checks: failure https://ci.example/23",
            f"watch issue open: https://github.com/{REPO}/issues/12"]))

    def test_the_wait_that_runs_out(self):
        self.assertEqual(report(FakeMain([RUNNING]), "--main-wait", "0"), (1, [
            f"main of {REPO} at {MAIN_SHA[:12]}: in_progress=1 success=1",
            "did not finish in 0 s, linux: in_progress"]))
        self.assertEqual(report(FakeMain([[]]), "--main-wait", "0"), (1, [
            f"main of {REPO} at {MAIN_SHA[:12]}: no check runs", "did not finish in 0 s, no check runs yet"]))

    def test_an_open_watch_issue_alone_keeps_the_status(self):
        code, lines = report(FakeMain([GREEN], issues=[{"number": 12, "title": "Windows red on main"}]))
        self.assertEqual((code, len(lines)), (0, 2))

    def test_a_refused_call_is_one_line(self):
        self.assertEqual(report(FakeMain([RuntimeError("HTTP 403")])), (1, [f"no report on main of {REPO}: HTTP 403"]))

    def test_the_arguments_that_do_not_go_together(self):
        for argv in (["--report-main", MAIN_SHA, "--pr", "7"], ["--report-main", MAIN_SHA, "--after-main"],
                     ["--report-main", ""], ["--pr", "7"], ["--sha", SHA],
                     ["--pr", "7", "--sha", SHA, "--main-wait", "-1"]):
            with contextlib.redirect_stderr(io.StringIO()), self.assertRaises(SystemExit) as stop:
                mp.parse_args(["--repo", REPO, *argv])
            self.assertEqual(stop.exception.code, 2, argv)


if __name__ == "__main__":
    unittest.main()
