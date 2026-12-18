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
