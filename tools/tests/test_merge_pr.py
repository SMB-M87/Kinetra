from __future__ import annotations

import contextlib
import datetime as dt
import io
import sys
import unittest
import urllib.parse
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import merge_pr as mp  # noqa: E402
import usage_ledger as ul  # noqa: E402

REPO = "SMB-M87/Kinetra"
SHA = "a" * 40
AT = dt.datetime(2026, 12, 10, 21, 5, 9, tzinfo=dt.timezone.utc)
BODY = "## What and why\n\nCloses #1\n\n## Review notes\n\nSessions: [worker](https://claude.ai/code/s1)\n" + mp.PLACEHOLDER + "\n"


class FakeGitHub:
    def __init__(self, pull: dict | None = None, runs: list[dict] | None = None,
                 record_after: int | None = None, record_ends: str = "success",
                 issues: list[dict] | None = None, files: list[str] | None = None):
        self.pull = {"state": "open", "merged": False, "head": {"sha": SHA}, "mergeable": True,
                     "mergeable_state": "clean", "body": BODY, **(pull or {})}
        self.runs = [{"id": 1, "name": "checks", "status": "completed", "conclusion": "success"},
                     {"id": 2, "name": "linux", "status": "completed", "conclusion": "skipped"},
                     {"id": 3, "name": "record", "status": "completed", "conclusion": "success"}] if runs is None else runs
        self.issues = issues or []
        self.files = ["src/a.cpp"] if files is None else files
        self.record_after = record_after
        self.record_ends = record_ends
        self.reads_left: int | None = None
        self.calls: list[tuple[str, str, dict | None]] = []

    def __call__(self, method: str, path: str, fields: dict | None = None) -> object:
        self.calls.append((method, path, fields))
        if method == "GET" and "/check-runs" in path:
            if self.reads_left is not None:
                if self.reads_left == 0:
                    self.runs[-1].update(status="completed", conclusion=self.record_ends)
                self.reads_left -= 1
            return {"check_runs": [dict(run) for run in self.runs]}
        if method == "GET" and "/issues?" in path:
            return [dict(issue) for issue in self.issues]
        if method == "GET" and "/files?" in path:
            page = int(path.rsplit("page=", 1)[1])
            return [{"filename": name} for name in self.files[(page - 1) * 100:page * 100]]
        if method == "GET":
            return self.pull
        if method == "PATCH":
            self.pull["body"] = fields["body"]
            if self.record_after is not None:
                self.runs = [run for run in self.runs if run["name"] != "record"]
                self.runs.append({"id": 99, "name": "record", "status": "in_progress"})
                self.reads_left = self.record_after
            return self.pull
        if method == "PUT":
            return {"sha": "b" * 40, "merged": True}
        raise AssertionError(path)

    def writes(self) -> list[str]:
        return [method for method, _, _ in self.calls if method != "GET"]


def run(fake: FakeGitHub, *extra: str, naps: list[float] | None = None) -> tuple[int, str]:
    out = io.StringIO()
    sleep = (naps if naps is not None else []).append
    with contextlib.redirect_stdout(out):
        code = mp.main(["--repo", REPO, "--pr", "7", "--sha", SHA, *extra], api=fake, sleep=sleep)
    return code, out.getvalue().strip()


USAGE = ("--session", "session_w", "--written", "10123", "--read", "3210000", "--usd", "1.256", "--at", "2026-12-10T21:05:09Z")


class EffortLine(unittest.TestCase):
    def test_the_form_of_the_docs(self):
        self.assertEqual(mp.effort_line(10123, 3210000, 1.256, AT),
                         "Effort: 10.1k tokens written (≈ 16 pages) · 3.2M read · $1.26 at 2026-12 prices, 21:05 UTC")

    def test_the_block_reads_back_in_the_ledger(self):
        block = mp.usage_block("session_w", "worker", 10123, 3210000, 1.256, AT)
        self.assertEqual(ul.parse_blocks(block)[0]["session"], "session_w")
        self.assertIn('"at":"2026-12-10T21:05:09Z"', block)

    def test_the_model_reads_back_in_the_ledger(self):
        block = mp.usage_block("session_w", "tester", 1, 2, 0.5, AT, "claude-sonnet-5-5")
        parsed = ul.parse_blocks(block)[0]
        self.assertEqual((parsed["role"], parsed["model"]), ("tester", "sonnet"))
        self.assertNotIn("model", mp.usage_block("session_w", "worker", 1, 2, 0.5, AT))

    def test_the_step_model_reads_back_in_the_ledger(self):
        block = mp.usage_block("session_m", "worker", 1, 2, 0.5, AT, "opus", "claude-sonnet-5-5")
        parsed = ul.parse_blocks(block)[0]
        self.assertEqual((parsed["model"], parsed["step_model"]), ("opus", "sonnet"))
        self.assertNotIn("step_model", mp.usage_block("session_w", "worker", 1, 2, 0.5, AT, "opus"))

    def test_a_step_model_alone_has_the_fixed_form_and_an_empty_one_is_left_out(self):
        self.assertEqual(mp.usage_block("session_m", "worker", 1, 2, 0.5, AT, None, "sonnet"),
                         '<!-- kinetra-usage {"kind":"post","session":"session_m","role":"worker","written":1,"read":2,'
                         '"usd":0.5,"step_model":"sonnet","at":"2026-12-10T21:05:09Z"} -->')
        self.assertNotIn("step_model", mp.usage_block("session_m", "worker", 1, 2, 0.5, AT, "opus", ""))

    def test_the_last_placeholder_is_replaced(self):
        body = "quoted: " + mp.PLACEHOLDER + "\nend\n" + mp.PLACEHOLDER + "\n"
        self.assertEqual(mp.fill_effort(body, "L", "B"), "quoted: " + mp.PLACEHOLDER + "\nend\nL\nB\n")
        self.assertIsNone(mp.fill_effort("no placeholder", "L", "B"))


