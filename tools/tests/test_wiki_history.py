"""Tests of tools/wiki_history.py on temporary repositories; no network.

Run: python3 -m unittest discover -s tools/tests
The fixtures' dated pages are dated 2000 and the others start with Fixture-, so a relink
of this repository never matches them.
"""

from __future__ import annotations

import contextlib
import importlib.util
import io
import re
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


FIRST = """# First

Status: implemented · Branch: `one`

[Guide](../README.md) · [Code](../../src/engine.cpp#L3) · [Sources](../../src/) · [Root](../..)

See [second](2000-01-02-second.md#decisions), [lessons](Fixture-lessons.md), [a section](#problem),
[the web](https://example.com/a.md) and [Lab's design](https://github.com/acme/Lab/blob/main/docs/design/2000-01-05-lab.md#why).

`docs/wiki/2000-01-01-first.md` stays as quoted, and so does [this](2000-01-02-second.md) in `code [x](2000-01-02-second.md)`.

```markdown
[template](2000-01-02-second.md)
```
"""


def engine_files() -> dict[str, str]:
    return {
        "docs/wiki/2000-01-01-first.md": FIRST,
        "docs/wiki/2000-01-02-second.md": "# Second\n\nAfter [first](2000-01-01-first.md).\n",
        "docs/wiki/Fixture-lessons.md": "# Fixture lessons\n\n[Rules](../../AGENTS.md#git) and [first](2000-01-01-first.md#x).\n",
        "docs/README.md": "# Docs\n",
        "docs/notes.md": "- [Design](wiki/2000-01-01-first.md#test-plan), `wiki/2000-01-02-second.md`,\n"
        "  [old design](design/2000-01-07-old.md#why) and [missing](design/2000-01-08-missing.md).\n"
        "- Lab: [its design](https://github.com/acme/Lab/blob/main/docs/design/2000-01-05-lab.md).\n",
        "README.md": "[History](docs/wiki/2000-01-02-second.md)\n",
        "src/engine.cpp": "// Why: docs/wiki/2000-01-01-first.md#decisions, not docs/design/2000-01-08-missing.md.\n",
    }


