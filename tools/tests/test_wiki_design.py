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


def pull(number: int, merged: str | None, title: str = "feat(x): a change", ref: str = "feat/x", body: str = "## Problem\r\n\r\nWhy.", base: str = "main") -> dict:
    return {
        "number": number,
        "title": title,
        "merged_at": merged,
        "html_url": f"https://github.com/{REPO}/pull/{number}",
        "head": {"ref": ref},
        "base": {"ref": base},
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
            pull(4, None),
            pull(5, "2000-01-03T11:00:00Z", ref="chore/wiki-history"),
            pull(6, "2000-01-03T12:00:00Z", ref="chore/kinetra-pointer"),
            pull(7, "1999-12-31T23:00:00Z"),
            pull(8, "2000-01-04T09:00:00Z", body=None),
            pull(9, "2000-01-04T10:00:00Z", ref="docs/9-pages", base="wiki"),
            pull(10, "2000-01-04T11:00:00Z", ref="docs/10-rule"),
            pull(11, "2000-01-04T12:00:00Z", ref="chore/1181-kinetra-pointer"),
            pull(12, "2000-01-04T13:00:00Z", ref="chore/bump-kinetra-moved-stubs"),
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

    def test_pages_of_pull_requests_without_impact_are_dropped(self) -> None:
        old = self.wiki / "design/2000-01/2000-01-02/2000-01-02-engine-2-docs-a-rule.md"
        old.parent.mkdir(parents=True)
        old.write_text(f"# docs: a rule\n\n*Pull request [{REPO}#2](https://github.com/{REPO}/pull/2), merged 2000-01-02 from `docs/2-rule`.*\n\nWhy.\n")
        out = self.record()
        self.assertIn("2 pull requests recorded, 1 pages dropped", out)
        self.assertFalse(old.exists())
        self.assertNotIn("engine-9-", " ".join(self.pages()))
        self.assertNotIn("engine-10-", " ".join(self.pages()))
        self.assertNotIn("engine-11-", " ".join(self.pages()))
        self.assertNotIn("engine-12-", " ".join(self.pages()))
        self.assertEqual(len(self.pages()), 2)

    def write_page(self, name: str, text: str) -> Path:
        path = self.wiki / f"design/{name[:7]}/{name[:10]}/{name}.md"
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)
        return path

    def pull_line(self, number: int, day: str, ref: str) -> str:
        return f"*Pull request [{REPO}#{number}](https://github.com/{REPO}/pull/{number}), merged {day} from `{ref}`.*"

    def test_pruning_keeps_pages_of_changes_with_impact_and_written_designs(self) -> None:
        feat = self.write_page("2000-01-02-engine-20-feat-y", f"# feat: y\n\n{self.pull_line(20, '2000-01-02', 'feat/y')}\n\nQuoted:\n\n{self.pull_line(21, '2000-01-02', 'docs/21-x')}\n")
        fix = self.write_page("2000-01-02-engine-22-fix-docs-links", f"# fix\n\n{self.pull_line(22, '2000-01-02', 'fix/docs-links')}\n")
        written = self.write_page("2000-01-02-a-design", "# A design\n\nStatus: Accepted\n\nfrom `docs/x`.\n")
        published = self.write_page("2000-01-02-published", f"<!-- wiki_publish: docs/wiki/design/x.md -->\n# P\n\n{self.pull_line(23, '2000-01-02', 'docs/23-x')}\n")
        self.assertIn("0 pages dropped", self.record())
        for page in (feat, fix, written, published):
            self.assertTrue(page.exists(), page.name)

    def test_a_dry_run_counts_the_pages_it_would_drop_and_removes_none(self) -> None:
        old = self.write_page("2000-01-02-engine-2-docs-a-rule", f"# docs\n\n{self.pull_line(2, '2000-01-02', 'docs/2-rule')}\n")
        self.assertIn("2 pull requests would be recorded, 1 pages dropped", self.record("--dry-run"))
        self.assertTrue(old.exists())

    def test_a_pull_request_against_wiki_gets_no_page_whatever_its_branch(self) -> None:
        self.pulls = [pull(30, "2000-01-05T10:00:00Z", ref="feat/30-pages", base="wiki"), pull(31, "2000-01-05T11:00:00Z", ref="feat/31-x")]
        self.assertIn("1 pull requests recorded", self.record())
        self.assertEqual([p.split("/")[-1] for p in self.pages()], ["2000-01-05-engine-31-feat-x-a-change.md"])

    def test_indexes_and_sidebar_forget_a_dropped_page(self) -> None:
        self.write_page("1999-12-30-engine-1-docs-old", f"# docs: old\n\n{self.pull_line(1, '1999-12-30', 'docs/1-old')}\n")
        self.record()
        self.assertNotIn("1999-12-30-engine-1-docs-old", [d.name for d in wiki_design.designs(self.wiki)])
        self.assertEqual(
            wiki_design.sidebar_lines(self.wiki),
            ["- [All design documents](Design-documents)", "- [January 2000](Design-2000-01) (2)"],
        )
        self.assertNotIn("1999-12", " ".join(wiki_design.index_pages(self.wiki, "")))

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
