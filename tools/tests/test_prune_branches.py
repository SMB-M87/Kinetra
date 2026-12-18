"""Tests of tools/prune_branches.py against a GitHub held in memory; no network.

Run: python3 -m unittest discover -s tools/tests
"""

from __future__ import annotations

import importlib.util
import io
import sys
import unittest
from contextlib import redirect_stderr
from datetime import datetime, timedelta, timezone
from pathlib import Path
from unittest import mock
from urllib.parse import parse_qs, unquote, urlsplit

HERE = Path(__file__).resolve().parent
TOOL = HERE.parent / "prune_branches.py"
spec = importlib.util.spec_from_file_location("prune_branches", TOOL)
prune_branches = importlib.util.module_from_spec(spec)
sys.modules["prune_branches"] = prune_branches
spec.loader.exec_module(prune_branches)

REPO = "acme/Lab"
NOW = datetime(2026, 12, 18, 12, 0, tzinfo=timezone.utc)
WEEK = timedelta(days=7)


def stamp(days_ago: float) -> str:
    return (NOW - timedelta(days=days_ago)).strftime("%Y-%m-%dT%H:%M:%SZ")


class FakeGitHub:
    """Branches, open pull requests and comparisons of one repository, and every delete made.

    ``branches`` maps a name to (ahead, head commit age in days, protected); ahead None means
    no common ancestor with main, so the comparison answers 404 (None)."""

    def __init__(self, branches: dict[str, tuple[int | None, float, bool]], open_heads: list[tuple[str, ...]] = (), page: int | None = None) -> None:
        self.branches = dict(branches)
        self.open_heads = [(h + ("main",))[:3] for h in open_heads]
        self.deleted: list[str] = []
        self.compared: list[str] = []
        self.page = page

    def _page(self, items: list, query: dict) -> list:
        size = self.page or int(query.get("per_page", ["30"])[0])
        number = int(query.get("page", ["1"])[0])
        return items[(number - 1) * size:number * size]

    def get(self, path: str):
        parts = urlsplit(path)
        query = parse_qs(parts.query)
        if parts.path == f"repos/{REPO}":
            return {"default_branch": "main"}
        route = parts.path.removeprefix(f"repos/{REPO}/")
        if route == "branches":
            items = [{"name": n, "protected": p, "commit": {"sha": f"sha-{n}"}} for n, (_, _, p) in sorted(self.branches.items())]
            return self._page(items, query)
        if route == "pulls":
            assert query["state"] == ["open"]
            items = [{"head": {"ref": ref, "repo": {"full_name": owner}}, "base": {"ref": base}} for ref, owner, base in self.open_heads]
            return self._page(items, query)
        if route.startswith("compare/"):
            base, head = unquote(route.removeprefix("compare/")).split("...")
            assert base == "main"
            self.compared.append(head)
            ahead, age, _ = self.branches[head]
            if ahead is None:
                return None
            base_sha = f"sha-{head}" if ahead == 0 else "sha-older"
            return {"ahead_by": ahead, "merge_base_commit": {"sha": base_sha, "commit": {"committer": {"date": stamp(age)}}}}
        raise AssertionError(f"unexpected GET {path}")

    def delete(self, path: str) -> None:
        prefix = f"repos/{REPO}/git/refs/heads/"
        assert path.startswith(prefix), path
        name = unquote(path.removeprefix(prefix))
        self.deleted.append(name)
        del self.branches[name]


def run(github: FakeGitHub, dry_run: bool = False) -> tuple[list[str], list[str]]:
    lines: list[str] = []
    pruned = prune_branches.prune(github, REPO, dry_run, WEEK, now=NOW, log=lines.append)
    return pruned, lines


STANDING = {
    "main": (0, 1, True),
    "claude/empty-old": (0, 30, False),
    "claude/with-work": (1, 30, False),
    "claude/young": (0, 2, False),
    "feat/open-pr": (0, 30, False),
    "release": (0, 30, True),
    "bench-data": (None, 60, False),
    "media/shots": (None, 60, False),
}