class Checks(unittest.TestCase):
    def test_pending_failed_and_none(self):
        self.assertEqual(mp.failed_checks([]), ["no check runs on the head"])
        runs = [{"name": "a", "status": "in_progress"}, {"name": "b", "status": "completed", "conclusion": "failure"},
                {"name": "c", "status": "completed", "conclusion": "neutral"}]
        self.assertEqual(mp.failed_checks(runs), ["a: in_progress", "b: failure"])

    def record(self, id_: int, conclusion: str, completed_at: str) -> dict:
        return {"id": id_, "name": "record", "status": "completed", "conclusion": conclusion,
                "completed_at": completed_at}

    def test_cancelled_then_success_passes(self):
        runs = [self.record(4, "cancelled", "2026-12-11T10:00:05Z"), self.record(5, "success", "2026-12-11T10:00:40Z")]
        self.assertEqual(mp.failed_checks(runs), [])

    def test_success_then_cancelled_refuses(self):
        runs = [self.record(4, "success", "2026-12-11T10:00:05Z"), self.record(5, "cancelled", "2026-12-11T10:00:40Z")]
        self.assertEqual(mp.failed_checks(runs), ["record: cancelled"])

    def test_cancelled_alone_refuses(self):
        self.assertEqual(mp.failed_checks([self.record(4, "cancelled", "2026-12-11T10:00:05Z")]), ["record: cancelled"])

    def test_a_twin_of_another_name_does_not_count(self):
        runs = [self.record(4, "cancelled", "2026-12-11T10:00:05Z"),
                {"id": 5, "name": "checks", "status": "completed", "conclusion": "success", "completed_at": "2026-12-11T10:00:40Z"}]
        self.assertEqual(mp.failed_checks(runs), ["record: cancelled"])

    def test_a_cancelled_twin_does_not_block_the_merge(self):
        fake = FakeGitHub()
        fake.runs.insert(2, {"id": 0, "name": "record", "status": "completed", "conclusion": "cancelled"})
        code, out = run(fake)
        self.assertEqual((code, out), (0, f"merged {REPO}#7 at {'b' * 40}"))


