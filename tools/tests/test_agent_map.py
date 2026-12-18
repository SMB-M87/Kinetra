from __future__ import annotations

import contextlib
import importlib.util
import io
import subprocess
import sys
import tempfile
import unittest
import unittest.mock
from pathlib import Path

TOOL = Path(__file__).resolve().parents[1] / "agent_map.py"
spec = importlib.util.spec_from_file_location("agent_map", TOOL)
agent_map = importlib.util.module_from_spec(spec)
sys.modules["agent_map"] = agent_map
spec.loader.exec_module(agent_map)

HEADER = """#pragma once

namespace kinetra {

/// Settings of a Widget. Second sentence.
struct WidgetSettings {
    /// Indented member: not a main name.
    int size{};
};
/// A widget that turns.
class Widget {
  public:
    /// Member, indented.
    void turn();
};
/// Builds a widget.
template <typename T>
[[nodiscard]] Widget make_widget(T value);
/// Equal widgets.
bool operator==(const Widget &, const Widget &);
// A plain comment has no summary.
int undocumented();
} // namespace kinetra
"""


class Summaries(unittest.TestCase):
    def test_markdown_takes_the_first_sentence_below_the_title_without_links(self):
        text = "# Title\n\nThe [first](a.md) sentence. The second.\n\n## Table of contents\n"
        self.assertEqual(agent_map.markdown_summary(text), "The first sentence.")

    def test_markdown_keeps_a_paragraph_that_starts_with_a_link(self):
        text = "# Title\n\n[Kinetra](../README.md) is the engine. More.\n"
        self.assertEqual(agent_map.markdown_summary(text), "Kinetra is the engine.")

    def test_a_quote_starts_a_new_sentence(self):
        self.assertEqual(agent_map.shorten('Filled by poll(). "Pressed" flags.'), "Filled by poll().")

    def test_markdown_skips_front_matter_and_navigation_lines(self):
        text = "---\nname: x\n---\n# Title\n\n[Index](README.md)\n\nBody text.\n"
        self.assertEqual(agent_map.markdown_summary(text), "Body text.")

    def test_long_summaries_are_cut_at_a_word(self):
        summary = agent_map.shorten("word " * 100)
        self.assertLessEqual(len(summary), agent_map.SUMMARY_LIMIT)
        self.assertTrue(summary.endswith("word…"))

    def test_python_takes_the_first_docstring_paragraph(self):
        text = '#!/usr/bin/env python3\n"""Does one thing\nacross two lines.\n\nUsage: x\n"""\n'
        self.assertEqual(agent_map.python_summary(text), "Does one thing across two lines.")

    def test_python_skips_comments_before_the_docstring(self):
        text = '#!/usr/bin/env python3\n# SPDX: MIT\n"""Does one thing."""\n'
        self.assertEqual(agent_map.python_summary(text), "Does one thing.")

    def test_shell_takes_the_first_comment_block(self):
        text = "#!/usr/bin/env bash\n# Moves a pointer\n# to main. Details.\nset -e\n"
        self.assertEqual(agent_map.shell_summary(text), "Moves a pointer to main.")

    def test_skill_takes_its_description(self):
        text = '---\nname: verify\ndescription: "Run checks. Use after changing files."\n---\n'
        self.assertEqual(agent_map.skill_summary(text), "Run checks.")


