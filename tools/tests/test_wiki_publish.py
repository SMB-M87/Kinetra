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

sys.path.insert(0, str(Path(__file__).resolve().parent))
from test_wiki_history import repository, tree  # noqa: E402

TOOL = Path(__file__).resolve().parents[1] / "wiki_publish.py"
spec = importlib.util.spec_from_file_location("wiki_publish", TOOL)
wiki_publish = importlib.util.module_from_spec(spec)
sys.modules["wiki_publish"] = wiki_publish
spec.loader.exec_module(wiki_publish)
MARK = wiki_publish.history.PUBLISHED_MARK

ENGINE = "acme/Engine"
LAB = "acme/Lab"
BLOB = f"https://github.com/{ENGINE}/blob/main"

DOCS_INDEX = """# Documentation

Where to read what.

[Architecture](architecture.md#layers) · [Navigation](engine/navigation.md)
[Code](../src/sim/a.cpp#L3) · [Headers](../include/) · [Module](../src/sim/)
[Finished](design/2000-01-01-first.md#why) · [Lab](https://github.com/acme/Lab/blob/main/labs/demo/README.md#run)
[Rules](../AGENTS.md) · [Skill](../.agents/skills/x/SKILL.md) · [Top](#documentation) · [Web](https://example.com/a.md)

`[span](architecture.md)` stays.

```markdown
[fenced](architecture.md)
```
"""

SKILL = """---
name: x
description: "Does x, and nothing else."
---

# X steps

1. Read [the guide](../../../docs/workflow.md#start).
"""


def engine_files() -> dict[str, str]:
    return {
        "README.md": "# Engine\n\n![Shot](docs/media/a.png)\n<img src=\"docs/media/b.gif\" alt=\"b\">\n[Docs](docs/README.md)\n",
        "AGENTS.md": "# Agents\n\nRead [.agents/README.md](.agents/README.md).\n",
        "docs/README.md": DOCS_INDEX,
        "docs/architecture.md": "# Architecture\n\n## Layers\n",
        "docs/engine/navigation.md": "# Navigation and steering\n",
        "docs/workflow.md": "# Workflow\n\n## Start\n",
        "docs/media/README.md": "# Media\n",
        "docs/wiki/Fixture-out.md": "# Outbox\n",
        "src/sim/README.md": "# Simulation\n\n[Back](../../docs/README.md)\n",
        "src/sim/a.cpp": "int a;\n",
        "include/glad/README.md": "# glad\n",
        ".agents/README.md": "# Agent guide\n",
        ".agents/skills/README.md": "# Skills\n",
        ".agents/skills/x/README.md": "# x\n",
        ".agents/skills/x/SKILL.md": SKILL,
        ".agents/skills/x/checklist.md": "# Checklist\n",
    }


class PageNameTest(unittest.TestCase):
    def test_names_come_from_the_path(self) -> None:
        cases = {
            "README.md": "Project-overview",
            "docs/README.md": "Home",
            "docs/architecture.md": "Architecture",
            "docs/engine/navigation.md": "Engine-navigation",
            "docs/wiki/x.md": None,
            "src/runtime/README.md": "Runtime",
            "labs/README.md": "Labs",
            "labs/i4sim/tests/README.md": "I4sim-tests",
            "tools/verify/impact.md": "Tools-verify-impact",
            ".agents/README.md": "Agent-guide",
            ".agents/skills/feature/README.md": "Skill-feature",
            ".agents/skills/feature/SKILL.md": "Skill-feature-steps",
        }
        for path, name in cases.items():
            self.assertEqual(wiki_publish.page_name(path), name, path)

    def test_sections_come_from_the_path(self) -> None:
        cases = {
            "README.md": "Readme and policies",
            "docs/README.md": "Readme and policies",
            "CONTRIBUTING.md": "Readme and policies",
            "SECURITY.md": "Readme and policies",
            "labs/README.md": "Labs",
            "labs/i4sim/docs/cards.md": "Labs",
            "src/runtime/README.md": "Modules",
            "include/kinetra/view/README.md": "Modules",
            "tools/README.md": "Tools",
            "tools/verify/impact.md": "Tools",
            "docs/architecture.md": "Architecture and guides",
            "docs/releases/v0.2.0.md": "Releases",
            "docs/workflow.md": "Way of working",
            ".agents/README.md": "Way of working",
            ".agents/skills/feature/SKILL.md": "Skills",
        }
        for path, title in cases.items():
            self.assertEqual(wiki_publish.section_of(path).title, title, path)
        folded = {section.title for section in wiki_publish.SECTIONS if section.folded}
        self.assertEqual(folded, {"Tools", "Releases", "Skills", "Design documents", "History"})

    def test_unpublished_files(self) -> None:
        for path in ("AGENTS.md", "docs/wiki/Fixture-out.md", "include/glad/README.md", "src/a.cpp", ".github/x.md"):
            self.assertIsNone(wiki_publish.page_name(path), path)


