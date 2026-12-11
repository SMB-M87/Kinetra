"""Tests for tools/lab_ref.py: which Kinetra-Lab commit CI's `lab` job builds, against a fake
GitHub; no network.

Run: python3 -B -m unittest discover -s tools/tests -p test_lab_ref.py
"""

from __future__ import annotations

import contextlib
import io
import os
import sys
import tempfile
import unittest
import unittest.mock
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import lab_ref as lr  # noqa: E402

LAB = lr.LAB


def pull(number: int, body: str, ref: str = "feature/x", repo: str = LAB) -> dict:
    return {"number": number, "body": body, "head": {"ref": ref, "repo": {"full_name": repo}}}


class FakeGitHub:
    """Answers the GETs lab_ref.py makes; records them."""

    def __init__(self, pulls: list[dict], files: dict[int, list[str]] | None = None,
                 merged: dict[str, list[dict]] | None = None, fail: str | None = None):
        self.pulls = pulls
        self.files = files or {}
        self.merged = merged or {}
        self.fail = fail
        self.calls: list[str] = []

    def __call__(self, path: str) -> object:
        self.calls.append(path)
        if self.fail and self.fail in path:
            raise RuntimeError(f"HTTP 502 on {path}")
        route, _, query = path.partition("?")
        params = dict(item.split("=") for item in query.split("&") if item)
        page, size = int(params.get("page", 1)), int(params.get("per_page", 30))
        if route == f"repos/{LAB}/pulls":
            items = self.pulls
        elif route.startswith(f"repos/{LAB}/pulls/") and route.endswith("/files"):
            number = int(route.split("/")[-2])
            items = [{"filename": name} for name in self.files.get(number, [])]
        elif route.startswith(f"repos/{lr.KINETRA}/commits/") and route.endswith("/pulls"):
            return self.merged.get(route.split("/")[-2], [])
        else:
            raise AssertionError(f"unexpected call {path}")
        return items[(page - 1) * size:page * size]


def run(api: FakeGitHub, pr: int | None = None, commit: str | None = None) -> tuple[dict, str]:
    notes: list[str] = []
    result = lr.resolve(api, pr, commit, notes.append)
    return result, "\n".join(notes)


class LinksTest(unittest.TestCase):
    def test_the_forms_of_a_link(self):
        for body in ("Needs SMB-M87/Kinetra#369 first.", "Kinetra#369", "(smb-m87/kinetra#369)",
                     "https://github.com/SMB-M87/Kinetra/pull/369", "github.com/SMB-M87/Kinetra/issues/369."):
            self.assertTrue(lr.links(body, 369), body)

    def test_not_a_link(self):
        for body in ("Kinetra-Lab#369", "#369", "SMB-M87/Kinetra#3690", "Kinetra#36", "Other/Kinetra#369",
                     "github.com/SMB-M87/Kinetra-Lab/pull/369", "", None):
            self.assertFalse(lr.links(body, 369), body)