class NewestRun(unittest.TestCase):
    def run_(self, id_: int, name: str, conclusion: str | None) -> dict:
        if conclusion is None:
            return {"id": id_, "name": name, "status": "in_progress"}
        return {"id": id_, "name": name, "status": "completed", "conclusion": conclusion}

    def test_an_older_failure_and_a_newer_success_pass(self):
        runs = [self.run_(5, "record", "success"), self.run_(3, "record", "failure"), self.run_(4, "checks", "success")]
        self.assertEqual(mp.failed_checks(runs), [])

    def test_a_newer_failure_refuses(self):
        runs = [self.run_(3, "record", "success"), self.run_(5, "record", "failure")]
        self.assertEqual(mp.failed_checks(runs), ["record: failure"])

    def test_another_check_failing_refuses(self):
        runs = [self.run_(3, "record", "failure"), self.run_(5, "record", "success"), self.run_(4, "checks", "failure")]
        self.assertEqual(mp.failed_checks(runs), ["checks: failure"])

    def test_a_newer_run_in_progress_is_pending(self):
        runs = [self.run_(3, "record", "success"), self.run_(5, "record", None)]
        self.assertEqual(mp.failed_checks(runs), ["record: in_progress"])

    def test_an_older_failure_does_not_block_the_merge(self):
        fake = FakeGitHub()
        fake.runs.insert(0, self.run_(0, "record", "failure"))
        self.assertEqual(run(fake), (0, f"merged {REPO}#7 at {'b' * 40}"))

    def test_a_failed_rerun_after_a_success_merges_only_through_the_edit(self):
        runs = [self.run_(155768335385, "checks", "success"), self.run_(155768335386, "record", "success"),
                self.run_(155776083765, "record", "failure")]
        fake, naps = FakeGitHub(runs=[dict(r) for r in runs], record_after=1), []
        self.assertEqual(run(fake, *USAGE, naps=naps), (0, f"merged {REPO}#7 at {'b' * 40}"))
        self.assertEqual(naps, [mp.POLL])
        self.assertEqual(fake.writes(), ["PATCH", "PUT"])
        fake = FakeGitHub(runs=[dict(r) for r in runs], record_after=1)
        self.assertEqual(run(fake), (1, f"not merged {REPO}#7: checks record: failure"))
        self.assertEqual(fake.writes(), [])

    def test_a_red_record_before_the_edit_waits_for_its_new_run(self):
        fake, naps = FakeGitHub(record_after=1), []
        fake.runs[2].update(conclusion="failure")
        self.assertEqual(run(fake, *USAGE, naps=naps), (0, f"merged {REPO}#7 at {'b' * 40}"))
        self.assertEqual(naps, [mp.POLL])
        self.assertEqual(fake.writes(), ["PATCH", "PUT"])

    def test_a_red_record_without_a_new_run_is_refused_after_the_wait(self):
        fake, naps = FakeGitHub(), []
        fake.runs[2].update(conclusion="failure")
        code, line = run(fake, *USAGE, "--wait", "10", naps=naps)
        self.assertEqual((code, line), (1, f"not merged {REPO}#7: after the effort line, checks record: failure"))
        self.assertEqual(naps, [10])

    def test_a_red_record_refuses_at_once_without_an_edit(self):
        fake = FakeGitHub()
        fake.runs[2].update(conclusion="failure")
        self.assertEqual(run(fake), (1, f"not merged {REPO}#7: checks record: failure"))
        self.assertEqual(run(fake, *USAGE, "--dry-run")[0], 1)
        self.assertEqual(fake.writes(), [])

    def test_a_red_check_of_another_name_refuses_before_the_edit(self):
        fake = FakeGitHub(record_after=0)
        fake.runs[0].update(conclusion="failure")
        self.assertEqual(run(fake, *USAGE), (1, f"not merged {REPO}#7: checks checks: failure"))
        self.assertEqual(fake.writes(), [])


class NewestRunByContract(unittest.TestCase):
    def run_(self, id_: int, name: str, conclusion: str) -> dict:
        return {"id": id_, "name": name, "status": "completed", "conclusion": conclusion}

    def test_the_newest_run_decides_whatever_order_github_lists_them_in(self):
        runs = [self.run_(9, "record", "failure"), self.run_(2, "record", "success"), self.run_(1, "checks", "success")]
        self.assertEqual(mp.failed_checks(runs), ["record: failure"])

    def test_each_name_is_judged_by_its_own_newest_run_and_named_once(self):
        runs = [self.run_(3, "a", "failure"), self.run_(7, "a", "success"), self.run_(2, "b", "success"),
                self.run_(6, "b", "failure"), self.run_(4, "b", "failure")]
        self.assertEqual(mp.failed_checks(runs), ["b: failure"])

    def test_a_red_record_with_the_line_already_filled_refuses_without_a_write_or_a_wait(self):
        filled = mp.fill_effort(BODY, "Effort: done", '<!-- kinetra-usage {"session":"session_w"} -->')
        fake, naps = FakeGitHub(pull={"body": filled}, record_after=0), []
        fake.runs[2].update(conclusion="failure")
        self.assertEqual(run(fake, *USAGE, naps=naps), (1, f"not merged {REPO}#7: checks record: failure"))
        self.assertEqual((fake.writes(), naps), ([], []))

    def test_a_red_docs_check_which_an_edit_does_not_restart_refuses_before_the_edit(self):
        fake, naps = FakeGitHub(record_after=0), []
        fake.runs.insert(0, self.run_(4, "docs-check", "failure"))
        self.assertEqual(run(fake, *USAGE, naps=naps), (1, f"not merged {REPO}#7: checks docs-check: failure"))
        self.assertEqual((fake.writes(), naps), ([], []))


