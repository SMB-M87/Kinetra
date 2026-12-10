#!/usr/bin/env python3
"""Write the agent map: one line per document, module, header, tool and skill of a repository.

Usage: python3 tools/agent_map.py [--root DIR] [--output PATH] [--check]

The map (``docs/agent-map.md`` by default) lets an agent find the one file or section a task
needs without opening others (SMB-M87/Kinetra#292). Nothing in it is written by hand: each
line comes from what the repository already holds, so the map is written once, at its source.

- A Markdown page or README: its first sentence below the ``# `` title.
- A header: its main names (the declarations with a ``///`` summary at column 0) and the first
  sentence of the summary of the declaration named like the file, else of the first one.
- A Python tool: the first line of its docstring; a shell tool: its first comment line.
- A skill: the first sentence of the ``description`` in its ``SKILL.md``.

Files come from ``git ls-files`` (tracked and untracked, not ignored), so submodule contents
and build directories never show. Kinetra-Lab runs the same script for its own map, as
``python3 external/Kinetra/tools/agent_map.py``; ``external/`` is skipped by default.
``--check`` writes nothing and fails when the map differs from what the script would write.
Exit status: 0 when written or up to date, 1 when ``--check`` finds the map stale.
"""

from __future__ import annotations

import argparse
import os
import re
import subprocess
import sys
from pathlib import Path

DEFAULT_OUTPUT = "docs/agent-map.md"
# Third-party code and other repositories: not ours to map.
EXCLUDED_DIRS = ("external/", "third_party/", "include/glad/", "include/KHR/", ".github/", "docs/wiki/")
HEADER_SUFFIXES = (".h", ".hpp")
TOOL_SUFFIXES = (".py", ".sh")
SUMMARY_LIMIT = 120
NAME_LIMIT = 6

SENTENCE_END = re.compile(r"(?<=[.!?])\s+(?=[A-Z`*(\[])")
MARKDOWN_LINK = re.compile(r"\[([^\]]+)\]\([^)]*\)")
TYPE_DECLARATION = re.compile(r"\b(?:struct|class|union|enum(?:\s+class)?|concept)\s+(\w+)")
ALIAS = re.compile(r"^using\s+(\w+)\s*=")
FUNCTION = re.compile(r"(~?\w+)\s*\(")
VARIABLE = re.compile(r"(\w+)\s*(?:=|\{|;|\[)")
NOT_NAMES = {"if", "for", "while", "return", "sizeof", "decltype", "static_assert", "alignas"}


def repository_files(root: Path) -> list[str]:
    """Tracked plus untracked, non-ignored files below root, as sorted POSIX paths."""
    output = subprocess.run(
        ["git", "-C", str(root), "ls-files", "--cached", "--others", "--exclude-standard"],
        check=True,
        capture_output=True,
        text=True,
    ).stdout
    return sorted({line for line in output.splitlines() if line and (root / line).is_file()})


def excluded(path: str) -> bool:
    return path.startswith(EXCLUDED_DIRS)


def shorten(text: str) -> str:
    """One line of plain text: links unwrapped, the first sentence, at most SUMMARY_LIMIT."""
    text = MARKDOWN_LINK.sub(r"\1", " ".join(text.split()))
    text = SENTENCE_END.split(text, maxsplit=1)[0]
    if len(text) > SUMMARY_LIMIT:
        text = text[: SUMMARY_LIMIT - 1].rsplit(" ", 1)[0] + "…"
    return text.replace("|", "\\|")


def markdown_summary(text: str) -> str:
    """The first sentence of the first paragraph below the ``# `` title, or an empty string."""
    lines = text.splitlines()
    if lines and lines[0].strip() == "---":  # front matter
        end = next((i for i, line in enumerate(lines[1:], 1) if line.strip() == "---"), 0)
        lines = lines[end + 1 :]
    paragraph: list[str] = []
    seen_title = False
    for line in lines:
        stripped = line.strip()
        if not seen_title:
            seen_title = stripped.startswith("# ")
            continue
        if not stripped:
            if paragraph:
                break
            continue
        if stripped.startswith(("#", "|", "```", "<", "- ", "[", "!")):
            if paragraph:
                break
            continue
        paragraph.append(stripped)
    return shorten(" ".join(paragraph))


def declared_name(line: str) -> str | None:
    """The name a column-0 C++ declaration line declares, or None for an operator or none."""
    line = re.sub(r"\[\[[^\]]*\]\]", "", line).strip()
    if match := ALIAS.match(line):
        return match.group(1)
    if match := TYPE_DECLARATION.search(line):
        return match.group(1)
    if "operator" in line.split("(", 1)[0]:
        return None
    if match := FUNCTION.search(line):
        name = match.group(1)
        return None if name in NOT_NAMES else name
    if match := VARIABLE.search(line):
        return match.group(1)
    return None


def header_declarations(text: str) -> list[tuple[str, str]]:
    """(name, summary) of each declaration at column 0 that has a ``///`` summary, in order.

    A summary above a ``namespace`` line describes the whole file: its name is empty.
    """
    found: list[tuple[str, str]] = []
    comment: list[str] = []
    for line in text.splitlines():
        if line.startswith("///"):
            comment.append(line[3:].strip())
            continue
        if not comment:
            continue
        if not line.strip() or line.startswith(("template", "//")):
            continue  # a template head or a plain comment between the summary and its line
        summary = " ".join(part for part in comment if part)
        if line.startswith("namespace"):
            found.append(("", summary))
        elif not line[0].isspace() and (name := declared_name(line)):
            found.append((name, summary))
        comment = []
    return found


