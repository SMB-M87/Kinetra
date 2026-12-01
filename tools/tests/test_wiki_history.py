"""Tests of tools/wiki_history.py on temporary repositories; no network.

Run: python3 -m unittest discover -s tools/tests
The fixtures' design names are dated 2000 and their outbox pages start with Fixture-, so
a relink of this repository never matches them.
"""

from __future__ import annotations

import contextlib
import importlib.util
import io
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

TOOL = Path(__file__).resolve().parents[1] / "wiki_history.py"
spec = importlib.util.spec_from_file_location("wiki_history", TOOL)
wiki_history = importlib.util.module_from_spec(spec)
sys.modules["wiki_history"] = wiki_history  # dataclasses look their module up by name
spec.loader.exec_module(wiki_history)

ENGINE = "acme/Engine"
LAB = "acme/Lab"
SHA = "a" * 40


def git(root: Path, *args: str) -> str:
    return subprocess.run(["git", "-C", str(root), *args], check=True, capture_output=True, text=True).stdout


def write(root: Path, files: dict[str, str]) -> None:
    for path, text in files.items():
        (root / path).parent.mkdir(parents=True, exist_ok=True)
        (root / path).write_text(text, encoding="utf-8")


def repository(root: Path, files: dict[str, str], submodule: tuple[str, str, str] | None = None) -> Path:
    root.mkdir(parents=True)
    git(root, "init", "-q")
    git(root, "config", "user.email", "test@example.com")
    git(root, "config", "user.name", "Test")
    write(root, files)
    git(root, "add", ".")
    if submodule:
        path, url, sha = submodule
        (root / ".gitmodules").write_text(f'[submodule "{path}"]\n\tpath = {path}\n\turl = {url}\n')
        git(root, "add", ".gitmodules")
        git(root, "update-index", "--add", "--cacheinfo", f"160000,{sha},{path}")
    git(root, "commit", "-q", "-m", "fixture")
    return root


def tree(root: Path) -> dict[str, str]:
    return {
        str(path.relative_to(root)): path.read_text(encoding="utf-8")
        for path in sorted(root.rglob("*"))
        if path.is_file() and ".git" not in path.relative_to(root).parts
    }


INDEX = """# Design documents

## Index

| Date | Document | Status |
| --- | --- | --- |
| 2000-01-03 | [Draft](2000-01-03-draft.md): still open | draft |
| 2000-01-02 | [Second](2000-01-02-second.md): uses [first](2000-01-01-first.md) | implemented |
| 2000-01-01 | [Zeta](2000-01-01-zeta.md): listed first, a later name | implemented |
| 2000-01-01 | [First](2000-01-01-first.md): the start | implemented |
"""

FIRST = """# First

Status: implemented · Branch: `one`

[Directory guide](README.md) · [Code](../../src/engine.cpp#L3) · [Sources](../../src/) · [Root](../..)

See [second](2000-01-02-second.md#decisions), [the draft](2000-01-03-draft.md), [a section](#problem),
[the web](https://example.com/a.md) and [Lab's design](https://github.com/acme/Lab/blob/main/docs/design/2000-01-05-lab.md#why).

`docs/design/2000-01-01-first.md` stays as quoted, and so does [this](2000-01-02-second.md) in `code [x](2000-01-02-second.md)`.

```markdown
[template](2000-01-02-second.md)
```
"""

SECOND = "# Second\n\n**Status** Implemented · **Branch** `two`\n\nAfter [first](2000-01-01-first.md).\n"
ABANDONED = "# Gone\n\nStatus: abandoned · Branch: `x`\n\nNever built.\n"
DRAFT = "# Draft\n\nStatus: draft · Branch: `three`\n\nBuilds on [first](2000-01-01-first.md#first).\n"


def engine_files() -> dict[str, str]:
    return {
        "docs/design/README.md": INDEX,
        "docs/design/2000-01-01-first.md": FIRST,
        "docs/design/2000-01-02-second.md": SECOND,
        "docs/design/2000-01-04-gone.md": ABANDONED,
        "docs/design/2000-01-01-zeta.md": "# Zeta\n\nStatus: implemented\n",
        "docs/design/2000-01-03-draft.md": DRAFT,
        "docs/roadmap.md": "- Item: [design](design/2000-01-01-first.md#test-plan), "
        "[draft](design/2000-01-03-draft.md), `design/2000-01-02-second.md`.\n"
        "- Lab: [its design](https://github.com/acme/Lab/blob/main/docs/design/2000-01-05-lab.md).\n",
        "README.md": "[History](docs/design/2000-01-02-second.md)\n",
        "src/engine.cpp": "// Why: docs/design/2000-01-01-first.md#decisions, not docs/design/2000-01-03-draft.md.\n",
    }