class RecordAfterTheEdit(unittest.TestCase):
    def test_waits_for_the_new_record_run_and_merges(self):
        fake, naps = FakeGitHub(record_after=2), []
        self.assertEqual(run(fake, *USAGE, naps=naps), (0, f"merged {REPO}#7 at {'b' * 40}"))
        self.assertEqual(naps, [mp.POLL, mp.POLL])
        self.assertEqual(fake.writes(), ["PATCH", "PUT"])

    def test_a_red_new_record_run_is_refused(self):
        fake = FakeGitHub(record_after=0, record_ends="failure")
        code, line = run(fake, *USAGE)
        self.assertEqual((code, line), (1, f"not merged {REPO}#7: after the effort line, checks record: failure"))
        self.assertEqual(fake.writes(), ["PATCH"])

    def test_the_wait_is_bounded(self):
        fake, naps = FakeGitHub(record_after=100), []
        code, line = run(fake, *USAGE, "--wait", "25", naps=naps)
        self.assertEqual((code, line), (1, f"not merged {REPO}#7: after the effort line, checks record: in_progress"))
        self.assertEqual(naps, [10, 10, 5])

    def test_no_new_run_waits_out_the_bound_and_merges(self):
        fake, naps = FakeGitHub(), []
        self.assertEqual(run(fake, *USAGE, "--wait", "20", naps=naps)[0], 0)
        self.assertEqual(naps, [10, 10])

    def test_a_second_call_keeps_the_filled_line_and_merges(self):
        fake = FakeGitHub(record_after=100)
        self.assertEqual(run(fake, *USAGE, "--wait", "0")[0], 1)
        fake.runs[-1].update(status="completed", conclusion="success")
        fake.reads_left, fake.calls = None, []
        self.assertEqual(run(fake, *USAGE)[0], 0)
        self.assertEqual(fake.writes(), ["PUT"])
        self.assertEqual(fake.pull["body"].count("kinetra-usage"), 1)

    def test_a_negative_wait_is_invalid(self):
        with contextlib.redirect_stderr(io.StringIO()), self.assertRaises(SystemExit) as stop:
            mp.parse_args(["--repo", REPO, "--pr", "7", "--sha", SHA, "--wait", "-1"])
        self.assertEqual(stop.exception.code, 2)


RED = {"number": 970, "title": "CI red on main", "user": {"login": "github-actions[bot]"}}
CODE_RUNS = [{"id": 1, "name": "changes", "status": "completed", "conclusion": "success"},
             {"id": 2, "name": "linux (gcc)", "status": "completed", "conclusion": "success"},
             {"id": 3, "name": "windows (CLANG64)", "status": "completed", "conclusion": "success"},
             {"id": 4, "name": "record", "status": "completed", "conclusion": "success"}]


def skipped_builds() -> list[dict]:
    return [{"id": 1, "name": "changes", "status": "completed", "conclusion": "success"},
            {"id": 2, "name": "linux", "status": "completed", "conclusion": "skipped"},
            {"id": 3, "name": "windows (${{ matrix.msystem }})", "status": "completed", "conclusion": "skipped"},
            {"id": 4, "name": "record", "status": "completed", "conclusion": "success"}]


class RedMain(unittest.TestCase):
    def fake(self, body: str = BODY, runs: list[dict] | None = None, issues: list[dict] | None = None,
             files: list[str] | None = None) -> FakeGitHub:
        return FakeGitHub(pull={"body": body}, runs=[dict(r) for r in (runs or CODE_RUNS)],
                          issues=[RED] if issues is None else issues, files=files)

    def test_an_unrelated_code_pull_request_is_refused(self):
        fake = self.fake()
        code, line = run(fake)
        self.assertEqual(code, 1)
        self.assertEqual(line, f"not merged {REPO}#7: main is red, #970 is open; merge its repair first")
        self.assertEqual(fake.writes(), [])

    def test_the_older_title_also_counts(self):
        code, line = run(self.fake(issues=[{**RED, "title": "Windows red on main"}]))
        self.assertEqual(code, 1)
        self.assertIn("#970 is open", line)

    def test_the_repair_merges(self):
        for closing in ("Closes #970", "fixes #970", "Resolved: #970", f"Closes {REPO}#970"):
            with self.subTest(closing=closing):
                code, line = run(self.fake(body=BODY.replace("Closes #1", f"Closes #1\n{closing}")))
                self.assertEqual((code, line), (0, f"merged {REPO}#7 at {'b' * 40}"))

    def test_a_mention_or_another_number_is_no_repair(self):
        for text in ("See #970", "Closes #9701", "Closes #97", "Closes SMB-M87/Other#970"):
            with self.subTest(text=text):
                self.assertEqual(run(self.fake(body=BODY.replace("Closes #1", text)))[0], 1)

    def test_a_docs_only_pull_request_merges(self):
        self.assertEqual(run(self.fake(runs=skipped_builds()))[0], 0)

    def test_a_build_that_ran_is_not_docs_only(self):
        runs = skipped_builds()
        runs[2]["conclusion"] = "success"
        self.assertEqual(run(self.fake(runs=runs))[0], 1)

    def test_skipped_builds_without_a_passed_changes_job_are_not_docs_only(self):
        runs = [r for r in skipped_builds() if r["name"] != "changes"]
        self.assertEqual(run(self.fake(runs=runs))[0], 1)

    def test_a_pointer_only_pull_request_merges(self):
        self.assertEqual(run(self.fake(files=["external/Kinetra"]))[0], 0)

    def test_the_pointer_with_other_files_is_refused(self):
        self.assertEqual(run(self.fake(files=["external/Kinetra", "src/a.cpp"]))[0], 1)

    def test_the_files_are_read_past_the_first_page(self):
        files = ["external/Kinetra"] * 100 + ["src/a.cpp"]
        self.assertEqual(run(self.fake(files=files))[0], 1)

    def test_a_pull_request_or_another_title_is_no_watch_issue(self):
        others = [{**RED, "pull_request": {}}, {**RED, "number": 5, "title": "Something else"}]
        self.assertEqual(run(self.fake(issues=others))[0], 0)

    def test_dry_run_reports_the_refusal(self):
        code, line = run(self.fake(), "--dry-run")
        self.assertEqual(code, 1)
        self.assertIn("main is red", line)