class ResolveTest(unittest.TestCase):
    def test_no_lab_pull_request_builds_main(self):
        api = FakeGitHub([pull(5, "unrelated")])
        result, notes = run(api, pr=369)
        self.assertEqual(result, {"ref": "main", "pull": "", "kinetra_pr": "369"})
        self.assertIn("building Lab main", notes)

    def test_a_linked_pull_request_that_moves_the_pointer_is_built(self):
        api = FakeGitHub([pull(840, "Follows SMB-M87/Kinetra#369.")], {840: ["src/a.cpp", lr.POINTER_PATH]})
        result, notes = run(api, pr=369)
        self.assertEqual(result, {"ref": "refs/pull/840/head", "pull": "840", "kinetra_pr": "369"})
        self.assertIn("#840 links", notes)

    def test_a_link_without_a_pointer_move_does_not_count(self):
        api = FakeGitHub([pull(840, "SMB-M87/Kinetra#369")], {840: ["docs/x.md", "external/Kinetra-old"]})
        self.assertEqual(run(api, pr=369)[0]["ref"], "main")

    def test_the_pointer_workflow_pull_request_is_skipped(self):
        api = FakeGitHub([pull(841, "- Kinetra#369: x", ref=lr.POINTER_BRANCH)], {841: [lr.POINTER_PATH]})
        self.assertEqual(run(api, pr=369)[0]["ref"], "main")
        self.assertNotIn(f"repos/{LAB}/pulls/841/files", " ".join(api.calls))

    def test_a_fork_pull_request_is_never_built(self):
        for repo in ("someone/Kinetra-Lab", None):
            fork = pull(842, "Kinetra#369", repo=repo)
            sha = "e" * 40
            # The push to main resolves Kinetra#369, so the --commit case reaches the fork filter.
            api = FakeGitHub([fork], {842: [lr.POINTER_PATH]},
                             merged={sha: [{"number": 369, "merge_commit_sha": sha}]})
            self.assertEqual(run(api, pr=369)[0]["ref"], "main", repo)
            self.assertEqual(run(api, commit=sha)[0], {"ref": "main", "pull": "", "kinetra_pr": "369"}, repo)
            self.assertNotIn(f"repos/{LAB}/pulls/842/files", " ".join(api.calls))

    def test_a_lab_branch_is_built_next_to_a_newer_fork(self):
        api = FakeGitHub([pull(850, "Kinetra#369"), pull(860, "Kinetra#369", repo="someone/Kinetra-Lab")],
                         {850: [lr.POINTER_PATH], 860: [lr.POINTER_PATH]})
        result, notes = run(api, pr=369)
        self.assertEqual(result["pull"], "850")
        self.assertNotIn("Several", notes)

    def test_the_newest_of_several_is_built_with_a_notice(self):
        api = FakeGitHub([pull(850, "Kinetra#369"), pull(860, "Kinetra#369")],
                         {850: [lr.POINTER_PATH], 860: [lr.POINTER_PATH]})
        result, notes = run(api, pr=369)
        self.assertEqual(result["pull"], "860")
        self.assertIn("::notice title=Several Lab pull requests::", notes)
        self.assertIn("#850 also link", notes)

    def test_every_page_of_open_pull_requests_is_read(self):
        pulls = [pull(n, "unrelated") for n in range(1, lr.PAGE + 1)] + [pull(999, "Kinetra#369")]
        api = FakeGitHub(pulls, {999: [lr.POINTER_PATH]})
        self.assertEqual(run(api, pr=369)[0]["pull"], "999")

    def test_a_push_to_main_uses_the_pull_request_it_merged(self):
        sha = "b" * 40
        api = FakeGitHub([pull(840, "Kinetra#364")], {840: [lr.POINTER_PATH]},
                         merged={sha: [{"number": 360, "merge_commit_sha": "c" * 40},
                                       {"number": 364, "merge_commit_sha": sha}]})
        self.assertEqual(run(api, commit=sha)[0], {"ref": "refs/pull/840/head", "pull": "840", "kinetra_pr": "364"})

    def test_a_direct_push_builds_main(self):
        result, notes = run(FakeGitHub([]), commit="d" * 40)
        self.assertEqual(result, {"ref": "main", "pull": "", "kinetra_pr": ""})
        self.assertIn("No pull request merged ddddddd", notes)

    def test_an_api_failure_falls_back_to_main_with_a_warning(self):
        api = FakeGitHub([pull(840, "Kinetra#369")], {840: [lr.POINTER_PATH]}, fail="/files")
        result, notes = run(api, pr=369)
        self.assertEqual(result["ref"], "main")
        self.assertIn("::warning title=Lab pull requests not read::HTTP 502", notes)


class MainTest(unittest.TestCase):
    def test_writes_the_outputs(self):
        api = FakeGitHub([pull(840, "Kinetra#369")], {840: [lr.POINTER_PATH]})
        with tempfile.TemporaryDirectory() as folder:
            output = Path(folder) / "output"
            out = io.StringIO()
            with contextlib.redirect_stdout(out), unittest.mock.patch.dict(os.environ, {"GITHUB_OUTPUT": str(output)}):
                self.assertEqual(lr.main(["--pr", "369"], api=api), 0)
            self.assertEqual(output.read_text(), "ref=refs/pull/840/head\npull=840\nkinetra_pr=369\n")
            self.assertTrue(out.getvalue().endswith("ref=refs/pull/840/head\npull=840\nkinetra_pr=369\n"))


if __name__ == "__main__":
    unittest.main()
