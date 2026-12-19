import contextlib
import io
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import strip_comments  # noqa: E402


class Strip(unittest.TestCase):
    def test_cpp_lines_trailing_and_inline_comments_go(self):
        source = "// File.\n\n#pragma once\n\nint a = 1; // one\nint f(int /*x*/ y);\n    // inner\nint b;\n"
        stripped, comments = strip_comments.strip("a.h", source)
        self.assertEqual(stripped, "#pragma once\n\nint a = 1;\nint f(int y);\nint b;\n")
        self.assertEqual(len(comments), 4)

    def test_directives_stay(self):
        source = "int a; // NOLINT\n"
        self.assertEqual(strip_comments.strip("a.cpp", source), (source, []))

    def test_a_directive_keeps_itself_and_loses_its_reason(self):
        cases = {
            "a.cpp": ("int a; // NOLINT(bugprone-x) because\n", "int a; // NOLINT(bugprone-x)\n"),
            "a.py": ("import x  # noqa: E402  (a sibling)\n", "import x  # noqa: E402\n"),
            "a.sh": ("#!/bin/sh\n# shellcheck disable=SC2016 # Markdown\necho '`x`'\n", "#!/bin/sh\n# shellcheck disable=SC2016\necho '`x`'\n"),
            ".github/workflows/a.yml": ("on: push\njobs:\n  a:\n    run: |\n      # shellcheck disable=SC2016 # why\n      make\n", "on: push\njobs:\n  a:\n    run: |\n      # shellcheck disable=SC2016\n      make\n"),
        }
        for path, (source, expected) in cases.items():
            with self.subTest(path=path):
                self.assertEqual(strip_comments.strip(path, source)[0], expected)

    def test_a_lonely_docstring_becomes_pass(self):
        source = 'def f():\n    """Doc."""\n\n\ndef g():\n    """Doc."""\n\n    return 1  # one\n'
        stripped, _ = strip_comments.strip("a.py", source)
        self.assertEqual(stripped, "def f():\n    pass\n\n\ndef g():\n    return 1\n")

    def test_help_docstring_stays(self):
        source = '"""Help."""\nimport argparse\nargparse.ArgumentParser(description=__doc__)\n'
        self.assertEqual(strip_comments.strip("a.py", source)[0], source)

    def test_shell_and_yaml_comment_lines_go(self):
        self.assertEqual(strip_comments.strip("a.sh", "#!/bin/sh\n# say\necho hi # now\n")[0], "#!/bin/sh\necho hi\n")
        yaml = "on: push\n# why\njobs:\n  a:\n    run: |\n      # step\n      make\n"
        self.assertEqual(strip_comments.strip(".github/workflows/a.yml", yaml)[0], "on: push\njobs:\n  a:\n    run: |\n      make\n")


class Normalized(unittest.TestCase):
    def test_comments_and_whitespace_do_not_count(self):
        self.assertEqual(strip_comments.normalized("a.cpp", "int a; // x\n"), strip_comments.normalized("a.cpp", "int  a;\n"))
        self.assertEqual(strip_comments.normalized("a.py", 'def f():\n    """D."""\n'), strip_comments.normalized("a.py", "def f():\n    pass\n"))

    def test_code_counts(self):
        self.assertNotEqual(strip_comments.normalized("a.cpp", "int a;\n"), strip_comments.normalized("a.cpp", "int b;\n"))
        self.assertNotEqual(strip_comments.normalized("a.sh", "echo a\n"), strip_comments.normalized("a.sh", "echo b\n"))
        self.assertNotEqual(strip_comments.normalized("a.py", "x = 1\n"), strip_comments.normalized("a.py", "x = 2\n"))


class StripEdges(unittest.TestCase):
    def test_a_comment_between_two_tokens_keeps_them_apart(self):
        self.assertEqual(strip_comments.strip("a.cpp", "int/**/a;\n")[0], "int a;\n")

    def test_a_spliced_line_comment_goes_with_its_continuation(self):
        source = "// note \\\nint hidden;\nint a;\n"
        self.assertEqual(strip_comments.strip("a.cpp", source)[0], "int a;\n")

    def test_a_docstring_with_a_trailing_comment_goes_with_it(self):
        source = 'def f():\n    """Doc."""  # why\n    return 1\n'
        self.assertEqual(strip_comments.strip("a.py", source)[0], "def f():\n    return 1\n")

    def test_help_keeps_only_the_module_docstring(self):
        source = '"""Help."""\nimport argparse\n\n\ndef f():\n    """Doc."""\n    return argparse.ArgumentParser(description=__doc__)\n'
        expected = '"""Help."""\nimport argparse\n\n\ndef f():\n    return argparse.ArgumentParser(description=__doc__)\n'
        self.assertEqual(strip_comments.strip("a.py", source)[0], expected)


class NormalizedEdges(unittest.TestCase):
    def test_joined_tokens_count_as_a_code_change(self):
        self.assertNotEqual(strip_comments.normalized("a.cpp", "int/**/a;\n"), strip_comments.normalized("a.cpp", "inta;\n"))

    def test_a_string_statement_that_is_no_docstring_counts(self):
        self.assertNotEqual(
            strip_comments.normalized("a.py", 'if x:\n    "a"\n    y = 1\n'),
            strip_comments.normalized("a.py", 'if x:\n    "b"\n    y = 1\n'),
        )