def train_step(conclusion: str = "success") -> list[dict]:
    return skipped_builds() + [{"id": 5, "name": mp.TRAIN_STEP, "status": "completed", "conclusion": conclusion}]


class TrainStep(unittest.TestCase):
    def fake(self, base: str, runs: list[dict], issues: list[dict] | None = None) -> FakeGitHub:
        return FakeGitHub(pull={"base": {"ref": base}}, runs=runs, issues=issues)

    def test_a_green_step_merges_into_its_integration_branch(self):
        fake = self.fake("integration/views", train_step())
        self.assertEqual(run(fake, *USAGE), (0, f"merged {REPO}#7 at {'b' * 40}"))
        self.assertEqual(fake.writes(), ["PATCH", "PUT"])

    def test_a_red_step_is_refused(self):
        code, line = run(self.fake("integration/views", train_step("failure")))
        self.assertEqual((code, line), (1, f"not merged {REPO}#7: checks {mp.TRAIN_STEP}: failure"))

    def test_a_step_moved_to_main_is_refused_before_any_write(self):
        fake = self.fake("main", train_step())
        code, line = run(fake, *USAGE)
        self.assertEqual(code, 1)
        self.assertIn("CI ran only the light checks of a train step", line)
        self.assertEqual(fake.writes(), [])

    def test_nothing_merges_into_main_before_its_gate_is_there(self):
        for runs in ([check(4, "record")], skipped_builds()):
            fake = self.fake("main", runs)
            self.assertEqual(run(fake, *USAGE), (1, f"not merged {REPO}#7: no '{mp.GATE}' on the head yet"))
            self.assertEqual(fake.writes(), [])
            self.assertEqual(run(self.fake("main", runs + [check(5, mp.GATE)]))[0], 0)
            self.assertEqual(run(self.fake("wiki", [check(4, "docs-check")]))[0], 0)

    def test_a_step_moved_to_main_merges_after_a_run_for_main(self):
        gate = {"id": 9, "name": mp.GATE, "status": "completed", "conclusion": "success"}
        self.assertEqual(run(self.fake("main", train_step() + [gate]))[0], 0)

    def test_an_old_step_gate_does_not_count_after_a_run_for_main(self):
        gate = {"id": 9, "name": mp.GATE, "status": "completed", "conclusion": "success"}
        for conclusion in ("cancelled", "failure"):
            with self.subTest(conclusion):
                runs = train_step(conclusion) + [gate]
                self.assertEqual(run(self.fake("main", runs), *USAGE)[0], 0)
                self.assertEqual(run(self.fake("integration/views", runs))[0], 1)
                self.assertEqual(run(self.fake("main", train_step(conclusion) + [{**gate, "conclusion": "failure"}]))[0], 1)

    def test_the_run_on_the_trains_branch_never_replaces_or_blocks_the_gate_of_main(self):
        gate = {"id": 9, "name": mp.GATE, "status": "completed", "conclusion": "success"}
        for conclusion in ("success", "failure"):
            with self.subTest(conclusion):
                branch = {"id": 8, "name": mp.TRAIN_BRANCH, "status": "completed", "conclusion": conclusion}
                self.assertEqual(run(self.fake("main", [branch]))[0], 1)
                self.assertEqual(run(self.fake("main", [branch, gate]))[0], 0)
                self.assertEqual(run(self.fake("main", [branch, {**gate, "conclusion": "failure"}]))[0], 1)

    def test_a_red_job_of_the_run_on_the_trains_branch_does_not_block_a_green_gate_of_main(self):
        def job(number: int, name: str, conclusion: str, suite: int) -> dict:
            return {"id": number, "name": name, "status": "completed", "conclusion": conclusion,
                    "check_suite": {"id": suite}}

        def both(own_lab: str, own_gate: str) -> list[dict]:
            return [job(1, "changes", "success", 100), job(2, "changes", "success", 200),
                    job(3, "lab", own_lab, 100), job(4, "lab", "failure", 200),
                    job(5, mp.GATE, own_gate, 100), job(6, mp.TRAIN_BRANCH, "failure", 200)]

        self.assertEqual(run(self.fake("main", both("failure", "failure")))[0], 1)
        self.assertEqual(run(self.fake("main", both("success", "success"))), (0, f"merged {REPO}#7 at {'b' * 40}"))

    def test_a_train_that_read_the_run_of_its_branch_is_not_docs_only(self):
        built = [{"id": number, "name": name, "status": "completed", "conclusion": "success"}
                 for number, name in ((1, "changes"), (2, "linux"), (3, "windows (CLANG64)"), (4, mp.TRAIN_BRANCH))]
        read = [{"id": number, "name": name, "status": "completed", "conclusion": conclusion}
                for number, name, conclusion in ((11, "changes", "success"), (12, "linux", "skipped"),
                                                 (13, "windows (CLANG64)", "skipped"), (14, "train", "success"),
                                                 (15, mp.GATE, "success"))]
        self.assertEqual(run(self.fake("main", built + read))[0], 0)
        code, line = run(self.fake("main", built + read, [RED]))
        self.assertEqual(code, 1)
        self.assertIn("main is red", line)

    def test_a_docs_only_run_for_main_makes_a_moved_step_docs_only(self):
        gate = {"id": 9, "name": mp.GATE, "status": "completed", "conclusion": "success"}
        self.assertEqual(run(self.fake("main", train_step() + [gate], [RED]))[0], 0)

    def test_a_step_is_not_docs_only_on_a_red_main(self):
        self.assertTrue(mp.docs_only(skipped_builds()))
        self.assertFalse(mp.docs_only(train_step()))
        code, line = run(self.fake("integration/views", train_step(), [RED]))
        self.assertEqual(code, 1)
        self.assertIn("main is red", line)


