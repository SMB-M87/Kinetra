from __future__ import annotations

import contextlib
import importlib.util
import io
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

TOOLS = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(TOOLS))
spec = importlib.util.spec_from_file_location("check_comments", TOOLS / "check_comments.py")
check_comments = importlib.util.module_from_spec(spec)
sys.modules["check_comments"] = check_comments
spec.loader.exec_module(check_comments)


def lines(path: str, source: str) -> list[int]:
    return [comment.line for comment in check_comments.comments_in(path, source)]


class Languages(unittest.TestCase):
    def test_python_comments_and_docstrings(self) -> None:
        source = 'x = "# not"  # trailing\n\n\ndef f():\n    """Doc."""\n    return 1\n'
        self.assertEqual(lines("tools/a.py", source), [1, 5])

    def test_python_module_docstring_shown_as_help_stays(self) -> None:
        source = '"""Usage: a.py"""\nimport argparse\nargparse.ArgumentParser(description=__doc__)\n'
        self.assertEqual(lines("tools/a.py", source), [])

    def test_python_module_docstring_not_shown_goes(self) -> None:
        self.assertEqual(lines("tools/a.py", '"""Tests of a."""\nimport os\n'), [1])

    def test_shell_hash_inside_words_and_quotes_is_code(self) -> None:
        source = 'echo "# a" \'# b\' $# ${#x} a#b\nls # c\n'
        self.assertEqual(lines("tools/a.sh", source), [2])

    def test_shell_heredoc_body_is_text(self) -> None:
        source = "cat <<'EOF'\n# text\nEOF\n# d\ncat <<< \"$x\" # e\n"
        self.assertEqual(lines("tools/a.sh", source), [4, 5])

    def test_extensionless_shell_script_by_shebang(self) -> None:
        self.assertEqual(lines("tools/run", "#!/usr/bin/env bash\n# a\n"), [2])

    def test_cmake_line_bracket_and_quoted(self) -> None:
        source = 'set(A "#x") # a\n#[[ b\n c ]]\nset(B [=[#y]=])\n'
        self.assertEqual(lines("CMakeLists.txt", source), [1, 2])

    def test_workflow_yaml_and_its_run_blocks(self) -> None:
        source = (
            "# top\n"
            "jobs:\n"
            "  a:\n"
            "    steps:\n"
            "      - run: |\n"
            "          # in shell\n"
            '          echo "## not" >> "$GITHUB_STEP_SUMMARY"\n'
            "      - with:\n"
            "          body: |\n"
            "            # a heading\n"
            "        name: x # trailing\n"
        )
        self.assertEqual(lines(".github/workflows/ci.yml", source), [1, 6, 11])

    def test_shell_left_shift_in_arithmetic_is_not_a_heredoc(self) -> None:
        source = "x=$(( 1 << shift ))\n# a\nshift\n# b\n"
        self.assertEqual(lines("tools/a.sh", source), [2, 4])

    def test_shell_heredoc_with_dash_ends_at_a_tab_indented_delimiter(self) -> None:
        source = "cat <<-EOF # a\n\t# text\n\tEOF\n# b\n"
        self.assertEqual(lines("tools/a.sh", source), [1, 4])

    def test_cmake_escaped_quote_does_not_end_a_quoted_argument(self) -> None:
        found = check_comments.comments_in("cmake/a.cmake", 'set(A "a\\"#b") # c\n')
        self.assertEqual([comment.text for comment in found], ["# c"])

    def test_workflow_key_after_a_run_block_is_yaml_not_shell(self) -> None:
        source = (
            "      - run: |\n"
            "          echo hi\n"
            "        name: Don't fail\n"
            "        env:\n"
            "          X: 1 # a\n"
        )
        self.assertEqual(lines(".github/workflows/ci.yml", source), [5])

    def test_workflow_hash_inside_a_value_is_text(self) -> None:
        source = "url: http://x#y\nname: 'a # b'\n- run: echo a#b # c\n"
        self.assertEqual(lines(".github/workflows/ci.yml", source), [3])

    def test_python_module_docstring_stays_only_when_shown_as_help(self) -> None:
        source = '"""Tools of a."""\nimport os\nprint(os.path.__doc__)\n'
        self.assertEqual(lines("tools/a.py", source), [1])

    def test_javascript(self) -> None:
        source = "const u = 'http://x'; // a\nconst t = `\n// in template\n`; /* b */\n"
        self.assertEqual(lines("tools/a.mjs", source), [1, 4])

    def test_javascript_regex_literal_is_code(self) -> None:
        source = "const a = s.replace(/\\/*/g, x); // a\nconst b = n / 2 / 3; /* b */\n"
        self.assertEqual(lines("tools/a.mjs", source), [1, 2])

    def test_shell_quotes_nest_inside_command_substitution(self) -> None:
        source = 'echo "$(git log --format="%h #x")" # a\nx=`echo "#y"` # b\necho "$( (cd a) )" # c\n'
        self.assertEqual(lines("tools/a.sh", source), [1, 2, 3])

    def test_workflow_github_script_block_is_javascript(self) -> None:
        source = "steps:\n  - uses: actions/github-script@v7\n    with:\n      script: |\n        const a = '#';\n        // b\n"
        self.assertEqual(lines(".github/workflows/a.yml", source), [6])

    def test_cpp(self) -> None:
        self.assertEqual(lines("src/a.cpp", '/// a\nauto s = "//";\n'), [1])


