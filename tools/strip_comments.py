#!/usr/bin/env python3
"""Remove every comment from own source, the mechanical step of SMB-M87/Kinetra#438.

Usage: python3 tools/strip_comments.py [--raw DIR] [--names FILE] [--root DIR] [PATH ...]
       python3 tools/strip_comments.py --verify REF [--root DIR]

Removes each comment that tools/check_comments.py reports: a line that held only a comment goes,
a trailing comment goes with the spaces before it, and a Python docstring goes with its lines
(a body left empty gets `pass`). Run clang-format on the C++ files afterwards.

Refuses a file that reads its own source (a shell script on $0 or $BASH_SOURCE, Python on
__file__): its comments may be its usage text. Such a file is left alone and the run exits 1.

--raw DIR writes the removed comments as DIR/<source path>.md, each with its line and the code
line that follows, for the wiki branch's raw/comments/. --names FILE lists the removed comments
that name a unit, an ownership rule or a precondition, per file.

--verify REF compares, per file, the code of REF with the code of the working tree, both with
their comments left out: C++ and JavaScript by their token stream, Python by its syntax tree
without docstrings, shell, CMake and YAML by their non-empty lines. Exits 1 on a difference.
"""

from __future__ import annotations

import argparse
import ast
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import check_comments  # noqa: E402
import comment_lexer  # noqa: E402

NAMES = re.compile(
    r"\b(?:must|owns?|owned|owner|non-null|not null|nullptr|in (?:metres|meters|seconds|radians|degrees|pixels)"
    r"|metres|meters|seconds|radians|degrees|milliseconds|precondition|requires|caller)\b",
    re.IGNORECASE,
)

DIRECTIVE_PREFIX = {
    "cpp": re.compile(r"//\s*(?:NOLINT(?:NEXTLINE|BEGIN|END)?(?:\([\w,.*-]+\))?|IWYU pragma: \w+(?: \S+)?)"),
    "python": re.compile(r"#\s*(?:noqa(?::\s*[A-Z]+\d+(?:,\s*[A-Z]+\d+)*)?|type: ignore(?:\[[\w, -]+\])?)"),
    "shell": re.compile(r"#\s*shellcheck (?:disable|source|shell)=\S+"),
}

SHELL_READER = re.compile(r"(?<![^\s{;|&()])(?:sed|grep|awk|head|tail|cat|cut|less|more)(?=\s)|(?<!<)<(?!<)")

SHELL_OWN_FILE = re.compile(r'(?<![\w$])"?\$(?:0|\{0\}|BASH_SOURCE|\{BASH_SOURCE(?:\[0\])?\})"?(?=[\s<>]|$)')

SHELL_COMMAND_BREAK = re.compile(r"[;|&()\n]")

PATH_METHODS = {"resolve", "absolute", "expanduser"}

READS = {"open", "read_text", "read_bytes", "readlines", "getsource", "getsourcelines", "getline", "getlines"}

LEAVES_FILE = {"parent", "parents", "with_name", "with_suffix", "with_stem", "joinpath", "dirname"}

FENCE = {"cpp": "cpp", "python": "python", "shell": "bash", "cmake": "cmake", "javascript": "js", "yaml": "yaml"}


class SelfReading(ValueError):
    pass


def names_own_file(node: ast.AST) -> bool:
    while True:
        if isinstance(node, ast.Name):
            return node.id == "__file__"
        if isinstance(node, ast.Attribute):
            if node.attr in LEAVES_FILE:
                return False
            node = node.value
        elif isinstance(node, ast.Call):
            name = node.func.attr if isinstance(node.func, ast.Attribute) else getattr(node.func, "id", "")
            if name in LEAVES_FILE:
                return False
            if isinstance(node.func, ast.Attribute) and name in PATH_METHODS:
                node = node.func.value
            elif node.args:
                node = node.args[0]
            else:
                return False
        else:
            return False


def shell_quotes_blanked(code: str) -> str:
    out = list(code)
    nesting: list[str] = []
    index = 0
    while index < len(code):
        char = code[index]
        top = nesting[-1] if nesting else ""
        if top == "'":
            if char == "'":
                nesting.pop()
            elif char != "\n":
                out[index] = " "
            index += 1
            continue
        if char == "\\":
            index += 2
            continue
        if code.startswith("$(", index):
            nesting.append("$(")
            index += 2
            continue
        if top == '"':
            if char == '"':
                nesting.pop()
            elif char in ";|&()<>":
                out[index] = " "
        elif char == "'":
            nesting.append("'")
        elif char == '"':
            nesting.append('"')
        elif char == ")" and top == "$(":
            nesting.pop()
        index += 1
    return "".join(out)