def check(number: int, name: str, conclusion: str = "success") -> dict:
    return {"id": number, "name": name, "status": "completed", "conclusion": conclusion}


class TrainStepLimits(unittest.TestCase):
    def fake(self, base: str | None, runs: list[dict], **more) -> FakeGitHub:
        pull = {"base": {"ref": base}} if base is not None else {}
        return FakeGitHub(pull={**pull, "body": more.pop("body", BODY)}, runs=runs, **more)

    def test_a_step_whose_gate_has_not_reported_is_refused(self):
        for name, runs in (("ci has not started", [check(4, "record")]),
                           ("the gate is not there yet", [check(1, "changes"), check(4, "record")]),
                           ("the builds are skipped", skipped_builds())):
            with self.subTest(name):
                fake = self.fake("integration/views", runs)
                self.assertEqual(run(fake, *USAGE)[0], 1)
                self.assertEqual(fake.writes(), [])

    def test_a_full_run_also_merges_into_an_integration_branch(self):
        runs = [check(1, "changes"), check(2, "linux"), check(3, "windows (UCRT64)"), check(4, "record"),
                check(5, mp.GATE)]
        self.assertEqual(run(self.fake("integration/views", runs))[0], 0)

    def test_a_step_merges_only_into_an_integration_branch(self):
        for base in ("main", "wiki", "feat/x", "integration", "feat/integration/views", None):
            with self.subTest(base=base):
                fake = self.fake(base, train_step())
                self.assertEqual(run(fake)[0], 1)
                self.assertEqual(fake.writes(), [])

    def test_no_exception_to_a_red_main_lets_a_moved_step_through(self):
        repair = BODY.replace("Closes #1", "Closes #970")
        for name, more in (("repair", {"body": repair}), ("pointer-only", {"files": ["external/Kinetra"]}),
                           ("documentation", {"files": ["docs/a.md"]})):
            with self.subTest(name):
                fake = self.fake("main", train_step(), issues=[RED], **more)
                self.assertEqual(run(fake)[0], 1)
                self.assertEqual(fake.writes(), [])

    def test_a_repair_and_a_pointer_step_merge_on_a_red_main(self):
        repair = BODY.replace("Closes #1", "Closes #970")
        for name, more in (("repair", {"body": repair}), ("pointer-only", {"files": ["external/Kinetra"]})):
            with self.subTest(name):
                fake = self.fake("integration/views", train_step(), issues=[RED], **more)
                self.assertEqual(run(fake), (0, f"merged {REPO}#7 at {'b' * 40}"))


class QueryingGitHub(FakeGitHub):
    def __call__(self, method: str, path: str, fields: dict | None = None) -> object:
        if method == "GET" and "/issues?" in path:
            self.calls.append((method, path, fields))
            query = dict(part.split("=", 1) for part in path.split("?", 1)[1].split("&"))
            state = query.get("state", "open")
            creator = urllib.parse.unquote(query["creator"]) if "creator" in query else None
            return [dict(issue) for issue in self.issues
                    if (state == "all" or issue.get("state", "open") == state)
                    and (creator is None or issue["user"]["login"] == creator)]
        return super().__call__(method, path, fields)