class Exceptions(unittest.TestCase):
    def test_bare_directives_and_license_stay(self) -> None:
        cpp = (
            "// SPDX-License-Identifier: MIT\n"
            "int a; // NOLINT(bugprone-x)\n"
            "// NOLINTNEXTLINE\n"
            "// clang-format off\n"
            "#include <a> // IWYU pragma: keep\n"
        )
        self.assertEqual(lines("src/a.cpp", cpp), [])
        python = "#!/usr/bin/env python3\n# -*- coding: utf-8 -*-\nimport a  # noqa: E402\nb = 1  # type: ignore[x]\n"
        self.assertEqual(lines("tools/a.py", python), [])
        self.assertEqual(lines("tools/a.sh", "#!/bin/sh\n# shellcheck disable=SC2086\n"), [])

    def test_license_line_in_a_block_comment_stays(self) -> None:
        self.assertEqual(lines("src/a.cpp", "/* SPDX-License-Identifier: MIT OR Apache-2.0 */\n"), [])

    def test_a_directive_with_a_reason_is_a_comment(self) -> None:
        self.assertEqual(lines("src/a.cpp", "int a; // NOLINT: the API wants it\n"), [1])
        self.assertEqual(lines("tools/a.py", "import a  # noqa: E402 because of the path\n"), [1])

    def test_shell_directive_stays_in_a_workflow_run_block(self) -> None:
        source = "- run: |\n    # shellcheck disable=SC2086\n    echo $x\n"
        self.assertEqual(lines(".github/workflows/ci.yml", source), [])

    def test_workflow_version_after_an_action_pinned_by_sha_stays(self) -> None:
        sha = "44f5200f40cc9c28b5d3fdc83540783f92d61f5e"
        source = (
            f"steps:\n  - uses: owner/action@{sha} # v2.35.0\n"
            f"  - uses: owner/action/sub@{sha}  #v3\n"
            "  - uses: owner/action@v2 # v2.35.0\n"
            f"  - uses: owner/action@{sha} # pinned for safety\n"
            f"  - name: x # v1\n"
        )
        self.assertEqual(lines(".github/workflows/ci.yml", source), [4, 5, 6])

    def test_workflow_version_needs_a_full_commit_sha_before_it(self) -> None:
        sha = "44f5200f40cc9c28b5d3fdc83540783f92d61f5e"
        source = (
            "steps:\n"
            "  - uses: owner/action@44f5200 # v2\n"
            f"  - uses: owner/action@{sha[:-1]} # v2\n"
            f"  - uses: owner/action@{sha}0 # v2\n"
            f"  - uses: owner/action@{sha.upper()} # v2\n"
            f"  - name: owner/action@{sha} # v2\n"
        )
        self.assertEqual(lines(".github/workflows/ci.yml", source), [2, 3, 4, 5, 6])

    def test_workflow_comment_after_a_pinned_action_must_be_only_a_version(self) -> None:
        sha = "44f5200f40cc9c28b5d3fdc83540783f92d61f5e"
        source = (
            "steps:\n"
            f"  - uses: owner/action@{sha} # v2.35.0-rc1\n"
            f"  - uses: owner/action@{sha} # v2.35.0 latest\n"
            f"  - uses: owner/action@{sha} # 2.35.0\n"
            f"  - uses: owner/action@{sha} # v1.2.3.4\n"
            f"  - uses: owner/action@{sha}\n"
            "    # v2.35.0\n"
        )
        self.assertEqual(lines(".github/workflows/ci.yml", source), [2, 3, 4, 5, 7])

    def test_pinned_version_stays_only_in_workflows(self) -> None:
        line = "uses: owner/action@44f5200f40cc9c28b5d3fdc83540783f92d61f5e # v2\n"
        self.assertEqual(lines("tools/a.sh", line), [1])
        self.assertEqual(lines(".github/workflows/ci.yml", "steps:\n  - " + line), [])

    def test_shebang_only_on_the_first_line(self) -> None:
        self.assertEqual(lines("tools/a.sh", "echo\n#!/bin/sh\n"), [2])

    def test_third_party_generated_and_config_files_are_skipped(self) -> None:
        for path in (
            "third_party/doctest/doctest.h",
            "include/KHR/khrplatform.h",
            "include/glad/glad.h",
            "src/glad.c",
            "src/runtime/font_atlas.inc",
            "tools/tests/fixtures/a.py",
            ".gitignore",
            ".clang-tidy",
            ".github/ISSUE_TEMPLATE/bug.yml",
            ".agents/budget.txt",
        ):
            self.assertEqual(lines(path, "// a\n# b\n"), [], path)