def self_reading_line(kind: str, source: str) -> int | None:
    if kind == "shell":
        code = source
        starts = line_starts(source)
        for comment in check_comments.LEXERS["shell"](source).comments:
            start, end = span_of(code, starts, comment)
            code = code[:start] + "".join(c if c == "\n" else " " for c in comment.text) + code[end:]
        code = shell_quotes_blanked(code)
        code = code.replace("\\\n", "  ")
        start = 0
        for brk in [*SHELL_COMMAND_BREAK.finditer(code), None]:
            end = brk.start() if brk else len(code)
            reader = SHELL_READER.search(code, start, end)
            if reader and SHELL_OWN_FILE.search(code, reader.end(), end):
                return source.count("\n", 0, reader.start()) + 1
            start = end + 1
        return None
    if kind == "python":
        for node in ast.walk(ast.parse(source)):
            if not isinstance(node, ast.Call):
                continue
            func = node.func
            name = func.attr if isinstance(func, ast.Attribute) else getattr(func, "id", "")
            if name not in READS:
                continue
            if node.args and names_own_file(node.args[0]):
                return node.lineno
            if isinstance(func, ast.Attribute) and isinstance(func.value, ast.Call) and names_own_file(func.value):
                return node.lineno
    return None


def line_starts(source: str) -> list[int]:
    return [0] + [index + 1 for index, char in enumerate(source) if char == "\n"]


def span_of(source: str, starts: list[int], comment: comment_lexer.Comment) -> tuple[int, int]:
    start = starts[comment.line - 1] + comment.column - 1
    if source.startswith(comment.text, start):
        return start, start + len(comment.text)
    found = source.find(comment.text, starts[comment.line - 1])
    if found < 0:
        raise ValueError(f"comment at line {comment.line} not found")
    return found, found + len(comment.text)


def docstring_spans(source: str, starts: list[int]) -> tuple[list[tuple[int, int]], set[int]]:
    tree = ast.parse(source)
    shown_as_help = any(isinstance(node, ast.Name) and node.id == "__doc__" for node in ast.walk(tree))
    spans: list[tuple[int, int]] = []
    lonely: set[int] = set()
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
        end_line = value.end_lineno or value.lineno
        first = starts[value.lineno - 1]
        last = starts[end_line] - 1 if end_line < len(starts) else len(source)
        text = source[first:last]
        segment = ast.get_source_segment(source, value) or ""
        before, _, after = text.partition(segment)
        if before.strip() or after.strip() and not after.strip().startswith("#"):
            raise ValueError(f"docstring at line {value.lineno} shares its line with code")
        spans.append((first, last))
        if len(body) == 1:
            lonely.add(first)
    return spans, lonely


def remove(source: str, start: int, end: int) -> str:
    line_start = source.rfind("\n", 0, start) + 1
    line_end = source.find("\n", end)
    line_end = len(source) if line_end < 0 else line_end
    before, after = source[line_start:start], source[end:line_end]
    if not before.strip() and not after.strip():
        cut_end = min(line_end + 1, len(source))
        previous = source[source.rfind("\n", 0, line_start - 1) + 1 : line_start].strip()
        previous_blank = line_start == 0 or not previous or previous.endswith(("{", ":"))
        following_end = source.find("\n", cut_end)
        following = source[cut_end : len(source) if following_end < 0 else following_end]
        if previous_blank and not following.strip() and cut_end < len(source):
            cut_end = len(source) if following_end < 0 else following_end + 1
        elif not previous and line_start > 0 and following.strip().startswith(("}", ")")):
            line_start = source.rfind("\n", 0, line_start - 1) + 1
        return source[:line_start] + source[cut_end:]
    if not after.strip():
        return source[: line_start + len(before.rstrip())] + source[end:]
    if not before.strip():
        return source[:start] + source[end:].lstrip(" \t")
    return source[: line_start + len(before.rstrip())] + " " + source[end:].lstrip(" \t")


def strip(path: str, source: str) -> tuple[str, list[comment_lexer.Comment]]:
    comments = check_comments.comments_in(path, source)
    if not comments:
        return source, []
    starts = line_starts(source)
    kind = check_comments.language(path, source.split("\n", 1)[0])
    line = self_reading_line(kind or "", source)
    if line is not None:
        raise SelfReading(
            f"{path}:{line}: reads its own source, so its comments may be its usage text or data; "
            "move that text into the code (a heredoc or a string), then strip it"
        )
    spans: list[tuple[int, int]] = []
    lonely: set[int] = set()
    if kind == "python":
        spans, lonely = docstring_spans(source, starts)
    docstrings = list(spans)
    for comment in comments:
        if kind == "python" and not comment.text.startswith("#"):
            continue
        start, end = span_of(source, starts, comment)
        prefix = DIRECTIVE_PREFIX.get("shell" if kind == "yaml" else kind)
        directive = prefix.match(comment.text) if prefix else None
        if directive:
            start += directive.end()
        if not any(first <= start < last for first, last in docstrings):
            spans.append((start, end))
    for start, end in sorted(spans, reverse=True):
        if start in lonely:
            indent = source[start : end].split("\n", 1)[0]
            indent = indent[: len(indent) - len(indent.lstrip())]
            source = source[:start] + indent + "pass" + source[end:]
        else:
            source = remove(source, start, end)
    if kind == "python":
        ast.parse(source)
    return source.lstrip("\n"), comments