class RedMainByContract(unittest.TestCase):
    def fake(self, body: str = BODY, runs: list[dict] | None = None, issues: list[dict] | None = None,
             files: list[str] | None = None) -> QueryingGitHub:
        return QueryingGitHub(pull={"body": body}, runs=[dict(r) for r in (runs or CODE_RUNS)],
                              issues=[RED] if issues is None else issues, files=files)

    def test_only_an_open_issue_by_the_bot_blocks(self):
        by_a_person = {**RED, "user": {"login": "SMB-M87"}}
        closed = {**RED, "state": "closed"}
        self.assertEqual(run(self.fake(issues=[by_a_person, closed]))[0], 0)
        self.assertEqual(run(self.fake(issues=[by_a_person, closed, RED]))[0], 1)

    def test_a_refusal_leaves_the_effort_placeholder_unwritten(self):
        fake = self.fake()
        code, line = run(fake, "--session", "s1", "--written", "100", "--read", "200", "--usd", "1.5",
                         "--at", "2026-12-18T10:00:00Z")
        self.assertEqual((code, line), (1, f"not merged {REPO}#7: main is red, #970 is open; merge its repair first"))
        self.assertEqual(fake.writes(), [])
        self.assertIn(mp.PLACEHOLDER, fake.pull["body"])

    def test_the_repair_merges_with_its_effort_line(self):
        fake = self.fake(body=BODY.replace("Closes #1", "Closes #970"))
        code, _ = run(fake, "--session", "s1", "--written", "100", "--read", "200", "--usd", "1.5",
                      "--at", "2026-12-18T10:00:00Z", "--wait", "0")
        self.assertEqual(code, 0)
        self.assertEqual(fake.writes(), ["PATCH", "PUT"])

    def test_a_keyword_inside_a_word_is_no_repair(self):
        for text in ("Encloses #970", "Unfixed #970", "Unresolved #970"):
            with self.subTest(text=text):
                self.assertEqual(run(self.fake(body=BODY.replace("Closes #1", text)))[0], 1)

    def test_the_repository_name_in_a_repair_ignores_case(self):
        body = BODY.replace("Closes #1", f"Fixes {REPO.lower()}#970")
        self.assertEqual(run(self.fake(body=body))[0], 0)

    def test_the_issue_url_after_a_keyword_is_a_repair(self):
        body = BODY.replace("Closes #1", f"Closes https://github.com/{REPO}/issues/970")
        self.assertEqual(run(self.fake(body=body))[0], 0)

    def test_a_pull_request_without_files_is_not_pointer_only(self):
        self.assertEqual(run(self.fake(files=[]))[0], 1)

    def test_a_path_that_only_starts_with_the_pointer_is_not_pointer_only(self):
        self.assertEqual(run(self.fake(files=["external/Kinetra-old"]))[0], 1)

    def test_a_skipped_job_of_another_name_does_not_make_docs_only(self):
        runs = [{"id": 1, "name": "changes", "status": "completed", "conclusion": "success"},
                {"id": 2, "name": "linuxdeploy", "status": "completed", "conclusion": "skipped"},
                {"id": 3, "name": "record", "status": "completed", "conclusion": "success"}]
        self.assertEqual(run(self.fake(runs=runs))[0], 1)

    def test_a_clear_main_merges_without_reading_the_files(self):
        fake = self.fake(issues=[])
        self.assertEqual(run(fake)[0], 0)
        self.assertFalse(any("/files?" in path for _, path, _ in fake.calls))