class WikiHistoryTest(unittest.TestCase):
    def setUp(self) -> None:
        self.scratch = tempfile.TemporaryDirectory()
        self.base = Path(self.scratch.name)
        self.engine_wiki = self.base / "engine.wiki"
        (self.engine_wiki / "design/2000-01/2000-01-07").mkdir(parents=True)
        (self.engine_wiki / "Home.md").write_text("Welcome\n")
        (self.engine_wiki / "design/2000-01/2000-01-07/2000-01-07-old.md").write_text("# Old\n")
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

    def test_outbox_pages_move_into_their_folders(self) -> None:
        root = self.move_engine()
        self.assertFalse((root / "docs/wiki").exists())
        for path in (
            "design/2000-01/2000-01-01/2000-01-01-first.md",
            "design/2000-01/2000-01-02/2000-01-02-second.md",
            "history/Fixture-lessons.md",
        ):
            self.assertTrue((self.engine_wiki / path).is_file(), path)
        self.assertEqual((self.engine_wiki / "Home.md").read_text(), "Welcome\n")

    def test_moved_page_links(self) -> None:
        self.move_engine()
        page = (self.engine_wiki / "design/2000-01/2000-01-01/2000-01-01-first.md").read_text()
        blob = f"https://github.com/{ENGINE}/blob/{SHA}"
        wiki = f"https://github.com/{ENGINE}/wiki"
        expected = [
            "# First",
            "",
            f"*Moved from [`docs/wiki/2000-01-01-first.md`]({blob}/docs/wiki/2000-01-01-first.md) at commit aaaaaaa.*",
            "",
            "Status: implemented · Branch: `one`",
            "",
            f"[Guide]({blob}/docs/README.md) · [Code]({blob}/src/engine.cpp#L3) · "
            f"[Sources](https://github.com/{ENGINE}/tree/{SHA}/src) · [Root](https://github.com/{ENGINE}/tree/{SHA})",
            "",
            f"See [second]({wiki}/2000-01-02-second#decisions), [lessons]({wiki}/Fixture-lessons), [a section](#problem),",
            f"[the web](https://example.com/a.md) and [Lab's design](https://github.com/{LAB}/wiki/2000-01-05-lab#why).",
            "",
            f"`docs/wiki/2000-01-01-first.md` stays as quoted, and so does "
            f"[this]({wiki}/2000-01-02-second) in `code [x](2000-01-02-second.md)`.",
            "",
            "```markdown",
            "[template](2000-01-02-second.md)",
            "```",
        ]
        self.assertEqual(page.splitlines(), expected)
        lessons = (self.engine_wiki / "history/Fixture-lessons.md").read_text().splitlines()[-1]
        self.assertEqual(lessons, f"[Rules](https://github.com/{ENGINE}/blob/{SHA}/AGENTS.md#git) and [first]({wiki}/2000-01-01-first#x).")

    def test_inbound_links_point_at_the_wiki(self) -> None:
        root = self.move_engine()
        wiki = f"https://github.com/{ENGINE}/wiki"
        self.assertEqual(
            (root / "docs/notes.md").read_text(),
            f"- [Design]({wiki}/2000-01-01-first#test-plan), `wiki/2000-01-02-second.md`,\n"
            f"  [old design]({wiki}/2000-01-07-old#why) and [missing](design/2000-01-08-missing.md).\n"
            f"- Lab: [its design](https://github.com/{LAB}/wiki/2000-01-05-lab).\n",
        )
        self.assertEqual((root / "README.md").read_text(), f"[History]({wiki}/2000-01-02-second)\n")
        self.assertEqual(
            (root / "src/engine.cpp").read_text(),
            f"// Why: {wiki}/2000-01-01-first#decisions, not docs/design/2000-01-08-missing.md.\n",
        )

    def test_second_run_changes_nothing(self) -> None:
        root = self.move_engine()
        before = (tree(root), tree(self.engine_wiki))
        self.run_tool(root, "move", "--repo", ENGINE, "--sha", "b" * 40)
        self.assertEqual((tree(root), tree(self.engine_wiki)), before)

    def test_dry_run_writes_nothing(self) -> None:
        root = repository(self.base / "engine", engine_files())
        (self.engine_wiki / "2000-01-09-top.md").write_text("# Top\n")
        before = (tree(root), tree(self.engine_wiki))
        self.run_tool(root, "move", "--repo", ENGINE, "--sha", SHA, "--dry-run")
        self.assertEqual((tree(root), tree(self.engine_wiki)), before)

    def test_links_through_a_submodule(self) -> None:
        # The engine's old design is in its wiki; a missing one is not.
        sub_sha = "c" * 40
        root = repository(
            self.base / "lab",
            {
                "docs/wiki/2000-01-06-lab.md": "# Lab\n\n"
                "[Engine](../../external/Engine/docs/design/2000-01-07-old.md#why) and "
                "[missing](../../external/Engine/docs/design/2000-01-08-missing.md) and "
                "[code](../../external/Engine/src/engine.cpp).\n",
                "docs/notes.md": "[Engine](../external/Engine/docs/design/2000-01-07-old.md) and "
                "[missing](../external/Engine/docs/design/2000-01-08-missing.md).\n",
                "tests/lab.cpp": "// external/Engine/docs/design/2000-01-07-old.md\n",
            },
            submodule=("external/Engine", "https://github.com/acme/Engine.git", sub_sha),
        )
        self.run_tool(root, "move", "--repo", LAB, "--sha", SHA)
        page = (self.lab_wiki / "design/2000-01/2000-01-06/2000-01-06-lab.md").read_text()
        self.assertIn(f"[Engine](https://github.com/{ENGINE}/wiki/2000-01-07-old#why)", page)
        self.assertIn(f"[missing](https://github.com/{ENGINE}/blob/{sub_sha}/docs/design/2000-01-08-missing.md)", page)
        self.assertIn(f"[code](https://github.com/{ENGINE}/blob/{sub_sha}/src/engine.cpp)", page)
        self.assertEqual(
            (root / "docs/notes.md").read_text(),
            f"[Engine](https://github.com/{ENGINE}/wiki/2000-01-07-old) and "
            "[missing](../external/Engine/docs/design/2000-01-08-missing.md).\n",
        )
        self.assertEqual((root / "tests/lab.cpp").read_text(), f"// https://github.com/{ENGINE}/wiki/2000-01-07-old\n")

    def test_relink_only_rewrites_links(self) -> None:
        root = repository(self.base / "engine", engine_files())
        self.run_tool(root, "relink", "--repo", ENGINE)
        self.assertTrue((root / "docs/wiki/2000-01-01-first.md").is_file())
        self.assertIn(f"https://github.com/{ENGINE}/wiki/2000-01-07-old#why", (root / "docs/notes.md").read_text())
        self.assertIn("(wiki/2000-01-01-first.md#test-plan)", (root / "docs/notes.md").read_text())

    def test_history_moves_into_its_folders(self) -> None:
        # The layouts before the day folders: pages next to Home, or flat in design/.
        (self.engine_wiki / "2000-01-01-top.md").write_text("# Top\n")
        (self.engine_wiki / "design/2000-01-02-flat.md").write_text("# Flat\n")
        (self.engine_wiki / "design/Design-documents.md").write_text("# Design documents\n\n| old rows |\n")
        (self.engine_wiki / "Fixture-log.md").write_text("# Log\n")
        (self.engine_wiki / "Published.md").write_text(f"{wiki_history.PUBLISHED_MARK} docs/x.md -->\n# X\n")
        root = repository(self.base / "engine", {"docs/README.md": "# Docs\n"})
        self.run_tool(root, "move", "--repo", ENGINE, "--sha", SHA)
        self.assertEqual(
            sorted(str(p.relative_to(self.engine_wiki)) for p in self.engine_wiki.rglob("*.md")),
            [
                "Home.md",
                "Published.md",
                "design/2000-01/2000-01-01/2000-01-01-top.md",
                "design/2000-01/2000-01-02/2000-01-02-flat.md",
                "design/2000-01/2000-01-07/2000-01-07-old.md",
                "history/Fixture-log.md",
            ],
        )


