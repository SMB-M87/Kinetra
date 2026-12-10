"""Tests of tools/agent_map.py on text and on a temporary Git repository; no build.

Run: python3 -m unittest discover -s tools/tests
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
/// A widget that turns: the main type of this header, so its summary is the longest one.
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

    def test_shell_takes_the_first_comment_block(self):
        text = "#!/usr/bin/env bash\n# Moves a pointer\n# to main. Details.\nset -e\n"
        self.assertEqual(agent_map.shell_summary(text), "Moves a pointer to main.")

    def test_skill_takes_its_description(self):
        text = '---\nname: verify\ndescription: "Run checks. Use after changing files."\n---\n'
        self.assertEqual(agent_map.skill_summary(text), "Run checks.")


class Headers(unittest.TestCase):
    def test_names_are_the_documented_column_zero_declarations(self):
        names = [name for name, _ in agent_map.header_declarations(HEADER)]
        self.assertEqual(names, ["WidgetSettings", "Widget", "make_widget"])

    def test_the_longest_summary_stands_for_the_header(self):
        line = agent_map.header_line("include/x/gadget.h", HEADER)
        self.assertIn("A widget that turns", line)
        self.assertTrue(line.endswith("Names: WidgetSettings, Widget, make_widget."))

    def test_a_declaration_named_like_the_file_wins(self):
        line = agent_map.header_line("include/x/widget_settings.h", HEADER)
        self.assertIn("— Settings of a Widget. Names:", line)

    def test_a_summary_above_the_namespace_describes_the_file(self):
        text = HEADER.replace("namespace kinetra {", "/// The widget module.\nnamespace kinetra {")
        self.assertIn("— The widget module. Names:", agent_map.header_line("include/x/widget.h", text))

    def test_a_header_without_summaries_has_no_line(self):
        self.assertIsNone(agent_map.header_line("include/x/empty.h", "#pragma once\nint x();\n"))

    def test_many_names_are_capped(self):
        text = "".join(f"/// F{i}.\nvoid f{i}();\n" for i in range(agent_map.NAME_LIMIT + 3))
        self.assertTrue(agent_map.header_line("a.h", text).endswith(", +3."))


class Repository(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory()
        self.root = Path(self.directory.name)
        files = {
            "README.md": "# Project\n\nA project.\n",
            "docs/README.md": "# Documentation\n\nThe index.\n",
            "src/core/README.md": "# Core\n\nThe core module.\n",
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
            "- `include/core/widget.h` — A widget that turns",
            "- `tools/run.py` — Runs it.",
            "- `.agents/skills/go/` — Go somewhere.",
            "[Documentation index](README.md)",
        ):
            self.assertIn(expected, text)
        for absent in ("third_party", "external/", "test_run.py", "Skill guide", "agent-map.md`"):
            self.assertNotIn(absent, text)

    def test_check_passes_on_a_fresh_map_and_fails_on_a_stale_one(self):
        self.assertEqual(self.run_tool("--check"), 1)  # no map yet
        self.run_tool()
        self.assertEqual(self.run_tool("--check"), 0)
        (self.root / "src/core/README.md").write_text("# Core\n\nChanged.\n", encoding="utf-8")
        self.assertEqual(self.run_tool("--check"), 1)

    def test_the_map_of_this_repository_is_current(self):
        repository = Path(__file__).resolve().parents[2]
        with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()):
            self.assertEqual(agent_map.main(["--root", str(repository), "--check"]), 0)


if __name__ == "__main__":
    unittest.main()
