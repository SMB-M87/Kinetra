from __future__ import annotations

import re
from dataclasses import dataclass


@dataclass(frozen=True)
class Comment:
    line: int
    column: int
    text: str


@dataclass(frozen=True)
class Lexed:
    comments: list[Comment]
    code: str


_RAW_STRING_START = re.compile(r'(?:u8|[uUL])?R"([^()\\ \t\n]{0,16})\(')
_IDENTIFIER_CHAR = re.compile(r"[A-Za-z0-9_]")


def _quoted_end(source: str, start: int, quote: str) -> int:
    index = start + 1
    while index < len(source):
        char = source[index]
        if char == "\\":
            index += 2
            continue
        if char == quote or char == "\n":
            return index + 1
        index += 1
    return len(source)


def _is_digit_separator(source: str, index: int) -> bool:
    if index == 0 or not source[index - 1].isalnum():
        return False
    start = index - 1
    while start > 0 and (_IDENTIFIER_CHAR.match(source[start - 1]) or source[start - 1] == "'"):
        start -= 1
    return source[start].isdigit()


def lex_cpp(source: str) -> Lexed:
    comments: list[Comment] = []
    code: list[str] = []
    index = 0
    line = 1
    line_start = 0
    while index < len(source):
        char = source[index]
        if char == "\n":
            code.append(char)
            line += 1
            line_start = index + 1
            index += 1
            continue
        if source.startswith("//", index):
            end = index
            while end < len(source) and source[end] != "\n":
                end += 2 if source.startswith("\\\n", end) else 1
            comments.append(Comment(line, index - line_start + 1, source[index:end]))
            line += source.count("\n", index, end)
            index = end
            continue
        if source.startswith("/*", index):
            end = source.find("*/", index + 2)
            end = len(source) if end < 0 else end + 2
            comments.append(Comment(line, index - line_start + 1, source[index:end]))
            newlines = source.count("\n", index, end)
            if newlines:
                line += newlines
                line_start = source.rfind("\n", index, end) + 1
                code.append("\n" * newlines)
            else:
                code.append(" ")
            index = end
            continue
        raw = _RAW_STRING_START.match(source, index)
        if raw and (index == 0 or not _IDENTIFIER_CHAR.match(source[index - 1])):
            closing = ")" + raw.group(1) + '"'
            end = source.find(closing, raw.end())
            end = len(source) if end < 0 else end + len(closing)
        elif char == '"' or (char == "'" and not _is_digit_separator(source, index)):
            end = _quoted_end(source, index, char)
        else:
            code.append(char)
            index += 1
            continue
        literal = source[index:end]
        code.append(literal)
        newlines = literal.count("\n")
        if newlines:
            line += newlines
            line_start = index + literal.rfind("\n") + 1
        index = end
    return Lexed(comments, "".join(code))


def _starts_regex(code: list[str]) -> bool:
    before = "".join(code[-40:]).rstrip()
    return not before or before[-1] in "(,=:[!&|?{};" or before.endswith("return")


def _regex_end(source: str, start: int) -> int:
    index = start + 1
    in_class = False
    while index < len(source) and source[index] != "\n":
        char = source[index]
        if char == "\\":
            index += 2
            continue
        if char == "[":
            in_class = True
        elif char == "]":
            in_class = False
        elif char == "/" and not in_class:
            return index + 1
        index += 1
    return index


def lex_javascript(source: str) -> Lexed:
    comments: list[Comment] = []
    code: list[str] = []
    index = 0
    line = 1
    line_start = 0
    while index < len(source):
        char = source[index]
        if char == "\n":
            line += 1
            line_start = index + 1
        if source.startswith("//", index) or source.startswith("/*", index):
            block = source[index + 1] == "*"
            end = source.find("*/" if block else "\n", index + 2)
            end = len(source) if end < 0 else end + (2 if block else 0)
            comments.append(Comment(line, index - line_start + 1, source[index:end]))
            newlines = source.count("\n", index, end)
            if newlines:
                line += newlines
                line_start = source.rfind("\n", index, end) + 1
            code.append("\n" * newlines if newlines else " " if block else "")
            index = end
            continue
        if char == "/" and _starts_regex(code):
            end = _regex_end(source, index)
            code.append(source[index:end])
            index = end
            continue
        if char in "\"'`":
            end = index + 1
            while end < len(source) and source[end] != char and (char == "`" or source[end] != "\n"):
                end += 2 if source[end] == "\\" else 1
            end = min(end + 1, len(source))
            literal = source[index:end]
            if "\n" in literal:
                line += literal.count("\n")
                line_start = index + literal.rfind("\n") + 1
            code.append(literal)
            index = end
            continue
        code.append(char)
        index += 1
    return Lexed(comments, "".join(code))


def lex_python(source: str) -> Lexed:
    import ast
    import io
    import tokenize

    comments: list[Comment] = []
    docstring_lines: set[int] = set()
    tree = ast.parse(source)
    shown_as_help = any(isinstance(node, ast.Name) and node.id == "__doc__" for node in ast.walk(tree))
    for node in ast.walk(tree):
        if not isinstance(node, (ast.Module, ast.ClassDef, ast.FunctionDef, ast.AsyncFunctionDef)):
            continue
        body = node.body
        if not body or not isinstance(body[0], ast.Expr):
            continue
        value = body[0].value
        if not (isinstance(value, ast.Constant) and isinstance(value.value, str)):
            continue
        if isinstance(node, ast.Module) and shown_as_help:
            continue
        comments.append(Comment(value.lineno, value.col_offset + 1, ast.get_source_segment(source, value) or ""))
        docstring_lines.update(range(value.lineno, (value.end_lineno or value.lineno) + 1))
    lines = source.splitlines(keepends=True)
    for token in tokenize.generate_tokens(io.StringIO(source).readline):
        if token.type == tokenize.COMMENT:
            row, column = token.start
            comments.append(Comment(row, column + 1, token.string))
            text = lines[row - 1]
            lines[row - 1] = text[:column].rstrip() + text[column + len(token.string) :]
    comments.sort(key=lambda comment: (comment.line, comment.column))
    code = "".join("\n" if number in docstring_lines else text for number, text in enumerate(lines, start=1))
    return Lexed(comments, code)