class DocsBranchWorkflowTest(unittest.TestCase):
    """The wiki-history workflow runs after the wiki branch's Docs check and publishes its pages (#436)."""

    def test_the_workflow_names_the_docs_branch_of_wiki_publish(self) -> None:
        sys.path.insert(0, str(TOOL.parent))
        import wiki_publish

        root = Path(__file__).resolve().parents[2]
        workflow = (root / ".github/workflows/wiki-history.yml").read_text(encoding="utf-8")
        push = workflow.split("  push:\n", 1)[1].split("\n  workflow_run:", 1)[0]
        # A push to the wiki branch runs only the workflows on that branch, so push names main alone.
        self.assertEqual(re.findall(r"branches: \[([^\]]*)\]", push), ["main"])
        run = workflow.split("  workflow_run:\n", 1)[1].split("\n  schedule:", 1)[0]
        check = (root / "tools/docs_branch/docs-check.yml").read_text(encoding="utf-8")
        name = re.search(r"^name: (.+)$", check, re.MULTILINE).group(1)
        self.assertIn(f"workflows: [{name}]", run)
        self.assertIn(f"branches: [{wiki_publish.DOCS_BRANCH}]", run)
        self.assertIn("types: [completed]", run)
        # Only a passed check of a push publishes, and with main's tools.
        self.assertIn("github.event.workflow_run.conclusion == 'success'", workflow)
        self.assertIn("github.event.workflow_run.event == 'push'", workflow)
        self.assertIn("ref: ${{ github.event_name == 'workflow_run' && 'main' || '' }}", workflow)
        script = (root / "tools/wiki_history.sh").read_text(encoding="utf-8")
        self.assertIn('wiki_publish.py" branch', script)
        self.assertIn('"${docs[@]}"', script)

if __name__ == "__main__":
    unittest.main()