class Headers(unittest.TestCase):
    def test_a_forward_declaration_is_no_name_of_the_header(self):
        text = "class Interpreter;\nstruct Settings;\nclass Socket {\n};\nbool serve(Socket &socket, Interpreter &interpreter);\n"
        self.assertEqual(agent_map.header_line("include/x/socket.h", text), "- `include/x/socket.h` — Names: Socket, serve.")

    def test_names_are_the_column_zero_declarations(self):
        names = [found[0] for found in agent_map.header_declarations(HEADER)]
        self.assertEqual(names, ["WidgetSettings", "Widget", "make_widget", "undocumented"])

    def test_the_line_lists_the_names(self):
        line = agent_map.header_line("include/x/gadget.h", HEADER)
        self.assertEqual(line, "- `include/x/gadget.h` — Names: WidgetSettings, Widget, make_widget, undocumented.")

    def test_the_declaration_shapes_of_the_repository_give_their_names(self):
        shapes = {
            "template <class T> class CellGrid {": "CellGrid",
            "template <std::movable Event> class EventLog {": "EventLog",
            "template <MachineState... States>\n    requires(sizeof...(States) > 0 && detail::distinct<States...>)\nclass StateMachine {": "StateMachine",
            "template <class State>\nconcept StateWithMemory = requires(State &state) {": "StateWithMemory",
            "template <class T>\n    requires std::movable<T> && Small<T>\nstruct Box {": "Box",
            "std::array<std::optional<PassingLanes>, 6>\npassing_lane_candidates(const PassingApproach &first,\n    PassingMargins margins);": "passing_lane_candidates",
            "inline constexpr std::uint16_t retrograde_never = std::numeric_limits<std::uint16_t>::max();": "retrograde_never",
            "inline constexpr Color panel_color{0.043f, 0.059f, 0.098f}, title_color{0.1f, 0.1f, 0.2f};": "panel_color",
            "inline constexpr ArrowStyle velocity_arrow{\n    .width = 0.04f, .head = 0.16f};": "velocity_arrow",
            "template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = own_layer<Layer>>\nclass LayerSet {": "LayerSet",
            "template <class Layer> constexpr Layer own_layer(Layer layer) {": "own_layer",
            "enum class Shape : std::uint8_t { circle, box };": "Shape",
            "using Seconds = double;": "Seconds",
            "extern const std::array<HabitatRule, habitats.size()> habitat_rules;": "habitat_rules",
            "std::array<float, sizes.size()>\nweights(const Grid &grid);": "weights",
        }
        for code, name in shapes.items():
            with self.subTest(name=name):
                declarations = agent_map.header_declarations(f"{code}\nint next();\n")
                self.assertEqual([found[0] for found in declarations], [name, "next"])

    def test_a_declaration_does_not_run_into_the_next(self):
        text = "template <class T> struct A {};\nstruct B {};\n"
        self.assertEqual(agent_map.header_declarations(text), [("A", True), ("B", True)])

    def test_a_header_without_declarations_has_no_line(self):
        self.assertIsNone(agent_map.header_line("include/x/empty.h", "#pragma once\n#include <x>\n"))

    def test_many_names_are_capped(self):
        text = "".join(f"void f{i}();\n" for i in range(agent_map.NAME_LIMIT + 3))
        self.assertTrue(agent_map.header_line("a.h", text).endswith(", +3."))