class Merge(unittest.TestCase):
    def test_fills_the_effort_line_and_merges_with_a_merge_commit(self):
        fake = FakeGitHub()
        code, line = run(fake, *USAGE)
        self.assertEqual((code, line), (0, f"merged {REPO}#7 at {'b' * 40}"))
        self.assertEqual(fake.writes(), ["PATCH", "PUT"])
        self.assertNotIn(mp.PLACEHOLDER, fake.pull["body"])
        self.assertIn("Effort: 10.1k tokens written", fake.pull["body"])
        self.assertEqual(fake.calls[-1][2], {"merge_method": "merge", "sha": SHA})

    def test_without_usage_the_description_stays(self):
        fake = FakeGitHub()
        self.assertEqual(run(fake)[0], 0)
        self.assertEqual(fake.writes(), ["PUT"])

    def test_a_moved_head_is_refused(self):
        fake = FakeGitHub(pull={"head": {"sha": "c" * 40}})
        code, line = run(fake, *USAGE)
        self.assertEqual(code, 1)
        self.assertIn("head is cccccccccccc", line)
        self.assertEqual(fake.writes(), [])

    def test_red_or_pending_checks_are_refused(self):
        fake = FakeGitHub(runs=[{"name": "linux", "status": "queued"}])
        code, line = run(fake)
        self.assertEqual((code, line), (1, f"not merged {REPO}#7: checks linux: queued"))
        self.assertEqual(fake.writes(), [])

    def test_a_conflict_is_refused(self):
        self.assertIn("conflict", run(FakeGitHub(pull={"mergeable_state": "dirty"}))[1])

    def test_a_missing_placeholder_is_refused_before_any_write(self):
        fake = FakeGitHub(pull={"body": "Effort: 1.0k tokens written"})
        code, line = run(fake, *USAGE)
        self.assertEqual(code, 1)
        self.assertIn("no 'Effort: counted by the orchestrator at the merge'", line)
        self.assertEqual(fake.writes(), [])

    def test_a_tester_block_with_its_model_is_filled_and_reads_back(self):
        fake = FakeGitHub()
        self.assertEqual(run(fake, *USAGE, "--role", "tester", "--model", "claude-opus-5[1m]")[0], 0)
        parsed = ul.parse_blocks(fake.pull["body"])
        self.assertEqual([(b["role"], b["model"]) for b in parsed], [("tester", "opus")])

    def test_a_manager_block_with_its_step_model_is_filled_and_reads_back(self):
        fake = FakeGitHub()
        self.assertEqual(run(fake, *USAGE, "--model", "opus", "--step-model", "sonnet")[0], 0)
        parsed = ul.parse_blocks(fake.pull["body"])
        self.assertEqual([(b["model"], b["step_model"]) for b in parsed], [("opus", "sonnet")])

    def test_a_manager_role_block_carries_the_step_model(self):
        fake = FakeGitHub()
        self.assertEqual(run(fake, *USAGE, "--role", "manager", "--model", "opus", "--step-model", "sonnet")[0], 0)
        parsed = ul.parse_blocks(fake.pull["body"])
        self.assertEqual([(b["role"], b["step_model"]) for b in parsed], [("manager", "sonnet")])

    def test_an_unknown_role_is_refused(self):
        fake = FakeGitHub()
        with contextlib.redirect_stderr(io.StringIO()), self.assertRaises(SystemExit) as raised:
            run(fake, *USAGE, "--role", "managr")
        self.assertEqual(raised.exception.code, 2)

    def test_every_role_the_ledger_knows_is_accepted(self):
        for role in ul.ROLES:
            fake = FakeGitHub()
            self.assertEqual(run(fake, *USAGE, "--role", role)[0], 0, role)
            self.assertEqual([b["role"] for b in ul.parse_blocks(fake.pull["body"])], [role])

    def test_a_step_model_without_usage_numbers_leaves_the_description_alone(self):
        fake = FakeGitHub()
        self.assertEqual(run(fake, "--step-model", "sonnet")[0], 0)
        self.assertEqual(fake.pull["body"], BODY)
        self.assertNotIn("PATCH", fake.writes())

    def test_the_step_model_is_not_added_to_a_description_already_filled(self):
        filled = BODY.replace(mp.PLACEHOLDER, mp.effort_line(1, 2, 0.5, AT) + "\n"
                              + mp.usage_block("session_w", "worker", 1, 2, 0.5, AT, "opus"))
        fake = FakeGitHub(pull={"body": filled})
        self.assertEqual(run(fake, *USAGE, "--model", "opus", "--step-model", "sonnet")[0], 0)
        self.assertEqual(fake.pull["body"], filled)

    def test_an_unknown_role_is_refused(self):
        with contextlib.redirect_stderr(io.StringIO()), self.assertRaises(SystemExit) as stop:
            mp.parse_args(["--repo", REPO, "--pr", "7", "--sha", SHA, "--role", "session"])
        self.assertEqual(stop.exception.code, 2)

    def test_dry_run_writes_nothing(self):
        fake = FakeGitHub()
        self.assertEqual(run(fake, *USAGE, "--dry-run"), (0, f"would merge {REPO}#7 at head {SHA[:12]}"))
        self.assertEqual(fake.writes(), [])

    def test_a_refused_call_is_one_line(self):
        def refuse(method, path, fields=None):
            raise RuntimeError("HTTP 403")
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            code = mp.main(["--repo", REPO, "--pr", "7", "--sha", SHA], api=refuse)
        self.assertEqual((code, out.getvalue().strip()), (1, f"not merged {REPO}#7: HTTP 403"))

    def test_session_needs_the_numbers(self):
        with contextlib.redirect_stderr(io.StringIO()), self.assertRaises(SystemExit) as stop:
            mp.parse_args(["--repo", REPO, "--pr", "7", "--sha", SHA, "--session", "s"])
        self.assertEqual(stop.exception.code, 2)


if __name__ == "__main__":
    unittest.main()
