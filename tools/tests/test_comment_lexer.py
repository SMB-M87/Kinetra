from __future__ import annotations

import importlib.util
import sys
import unittest
from pathlib import Path

TOOL = Path(__file__).resolve().parents[1] / "comment_lexer.py"
spec = importlib.util.spec_from_file_location("comment_lexer", TOOL)
comment_lexer = importlib.util.module_from_spec(spec)
sys.modules["comment_lexer"] = comment_lexer
spec.loader.exec_module(comment_lexer)


def found(source: str) -> list[tuple[int, int, str]]:
    return [(c.line, c.column, c.text) for c in comment_lexer.lex_cpp(source).comments]


class CppLexer(unittest.TestCase):
    def test_line_and_block_comments(self) -> None:
        source = "/// Summary.\nint x = 1; // trailing\n/* a\n   b */ int y;\n"
        self.assertEqual(
            found(source),
            [(1, 1, "/// Summary."), (2, 12, "// trailing"), (3, 1, "/* a\n   b */")],
        )

    def test_slashes_in_strings_are_code(self) -> None:
        self.assertEqual(found('auto url = "http://x/*y*/";\nchar c = \'/\';\n'), [])

    def test_escaped_quote_does_not_end_a_string(self) -> None:
        self.assertEqual(found('auto s = "a\\"//b"; // c\n'), [(1, 20, "// c")])

    def test_raw_string(self) -> None:
        source = 'auto s = R"x(a "// )" b)x"; /* c */\n'
        self.assertEqual(found(source), [(1, 29, "/* c */")])

    def test_raw_string_over_lines_keeps_line_numbers(self) -> None:
        self.assertEqual(found('auto s = R"(\n//\n)";\n// d\n'), [(4, 1, "// d")])

    def test_digit_separator_is_not_a_character_literal(self) -> None:
        self.assertEqual(found("int n = 1'000'000; // n\n"), [(1, 20, "// n")])

    def test_line_continuation_extends_a_line_comment(self) -> None:
        self.assertEqual(found("// a \\\nb\nint x;\n"), [(1, 1, "// a \\\nb")])

    def test_code_keeps_lines_without_comments(self) -> None:
        lexed = comment_lexer.lex_cpp("int a; // x\n/* y\n */ int b;\n")
        self.assertEqual(lexed.code, "int a; \n\n int b;\n")


class PythonLexer(unittest.TestCase):
    def test_code_drops_the_comment_not_the_same_text_in_a_string(self) -> None:
        lexed = comment_lexer.lex_python('s = "# x"  # x\n')
        self.assertEqual(lexed.code.rstrip(), 's = "# x"')


if __name__ == "__main__":
    unittest.main()