_SHELL_WORD_BREAK = set(" \t;|&()`")
_HEREDOC = re.compile(r"<<(-?)\s*(['\"]?)([A-Za-z_][A-Za-z0-9_]*)\2")


def _lex_hash_lines(source: str, first_line: int, comment_starts) -> list[Comment]:
    comments: list[Comment] = []
    lines = source.split("\n")
    number = 0
    nesting: list[str] = []
    heredoc: tuple[str, bool] | None = None
    while number < len(lines):
        text = lines[number]
        if heredoc is not None:
            delimiter, strip_tabs = heredoc
            if (text.lstrip("\t") if strip_tabs else text) == delimiter:
                heredoc = None
            number += 1
            continue
        column = 0
        while column < len(text):
            char = text[column]
            top = nesting[-1] if nesting else ""
            if top == "'":
                if char == "'":
                    nesting.pop()
                column += 1
                continue
            if char == "\\":
                column += 2
                continue
            if text.startswith("$(", column):
                nesting.append("$(")
                column += 2
                continue
            if char == "`":
                if top == "`":
                    nesting.pop()
                else:
                    nesting.append("`")
                column += 1
                continue
            if top == '"':
                if char == '"':
                    nesting.pop()
                column += 1
                continue
            if char in "'\"":
                nesting.append(char)
                column += 1
                continue
            if char == "(" and top in ("$(", "("):
                nesting.append("(")
                column += 1
                continue
            if char == ")" and top in ("$(", "("):
                nesting.pop()
                column += 1
                continue
            if char == "#" and comment_starts(text, column):
                comments.append(Comment(first_line + number, column + 1, text[column:]))
                break
            match = _HEREDOC.match(text, column) if char == "<" and not nesting else None
            in_arithmetic = text.count("((", 0, column) > text.count("))", 0, column)
            if match and not text.startswith("<<<", column) and not in_arithmetic:
                heredoc = (match.group(3), match.group(1) == "-")
                column = match.end()
                continue
            column += 1
        number += 1
    return comments


def _shell_comment_starts(text: str, column: int) -> bool:
    return column == 0 or text[column - 1] in _SHELL_WORD_BREAK


def lex_shell(source: str, first_line: int = 1) -> Lexed:
    return Lexed(_lex_hash_lines(source, first_line, _shell_comment_starts), "")


_CMAKE_BRACKET = re.compile(r"\[(=*)\[")


def lex_cmake(source: str) -> Lexed:
    comments: list[Comment] = []
    index = 0
    line = 1
    line_start = 0
    while index < len(source):
        char = source[index]
        if char == "\n":
            line += 1
            line_start = index + 1
            index += 1
            continue
        bracket = _CMAKE_BRACKET.match(source, index + 1 if char == "#" else index)
        if char == '"':
            end = index + 1
            while end < len(source) and source[end] != '"':
                end += 2 if source[end] == "\\" else 1
            end += 1
        elif bracket and (char == "#" or bracket.start() == index):
            closing = "]" + bracket.group(1) + "]"
            end = source.find(closing, bracket.end())
            end = len(source) if end < 0 else end + len(closing)
            if char == "#":
                comments.append(Comment(line, index - line_start + 1, source[index:end]))
        elif char == "#":
            end = source.find("\n", index)
            end = len(source) if end < 0 else end
            comments.append(Comment(line, index - line_start + 1, source[index:end]))
        else:
            index += 1
            continue
        newlines = source.count("\n", index, end)
        if newlines:
            line += newlines
            line_start = source.rfind("\n", index, end) + 1
        index = end
    return Lexed(comments, "")


_YAML_BLOCK = re.compile(r"^(\s*(?:-\s+)?)([A-Za-z0-9_-]+):\s*[|>][-+0-9]*\s*(#.*)?$")


def _yaml_comment_starts(text: str, column: int) -> bool:
    return column == 0 or text[column - 1] in " \t"


def lex_yaml(source: str) -> Lexed:
    comments: list[Comment] = []
    lines = source.split("\n")
    number = 0
    while number < len(lines):
        text = lines[number]
        comments.extend(_lex_hash_lines(text, number + 1, _yaml_comment_starts))
        block = _YAML_BLOCK.match(text)
        number += 1
        if not block:
            continue
        indent = len(block.group(1))
        start = number
        while number < len(lines) and (
            not lines[number].strip() or len(lines[number]) - len(lines[number].lstrip(" ")) > indent
        ):
            number += 1
        body = "\n".join(lines[start:number])
        if block.group(2) == "run":
            comments.extend(lex_shell(body, start + 1).comments)
        elif block.group(2) == "script":
            comments.extend(
                Comment(comment.line + start, comment.column, comment.text) for comment in lex_javascript(body).comments
            )
    return Lexed(comments, "")