class CommandLine(unittest.TestCase):
    def run_check(self, root: Path, *args: str) -> tuple[int, str]:
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            status = check_comments.main(["--root", str(root), *args])
        return status, out.getvalue()

    def repository(self, root: Path) -> None:
        def git(*args: str) -> None:
            subprocess.run(["git", *args], cwd=root, check=True, capture_output=True)

        git("init", "-q", "-b", "main")
        git("config", "user.email", "t@example.com")
        git("config", "user.name", "t")
        (root / "a.cpp").write_text("// old\nint a;\n")
        git("add", "a.cpp")
        git("commit", "-q", "-m", "base")
        git("checkout", "-q", "-b", "topic")
        (root / "a.cpp").write_text("// old\nint a; // new\n")
        (root / "b.py").write_text("x = 1\n")
        git("add", "a.cpp", "b.py")
        git("commit", "-q", "-m", "topic")

    def test_base_keeps_a_path_with_special_characters(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.repository(root)
            (root / "é.py").write_text("x = 1  # new\n")
            subprocess.run(["git", "add", "é.py"], cwd=root, check=True)
            subprocess.run(["git", "commit", "-q", "-m", "special"], cwd=root, check=True)
            status, out = self.run_check(root, "--base", "main")
        self.assertEqual(status, 1)
        self.assertIn("é.py:1: # new", out)

    def test_whole_tree_names_file_and_line(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.repository(root)
            status, out = self.run_check(root)
        self.assertEqual(status, 1)
        self.assertIn("a.cpp:1: // old", out)
        self.assertIn("a.cpp:2: // new", out)

    def test_base_counts_only_added_lines(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.repository(root)
            (root / "c.sh").write_text("# untracked\n")
            status, out = self.run_check(root, "--base", "main")
        self.assertEqual(status, 1)
        self.assertNotIn("a.cpp:1:", out)
        self.assertIn("a.cpp:2: // new", out)
        self.assertIn("c.sh:1: # untracked", out)

    def test_base_counts_a_block_comment_whose_inner_line_changed(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.repository(root)
            (root / "d.cpp").write_text("/* a\n   b\n*/\nint d;\n")
            subprocess.run(["git", "add", "d.cpp"], cwd=root, check=True)
            subprocess.run(["git", "commit", "-q", "-m", "d"], cwd=root, check=True)
            (root / "d.cpp").write_text("/* a\n   c\n*/\nint d;\n")
            status, out = self.run_check(root, "--base", "HEAD")
        self.assertEqual(status, 1)
        self.assertIn("d.cpp:1: /* a", out)

    def test_base_passes_an_added_action_pin_with_its_version(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.repository(root)
            workflow = root / ".github" / "workflows" / "a.yml"
            workflow.parent.mkdir(parents=True)
            workflow.write_text(
                "jobs:\n  a:\n    steps:\n"
                "      - uses: owner/action@44f5200f40cc9c28b5d3fdc83540783f92d61f5e # v2.35.0\n"
                "      - uses: owner/action@v2 # v2.35.0\n"
            )
            subprocess.run(["git", "add", "."], cwd=root, check=True)
            subprocess.run(["git", "commit", "-q", "-m", "pin"], cwd=root, check=True)
            status, out = self.run_check(root, "--base", "HEAD~1")
        self.assertEqual(status, 1)
        self.assertEqual([line for line in out.splitlines() if line.startswith(".github/")], [".github/workflows/a.yml:5: # v2.35.0"])

    def test_clean_change_passes(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.repository(root)
            status, out = self.run_check(root, "--base", "topic")
        self.assertEqual((status, out), (0, ""))

    def test_bad_base_is_a_git_error(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.repository(root)
            with contextlib.redirect_stderr(io.StringIO()):
                status, _ = self.run_check(root, "--base", "no-such-ref")
        self.assertEqual(status, 2)


if __name__ == "__main__":
    unittest.main()
