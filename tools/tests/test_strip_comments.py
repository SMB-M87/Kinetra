import contextlib
import io
import re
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


class SelfReadingEdges(unittest.TestCase):
    def assert_refused_at(self, path, source, line):
        with self.assertRaisesRegex(strip_comments.SelfReading, rf"^{re.escape(path)}:{line}: reads its own source"):
            strip_comments.strip(path, source)

    def assert_stripped(self, path, source, expected):
        self.assertEqual(strip_comments.strip(path, source)[0], expected)

    def test_lab_usage_readers_are_refused_at_their_line(self):
        self.assert_refused_at(
            "tools/bench/compare_with_main.sh",
            "#!/usr/bin/env bash\n# Usage: compare_with_main.sh\n# The base is main.\nusage() {\n"
            "    sed -n '/^# Usage:/,/^# The base/p' \"$0\" | sed '$d' | sed 's/^# \\{0,1\\}//' >&2\n}\n",
            5,
        )
        self.assert_refused_at("tools/release/video_draft.sh", "#!/usr/bin/env bash\n# Usage: x\n\n\nsed -n '2,13p' \"$0\" >&2\n", 5)

    def test_other_shell_readers_of_the_own_file_are_refused(self):
        cases = {
            "head": 'head -n 20 "$BASH_SOURCE"',
            "tail braces": "tail -n +2 ${0}",
            "awk on the file": "awk 'NR < 10' \"$0\"",
            "fd redirect": 'exec 3< "$0"',
            "alternation in double quotes": 'grep -E "^# (Usage|Options)" "$0"',
            "sed script in double quotes": 'sed -n "2,/^$/p;q" "$0"',
            "fd after a substitution": 'echo "$(date)"; exec 3< "$0"',
        }
        for name, code in cases.items():
            with self.subTest(name):
                self.assert_refused_at("a.sh", f"#!/bin/sh\n# Usage: a.sh\n{code}\n", 3)

    def test_a_quoted_substitution_before_the_reader_keeps_the_quotes_paired(self):
        cases = {
            "redirect": 'while read l; do :; done < "$0"',
            "alternation": 'grep -E "^# (U|O)" "$0"',
        }
        for name, code in cases.items():
            with self.subTest(name):
                self.assert_refused_at("a.sh", f'#!/bin/sh\n# Usage: a.sh\nx="$(date)"\n{code}\n', 4)

    def test_a_reader_continued_onto_the_next_line_is_refused(self):
        self.assert_refused_at("a.sh", "#!/bin/sh\n# Usage: a.sh\nsed -n '2p' \\\n    \"$0\" >&2\n", 3)

    def test_a_script_without_extension_is_recognised_by_its_shebang(self):
        self.assert_refused_at("tools/run", '#!/usr/bin/env bash\n# Usage: run\nsed -n 2p "$0"\n', 3)

    def test_a_reader_named_only_in_a_comment_does_not_refuse(self):
        self.assert_stripped("a.sh", '#!/bin/sh\n# was: sed -n 2p "$0"\necho hi\n', "#!/bin/sh\necho hi\n")

    def test_usage_text_held_in_a_heredoc_is_not_refused(self):
        source = '#!/bin/sh\n# x\nusage() {\n    cat <<EOF\nUsage: $0 [-h] < input\nEOF\n}\n'
        self.assert_stripped("a.sh", source, source.replace("# x\n", ""))

    def test_awk_record_variable_is_not_the_own_file(self):
        source = "#!/bin/sh\n# x\nawk '{ print $0 }' data.txt\n"
        self.assert_stripped("a.sh", source, source.replace("# x\n", ""))

    def test_reading_a_file_next_to_the_script_is_not_reading_itself(self):
        cases = {
            "a.sh": '#!/bin/sh\n# x\ncat "$(dirname "$0")/data.txt"\n',
            "b.sh": '#!/bin/bash\n# x\ngrep -c . "${BASH_SOURCE%/*}/data.txt"\n',
            "a.py": '# x\nfrom pathlib import Path\nprint(Path(__file__).with_name("data.txt").read_text())\n',
        }
        for path, source in cases.items():
            with self.subTest(path=path):
                self.assertEqual(len(strip_comments.strip(path, source)[1]), 1)

    def test_python_reading_its_resolved_path_is_refused(self):
        cases = {
            "abspath": "import os\n# Usage: a.py\nprint(open(os.path.abspath(__file__)).read())\n",
            "realpath in Path": "import os\nfrom pathlib import Path\n# Usage: a.py\nprint(Path(os.path.realpath(__file__)).read_text())\n",
            "resolve": "from pathlib import Path\n\n# Usage: a.py\nprint(Path(__file__).resolve().read_text())\n",
            "linecache": "import linecache\n\n# Usage: a.py\nprint(linecache.getline(__file__, 3))\n",
        }
        for name, source in cases.items():
            with self.subTest(name):
                self.assert_refused_at("a.py", source, source.count("\n"))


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

    def test_a_refusal_does_not_stop_the_other_files(self):
        source = '#!/bin/sh\n# Usage: c.sh\nhead -3 "$0"\n'
        (self.root / "c.sh").write_text(source, encoding="utf-8")
        err = io.StringIO()
        with contextlib.redirect_stderr(err):
            code, out = self.run_tool("b.sh", "c.sh", "src/a.cpp")
        self.assertEqual(code, 1)
        self.assertEqual(out, "Removed 3 comment(s) from 2 file(s).\n")
        self.assertEqual((self.root / "b.sh").read_text(encoding="utf-8"), "#!/bin/sh\necho hi\n")
        self.assertEqual((self.root / "c.sh").read_text(encoding="utf-8"), source)
        self.assertEqual(err.getvalue().count("refused: "), 1)

    def test_quoted_angle_brackets_and_here_strings_are_not_readers(self):
        for code in ('echo "usage: <file> $0"', 'read -r name <<< "$0"'):
            with self.subTest(code):
                self.assertEqual(len(strip_comments.strip("a.sh", f"#!/bin/bash\n# x\n{code}\n")[1]), 1)

    def test_a_clean_run_exits_zero_and_reports_no_refusal(self):
        err = io.StringIO()
        with contextlib.redirect_stderr(err):
            code, _ = self.run_tool()
        self.assertEqual((code, err.getvalue()), (0, ""))

    def test_verify_passes_a_strip_and_names_a_code_change(self):
        self.run_tool()
        self.assertEqual(self.run_tool("--verify", "HEAD"), (0, "0 file(s) differ in code from HEAD.\n"))
        (self.root / "src/a.cpp").write_text("int a = 2;\n", encoding="utf-8")
        self.assertEqual(
            self.run_tool("--verify", "HEAD"), (1, "src/a.cpp: code differs from HEAD\n1 file(s) differ in code from HEAD.\n")
        )


if __name__ == "__main__":
    unittest.main()