class SelfReading(unittest.TestCase):
    def test_a_file_that_reads_its_own_source_is_refused(self):
        cases = {
            "tools/bench/compare_with_main.sh": "#!/usr/bin/env bash\n# Usage: compare_with_main.sh [BASE]\n\nusage() { sed -n '2,/^$/s/^# \\{0,1\\}//p' \"$0\"; }\n",
            "tools/release/video_draft.sh": "#!/usr/bin/env bash\n# Usage: video_draft.sh VERSION\n[ \"$1\" = -h ] && { grep '^#' \"${BASH_SOURCE[0]}\" | cut -c3-; exit 0; }\n",
            "a.sh": "#!/bin/sh\n# data\nwhile read -r l; do echo \"$l\"; done < \"$0\"\n",
            "a.py": "# Usage: a.py\nfrom pathlib import Path\nprint(Path(__file__).read_text())\n",
            "b.py": "# Usage: b.py\nprint(open(__file__).read())\n",
        }
        for path, source in cases.items():
            with self.subTest(path=path), self.assertRaisesRegex(strip_comments.SelfReading, "reads its own source"):
                strip_comments.strip(path, source)

    def test_a_path_next_to_its_own_file_is_not_reading_itself(self):
        cases = {
            "a.sh": '#!/bin/sh\n# x\nhere=$(dirname "$0")\necho "usage: $0 X"\nsed -n 1p "$here/b"\n',
            "a.py": '# x\nfrom pathlib import Path\nprint((Path(__file__).resolve().parent / "b").read_text())\n',
        }
        for path, source in cases.items():
            with self.subTest(path=path):
                self.assertEqual(len(strip_comments.strip(path, source)[1]), 1)


class Command(unittest.TestCase):
    def setUp(self):
        scratch = tempfile.TemporaryDirectory()
        self.addCleanup(scratch.cleanup)
        self.root = Path(scratch.name)
        (self.root / "src").mkdir()
        (self.root / "src/a.cpp").write_text("// Lengths in metres.\nint a = 1; // one\n", encoding="utf-8")
        (self.root / "b.sh").write_text("#!/bin/sh\n# say\necho hi\n", encoding="utf-8")
        git = ["git", "-c", "user.name=t", "-c", "user.email=t@t", "-C", str(self.root)]
        subprocess.run(["git", "init", "-q", str(self.root)], check=True)
        subprocess.run([*git, "add", "."], check=True)
        subprocess.run([*git, "commit", "-q", "-m", "start"], check=True)

    def run_tool(self, *args: str) -> tuple[int, str]:
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            code = strip_comments.main([*args, "--root", str(self.root)])
        return code, out.getvalue()

    def test_a_strip_writes_the_files_the_raw_pages_and_the_names(self):
        code, out = self.run_tool("--raw", str(self.root / "raw"), "--names", str(self.root / "names.md"))
        self.assertEqual((code, out), (0, "Removed 3 comment(s) from 2 file(s).\n"))
        self.assertEqual((self.root / "src/a.cpp").read_text(encoding="utf-8"), "int a = 1;\n")
        self.assertEqual((self.root / "b.sh").read_text(encoding="utf-8"), "#!/bin/sh\necho hi\n")
        page = (self.root / "raw/src/a.cpp.md").read_text(encoding="utf-8")
        self.assertIn("## Line 1\n\n````cpp\n// Lengths in metres.\n````\n\nBefore: `int a = 1;`", page)
        self.assertIn("## Line 2\n\n````cpp\n// one\n````", page)
        names = (self.root / "names.md").read_text(encoding="utf-8")
        self.assertIn("### `src/a.cpp`", names)
        self.assertIn("- 1: // Lengths in metres.", names)
        self.assertNotIn("// one", names)
        self.assertNotIn("b.sh", names)

    def test_a_refused_file_is_left_alone_and_fails_the_run(self):
        source = '#!/bin/sh\n# Usage: c.sh\nsed -n 2p "$0"\n'
        (self.root / "c.sh").write_text(source, encoding="utf-8")
        err = io.StringIO()
        with contextlib.redirect_stderr(err):
            code, _ = self.run_tool("c.sh")
        self.assertEqual(code, 1)
        self.assertIn("refused: c.sh:3: reads its own source", err.getvalue())
        self.assertEqual((self.root / "c.sh").read_text(encoding="utf-8"), source)

    def test_verify_passes_a_strip_and_names_a_code_change(self):
        self.run_tool()
        self.assertEqual(self.run_tool("--verify", "HEAD"), (0, "0 file(s) differ in code from HEAD.\n"))
        (self.root / "src/a.cpp").write_text("int a = 2;\n", encoding="utf-8")
        self.assertEqual(
            self.run_tool("--verify", "HEAD"), (1, "src/a.cpp: code differs from HEAD\n1 file(s) differ in code from HEAD.\n")
        )


if __name__ == "__main__":
    unittest.main()