class PublishTest(unittest.TestCase):
    def setUp(self) -> None:
        self.scratch = tempfile.TemporaryDirectory()
        self.base = Path(self.scratch.name)
        self.wiki = self.base / "engine.wiki"
        self.wiki.mkdir()
        (self.wiki / "Home.md").write_text("Welcome\n")
        (self.wiki / "2000-01-01-first.md").write_text("# First\n\nStatus: implemented\n")
        (self.wiki / "design").mkdir()
        (self.wiki / "design/2000-01-03-acme-7-a-change.md").write_text(
            f"# A change\n\n*Pull request [{ENGINE}#7](https://github.com/{ENGINE}/pull/7), merged 2000-01-03 from `x`.*\n"
        )
        (self.wiki / "Design-documents.md").write_text("# Design documents\n")
        (self.wiki / "Review-lessons.md").write_text("# Review lessons\n")
        (self.wiki / "guides").mkdir()
        (self.wiki / "guides/Old.md").write_text(f"{MARK} docs/old.md -->\n# Old\n")

    def tearDown(self) -> None:
        self.scratch.cleanup()

    def publish(self, root: Path, repo: str = ENGINE, *extra: str) -> str:
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            code = wiki_publish.main(["publish", "--root", str(root), "--repo", repo, "--wiki", str(self.wiki), *extra])
        self.assertEqual(code, 0)
        return out.getvalue()

    def engine(self) -> Path:
        root = repository(self.base / "engine", engine_files())
        self.publish(root, ENGINE, "--other", LAB)
        return root

    def test_layout(self) -> None:
        self.engine()
        files = sorted(str(p.relative_to(self.wiki)) for p in self.wiki.rglob("*.md") if ".git" not in p.parts)
        self.assertEqual(
            files,
            [
                "Home.md",
                "_Sidebar.md",
                "design/2000-01/2000-01-01/2000-01-01-first.md",
                "design/2000-01/2000-01-01/Design-2000-01-01.md",
                "design/2000-01/2000-01-03/2000-01-03-acme-7-a-change.md",
                "design/2000-01/2000-01-03/Design-2000-01-03.md",
                "design/2000-01/Design-2000-01.md",
                "design/Design-documents.md",
                "design/weeks/Design-1999-W52.md",
                "design/weeks/Design-2000-W01.md",
                "guides/Architecture.md",
                "guides/Engine-navigation.md",
                "guides/Media.md",
                "history/Review-lessons.md",
                "modules/Sim.md",
                "readme-and-policies/Project-overview.md",
                "skills/Skill-x-checklist.md",
                "skills/Skill-x-steps.md",
                "skills/Skill-x.md",
                "skills/Skills.md",
                "working/Agent-guide.md",
                "working/Workflow.md",
            ],
        )
        self.assertEqual((self.wiki / "design/2000-01/2000-01-01/2000-01-01-first.md").read_text(), "# First\n\nStatus: implemented\n")

    def test_home_links(self) -> None:
        self.engine()
        lines = (self.wiki / "Home.md").read_text().splitlines()
        self.assertEqual(lines[0], f"{MARK} docs/README.md -->")
        self.assertEqual(lines[1], "# Documentation")
        self.assertEqual(
            lines[3],
            f"*Published from [`docs/README.md`]({BLOB}/docs/README.md). "
            "Edit it there: this page is rewritten after every merge to `main`.*",
        )
        self.assertEqual(
            lines[5:],
            [
                "Where to read what.",
                "",
                "[Architecture](Architecture#layers) · [Navigation](Engine-navigation)",
                f"[Code]({BLOB}/src/sim/a.cpp#L3) · [Headers](https://github.com/{ENGINE}/tree/main/include) · "
                "[Module](Sim)",
                f"[Finished](2000-01-01-first#why) · [Lab](https://github.com/{LAB}/wiki/Demo#run)",
                f"[Rules]({BLOB}/AGENTS.md) · [Skill](Skill-x-steps) · [Top](#documentation) · [Web](https://example.com/a.md)",
                "",
                "`[span](architecture.md)` stays.",
                "",
                "```markdown",
                "[fenced](architecture.md)",
                "```",
            ],
        )

    def test_images_and_front_matter(self) -> None:
        self.engine()
        overview = (self.wiki / "readme-and-policies/Project-overview.md").read_text()
        raw = f"https://github.com/{ENGINE}/raw/main/docs/media"
        self.assertIn(f"![Shot]({raw}/a.png)\n<img src=\"{raw}/b.gif\" alt=\"b\">\n[Docs](Home)\n", overview)
        steps = (self.wiki / "skills/Skill-x-steps.md").read_text().splitlines()
        self.assertEqual(steps[1], "# X steps")
        self.assertEqual(steps[5], "> Does x, and nothing else.")
        self.assertEqual(steps[-1], "1. Read [the guide](Workflow#start).")

    def test_sidebar(self) -> None:
        self.engine()
        sidebar = (self.wiki / "_Sidebar.md").read_text()
        self.assertIn(f"[Issues](https://github.com/{ENGINE}/issues)", sidebar.splitlines()[1])
        self.assertIn("<details open>\n<summary><b>Readme and policies</b> (1)</summary>\n\n- [Engine](Project-overview)\n", sidebar)
        self.assertNotIn("<b>Decisions</b>", sidebar)
        self.assertIn("- [x](Skill-x) · [steps](Skill-x-steps) · [checklist](Skill-x-checklist)\n", sidebar)
        self.assertIn(
            "<summary><b>Design documents</b> (2)</summary>\n\n- [All design documents](Design-documents)\n"
            "- [January 2000](Design-2000-01) (2)\n",
            sidebar,
        )
        self.assertIn("<summary><b>History</b> (1)</summary>\n\n- [Review lessons](Review-lessons)\n", sidebar)
        self.assertNotIn("Home)\n-", sidebar)

    def test_design_indexes(self) -> None:
        self.engine()
        design = self.wiki / "design"
        index = (design / "Design-documents.md").read_text()
        self.assertIn("## [January 2000](Design-2000-01) · 2 documents\n\nWeeks: [W01](Design-2000-W01) (1) · [W52](Design-1999-W52) (1)\n", index)
        month = (design / "2000-01/Design-2000-01.md").read_text()
        self.assertIn(
            "## [Week 1 of 2000 (2000-01-03 to 2000-01-09)](Design-2000-W01)\n\n"
            f"- [2000-01-03](Design-2000-01-03) · 1 document\n  - [A change](2000-01-03-acme-7-a-change) · [#7](https://github.com/{ENGINE}/pull/7)\n\n"
            "## [Week 52 of 1999 (1999-12-27 to 2000-01-02)](Design-1999-W52)\n\n"
            "- [2000-01-01](Design-2000-01-01) · 1 document\n  - [First](2000-01-01-first) · implemented\n",
            month,
        )
        day = (design / "2000-01/2000-01-01/Design-2000-01-01.md").read_text().splitlines()
        self.assertEqual(day[0], f"{MARK} design index -->")
        self.assertEqual(day[1], "# Design documents of Saturday 2000-01-01")
        self.assertEqual(day[-1], "- [First](2000-01-01-first) · implemented")

    def test_second_run_changes_nothing(self) -> None:
        root = self.engine()
        before = tree(self.wiki)
        self.assertIn("0 pages written and 0 removed", self.publish(root, ENGINE, "--other", LAB))
        self.assertEqual(tree(self.wiki), before)

    def test_removed_source_removes_its_page(self) -> None:
        root = self.engine()
        (root / "docs/architecture.md").unlink()
        (root / "docs/README.md").write_text("# Documentation\n")
        wiki_publish.history.git(root, "add", "-A")
        self.publish(root)
        self.assertFalse((self.wiki / "guides/Architecture.md").exists())
        self.assertTrue((self.wiki / "history/Review-lessons.md").exists())

    def test_dry_run_writes_nothing(self) -> None:
        root = repository(self.base / "engine", engine_files())
        before = tree(self.wiki)
        self.publish(root, ENGINE, "--dry-run")
        self.assertEqual(tree(self.wiki), before)

    def test_links_through_a_submodule(self) -> None:
        root = repository(
            self.base / "lab",
            {
                "docs/README.md": "# Lab docs\n\n[Nav](../external/Engine/docs/engine/navigation.md#x) · "
                "[Code](../external/Engine/src/sim/a.cpp) · [Sim](../external/Engine/src/sim/) · "
                "[Rules](https://github.com/acme/Engine/blob/main/.agents/README.md#git)\n",
            },
            submodule=("external/Engine", "https://github.com/acme/Engine.git", "c" * 40),
        )
        self.publish(root, LAB)
        wiki = f"https://github.com/{ENGINE}/wiki"
        self.assertEqual(
            (self.wiki / "Home.md").read_text().splitlines()[-1],
            f"[Nav]({wiki}/Engine-navigation#x) · [Code]({BLOB}/src/sim/a.cpp) · [Sim]({wiki}/Sim) · "
            f"[Rules]({wiki}/Agent-guide#git)",
        )