def next_code(source: str, comments: list[comment_lexer.Comment], comment: comment_lexer.Comment) -> str:
    lines = source.split("\n")
    covered = set()
    for other in comments:
        text = lines[other.line - 1]
        if other.column - 1 == len(text) - len(text.lstrip()):
            covered.update(range(other.line, other.line + other.text.count("\n") + 1))
    last = comment.line + comment.text.count("\n")
    rest = lines[last - 1][comment.column - 1 + len(comment.text.split("\n")[-1]) :] if "\n" not in comment.text else ""
    if rest.strip():
        return rest.strip()
    cut = {}
    for other in comments:
        cut[other.line] = min(cut.get(other.line, other.column), other.column)
    for number in range(last + 1, len(lines) + 1):
        if lines[number - 1].strip() and number not in covered:
            return lines[number - 1][: cut.get(number, 0) - 1 if number in cut else None].strip()
    return ""


def raw_page(path: str, kind: str, source: str, comments: list[comment_lexer.Comment], ref: str) -> str:
    out = [
        f"# Comments of {path}",
        "",
        f"Raw material, not published: the comments removed from `{path}` at `{ref}` (SMB-M87/Kinetra#438).",
        "A page issue explains what still matters on a wiki page and then deletes this file.",
        "",
    ]
    for comment in comments:
        code = next_code(source, comments, comment)
        out += [f"## Line {comment.line}", "", f"````{FENCE[kind]}", comment.text.rstrip(), "````", ""]
        if code:
            out += [f"Before: `{code.replace('`', chr(39))}`", ""]
    return "\n".join(out)


def git(root: Path, *args: str) -> str:
    return subprocess.run(["git", *args], cwd=root, check=True, capture_output=True, text=True).stdout


def normalized(path: str, source: str) -> object:
    kind = check_comments.language(path, source.split("\n", 1)[0])
    if kind in ("cpp", "javascript"):
        return check_comments.LEXERS[kind](source).code.split()
    if kind == "python":
        tree = ast.parse(source)
        for node in ast.walk(tree):
            if not isinstance(node, (ast.Module, ast.ClassDef, ast.FunctionDef, ast.AsyncFunctionDef)):
                continue
            body = node.body
            if not body or not isinstance(body[0], ast.Expr):
                continue
            value = body[0].value
            if isinstance(value, ast.Constant) and isinstance(value.value, str):
                del body[0]
            if not body:
                body.append(ast.Pass())
        return ast.dump(tree)
    starts = line_starts(source)
    for comment in sorted(check_comments.LEXERS[kind](source).comments, key=lambda c: (c.line, c.column), reverse=True):
        start, end = span_of(source, starts, comment)
        source = source[:start] + "\n" * comment.text.count("\n") + source[end:]
    return [" ".join(line.split()) for line in source.split("\n") if line.strip()]


def verify(root: Path, ref: str) -> int:
    differ = 0
    for path in git(root, "ls-files").splitlines():
        file = root / path
        if not file.is_file() or file.is_symlink():
            continue
        source = file.read_text(encoding="utf-8", errors="replace")
        if check_comments.language(path, source.split("\n", 1)[0]) is None:
            continue
        try:
            before = git(root, "show", f"{ref}:{path}")
        except subprocess.CalledProcessError:
            continue
        if normalized(path, before) != normalized(path, source):
            differ += 1
            print(f"{path}: code differs from {ref}")
    print(f"{differ} file(s) differ in code from {ref}.")
    return 1 if differ else 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("paths", nargs="*")
    parser.add_argument("--raw", type=Path)
    parser.add_argument("--names", type=Path)
    parser.add_argument("--verify")
    parser.add_argument("--root", type=Path, default=Path.cwd())
    args = parser.parse_args(argv)
    root = args.root.resolve()
    if args.verify:
        return verify(root, args.verify)
    ref = git(root, "rev-parse", "--short", "HEAD").strip()
    paths = args.paths or git(root, "ls-files").splitlines()
    names: list[str] = []
    total = files = refused = 0
    for path in paths:
        file = root / path
        if not file.is_file() or file.is_symlink():
            continue
        try:
            source = file.read_text(encoding="utf-8")
        except UnicodeDecodeError:
            continue
        try:
            stripped, comments = strip(path, source)
        except SelfReading as error:
            print(f"refused: {error}", file=sys.stderr)
            refused += 1
            continue
        if not comments:
            continue
        files += 1
        total += len(comments)
        file.write_text(stripped, encoding="utf-8")
        kind = check_comments.language(path, source.split("\n", 1)[0]) or "cpp"
        if args.raw:
            page = args.raw / f"{path}.md"
            page.parent.mkdir(parents=True, exist_ok=True)
            page.write_text(raw_page(path, kind, source, comments, ref), encoding="utf-8")
        hits = [c for c in comments if NAMES.search(c.text)]
        if hits:
            names.append(f"\n### `{path}`\n")
            names += [f"- {c.line}: {' '.join(c.text.split())[:200]}" for c in hits]
    if args.names:
        args.names.write_text("\n".join(names) + "\n", encoding="utf-8")
    print(f"Removed {total} comment(s) from {files} file(s).")
    if refused:
        print(f"Refused {refused} file(s) that read their own source.", file=sys.stderr)
    return 1 if refused else 0


if __name__ == "__main__":
    sys.exit(main())
