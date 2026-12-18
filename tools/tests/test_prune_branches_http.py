"""Tests of tools/prune_branches.py through main() and its real HTTP layer, with urlopen
answered in memory; no network. Written by the tester of SMB-M87/Kinetra#451.

Run: python3 -m unittest discover -s tools/tests -p test_prune_branches_http.py
"""

from __future__ import annotations

import importlib.util
import io
import json
import sys
import unittest
import urllib.error
from contextlib import redirect_stderr, redirect_stdout
from datetime import datetime, timedelta, timezone
from pathlib import Path
from unittest import mock
from urllib.parse import parse_qs, unquote, urlsplit

HERE = Path(__file__).resolve().parent
TOOL = HERE.parent / "prune_branches.py"
spec = importlib.util.spec_from_file_location("prune_branches_http_subject", TOOL)
prune_branches = importlib.util.module_from_spec(spec)
spec.loader.exec_module(prune_branches)

OLD = (datetime.now(timezone.utc) - timedelta(days=30)).strftime("%Y-%m-%dT%H:%M:%SZ")


class Response(io.BytesIO):
    def __enter__(self):
        return self

    def __exit__(self, *args):
        self.close()


class Server:
    """One repository as GitHub's REST API answers it. ``branches`` maps a name to its ahead
    count, or None for no common ancestor (the comparison answers 404). Every request is kept
    as (method, raw path) so tests can see what reached GitHub."""

    def __init__(self, repo: str, branches: dict[str, int | None], default: str = "main", pulls: list[dict] = (), fail_compare: int | None = None) -> None:
        self.repo = repo
        self.branches = dict(branches)
        self.default = default
        self.pulls = list(pulls)
        self.fail_compare = fail_compare
        self.requests: list[tuple[str, str]] = []

    def error(self, url: str, code: int):
        return urllib.error.HTTPError(url, code, "error", {}, io.BytesIO(b'{"message":"error"}'))

    def __call__(self, request, timeout=None):
        url = request.full_url
        method = request.get_method()
        parts = urlsplit(url)
        self.requests.append((method, parts.path))
        query = parse_qs(parts.query)
        path = parts.path.removeprefix("/")
        prefix = f"repos/{self.repo}"
        if method == "DELETE":
            name = unquote(path.removeprefix(f"{prefix}/git/refs/heads/"))
            if name not in self.branches:
                raise self.error(url, 422)
            del self.branches[name]
            return Response(b"")
        if path == prefix:
            return Response(json.dumps({"default_branch": self.default}).encode())
        route = path.removeprefix(prefix + "/")
        if route in ("branches", "pulls"):
            items = [{"name": n, "protected": False, "commit": {"sha": f"sha-{n}"}} for n in sorted(self.branches)] if route == "branches" else self.pulls
            size = int(query.get("per_page", ["30"])[0])
            page = int(query.get("page", ["1"])[0])
            return Response(json.dumps(items[(page - 1) * size:page * size]).encode())
        if route.startswith("compare/"):
            if self.fail_compare:
                raise self.error(url, self.fail_compare)
            base, head = unquote(route.removeprefix("compare/")).split("...")
            if base != self.default or head not in self.branches or self.branches[head] is None:
                raise self.error(url, 404)
            ahead = self.branches[head]
            sha = f"sha-{head}" if ahead == 0 else "sha-base"
            body = {"ahead_by": ahead, "merge_base_commit": {"sha": sha, "commit": {"committer": {"date": OLD}}}}
            return Response(json.dumps(body).encode())
        raise self.error(url, 404)


def pull(ref: str, owner_repo: str | None) -> dict:
    return {"head": {"ref": ref, "repo": None if owner_repo is None else {"full_name": owner_repo}}}


def call(server: Server, *argv: str) -> tuple[int, str, str]:
    out, err = io.StringIO(), io.StringIO()
    with mock.patch.object(prune_branches.urllib.request, "urlopen", server), mock.patch.dict("os.environ", {"GH_TOKEN": "t"}), redirect_stdout(out), redirect_stderr(err):
        code = prune_branches.main(list(argv))
    return code, out.getvalue(), err.getvalue()