class DocsBranchTest(unittest.TestCase):
    def setUp(self) -> None:
        self.scratch = tempfile.TemporaryDirectory()
        self.base = Path(self.scratch.name)
        self.root = repository(self.base / "engine", engine_files())
        self.docs = self.base / "docs"
        self.run_tool("export", str(self.docs), "--root", str(self.root), "--repo", ENGINE, "--other", LAB)

    def tearDown(self) -> None:
        self.scratch.cleanup()

    def run_tool(self, *args: str) -> str:
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            self.assertEqual(wiki_publish.main(list(args)), 0)
        return out.getvalue()

    def wiki(self, name: str, *extra: str) -> Path:
        wiki = self.base / name
        wiki.mkdir()
        (wiki / "Review-lessons.md").write_text("# Review lessons\n")
        self.run_tool("publish", "--root", str(self.root), "--repo", ENGINE, "--wiki", str(wiki), "--other", LAB, *extra)
        return wiki

    def test_moves(self) -> None:
        moved = [page.source for page in wiki_publish.pages_of(self.root) if wiki_publish.moves(page.source)]
        self.assertEqual(
            moved,
            [
                ".agents/README.md",
                ".agents/skills/README.md",
                ".agents/skills/x/README.md",
                "docs/README.md",
                "docs/architecture.md",
                "docs/engine/navigation.md",
                "docs/media/README.md",
                "docs/workflow.md",
                "src/sim/README.md",
            ],
        )
        for path in ("CONTRIBUTING.md", "tests/README.md", "tools/README.md", "src/control/README.md"):
            self.assertTrue(wiki_publish.moves(path), path)
        for path in ("README.md", "SECURITY.md", ".agents/skills/x/SKILL.md", "tools/verify/impact.md", "docs/design/2000-01-01-a.md"):
            self.assertFalse(wiki_publish.moves(path), path)

    def test_export_gives_the_pages_publish_gives_for_the_moved_files(self) -> None:
        published = {page.name for page in wiki_publish.pages_of(self.root) if wiki_publish.moves(page.source)}
        exported = {path.stem for path in self.docs.glob("*.md") if not path.stem.startswith("_")}
        self.assertEqual(exported, published)
        self.assertTrue((self.docs / "_Sidebar.md").is_file())
        workflow = (self.docs / ".github/workflows/docs-check.yml").read_text()
        self.assertEqual(workflow, wiki_publish.DOCS_CHECK_TEMPLATE.read_text())
        self.assertIn("  docs-check:\n    name: docs-check\n", workflow)

    def test_export_rewrites_links(self) -> None:
        home = (self.docs / "Home.md").read_text().splitlines()
        self.assertEqual(home[0], "# Documentation")
        self.assertIn("[Architecture](Architecture#layers) · [Navigation](Engine-navigation)", home)
        self.assertIn(
            f"[Code]({BLOB}/src/sim/a.cpp#L3) · [Headers](https://github.com/{ENGINE}/tree/main/include) · [Module](Sim)", home
        )
        self.assertIn(f"[Rules]({BLOB}/AGENTS.md) · [Skill](Skill-x-steps) · [Top](#documentation) · [Web](https://example.com/a.md)", home)
        self.assertNotIn(MARK, (self.docs / "Home.md").read_text())
        self.assertEqual((self.docs / "Sim.md").read_text(), "# Simulation\n\n[Back](Home)\n")
        sidebar = (self.docs / "_Sidebar.md").read_text()
        self.assertNotIn(MARK, sidebar)
        self.assertIn("- [x](Skill-x)\n", sidebar)
        self.assertNotIn("Skill-x-steps", sidebar)

    def test_publish_from_the_docs_branch_keeps_every_page(self) -> None:
        before = self.wiki("before")
        after = self.wiki("after", "--docs", str(self.docs))
        self.assertEqual(sorted(tree(after)), sorted(tree(before)))
        lines = (after / "guides/Architecture.md").read_text().splitlines()
        self.assertEqual(lines[0], f"{MARK} {wiki_publish.DOCS_BRANCH}:Architecture.md -->")
        self.assertIn(f"pull request against `{wiki_publish.DOCS_BRANCH}`", lines[3])
        self.assertEqual(tree(after)["Home.md"].splitlines()[4:], tree(before)["Home.md"].splitlines()[4:])
        self.assertIn("Edit it there", (after / "skills/Skill-x-steps.md").read_text())
        self.assertEqual((after / "history/Review-lessons.md").read_text(), "# Review lessons\n")
        sidebar = (after / "_Sidebar.md").read_text()
        self.assertIn("- [x](Skill-x) · [steps](Skill-x-steps) · [checklist](Skill-x-checklist)\n", sidebar)
        self.assertIn("- [Engine](Project-overview)", sidebar)

    def test_an_edit_on_the_docs_branch_reaches_the_wiki(self) -> None:
        wiki = self.wiki("wiki", "--docs", str(self.docs))
        (self.docs / "Architecture.md").write_text("# Architecture\n\n## Layers\n\nEdited on the branch.\n")
        (self.docs / "Media.md").unlink()
        out = self.run_tool("publish", "--root", str(self.root), "--repo", ENGINE, "--wiki", str(wiki), "--docs", str(self.docs))
        self.assertIn("1 pages written and 1 removed", out)
        self.assertTrue((wiki / "guides/Architecture.md").read_text().endswith("Edited on the branch.\n"))
        self.assertFalse((wiki / "guides/Media.md").exists())

    def test_a_page_in_a_folder_of_the_docs_branch_is_published(self) -> None:
        wiki = self.wiki("wiki", "--docs", str(self.docs))
        (self.docs / "guides").mkdir()
        (self.docs / "Media.md").rename(self.docs / "guides/Media.md")
        out = self.run_tool("publish", "--root", str(self.root), "--repo", ENGINE, "--wiki", str(wiki), "--docs", str(self.docs))
        self.assertIn("1 pages written and 0 removed", out)
        self.assertIn(f"{wiki_publish.DOCS_BRANCH}:guides/Media.md", (wiki / "guides/Media.md").read_text())

    def test_a_page_keeps_its_folder_of_the_docs_branch(self) -> None:
        wiki = self.wiki("wiki", "--docs", str(self.docs))
        (self.docs / "engine").mkdir()
        (self.docs / "Media.md").rename(self.docs / "engine/Media.md")
        (self.docs / "moved").mkdir()
        (self.docs / "moved/Old-media.md").write_text("# Media\n\nMoved to [Media](Media).\n")
        out = self.run_tool("publish", "--root", str(self.root), "--repo", ENGINE, "--wiki", str(wiki), "--docs", str(self.docs))
        self.assertIn("2 pages written and 1 removed", out)
        self.assertFalse((wiki / "guides/Media.md").exists())
        lines = (wiki / "engine/Media.md").read_text().splitlines()
        self.assertEqual(lines[0], f"{MARK} {wiki_publish.DOCS_BRANCH}:engine/Media.md -->")
        self.assertIn(f"/blob/{wiki_publish.DOCS_BRANCH}/engine/Media.md)", lines[3])
        self.assertTrue((wiki / "moved/Old-media.md").is_file())
        self.assertTrue((wiki / "guides/Architecture.md").is_file())

    def test_the_engine_section_of_the_docs_branch_is_published_open_before_tools(self) -> None:
        (self.docs / "_Sidebar.md").write_text(
            "**[Home](Home)**\n\n"
            "<details open>\n<summary><b>Engine</b> (2)</summary>\n\n- [Simulation](Sim)\n- [Navigation and steering](Engine-navigation)\n\n</details>\n\n"
            "<details>\n<summary><b>Tools</b> (1)</summary>\n\n- [Media](Media)\n\n</details>\n\n"
            "<details open>\n<summary><b>Way of working</b> (2)</summary>\n\n- [Agent guide](Agent-guide)\n- [Workflow](Workflow)\n\n</details>\n"
        )
        wiki = self.wiki("wiki", "--docs", str(self.docs))
        sidebar = (wiki / "_Sidebar.md").read_text()
        titles = re.findall(r"<summary><b>(.+?)</b>", sidebar)
        self.assertLess(titles.index("Readme and policies"), titles.index("Engine"))
        self.assertEqual(titles.index("Engine") + 1, titles.index("Tools"))
        self.assertLess(titles.index("Tools"), titles.index("Way of working"))
        self.assertIn("<details open>\n<summary><b>Engine</b> (2)</summary>\n\n- [Simulation](Sim)\n- [Navigation and steering](Engine-navigation)\n", sidebar)
        self.assertTrue((wiki / "engine/Sim.md").is_file())
        self.assertTrue((wiki / "engine/Engine-navigation.md").is_file())
        self.assertFalse((wiki / "Sim.md").exists())
        self.assertTrue((wiki / "tools/Media.md").is_file())

    def test_the_groups_of_the_docs_branch_are_published_with_their_own_counts(self) -> None:
        (self.docs / "engine/deep").mkdir(parents=True)
        for name in ("Engine-a", "Engine-b", "Engine-c", "Engine-d", "Engine-e"):
            (self.docs / f"engine/deep/{name}.md").write_text(f"# {name}\n")
        (self.docs / "_Sidebar.md").write_text(
            "**[Home](Home)**\n\n"
            "<details>\n<summary><b>Engine</b> (97)</summary>\n\n- [Engine-a](Engine-a)\n  - [Engine-b](Engine-b)\n\n"
            "<details>\n<summary>Deep (19)</summary>\n\n- [Engine-c](Engine-c)\n  - [Engine-d](Engine-d)\n\n</details>\n\n"
            "- [Engine-e](Engine-e)\n\n</details>\n\n"
            "<details>\n<summary><b>Tools</b></summary>\n\n<details>\n<summary>Films</summary>\n- [Media](Media)\n</details>\n</details>\n"
        )
        sidebar = (self.wiki("wiki", "--docs", str(self.docs)) / "_Sidebar.md").read_text()
        self.assertIn(
            "<details open>\n<summary><b>Engine</b> (5)</summary>\n\n- [Engine-a](Engine-a)\n  - [Engine-b](Engine-b)\n\n"
            "<details>\n<summary>Deep (2)</summary>\n\n- [Engine-c](Engine-c)\n  - [Engine-d](Engine-d)\n\n</details>\n\n"
            "- [Engine-e](Engine-e)\n\n</details>\n",
            sidebar,
        )
        self.assertIn(
            "<summary><b>Tools</b> (1)</summary>\n\n<details>\n<summary>Films (1)</summary>\n\n- [Media](Media)\n\n</details>\n\n</details>\n",
            sidebar,
        )
        self.assertEqual(sidebar.count("<details"), sidebar.count("</details>"))

    def test_a_grouped_root_page_keeps_its_sections_folder(self) -> None:
        (self.docs / "_Sidebar.md").write_text(
            "<details>\n<summary><b>Engine</b></summary>\n\n<details>\n<summary>Films</summary>\n\n"
            "  - [Media](Media)\n\n</details>\n\n</details>\n"
        )
        wiki = self.wiki("wiki", "--docs", str(self.docs))
        self.assertTrue((wiki / "engine/Media.md").is_file())

    def test_mains_own_pages_follow_the_groups_of_their_section(self) -> None:
        (self.docs / "_Sidebar.md").write_text(
            "<details>\n<summary><b>Readme and policies</b> (9)</summary>\n\n"
            "<details>\n<summary>Films</summary>\n\n- [Media](Media)\n- [Simulation](Sim)\n\n</details>\n\n</details>\n"
        )
        sidebar = (self.wiki("wiki", "--docs", str(self.docs)) / "_Sidebar.md").read_text()
        self.assertIn(
            "<summary><b>Readme and policies</b> (3)</summary>\n\n"
            "<details>\n<summary>Films (2)</summary>\n\n- [Media](Media)\n- [Simulation](Sim)\n\n</details>\n\n"
            "- [Engine](Project-overview)\n\n</details>\n",
            sidebar,
        )

    def test_neighbouring_groups_stay_apart_and_a_second_run_writes_nothing(self) -> None:
        (self.docs / "_Sidebar.md").write_text(
            "<details>\n<summary><b>Engine</b></summary>\n\n"
            "<details>\n<summary>Films</summary>\n\n- [Media](Media)\n\n</details>\n"
            "<details>\n<summary>Films</summary>\n\n- [Simulation](Sim)\n\n</details>\n\n"
            "- [Architecture](Architecture)\n\n</details>\n"
        )
        wiki = self.wiki("wiki", "--docs", str(self.docs))
        self.assertIn(
            "<summary><b>Engine</b> (3)</summary>\n\n"
            "<details>\n<summary>Films (1)</summary>\n\n- [Media](Media)\n\n</details>\n\n"
            "<details>\n<summary>Films (1)</summary>\n\n- [Simulation](Sim)\n\n</details>\n\n"
            "- [Architecture](Architecture)\n\n</details>\n",
            (wiki / "_Sidebar.md").read_text(),
        )
        out = self.run_tool("publish", "--root", str(self.root), "--repo", ENGINE, "--wiki", str(wiki), "--docs", str(self.docs))
        self.assertIn("0 pages written and 0 removed", out)

    def test_a_summary_with_an_attribute_keeps_its_name(self) -> None:
        text = (
            '<details>\n<summary class="x"><b class="y">Engine</b></summary>\n\n'
            '<details>\n<summary class="x">Routes</summary>\n\n- [a](a)\n\n</details>\n\n</details>\n'
        )
        sections = wiki_publish.sidebar_sections(text)
        self.assertEqual(list(sections), ["Engine"])
        self.assertIn("<summary>Routes (1)</summary>", sections["Engine"])

    def test_an_entry_in_a_comment_or_a_fence_is_not_published(self) -> None:
        for before, after in (("<!--\n", "-->\n"), ("```html\n", "```\n"), ("~~~~\n", "~~~~\n")):
            with self.subTest(before):
                text = (
                    f"<details>\n<summary><b>Engine</b></summary>\n\n{before}</details>\n- [a](a)\n{after}"
                    "- [b](b)\n\n</details>\n"
                )
                self.assertEqual(wiki_publish.sidebar_sections(text), {"Engine": ["- [b](b)"]})
                self.assertEqual(wiki_publish.sidebar_entries(text)[0].line, 8)

    def test_a_published_sidebar_reads_back_as_the_same_sections(self) -> None:
        text = (
            "<details>\n<summary><b>Engine</b></summary>\n\n- [a](a)\n  - [b](b)\n\n"
            "<details>\n<summary>Deep</summary>\n\n- [c](c)\n\n</details>\n\n- [d](d)\n\n</details>\n\n"
            "<details>\n<summary><b>Tools</b></summary>\n\n- [e](e)\n\n</details>\n"
        )
        first = wiki_publish.sidebar_sections(text)
        publisher = wiki_publish.Publisher(self.root, ENGINE, None, [])
        self.assertEqual(wiki_publish.sidebar_sections(publisher.sidebar(first)), first)

    def test_a_skills_files_join_its_entry_inside_a_group(self) -> None:
        (self.docs / "_Sidebar.md").write_text(
            "<details>\n<summary><b>Skills</b></summary>\n\n- [Skills](Skills)\n\n"
            "<details>\n<summary>Letters</summary>\n\n- [x](Skill-x)\n\n</details>\n\n</details>\n"
        )
        sidebar = (self.wiki("wiki", "--docs", str(self.docs)) / "_Sidebar.md").read_text()
        self.assertIn(
            "<summary>Letters (1)</summary>\n\n- [x](Skill-x) · [steps](Skill-x-steps) · [checklist](Skill-x-checklist)\n\n</details>\n",
            sidebar,
        )
        self.assertIn("<b>Skills</b> (2)", sidebar)

    def test_a_section_of_main_whose_folder_changed_leaves_no_stale_page(self) -> None:
        wiki = self.wiki("wiki", "--docs", str(self.docs))
        (wiki / "overview").mkdir()
        (wiki / "readme-and-policies/Project-overview.md").rename(wiki / "overview/Project-overview.md")
        self.run_tool("publish", "--root", str(self.root), "--repo", ENGINE, "--wiki", str(wiki), "--docs", str(self.docs))
        found = [path.relative_to(wiki).as_posix() for path in wiki.rglob("Project-overview.md")]
        self.assertEqual(found, ["readme-and-policies/Project-overview.md"])

    def history_sidebar(self, *names: str) -> None:
        lines = "".join(f"- [{name}]({name})\n" for name in names)
        (self.docs / "_Sidebar.md").write_text(f"**[Home](Home)**\n\n<details>\n<summary><b>History</b> (1)</summary>\n\n{lines}\n</details>\n")

    def test_a_branch_page_replaces_the_wiki_only_page_of_its_name(self) -> None:
        wiki = self.wiki("wiki", "--docs", str(self.docs))
        (wiki / "history/Usage-log.md").write_text("# Usage log\n\nOnly in the wiki.\n")
        (self.docs / "Review-lessons.md").write_text("# Review lessons\n\nOn the branch.\n")
        self.history_sidebar("Review-lessons")
        out = self.run_tool("publish", "--root", str(self.root), "--repo", ENGINE, "--wiki", str(wiki), "--docs", str(self.docs))
        self.assertNotIn("replace", out)
        lines = (wiki / "history/Review-lessons.md").read_text().splitlines()
        self.assertEqual(lines[0], f"{MARK} {wiki_publish.DOCS_BRANCH}:Review-lessons.md -->")
        self.assertEqual(lines[-1], "On the branch.")
        self.assertEqual((wiki / "history/Usage-log.md").read_text(), "# Usage log\n\nOnly in the wiki.\n")
        history = (wiki / "_Sidebar.md").read_text().split("<b>History</b>", 1)[1].split("</details>", 1)[0]
        self.assertEqual(re.findall(r"\]\(([\w-]+)\)", history), ["Review-lessons", "Usage-log"])
        again = self.run_tool("publish", "--root", str(self.root), "--repo", ENGINE, "--wiki", str(wiki), "--docs", str(self.docs))
        self.assertIn("0 pages written and 0 removed", again)

    def test_a_branch_page_in_another_folder_removes_the_wiki_only_page(self) -> None:
        wiki = self.wiki("wiki", "--docs", str(self.docs))
        (self.docs / "records").mkdir()
        (self.docs / "records/Review-lessons.md").write_text("# Review lessons\n\nOn the branch.\n")
        args = ("publish", "--root", str(self.root), "--repo", ENGINE, "--wiki", str(wiki), "--docs", str(self.docs))
        dry = self.run_tool(*args, "--dry-run")
        self.assertIn("replace history/Review-lessons.md by the wiki branch's page", dry)
        self.assertTrue((wiki / "history/Review-lessons.md").is_file())
        out = self.run_tool(*args)
        self.assertIn("replace history/Review-lessons.md", out)
        self.assertFalse((wiki / "history/Review-lessons.md").exists())
        self.assertIn("On the branch.", (wiki / "records/Review-lessons.md").read_text())
        self.assertEqual([p.name for p in wiki.rglob("Review-lessons.md")], ["Review-lessons.md"])

    def test_what_stays_on_main_is_listed_per_repository(self) -> None:
        lab = "SMB-M87/kinetra-lab"
        for path in (
            "README.md",
            "SECURITY.md",
            "docs/releases/v0.2.3.md",
            "docs/releases/v0.2.3-test-script.md",
            "docs/media/README.md",
            "labs/evo/docs/cards.md",
            "labs/evo/docs/ui-study.md",
            "labs/i4sim/blueprints/README.md",
            "tools/verify/impact.md",
            "docs/design/2000-01-01-a.md",
            "AGENTS.md",
            ".github/pull_request_template.md",
            "external/Kinetra/docs/README.md",
        ):
            self.assertFalse(wiki_publish.moves(path, lab), path)
        for path in (
            "CONTRIBUTING.md",
            "docs/README.md",
            "docs/releases/README.md",
            "docs/releases/newcomer-test.md",
            "labs/evo/README.md",
            "labs/evo/docs/minds.md",
            "labs/evo/findings.md",
            "launcher/README.md",
            "tools/bench/README.md",
            "external/README.md",
            ".agents/README.md",
        ):
            self.assertTrue(wiki_publish.moves(path, lab), path)
        self.assertTrue(wiki_publish.moves("docs/media/README.md", wiki_publish.KINETRA))
        self.assertFalse(wiki_publish.moves("tools/cards/settings.md", wiki_publish.KINETRA))
        self.assertTrue(wiki_publish.moves("labs/evo/docs/cards.md", "acme/Engine"))
        self.assertFalse(wiki_publish.moves(".agents/skills/x/SKILL.md", "acme/Engine"))

    def test_export_links_the_other_repository_by_default(self) -> None:
        self.assertEqual(wiki_publish.other_of("smb-m87/kinetra-lab"), wiki_publish.KINETRA)
        self.assertEqual(wiki_publish.other_of(wiki_publish.KINETRA), wiki_publish.LAB)

    def test_the_docs_check_finds_kinetras_tools_and_wiki_in_the_lab(self) -> None:
        workflow = wiki_publish.DOCS_CHECK_TEMPLATE.read_text()
        self.assertIn("          submodules: true\n", workflow)
        self.assertIn('echo "TOOLS=main/external/Kinetra/tools" >> "$GITHUB_ENV"', workflow)
        self.assertIn("git -C main/external/Kinetra fetch --depth 1 origin wiki", workflow)
        self.assertIn('echo "OTHER=--other-pages other-pages" >> "$GITHUB_ENV"', workflow)
        runs = re.findall(r"run: (python3 .+)", workflow)
        self.assertEqual(
            runs,
            [
                'python3 -B "$TOOLS/check_docs.py" --wiki pages $OTHER main',
                'python3 -B "$TOOLS/check_docs.py" --pages pages $OTHER main',
            ],
        )

    def test_the_sidebar_lists_each_history_page_once(self) -> None:
        wiki = self.wiki("wiki", "--docs", str(self.docs))
        (wiki / "history/Usage-log.md").write_text("# Usage log\n")
        (self.docs / "Notes.md").write_text("# Notes\n")
        self.history_sidebar("Notes", "Review-lessons")
        self.run_tool("publish", "--root", str(self.root), "--repo", ENGINE, "--wiki", str(wiki), "--docs", str(self.docs))
        history = (wiki / "_Sidebar.md").read_text().split("<b>History</b>", 1)[1].split("</details>", 1)[0]
        targets = re.findall(r"\]\(([\w-]+)\)", history)
        self.assertEqual(sorted(targets), ["Notes", "Review-lessons", "Usage-log"])

    def test_branch_prints_the_docs_branch(self) -> None:
        self.assertEqual(self.run_tool("branch").strip(), wiki_publish.DOCS_BRANCH)


