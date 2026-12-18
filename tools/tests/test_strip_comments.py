import sys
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


if __name__ == "__main__":
    unittest.main()
