"""Tests of tools/wiki_design.py on temporary wiki clones; no network.

Run: python3 -m unittest discover -s tools/tests
The fixtures are dated 2000, so a relink of this repository never matches them.
"""

from __future__ import annotations

import contextlib
import importlib.util
import io
import json
import sys
import tempfile
import unittest
from pathlib import Path

TOOL = Path(__file__).resolve().parents[1] / "wiki_design.py"
spec = importlib.util.spec_from_file_location("wiki_design", TOOL)
wiki_design = importlib.util.module_from_spec(spec)
sys.modules["wiki_design"] = wiki_design
spec.loader.exec_module(wiki_design)

REPO = "acme/Engine"
SINCE = "2000-01-01T00:00:00Z"


def pull(number: int, merged: str | None, title: str = "feat(x): a change", ref: str = "feat/x", body: str = "## Problem\r\n\r\nWhy.") -> dict:
    return {
        "number": number,
        "title": title,
        "merged_at": merged,
        "html_url": f"https://github.com/{REPO}/pull/{number}",
        "head": {"ref": ref},
        "user": {"type": "User"},
        "body": body,
    }


class RecordTest(unittest.TestCase):
    def setUp(self) -> None:
        self.scratch = tempfile.TemporaryDirectory()
        self.wiki = Path(self.scratch.name) / "engine.wiki"
        self.wiki.mkdir()
        self.pulls = [
            pull(3, "2000-01-03T10:00:00Z", "fix(sim): Stop at the Junction!"),
            pull(4, None),  # closed without a merge
            pull(5, "2000-01-03T11:00:00Z", ref="chore/wiki-history"),
            pull(6, "2000-01-03T12:00:00Z", ref="chore/kinetra-pointer"),
            pull(7, "1999-12-31T23:00:00Z"),  # before SINCE
            pull(8, "2000-01-04T09:00:00Z", body=None),
        ]

    def tearDown(self) -> None:
        self.scratch.cleanup()

    def record(self, *extra: str) -> str:
        path = Path(self.scratch.name) / "pulls.json"
        path.write_text(json.dumps(self.pulls))
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            code = wiki_design.main(["record", "--repo", REPO, "--wiki", str(self.wiki), "--pulls", str(path), "--since", SINCE, *extra])
        self.assertEqual(code, 0)
        return out.getvalue()

    def pages(self) -> list[str]:
        return sorted(str(p.relative_to(self.wiki)) for p in self.wiki.rglob("*.md"))

    def test_merged_pull_requests_of_people_become_pages(self) -> None:
        self.record()
        self.assertEqual(
            self.pages(),
            [
                "design/2000-01/2000-01-03/2000-01-03-engine-3-fix-sim-stop-at-the-junction.md",
                "design/2000-01/2000-01-04/2000-01-04-engine-8-feat-x-a-change.md",
            ],
        )
        page = (self.wiki / "design/2000-01/2000-01-03/2000-01-03-engine-3-fix-sim-stop-at-the-junction.md").read_text()
        self.assertEqual(
            page,
            "# fix(sim): Stop at the Junction!\n\n"
            f"*Pull request [{REPO}#3](https://github.com/{REPO}/pull/3), merged 2000-01-03 from `feat/x`.*\n\n"
            "## Problem\n\nWhy.\n",
        )
        empty = (self.wiki / "design/2000-01/2000-01-04/2000-01-04-engine-8-feat-x-a-change.md").read_text()
        self.assertTrue(empty.endswith("*No description.*\n"))

    def test_a_second_run_writes_nothing(self) -> None:
        self.record()
        self.pulls[0]["title"] = "renamed later"
        self.assertIn("0 pull requests recorded", self.record())
        self.assertEqual(len(self.pages()), 2)

    def test_dry_run_writes_nothing(self) -> None:
        self.assertIn("2 pull requests would be recorded", self.record("--dry-run"))
        self.assertEqual(self.pages(), [])

    def test_indexes_read_the_pull_request_line(self) -> None:
        self.record()
        designs = wiki_design.designs(self.wiki)
        self.assertEqual([d.pull for d in designs], [f"[#8](https://github.com/{REPO}/pull/8)", f"[#3](https://github.com/{REPO}/pull/3)"])
        self.assertEqual(
            wiki_design.sidebar_lines(self.wiki),
            ["- [All design documents](Design-documents)", "- [January 2000](Design-2000-01) (2)"],
        )


if __name__ == "__main__":
    unittest.main()
