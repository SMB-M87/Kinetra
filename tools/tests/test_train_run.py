from __future__ import annotations

import contextlib
import datetime as dt
import io
import os
import sys
import tempfile
import unittest
import unittest.mock
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import lab_ref as lr  # noqa: E402
import train_run as tr  # noqa: E402

REPO = "o/r"
SHA = "a" * 40
BRANCH = "integration/views"


def at(minutes_ago: float) -> str:
    return (dt.datetime.now(dt.timezone.utc) - dt.timedelta(minutes=minutes_ago)).strftime("%Y-%m-%dT%H:%M:%SZ")


def push(number: int, status: str = "in_progress", conclusion: str | None = None, **other: str) -> dict:
    return {"id": number, "event": "push", "head_sha": SHA, "head_branch": BRANCH, "status": status,
            "conclusion": conclusion, "created_at": at(0), **other}


class GitHub:
    def __init__(self, *answers: object, lab: list[dict] | None = None) -> None:
        self.answers = list(answers)
        self.lab = lab or []
        self.slept = 0.0

    def __call__(self, path: str) -> object:
        if path.startswith(f"repos/{lr.LAB}/pulls?"):
            return self.lab
        if path.startswith(f"repos/{lr.LAB}/pulls/"):
            return [{"filename": lr.POINTER_PATH}]
        answer = self.answers.pop(0) if len(self.answers) > 1 else self.answers[0]
        if isinstance(answer, Exception):
            raise answer
        return answer

    def sleep(self, seconds: float) -> None:
        self.slept += seconds


def runs(*items: dict) -> dict:
    return {"workflow_runs": list(items)}


def find(api: GitHub, paired_pr: int | None = None) -> tuple[int | None, str]:
    notes: list[str] = []
    return tr.find(api, REPO, BRANCH, SHA, paired_pr, notes.append, api.sleep), "\n".join(notes)


def wait(api: GitHub) -> tuple[bool, str]:
    notes: list[str] = []
    return tr.wait(api, REPO, 42, notes.append, api.sleep), "\n".join(notes)


class FindTests(unittest.TestCase):
    def test_a_running_a_green_and_a_red_run_are_read(self) -> None:
        for run in (push(42), push(42, "queued"), push(42, "completed", "success"), push(42, "completed", "failure")):
            with self.subTest(run=run):
                self.assertEqual(find(GitHub(runs(run)))[0], 42)

    def test_a_run_that_stopped_or_belongs_elsewhere_is_not_read(self) -> None:
        for run in (push(42, "completed", "cancelled"), push(42, head_branch="integration/other"),
                    push(42, head_sha="b" * 40), push(42, event="pull_request")):
            with self.subTest(run=run):
                self.assertIsNone(find(GitHub(runs(run)))[0])

    def test_only_a_run_of_the_last_hour_is_read(self) -> None:
        for created_at, read in ((at(55), True), (at(65), False), ("", False), ("yesterday", False)):
            with self.subTest(created_at=created_at):
                found = find(GitHub(runs(push(42, "completed", "success", created_at=created_at))))[0]
                self.assertEqual(found, 42 if read else None)

    def test_the_newest_run_is_read(self) -> None:
        self.assertEqual(find(GitHub(runs(push(41), push(43), push(42))))[0], 43)

    def test_a_run_that_appears_late_is_found(self) -> None:
        api = GitHub(runs(), runs(), runs(push(42)))
        self.assertEqual(find(api)[0], 42)
        self.assertEqual(api.slept, 2 * tr.LOOK_AGAIN)

    def test_no_run_means_building_after_a_bounded_wait(self) -> None:
        api = GitHub(runs())
        run, notes = find(api)
        self.assertIsNone(run)
        self.assertEqual(api.slept, tr.APPEARS)
        self.assertIn("this run builds", notes)

    def test_an_error_means_building(self) -> None:
        run, notes = find(GitHub(RuntimeError("HTTP 502")))
        self.assertIsNone(run)
        self.assertIn("::warning", notes)

    def test_a_paired_lab_pull_request_means_building(self) -> None:
        pair = {"number": 9, "body": f"With {lr.KINETRA}#7", "head": {"ref": "x", "repo": {"full_name": lr.LAB}}}
        self.assertIsNone(find(GitHub(runs(push(42)), lab=[pair]), 7)[0])
        self.assertEqual(find(GitHub(runs(push(42)), lab=[pair]), 8)[0], 42)
        self.assertEqual(find(GitHub(runs(push(42)), lab=[pair]))[0], 42)

    def test_a_lab_that_cannot_be_read_means_building(self) -> None:
        class LabDown(GitHub):
            def __call__(self, path: str) -> object:
                if path.startswith(f"repos/{lr.LAB}/"):
                    raise RuntimeError("HTTP 502")
                return super().__call__(path)

        self.assertIsNone(find(LabDown(runs(push(42))), 7)[0])
        self.assertEqual(find(LabDown(runs(push(42))))[0], 42)

    def test_a_run_that_built_the_lab_pull_request_of_the_last_step_means_building(self) -> None:
        pair = {"number": 9, "body": f"With {lr.KINETRA}#5", "head": {"ref": "x", "repo": {"full_name": lr.LAB}}}

        class StepMerged(GitHub):
            def __call__(self, path: str) -> object:
                if path == f"repos/{lr.KINETRA}/commits/{SHA}/pulls":
                    return [{"number": 7, "merge_commit_sha": "c" * 40}, {"number": 5, "merge_commit_sha": SHA}]
                return super().__call__(path)

        api = StepMerged(runs(push(42, "completed", "success")), lab=[pair])
        self.assertEqual(lr.resolve(api, None, SHA, lambda line: None)["pull"], "9")
        self.assertEqual(lr.resolve(api, 7, None, lambda line: None)["ref"], "main")
        self.assertIsNone(find(api, 7)[0], "the run built Lab's pull request 9, but this pull request must fit Lab main")
        self.assertEqual(find(StepMerged(runs(push(42, "completed", "success"))), 7)[0], 42)


