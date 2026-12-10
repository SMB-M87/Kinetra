"""Tests for tools/merge_pr.py: the effort line, the placeholder, the checks and a merge against a
fake GitHub; no network.

Run: python3 -B -m unittest discover -s tools/tests -p test_merge_pr.py
"""

from __future__ import annotations

import contextlib
import datetime as dt
import io
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import merge_pr as mp  # noqa: E402
import usage_ledger as ul  # noqa: E402

REPO = "SMB-M87/Kinetra"
SHA = "a" * 40
AT = dt.datetime(2026, 12, 10, 21, 5, 9, tzinfo=dt.timezone.utc)
BODY = "## What and why\n\nCloses #1\n\n## Review notes\n\nSessions: [worker](https://claude.ai/code/s1)\n" + mp.PLACEHOLDER + "\n"


class FakeGitHub:
    def __init__(self, pull: dict | None = None, runs: list[dict] | None = None):
        self.pull = {"state": "open", "merged": False, "head": {"sha": SHA}, "mergeable": True,
                     "mergeable_state": "clean", "body": BODY, **(pull or {})}
        self.runs = [{"name": "checks", "status": "completed", "conclusion": "success"},
                     {"name": "linux", "status": "completed", "conclusion": "skipped"}] if runs is None else runs
        self.calls: list[tuple[str, str, dict | None]] = []

    def __call__(self, method: str, path: str, fields: dict | None = None) -> object:
        self.calls.append((method, path, fields))
        if method == "GET" and "/check-runs" in path:
            return {"check_runs": self.runs}
        if method == "GET":
            return self.pull
        if method == "PATCH":
            self.pull["body"] = fields["body"]
            return self.pull
        if method == "PUT":
            return {"sha": "b" * 40, "merged": True}
        raise AssertionError(path)

    def writes(self) -> list[str]:
        return [method for method, _, _ in self.calls if method != "GET"]


def run(fake: FakeGitHub, *extra: str) -> tuple[int, str]:
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        code = mp.main(["--repo", REPO, "--pr", "7", "--sha", SHA, *extra], api=fake)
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