class Selection(unittest.TestCase):
    def test_deletes_only_an_old_empty_unguarded_branch(self) -> None:
        github = FakeGitHub(STANDING, open_heads=[("feat/open-pr", REPO)])
        pruned, lines = run(github)
        self.assertEqual(pruned, ["claude/empty-old"])
        self.assertEqual(github.deleted, ["claude/empty-old"])
        self.assertIn("deleted claude/empty-old: 0 ahead of main, head commit 30 days old", lines)
        self.assertEqual(lines[-1], f"{REPO}: 8 branches, deleted 1")

    def test_a_branch_with_commits_stays_whatever_its_age(self) -> None:
        github = FakeGitHub({"main": (0, 1, False), "old-work": (3, 400, False), "one": (1, 400, False)})
        pruned, lines = run(github)
        self.assertEqual(pruned, [])
        self.assertIn("keep old-work: 3 commits ahead of main", lines)
        self.assertIn("keep one: 1 commit ahead of main", lines)

    def test_an_open_pull_request_guards_its_head(self) -> None:
        github = FakeGitHub({"main": (0, 1, False), "wip": (0, 30, False)}, open_heads=[("wip", REPO)])
        pruned, lines = run(github)
        self.assertEqual(pruned, [])
        self.assertIn("keep wip: head of an open pull request", lines)
        self.assertNotIn("wip", github.compared)

    def test_a_fork_pull_request_of_the_same_name_does_not_guard(self) -> None:
        github = FakeGitHub({"main": (0, 1, False), "wip": (0, 30, False)}, open_heads=[("wip", "someone/Lab")])
        pruned, _ = run(github)
        self.assertEqual(pruned, ["wip"])

    def test_the_base_of_a_stacked_pull_request_stays(self) -> None:
        github = FakeGitHub({"main": (0, 1, False), "step-1": (0, 30, False), "step-2": (1, 30, False)}, open_heads=[("step-2", REPO, "step-1")])
        pruned, lines = run(github)
        self.assertEqual(pruned, [])
        self.assertIn("keep step-1: base of an open pull request", lines)

    def test_a_protected_branch_stays(self) -> None:
        github = FakeGitHub({"main": (0, 1, False), "release": (0, 30, True)})
        pruned, lines = run(github)
        self.assertEqual(pruned, [])
        self.assertIn("keep release: protected", lines)
        self.assertEqual(github.compared, [])

    def test_the_default_branch_stays_even_unprotected(self) -> None:
        github = FakeGitHub({"main": (0, 30, False)})
        pruned, lines = run(github)
        self.assertEqual(pruned, [])
        self.assertIn("keep main: the default branch", lines)

    def test_a_young_head_commit_stays(self) -> None:
        github = FakeGitHub({"main": (0, 1, False), "fresh": (0, 6.9, False), "week": (0, 7, False)})
        pruned, lines = run(github)
        self.assertEqual(pruned, ["week"])
        self.assertIn("keep fresh: 0 ahead, but head commit is only 6 days old", lines)

    def test_no_common_ancestor_is_skipped_and_said(self) -> None:
        github = FakeGitHub({"main": (0, 1, False), "bench-data": (None, 60, False)})
        pruned, lines = run(github)
        self.assertEqual(pruned, [])
        self.assertIn("keep bench-data: no common ancestor with main, cannot compare", lines)

    def test_a_head_missing_from_the_comparison_stays(self) -> None:
        branch = {"name": "odd", "protected": False, "commit": {"sha": "sha-odd"}}
        compare = {"ahead_by": 0, "merge_base_commit": {"sha": "sha-other", "commit": {"committer": {"date": stamp(30)}}}}
        delete, why = prune_branches.verdict(branch, "main", set(), compare, NOW, WEEK)
        self.assertFalse(delete)
        self.assertEqual(why, "head commit not found in the comparison")


class Runs(unittest.TestCase):
    def test_dry_run_deletes_nothing_and_says_what_it_would(self) -> None:
        github = FakeGitHub(STANDING, open_heads=[("feat/open-pr", REPO)])
        pruned, lines = run(github, dry_run=True)
        self.assertEqual(pruned, ["claude/empty-old"])
        self.assertEqual(github.deleted, [])
        self.assertIn("would delete claude/empty-old: 0 ahead of main, head commit 30 days old", lines)
        self.assertEqual(lines[-1], f"{REPO}: 8 branches, would delete 1")

    def test_a_second_run_deletes_nothing(self) -> None:
        github = FakeGitHub(STANDING, open_heads=[("feat/open-pr", REPO)])
        run(github)
        pruned, lines = run(github)
        self.assertEqual(pruned, [])
        self.assertEqual(github.deleted, ["claude/empty-old"])
        self.assertEqual(lines[-1], f"{REPO}: 7 branches, deleted 0")

    def test_every_page_of_branches_is_read(self) -> None:
        branches = {"main": (0, 1, False)} | {f"b{i:03}": (0, 30, False) for i in range(250)}
        github = FakeGitHub(branches)
        pruned, _ = run(github, dry_run=True)
        self.assertEqual(len(pruned), 250)

    def test_a_slash_in_a_name_reaches_the_refs_route(self) -> None:
        github = FakeGitHub({"main": (0, 1, False), "claude/a b": (0, 30, False)})
        pruned, _ = run(github)
        self.assertEqual(github.deleted, ["claude/a b"])


class Arguments(unittest.TestCase):
    def test_repo_needs_an_owner(self) -> None:
        with redirect_stderr(io.StringIO()), self.assertRaises(SystemExit) as raised:
            prune_branches.main(["--repo", "Lab"])
        self.assertEqual(raised.exception.code, 2)

    def test_min_age_must_be_positive(self) -> None:
        with redirect_stderr(io.StringIO()), self.assertRaises(SystemExit) as raised:
            prune_branches.main(["--repo", REPO, "--min-age-days", "0"])
        self.assertEqual(raised.exception.code, 2)

    def test_a_refusal_exits_1(self) -> None:
        def refuse(self, path, method="GET"):
            raise prune_branches.Refused("nope")

        with mock.patch.object(prune_branches.GitHub, "send", refuse), redirect_stderr(io.StringIO()):
            self.assertEqual(prune_branches.main(["--repo", REPO, "--dry-run"]), 1)


if __name__ == "__main__":
    unittest.main()
