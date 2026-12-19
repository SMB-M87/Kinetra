#!/usr/bin/env python3
"""Fail on any comment in own source (SMB-M87/Kinetra#438).

Usage: python3 tools/check_comments.py [--base REF] [--root DIR] [PATH ...]

Own source is every tracked C++, CMake, Python, shell, JavaScript and workflow YAML file,
except third-party and generated files. A comment is allowed only as a bare tool directive
(NOLINT, clang-format off/on, IWYU pragma, a shebang, noqa, type: ignore, a coding line,
shellcheck) or a license line; in a workflow, the version after an action pinned by commit
SHA (SMB-M87/Kinetra#231); a Python docstring only as the module docstring that the program
shows as its help (__doc__). Config files keep their comments.

Prints path:line: comment for each, and exits 1 when there is one (2 on a Git error).
With --base, only comments on lines the change adds since the merge base of REF count.
"""

from __future__ import annotations

import argparse
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import comment_lexer  # noqa: E402

THIRD_PARTY = ("third_party/", "include/KHR/", "include/glad/", "src/glad.c", "tools/tests/fixtures/")

CPP_SUFFIXES = (".h", ".hpp", ".cpp", ".cc", ".c")

DIRECTIVES = {
    "cpp": re.compile(
        r"^(?://|/\*)\s*(?:NOLINT(?:NEXTLINE|BEGIN|END)?(?:\([\w,.*-]+\))?|clang-format (?:off|on)"
        r"|IWYU pragma: \w+(?: \S+)?)\s*(?:\*/)?$"
    ),
    "python": re.compile(r"^#\s*(?:noqa(?::\s*[A-Z]+\d+(?:,\s*[A-Z]+\d+)*)?|type: ignore(?:\[[\w, -]+\])?|-\*- coding: [\w-]+ -\*-)$"),
    "shell": re.compile(r"^#\s*shellcheck (?:disable|source|shell)=\S+$"),
}
SHEBANG = re.compile(r"^#!\S")
PINNED_ACTION = re.compile(r"^\s*(?:-\s+)?uses:\s+[\w.-]+/[\w./-]+@[0-9a-f]{40}\s+$")
PINNED_VERSION = re.compile(r"^#\s*v\d+(?:\.\d+){0,2}$")
LICENSE = re.compile(r"^(?://|#|/\*)\s*SPDX-License-Identifier: [\w.+-]+(?: (?:AND|OR|WITH) [\w.+-]+)*\s*(?:\*/)?$")


def language(path: str, first_line: str) -> str | None:
    if path.startswith(THIRD_PARTY) or path.endswith(".inc"):
        return None
    name = path.rsplit("/", 1)[-1]
    if path.endswith(CPP_SUFFIXES):
        return "cpp"
    if path.endswith(".py"):
        return "python"
    if path.endswith(".sh") or re.match(r"^#!.*\b(?:ba|z)?sh\b", first_line):
        return "shell"
    if name == "CMakeLists.txt" or path.endswith(".cmake"):
        return "cmake"
    if path.endswith((".js", ".mjs")):
        return "javascript"
    if path.startswith((".github/workflows/", ".github/actions/")) and path.endswith((".yml", ".yaml")):
        return "yaml"
    return None


LEXERS = {
    "cpp": comment_lexer.lex_cpp,
    "python": comment_lexer.lex_python,
    "shell": comment_lexer.lex_shell,
    "cmake": comment_lexer.lex_cmake,
    "javascript": comment_lexer.lex_javascript,
    "yaml": comment_lexer.lex_yaml,
}


def allowed(kind: str, comment: comment_lexer.Comment) -> bool:
    text = comment.text.strip()
    if comment.line == 1 and comment.column == 1 and SHEBANG.match(text):
        return True
    if LICENSE.match(text):
        return True
    directive = DIRECTIVES.get("shell" if kind == "yaml" else kind)
    return bool(directive and directive.match(text))


def pinned_version(lines: list[str], comment: comment_lexer.Comment) -> bool:
    before = lines[comment.line - 1][: comment.column - 1]
    return bool(PINNED_ACTION.match(before) and PINNED_VERSION.match(comment.text.strip()))


def comments_in(path: str, source: str) -> list[comment_lexer.Comment]:
    kind = language(path, source.split("\n", 1)[0])
    if kind is None:
        return []
    lines = source.split("\n")
    return [
        comment
        for comment in LEXERS[kind](source).comments
        if not allowed(kind, comment) and not (kind == "yaml" and pinned_version(lines, comment))
    ]


def git(root: Path, *args: str) -> str:
    return subprocess.run(["git", "-c", "core.quotePath=false", *args], cwd=root, check=True, capture_output=True, text=True).stdout


def added_lines(root: Path, base: str) -> dict[str, set[int]]:
    merge_base = git(root, "merge-base", base, "HEAD").strip()
    added: dict[str, set[int]] = {}
    path = ""
    for line in git(root, "diff", "--unified=0", "--no-renames", merge_base, "--").splitlines():
        if line.startswith("+++ "):
            path = line[6:] if line.startswith("+++ b/") else ""
        elif line.startswith("@@") and path:
            match = re.match(r"@@ -\S+ \+(\d+)(?:,(\d+))? @@", line)
            if match:
                start, count = int(match.group(1)), int(match.group(2) or "1")
                added.setdefault(path, set()).update(range(start, start + count))
    for untracked in git(root, "ls-files", "--others", "--exclude-standard").splitlines():
        added[untracked] = set(range(1, 1_000_000))
    return added


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("paths", nargs="*")
    parser.add_argument("--base")
    parser.add_argument("--root", type=Path, default=Path.cwd())
    args = parser.parse_args(argv)
    root = args.root.resolve()
    try:
        paths = args.paths or git(root, "ls-files", "--cached", "--others", "--exclude-standard").splitlines()
        added = added_lines(root, args.base) if args.base else None
    except subprocess.CalledProcessError as error:
        print(error.stderr.strip(), file=sys.stderr)
        return 2
    if added is not None:
        paths = [path for path in paths if path in added]
    found = 0
    for path in paths:
        file = root / path
        if not file.is_file() or file.is_symlink():
            continue
        source = file.read_text(encoding="utf-8", errors="replace")
        for comment in comments_in(path, source):
            span = set(range(comment.line, comment.line + comment.text.count("\n") + 1))
            if added is not None and not span & added[path]:
                continue
            found += 1
            print(f"{path}:{comment.line}: {comment.text.splitlines()[0][:100]}")
    if found:
        print(f"{found} comment(s) in own source; the code explains itself, the wiki explains the rest.")
    return 1 if found else 0


if __name__ == "__main__":
    sys.exit(main())