def header_line(path: str, text: str) -> str | None:
    """The map line of a header, or None when it has no documented declaration."""
    declarations = header_declarations(text)
    if not declarations:
        return None
    names: list[str] = []
    for name, _ in declarations:
        if name and name not in names:
            names.append(name)
    stem = Path(path).stem.replace("_", "").lower()
    # The file's own summary, else the one of the declaration named like the file, else the
    # longest: the main type of a header usually carries the most explanation.
    main = next((summary for name, summary in declarations if not name), None)
    main = main or next((summary for name, summary in declarations if name.lower() == stem), None)
    main = main or max((summary for _, summary in declarations), key=len)
    if not names:
        return f"- `{path}` — {shorten(main)}"
    shown = ", ".join(names[:NAME_LIMIT]) + (f", +{len(names) - NAME_LIMIT}" if len(names) > NAME_LIMIT else "")
    return f"- `{path}` — {shorten(main)} Names: {shown}."


def python_summary(text: str) -> str:
    """The first sentence of the module docstring's first paragraph."""
    match = re.match(r'(?:#![^\n]*\n)?\s*(?:"""|\'\'\')(.*?)(?:\n\s*\n|"""|\'\'\')', text, re.DOTALL)
    return shorten(match.group(1)) if match else ""


def shell_summary(text: str) -> str:
    """The first sentence of the first comment block below the shebang."""
    paragraph: list[str] = []
    for line in text.splitlines()[1:]:
        stripped = line.strip()
        if stripped.startswith("#") and stripped.strip("# "):
            paragraph.append(stripped.lstrip("# "))
        elif paragraph or stripped:
            break
    return shorten(" ".join(paragraph))


def skill_summary(text: str) -> str:
    match = re.search(r"^description:\s*(.+)$", text, re.MULTILINE)
    return shorten(match.group(1).strip("\"'")) if match else ""


def entry(path: str, summary: str) -> str:
    return f"- `{path}` — {summary}" if summary else f"- `{path}`"


def sections(root: Path, output: str) -> dict[str, list[str]]:
    """The map's lines by section title, each section sorted by path."""
    found: dict[str, list[str]] = {"Documents": [], "Modules": [], "Headers": [], "Tools": [], "Skills": []}
    for path in repository_files(root):
        if excluded(path) or path == output:
            continue
        name = Path(path).name
        parts = Path(path).parts
        if name == "SKILL.md" and ".agents" in parts:
            found["Skills"].append(entry(str(Path(path).parent.as_posix()) + "/", skill_summary(read(root, path))))
        elif path.endswith(".md") and ".agents" in parts and "skills" in parts and parts[-2] != "skills":
            continue  # a skill's own pages: its SKILL.md and README stand for them
        elif name == "README.md" and len(parts) > 1 and not path.startswith(("docs/", ".agents/")):
            found["Modules"].append(entry(Path(path).parent.as_posix() + "/", markdown_summary(read(root, path))))
        elif path.endswith(".md") and (len(parts) == 1 or path.startswith(("docs/", ".agents/"))):
            if name not in ("CHANGELOG.md", "LICENSE.md"):
                found["Documents"].append(entry(path, markdown_summary(read(root, path))))
        elif path.endswith(HEADER_SUFFIXES):
            if line := header_line(path, read(root, path)):
                found["Headers"].append(line)
        elif path.endswith(TOOL_SUFFIXES) and path.startswith("tools/") and "tests" not in parts:
            text = read(root, path)
            found["Tools"].append(entry(path, python_summary(text) if path.endswith(".py") else shell_summary(text)))
    return {title: lines for title, lines in found.items() if lines}


def read(root: Path, path: str) -> str:
    return (root / path).read_text(encoding="utf-8", errors="replace")


def slug(title: str) -> str:
    return re.sub(r"[^a-z0-9 -]", "", title.lower()).replace(" ", "-")


def render(root: Path, output: str) -> str:
    """The whole map as Markdown."""
    found = sections(root, output)
    out_dir = (root / output).parent
    navigation = [
        f"[{label}]({Path(os.path.relpath(root / target, out_dir)).as_posix()})"
        for label, target in (("Documentation index", "docs/README.md"), ("Agent guide", ".agents/README.md"))
        if (root / target).is_file() and target != output
    ]
    lines = [
        "# Agent map",
        "",
        "One line per document, module, header, tool and skill: where to look before opening anything. "
        "Generated by `tools/agent_map.py` from the README first lines, the headers' `///` summaries, "
        "the tools' docstrings and the skills' descriptions; do not edit it by hand, rerun the script "
        "(CI fails on a stale map). Read a section by its heading, not a whole file.",
        "",
        "## Table of contents",
        "",
        *[f"- [{title}](#{slug(title)})" for title in found],
        "",
    ]
    if navigation:
        lines += [" · ".join(navigation), ""]
    for title, entries in found.items():
        lines += [f"## {title}", "", *entries, ""]
    return "\n".join(lines)


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--root", type=Path, default=Path.cwd(), help="repository root (default: current directory)")
    parser.add_argument("--output", default=DEFAULT_OUTPUT, help=f"map path below the root (default: {DEFAULT_OUTPUT})")
    parser.add_argument("--check", action="store_true", help="fail when the map is stale instead of writing it")
    args = parser.parse_args(argv)
    root = args.root.resolve()
    text = render(root, args.output)
    target = root / args.output
    if args.check:
        current = target.read_text(encoding="utf-8") if target.is_file() else ""
        if current != text:
            print(f"{args.output} is stale: run python3 tools/agent_map.py and commit the result.", file=sys.stderr)
            return 1
        print(f"{args.output} is up to date.")
        return 0
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_text(text, encoding="utf-8")
    print(f"Wrote {args.output} ({len(text)} characters, about {len(text) // 4} tokens).")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