LAB_FILES = {
    "README.md": "# Lab\n\n[Guide](docs/guide.md) · [V1](docs/releases/v0.1.0.md)\n",
    "docs/README.md": "# Documentation\n\n[Guide](guide.md) · [Cards](../labs/evo/docs/cards.md)\n"
    "[Arch](https://github.com/SMB-M87/Kinetra/blob/main/docs/sample-page.md)\n",
    "docs/guide.md": "# Guide\n\n[V1](releases/v0.1.0.md)\n",
    "docs/releases/v0.1.0.md": "# v0.1.0\n\n[Guide](../guide.md)\n",
    "labs/evo/README.md": "# Evo\n",
    "labs/evo/docs/cards.md": "# Evo cards\n",
}


class LabDocsBranchTest(unittest.TestCase):
    def setUp(self) -> None:
        self.scratch = tempfile.TemporaryDirectory()
        self.base = Path(self.scratch.name)
        self.root = repository(self.base / "lab", LAB_FILES)
        self.docs = self.base / "docs"
        self.run_tool("export", str(self.docs), "--root", str(self.root), "--repo", wiki_publish.LAB)

    def tearDown(self) -> None:
        self.scratch.cleanup()

    def run_tool(self, *args: str) -> str:
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            self.assertEqual(wiki_publish.main(list(args)), 0)
        return out.getvalue()

    def test_the_lab_exports_neither_its_release_texts_nor_its_cards(self) -> None:
        exported = sorted(path.stem for path in self.docs.glob("*.md") if not path.stem.startswith("_"))
        self.assertEqual(exported, ["Evo", "Guide", "Home"])

    def test_the_lab_publishes_its_release_texts_and_cards_from_main(self) -> None:
        wiki = self.base / "wiki"
        wiki.mkdir()
        self.run_tool("publish", "--root", str(self.root), "--repo", "smb-m87/kinetra-lab", "--wiki", str(wiki), "--docs", str(self.docs))
        sources = {
            str(path.relative_to(wiki)): path.read_text().splitlines()[0]
            for path in wiki.rglob("*.md")
            if path.read_text().startswith(MARK)
        }
        self.assertEqual(sources["releases/Releases-v0.1.0.md"], f"{MARK} docs/releases/v0.1.0.md -->")
        self.assertEqual(sources["labs/Evo-docs-cards.md"], f"{MARK} labs/evo/docs/cards.md -->")
        self.assertEqual(sources["readme-and-policies/Project-overview.md"], f"{MARK} README.md -->")
        self.assertEqual(sources["guides/Guide.md"], f"{MARK} {wiki_publish.DOCS_BRANCH}:Guide.md -->")
        self.assertEqual(sources["labs/Evo.md"], f"{MARK} {wiki_publish.DOCS_BRANCH}:Evo.md -->")

    def test_the_lab_export_links_kinetras_files_to_kinetras_wiki(self) -> None:
        home = (self.docs / "Home.md").read_text()
        self.assertIn("[Arch](https://github.com/SMB-M87/Kinetra/wiki/Sample-page)", home)
        self.assertIn("[Cards](Evo-docs-cards)", home)