class Repository(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory()
        self.root = Path(self.directory.name)
        files = {
            "README.md": "# Project\n\nA project.\n",
            "docs/README.md": "# Documentation\n\nThe index.\n",
            "src/core/README.md": "# Core\n\nThe core module.\n",
            "src/core/decisions.md": "# Decisions\n\nWhy the core is so.\n",
            "include/core/widget.h": HEADER,
            "third_party/lib/lib.h": "/// Vendor.\nint vendor();\n",
            "external/Other/README.md": "# Other\n\nAnother repository.\n",
            "tools/run.py": '"""Runs it."""\n',
            "tools/tests/test_run.py": '"""A test."""\n',
            ".agents/skills/go/SKILL.md": "---\ndescription: Go somewhere.\n---\n",
            ".agents/skills/go/README.md": "# Go\n\nSkill guide.\n",
        }
        for path, text in files.items():
            (self.root / path).parent.mkdir(parents=True, exist_ok=True)
            (self.root / path).write_text(text, encoding="utf-8")
        subprocess.run(["git", "init", "-q", str(self.root)], check=True)
        subprocess.run(["git", "-C", str(self.root), "add", "."], check=True)
        (self.root / "NOTES.md").write_text("# Notes\n\nScratch, not added.\n", encoding="utf-8")

    def tearDown(self):
        self.directory.cleanup()

    def run_tool(self, *args: str) -> int:
        with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()):
            return agent_map.main(["--root", str(self.root), *args])

    def test_the_map_lists_each_kind_and_skips_vendor_tests_and_skill_pages(self):
        self.assertEqual(self.run_tool(), 0)
        text = (self.root / "docs/agent-map.md").read_text(encoding="utf-8")
        for expected in (
            "- `README.md` — A project.",
            "- `src/core/` — The core module.",
            "- `src/core/decisions.md` — Why the core is so.",
            "- `include/core/widget.h` — Names: WidgetSettings, Widget",
            "- `tools/run.py` — Runs it.",
            "- `.agents/skills/go/` — Go somewhere.",
            "[Documentation index](README.md)",
        ):
            self.assertIn(expected, text)
        for absent in ("third_party", "external/", "test_run.py", "Skill guide", "agent-map.md`", "NOTES.md"):
            self.assertNotIn(absent, text)

    def test_in_its_own_repository_the_navigation_names_the_wiki_for_a_moved_file(self):
        (self.root / "docs/README.md").unlink()
        with unittest.mock.patch.object(agent_map, "REPOSITORY", self.root.resolve()):
            self.assertEqual(self.run_tool(), 0)
        text = (self.root / "docs/agent-map.md").read_text(encoding="utf-8")
        self.assertIn(
            "[Documentation index](https://github.com/SMB-M87/Kinetra/wiki/Home) · "
            "[Agent guide](https://github.com/SMB-M87/Kinetra/wiki/Work-agent-guide)",
            text,
        )

    def test_check_passes_on_a_fresh_map_and_fails_on_a_stale_one(self):
        self.assertEqual(self.run_tool("--check"), 1)
        self.run_tool()
        self.assertEqual(self.run_tool("--check"), 0)
        self.assertEqual(self.run_tool("--check"), 0, "an untracked file does not make the map stale")
        (self.root / "src/core/README.md").write_text("# Core\n\nChanged.\n", encoding="utf-8")
        self.assertEqual(self.run_tool("--check"), 1)

    def test_the_pages_of_the_docs_branch_get_a_line_each_when_the_ref_exists(self):
        self.run_tool()
        self.assertNotIn("## Wiki pages", (self.root / "docs/agent-map.md").read_text(encoding="utf-8"))
        branch = agent_map.docs_branch()
        scratch = tempfile.TemporaryDirectory()
        self.addCleanup(scratch.cleanup)
        pages = Path(scratch.name)
        (pages / "Home.md").write_text("# Documentation\n\nWhere to read what. And more.\n", encoding="utf-8")
        (pages / "Engine-navigation.md").write_text("# Navigation\n\nHow agents steer.\n", encoding="utf-8")
        (pages / "_Sidebar.md").write_text("- [Home](Home)\n", encoding="utf-8")
        for folder, name, text in (
            ("engine", "Engine-runtime.md", "# Runtime\n\nThe frame loop.\n"),
            ("moved", "Runtime.md", "# Runtime\n\nMoved to [Engine-runtime](Engine-runtime).\n"),
            (".github", "Note.md", "# Note\n\nHidden.\n"),
        ):
            (pages / folder).mkdir()
            (pages / folder / name).write_text(text, encoding="utf-8")
        git = ["git", "-c", "user.name=t", "-c", "user.email=t@t", "-C"]
        subprocess.run(["git", "init", "-q", str(pages)], check=True)
        subprocess.run([*git, str(pages), "add", "."], check=True)
        subprocess.run([*git, str(pages), "commit", "-q", "-m", "pages"], check=True)
        subprocess.run(["git", "-C", str(self.root), "fetch", "-q", str(pages), f"HEAD:refs/remotes/origin/{branch}"], check=True)
        self.run_tool()
        text = (self.root / "docs/agent-map.md").read_text(encoding="utf-8")
        self.assertIn(
            f"## Wiki pages\n\nThe explaining pages, on the `{branch}` branch: read one with "
            f"`git show origin/{branch}:<path>.md`.\n\n"
            "- `Engine-navigation` — How agents steer.\n- `Home` — Where to read what.\n"
            "- `engine/Engine-runtime` — The frame loop.\n",
            text,
        )
        self.assertNotIn("_Sidebar", text)
        self.assertNotIn("moved/", text)
        self.assertNotIn("Hidden", text)

    def test_the_raw_comments_of_the_docs_branch_are_no_wiki_pages(self):
        branch = agent_map.docs_branch()
        scratch = tempfile.TemporaryDirectory()
        self.addCleanup(scratch.cleanup)
        pages = Path(scratch.name)
        (pages / "Home.md").write_text("# Documentation\n\nWhere to read what.\n", encoding="utf-8")
        (pages / "raw/comments/src").mkdir(parents=True)
        (pages / "raw/comments/src/a.cpp.md").write_text("# Comments of src/a.cpp\n\nRaw material.\n", encoding="utf-8")
        (pages / "raw/names.md").write_text("# Names\n\nUnits.\n", encoding="utf-8")
        git = ["git", "-c", "user.name=t", "-c", "user.email=t@t", "-C"]
        subprocess.run(["git", "init", "-q", str(pages)], check=True)
        subprocess.run([*git, str(pages), "add", "."], check=True)
        subprocess.run([*git, str(pages), "commit", "-q", "-m", "pages"], check=True)
        subprocess.run(["git", "-C", str(self.root), "fetch", "-q", str(pages), f"HEAD:refs/remotes/origin/{branch}"], check=True)
        self.assertEqual(agent_map.wiki_pages(self.root), ["- `Home` — Where to read what."])

    def test_the_map_of_this_repository_renders_and_is_never_committed(self):
        repository = Path(__file__).resolve().parents[2]
        text = agent_map.render(repository, agent_map.DEFAULT_OUTPUT)
        self.assertIn("## Headers", text)
        ignored = subprocess.run(
            ["git", "-C", str(repository), "check-ignore", "-q", "--no-index", agent_map.DEFAULT_OUTPUT]
        )
        self.assertEqual(ignored.returncode, 0, "docs/agent-map.md is written per session, not committed (#300)")


if __name__ == "__main__":
    unittest.main()