class ThroughHttp(unittest.TestCase):
    def test_an_open_pull_request_guards_its_head_whatever_the_case_of_the_repo_name(self) -> None:
        # GitHub names are case-insensitive: --repo smb-m87/kinetra is the same repository as
        # the pull request's head repo SMB-M87/Kinetra, so its open pull request guards "wip".
        server = Server("smb-m87/kinetra", {"main": 0, "wip": 0}, pulls=[pull("wip", "SMB-M87/Kinetra")])
        code, out, _ = call(server, "--repo", "smb-m87/kinetra")
        self.assertEqual(code, 0)
        self.assertIn("wip", server.branches)
        self.assertIn("keep wip: head of an open pull request", out)

    def test_an_open_pull_request_on_the_second_page_still_guards(self) -> None:
        pulls = [pull(f"other-{i:03}", "acme/Lab") for i in range(100)] + [pull("wip", "acme/Lab")]
        server = Server("acme/Lab", {"main": 0, "wip": 0}, pulls=pulls)
        code, out, _ = call(server, "--repo", "acme/Lab")
        self.assertEqual(code, 0)
        self.assertIn("wip", server.branches)
        self.assertIn("keep wip: head of an open pull request", out)

    def test_a_pull_request_from_a_deleted_fork_does_not_break_the_run(self) -> None:
        server = Server("acme/Lab", {"main": 0, "empty": 0}, pulls=[pull("empty", None)])
        code, out, _ = call(server, "--repo", "acme/Lab")
        self.assertEqual(code, 0)
        self.assertNotIn("empty", server.branches)
        self.assertIn("deleted empty: 0 ahead of main, head commit 30 days old", out)

    def test_a_dry_run_sends_no_request_but_reads(self) -> None:
        server = Server("acme/Lab", {"main": 0, "a": 0, "b": 0, "c": 2})
        code, out, _ = call(server, "--repo", "acme/Lab", "--dry-run")
        self.assertEqual(code, 0)
        self.assertEqual({method for method, _ in server.requests}, {"GET"})
        self.assertEqual(sorted(server.branches), ["a", "b", "c", "main"])
        self.assertTrue(out.rstrip().endswith("acme/Lab: 4 branches, would delete 2"))

    def test_the_comparison_is_against_the_repository_default_branch(self) -> None:
        # The default branch is "trunk": "main" is an ordinary branch 0 ahead of it.
        server = Server("acme/Lab", {"trunk": 0, "main": 0, "work": 1}, default="trunk")
        code, out, _ = call(server, "--repo", "acme/Lab")
        self.assertEqual(code, 0)
        self.assertEqual(sorted(server.branches), ["trunk", "work"])
        self.assertIn("keep trunk: the default branch", out)
        self.assertIn("keep work: 1 commit ahead of trunk", out)
        self.assertIn(("GET", "/repos/acme/Lab/compare/trunk...main"), server.requests)

    def test_a_name_with_url_characters_is_encoded_on_every_route(self) -> None:
        name = "claude/a#b?c%d+e"
        server = Server("acme/Lab", {"main": 0, name: 0})
        code, out, _ = call(server, "--repo", "acme/Lab")
        self.assertEqual(code, 0)
        self.assertNotIn(name, server.branches)
        self.assertIn(("GET", "/repos/acme/Lab/compare/main...claude/a%23b%3Fc%25d%2Be"), server.requests)
        self.assertIn(("DELETE", "/repos/acme/Lab/git/refs/heads/claude/a%23b%3Fc%25d%2Be"), server.requests)
        self.assertIn(f"deleted {name}:", out)

    def test_a_404_on_the_comparison_keeps_the_branch_and_the_run_goes_on(self) -> None:
        server = Server("acme/Lab", {"main": 0, "bench-data": None, "zz-empty": 0})
        code, out, _ = call(server, "--repo", "acme/Lab")
        self.assertEqual(code, 0)
        self.assertIn("bench-data", server.branches)
        self.assertNotIn("zz-empty", server.branches)
        self.assertIn("keep bench-data: no common ancestor with main, cannot compare", out)

    def test_another_error_on_the_comparison_exits_1_and_deletes_nothing(self) -> None:
        server = Server("acme/Lab", {"main": 0, "empty": 0}, fail_compare=500)
        code, _, err = call(server, "--repo", "acme/Lab")
        self.assertEqual(code, 1)
        self.assertIn("empty", server.branches)
        self.assertNotIn("DELETE", {method for method, _ in server.requests})
        self.assertIn("GitHub refused:", err)
        self.assertIn("answered 500", err)


if __name__ == "__main__":
    unittest.main()