class CheckTest(unittest.TestCase):
    def test_clashing_names_and_missing_titles(self) -> None:
        with tempfile.TemporaryDirectory() as scratch:
            root = repository(
                Path(scratch) / "repo",
                {"docs/sim.md": "# Sim\n", "src/sim/README.md": "No title.\n", "docs/_x.md": "# X\n"},
            )
            self.assertEqual(
                wiki_publish.problems(root),
                [
                    "docs/_x.md: wiki page _x is reserved",
                    "src/sim/README.md: wiki page Sim is also docs/sim.md; rename one",
                    "src/sim/README.md: no '# ' title for its wiki page",
                ],
            )
            with contextlib.redirect_stderr(io.StringIO()):
                self.assertEqual(wiki_publish.main(["check", "--root", str(root)]), 1)


class DocsBranchContractTest(unittest.TestCase):
    def test_an_exported_branch_passes_the_docs_check(self) -> None:
        import check_docs

        with tempfile.TemporaryDirectory() as scratch:
            root = repository(Path(scratch) / "engine", engine_files())
            docs = Path(scratch) / "docs"
            with contextlib.redirect_stdout(io.StringIO()):
                self.assertEqual(wiki_publish.main(["export", str(docs), "--root", str(root), "--repo", ENGINE, "--other", LAB]), 0)
            self.assertEqual(check_docs.wiki_problems(docs, root), [])

    def test_this_repository_keeps_no_page_that_moves_to_the_wiki_branch(self) -> None:
        root = TOOL.parents[1]
        moving = [page.source for page in wiki_publish.pages_of(root) if wiki_publish.moves(page.source)]
        self.assertEqual(moving, ["CONTRIBUTING.md"])
        self.assertLess(len((root / "CONTRIBUTING.md").read_text(encoding="utf-8")), 1000)

    def test_this_repository_links_no_page_the_wiki_branch_moved(self) -> None:
        moved = (
            "Agent-guide Agents Architecture CONTRIBUTING Control Conventions Development Documentation "
            "Experiment Github Media Runtime Simulation Testing Tests Workbench Workflow"
        ).split()
        link = re.compile(rf"(?:SMB-M87/Kinetra|\{{\{{ github\.repository \}}\}})/wiki/(?:{'|'.join(moved)})(?![\w-])", re.IGNORECASE)
        root = TOOL.parents[1]
        files = subprocess.run(["git", "ls-files", "-z"], cwd=root, capture_output=True, text=True, check=True).stdout.split("\0")
        found = []
        for name in filter(None, files):
            path = root / name
            if path.is_file() and not path.is_symlink():
                try:
                    text = path.read_text(encoding="utf-8")
                except UnicodeDecodeError:
                    continue
                found += [f"{name}: {m.group(0)}" for m in link.finditer(text)]
        self.assertEqual(found, [])


if __name__ == "__main__":
    unittest.main()