class WaitTests(unittest.TestCase):
    def test_it_follows_the_run_to_its_end(self) -> None:
        for conclusion, green in (("success", True), ("failure", False), ("cancelled", False), (None, False)):
            with self.subTest(conclusion=conclusion):
                api = GitHub(push(42, "queued"), push(42), push(42, "completed", conclusion))
                self.assertEqual(wait(api)[0], green)
                self.assertEqual(api.slept, 2 * tr.POLL)

    def test_a_short_outage_is_survived_and_a_long_one_is_red(self) -> None:
        down = RuntimeError("HTTP 502")
        self.assertTrue(wait(GitHub(down, down, push(42, "completed", "success")))[0])
        green, notes = wait(GitHub(down))
        self.assertFalse(green)
        self.assertIn("Re-run this job", notes)

    def test_short_outages_far_apart_do_not_add_up(self) -> None:
        outage = [RuntimeError("HTTP 502")] * (tr.MISSES - 1)
        self.assertTrue(wait(GitHub(*outage, push(42), *outage, push(42, "completed", "success")))[0])


class MainTests(unittest.TestCase):
    def call(self, api: GitHub, *args: str) -> tuple[int, str, str]:
        with tempfile.TemporaryDirectory() as folder:
            output = Path(folder) / "output"
            output.touch()
            said = io.StringIO()
            with unittest.mock.patch.dict(os.environ, GITHUB_OUTPUT=str(output)), contextlib.redirect_stdout(said):
                code = tr.main(list(args), api, api.sleep)
            return code, output.read_text(), said.getvalue()

    def test_find_writes_the_output_the_workflow_reads(self) -> None:
        arguments = ("find", "--repo", REPO, "--branch", BRANCH, "--sha", SHA, "--pr", "7", "--paired-lab")
        self.assertEqual(self.call(GitHub(runs(push(42))), *arguments)[:2], (0, "train_run=42\n"))
        self.assertEqual(self.call(GitHub(runs()), *arguments)[:2], (0, "train_run=\n"))

    def test_wait_ends_with_the_result_of_the_run(self) -> None:
        arguments = ("wait", "--repo", REPO, "--run", "42")
        self.assertEqual(self.call(GitHub(push(42, "completed", "success")), *arguments)[0], 0)
        self.assertEqual(self.call(GitHub(push(42, "completed", "failure")), *arguments)[0], 1)


if __name__ == "__main__":
    unittest.main()