class WikiHistoryTest(unittest.TestCase):
    def setUp(self) -> None:
        self.scratch = tempfile.TemporaryDirectory()
        self.base = Path(self.scratch.name)
        self.engine_wiki = self.base / "engine.wiki"
        self.engine_wiki.mkdir()
        (self.engine_wiki / "Home.md").write_text("Welcome\n")
        self.lab_wiki = self.base / "lab.wiki"
        self.lab_wiki.mkdir()
        (self.lab_wiki / "2000-01-05-lab.md").write_text("# Lab\n")

    def tearDown(self) -> None:
        self.scratch.cleanup()

    def run_tool(self, root: Path, *args: str) -> None:
        wikis = ["--wiki", f"{ENGINE}={self.engine_wiki}", "--wiki", f"{LAB}={self.lab_wiki}"]
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(wiki_history.main([*args, "--root", str(root), *wikis]), 0)

    def move_engine(self) -> Path:
        root = repository(self.base / "engine", engine_files())
        self.run_tool(root, "move", "--repo", ENGINE, "--sha", SHA)
        return root

    def test_moves_finished_designs_and_keeps_current_ones(self) -> None:
        root = self.move_engine()
        designs = sorted(p.name for p in (root / "docs/design").iterdir())
        self.assertEqual(designs, ["2000-01-03-draft.md", "README.md"])
        for page in ("2000-01-01-first", "2000-01-01-zeta", "2000-01-02-second", "2000-01-04-gone"):
            self.assertTrue((self.engine_wiki / "design" / f"{page}.md").is_file(), page)

    def test_moved_page_links(self) -> None:
        self.move_engine()
        page = (self.engine_wiki / "design/2000-01-01-first.md").read_text()
        blob = f"https://github.com/{ENGINE}/blob/{SHA}"
        expected = [
            "# First",
            "",
            f"*Moved from [`docs/design/2000-01-01-first.md`]({blob}/docs/design/2000-01-01-first.md) at commit aaaaaaa.*",
            "",
            "Status: implemented · Branch: `one`",
            "",
            f"[Directory guide]({blob}/docs/design/README.md) · [Code]({blob}/src/engine.cpp#L3) · "
            f"[Sources](https://github.com/{ENGINE}/tree/{SHA}/src) · [Root](https://github.com/{ENGINE}/tree/{SHA})",
            "",
            f"See [second](https://github.com/{ENGINE}/wiki/2000-01-02-second#decisions), "
            f"[the draft]({blob}/docs/design/2000-01-03-draft.md), [a section](#problem),",
            f"[the web](https://example.com/a.md) and [Lab's design](https://github.com/{LAB}/wiki/2000-01-05-lab#why).",
            "",
            f"`docs/design/2000-01-01-first.md` stays as quoted, and so does "
            f"[this](https://github.com/{ENGINE}/wiki/2000-01-02-second) in `code [x](2000-01-02-second.md)`.",
            "",
            "```markdown",
            "[template](2000-01-02-second.md)",
            "```",
        ]
        self.assertEqual(page.splitlines(), expected)

    def test_inbound_links_point_at_the_wiki(self) -> None:
        root = self.move_engine()
        wiki = f"https://github.com/{ENGINE}/wiki"
        self.assertEqual(
            (root / "docs/roadmap.md").read_text(),
            f"- Item: [design]({wiki}/2000-01-01-first#test-plan), "
            "[draft](design/2000-01-03-draft.md), `design/2000-01-02-second.md`.\n"
            f"- Lab: [its design](https://github.com/{LAB}/wiki/2000-01-05-lab).\n",
        )
        self.assertEqual((root / "README.md").read_text(), f"[History]({wiki}/2000-01-02-second)\n")
        self.assertEqual(
            (root / "src/engine.cpp").read_text(),
            f"// Why: {wiki}/2000-01-01-first#decisions, not docs/design/2000-01-03-draft.md.\n",
        )
        draft = (root / "docs/design/2000-01-03-draft.md").read_text()
        self.assertIn(f"[first]({wiki}/2000-01-01-first#first)", draft)

    def test_index_rows_move_to_the_wiki_newest_first(self) -> None:
        root = self.move_engine()
        index = (root / "docs/design/README.md").read_text()
        self.assertIn("| 2000-01-03 | [Draft](2000-01-03-draft.md)", index)
        self.assertNotIn("2000-01-01-first", index)
        self.assertNotIn("2000-01-02-second", index)
        wiki = f"https://github.com/{ENGINE}/wiki"
        rows = [line for line in (self.engine_wiki / "design/Design-documents.md").read_text().splitlines() if line.startswith("| 2000")]
        self.assertEqual(
            rows,
            [
                f"| 2000-01-04 | [Gone]({wiki}/2000-01-04-gone) | abandoned |",
                f"| 2000-01-02 | [Second]({wiki}/2000-01-02-second): uses [first]({wiki}/2000-01-01-first) | implemented |",
                f"| 2000-01-01 | [Zeta]({wiki}/2000-01-01-zeta): listed first, a later name | implemented |",
                f"| 2000-01-01 | [First]({wiki}/2000-01-01-first): the start | implemented |",
            ],
        )
        self.assertEqual((self.engine_wiki / "Home.md").read_text(), "Welcome\n")

    def test_second_run_changes_nothing(self) -> None:
        root = self.move_engine()
        before = (tree(root), tree(self.engine_wiki))
        self.run_tool(root, "move", "--repo", ENGINE, "--sha", "b" * 40)
        self.assertEqual((tree(root), tree(self.engine_wiki)), before)

    def test_a_later_move_merges_into_the_wiki_index(self) -> None:
        root = self.move_engine()
        draft = root / "docs/design/2000-01-03-draft.md"
        draft.write_text(draft.read_text().replace("Status: draft", "Status: implemented"))
        self.run_tool(root, "move", "--repo", ENGINE, "--sha", SHA)
        rows = [line[:12] for line in (self.engine_wiki / "design/Design-documents.md").read_text().splitlines() if line.startswith("| 2000")]
        self.assertEqual(rows, ["| 2000-01-04", "| 2000-01-03", "| 2000-01-02", "| 2000-01-01", "| 2000-01-01"])
        self.assertEqual(sorted(p.name for p in (root / "docs/design").iterdir()), ["README.md"])

    def test_dry_run_writes_nothing(self) -> None:
        root = repository(self.base / "engine", engine_files())
        before = (tree(root), tree(self.engine_wiki))
        self.run_tool(root, "move", "--repo", ENGINE, "--sha", SHA, "--dry-run")
        self.assertEqual((tree(root), tree(self.engine_wiki)), before)

    def test_links_through_a_submodule(self) -> None:
        # The engine's first design is in its wiki; its draft is not.
        (self.engine_wiki / "2000-01-01-first.md").write_text("# First\n")
        sub_sha = "c" * 40
        root = repository(
            self.base / "lab",
            {
                "docs/design/2000-01-05-lab.md": "# Lab\n\nStatus: implemented\n\n"
                "[Engine](../../external/Engine/docs/design/2000-01-01-first.md#why) and "
                "[its draft](../../external/Engine/docs/design/2000-01-03-draft.md) and "
                "[code](../../external/Engine/src/engine.cpp).\n",
                "docs/notes.md": "[Engine](../external/Engine/docs/design/2000-01-01-first.md) and "
                "[draft](../external/Engine/docs/design/2000-01-03-draft.md).\n",
                "tests/lab.cpp": "// external/Engine/docs/design/2000-01-01-first.md\n",
            },
            submodule=("external/Engine", "https://github.com/acme/Engine.git", sub_sha),
        )
        self.lab_wiki.joinpath("2000-01-05-lab.md").unlink()
        self.run_tool(root, "move", "--repo", LAB, "--sha", SHA)
        page = (self.lab_wiki / "design/2000-01-05-lab.md").read_text()
        self.assertIn(f"[Engine](https://github.com/{ENGINE}/wiki/2000-01-01-first#why)", page)
        self.assertIn(f"[its draft](https://github.com/{ENGINE}/blob/{sub_sha}/docs/design/2000-01-03-draft.md)", page)
        self.assertIn(f"[code](https://github.com/{ENGINE}/blob/{sub_sha}/src/engine.cpp)", page)
        self.assertEqual(
            (root / "docs/notes.md").read_text(),
            f"[Engine](https://github.com/{ENGINE}/wiki/2000-01-01-first) and "
            "[draft](../external/Engine/docs/design/2000-01-03-draft.md).\n",
        )
        self.assertEqual((root / "tests/lab.cpp").read_text(), f"// https://github.com/{ENGINE}/wiki/2000-01-01-first\n")

    def test_relink_only_rewrites_links(self) -> None:
        (self.engine_wiki / "2000-01-01-first.md").write_text("# First\n")
        root = repository(self.base / "engine", engine_files())
        self.run_tool(root, "relink", "--repo", ENGINE)
        self.assertTrue((root / "docs/design/2000-01-01-first.md").is_file())
        self.assertIn(f"https://github.com/{ENGINE}/wiki/2000-01-01-first#test-plan", (root / "docs/roadmap.md").read_text())
        self.assertNotIn("2000-01-01-first", (self.engine_wiki / "Home.md").read_text())

    def test_outbox_pages_move_and_inbound_links_follow(self) -> None:
        root = repository(
            self.base / "engine",
            {
                "docs/wiki/Fixture-lessons.md": "# Fixture lessons\n\n[Rules](../../AGENTS.md#git) and [log](Fixture-log.md#x).\n",
                "docs/wiki/Fixture-log.md": "# Fixture log\n",
                "docs/README.md": "[Lessons](wiki/Fixture-lessons.md#ci)\n",
                "tools/check.py": "# docs/wiki/Fixture-lessons.md#ci\n",
            },
        )
        self.run_tool(root, "move", "--repo", ENGINE, "--sha", SHA)
        wiki = f"https://github.com/{ENGINE}/wiki"
        self.assertFalse((root / "docs/wiki").exists())
        self.assertEqual(
            (self.engine_wiki / "history/Fixture-lessons.md").read_text().splitlines()[-1],
            f"[Rules](https://github.com/{ENGINE}/blob/{SHA}/AGENTS.md#git) and [log]({wiki}/Fixture-log#x).",
        )
        self.assertEqual((root / "docs/README.md").read_text(), f"[Lessons]({wiki}/Fixture-lessons#ci)\n")
        self.assertEqual((root / "tools/check.py").read_text(), f"# {wiki}/Fixture-lessons#ci\n")
        self.assertFalse((self.engine_wiki / "design/Design-documents.md").exists())

    def test_history_at_the_top_of_the_wiki_moves_into_folders(self) -> None:
        # The layout before the folders: pages next to Home; a published page stays.
        (self.engine_wiki / "2000-01-01-old.md").write_text("# Old\n")
        (self.engine_wiki / "Design-documents.md").write_text(wiki_history.index_page(ENGINE, ["| 2000-01-01 | [Old](x) | implemented |\n"]))
        (self.engine_wiki / "Fixture-log.md").write_text("# Log\n")
        (self.engine_wiki / "Published.md").write_text(f"{wiki_history.PUBLISHED_MARK} docs/x.md -->\n# X\n")
        root = repository(self.base / "engine", {"docs/design/2000-01-02-new.md": "# New\n\nStatus: implemented\n"})
        self.run_tool(root, "move", "--repo", ENGINE, "--sha", SHA)
        top = sorted(p.name for p in self.engine_wiki.iterdir() if p.is_file())
        self.assertEqual(top, ["Home.md", "Published.md"])
        self.assertEqual(sorted(p.name for p in (self.engine_wiki / "history").iterdir()), ["Fixture-log.md"])
        designs = sorted(p.name for p in (self.engine_wiki / "design").iterdir())
        self.assertEqual(designs, ["2000-01-01-old.md", "2000-01-02-new.md", "Design-documents.md"])
        rows = [line[:12] for line in (self.engine_wiki / "design/Design-documents.md").read_text().splitlines() if line.startswith("| 2000")]
        self.assertEqual(rows, ["| 2000-01-02", "| 2000-01-01"])


if __name__ == "__main__":
    unittest.main()
