#!/usr/bin/env python3
"""Write the agent map: one line per document, module, header, tool and skill of a repository.

Usage: python3 tools/agent_map.py [--root DIR] [--output PATH] [--check]

The map (``docs/agent-map.md`` by default) lets an agent find the one file or section a task
needs without opening others (SMB-M87/Kinetra#292). Nothing in it is written by hand: each
line comes from what the repository already holds, so the map is written once, at its source.
In Kinetra the map is not committed: a Claude Code session writes it at its start (the
SessionStart hook in ``.claude/settings.json``), so it always matches the checkout and two open
pull requests never conflict on it (SMB-M87/Kinetra#300).

- A Markdown page or README: its first sentence below the ``# `` title. A module's own pages
  (``labs/evo/decisions.md``) count as documents too.
- A header: its main names (the declarations with a ``///`` summary at column 0) and the first
  sentence of the file's own summary (a ``///`` above its first ``namespace``), else of the
  declaration named like the file, else of the first type, else of the first declaration.
- A Python tool: the first line of its docstring; a shell tool: its first comment line.
- A skill: the first sentence of the ``description`` in its ``SKILL.md``.
- A wiki page: each ``<Page>.md`` of ``origin/<wiki branch>`` (``DOCS_BRANCH`` in
  ``wiki_publish.py``), also in its folders, shown by its path without ``.md``, by its first
  sentence, read with ``git show``; hidden folders, ``_`` pages and the stubs under ``moved/``
  are left out, and the section when that ref is absent. Read a page with
  ``git show origin/<branch>:<path>.md``.

Files come from ``git ls-files`` (tracked only), so scratch files, submodule contents
and build directories never show. Kinetra-Lab runs the same script for its own map, as
``python3 external/Kinetra/tools/agent_map.py``; ``external/`` is skipped by default.
``--check`` writes nothing and fails when the map differs from what the script would write, for
a repository that still commits its map (Kinetra-Lab, for now).
Exit status: 0 when written or up to date, 1 when ``--check`` finds the map stale.
"""

from __future__ import annotations

import argparse
import ast
import os
import re
import subprocess
import sys
from pathlib import Path

DEFAULT_OUTPUT = "docs/agent-map.md"
REPOSITORY = Path(__file__).resolve().parents[1]
# The map's navigation: a file of the mapped repository, else, in this script's own repository,
# whose explaining pages live in its wiki, that wiki's page.
NAVIGATION = (("Documentation index", "docs/README.md", "Home"), ("Agent guide", ".agents/README.md", "Work-agent-guide"))
WIKI_URL = "https://github.com/SMB-M87/Kinetra/wiki/"
# Third-party code and other repositories: not ours to map.
EXCLUDED_DIRS = ("external/", "third_party/", "include/glad/", "include/KHR/", ".github/", "docs/wiki/")
HEADER_SUFFIXES = (".h", ".hpp")
TOOL_SUFFIXES = (".py", ".sh")
SUMMARY_LIMIT = 120
NAME_LIMIT = 6

SENTENCE_END = re.compile(r"(?<=[.!?])\s+(?=[A-Z`*(\[\"'])")
MARKDOWN_LINK = re.compile(r"\[([^\]]+)\]\([^)]*\)")
TYPE_DECLARATION = re.compile(r"\b(?:struct|class|union|enum(?:\s+class)?|concept)\s+(\w+)")
ALIAS = re.compile(r"^using\s+(\w+)\s*=")
FUNCTION = re.compile(r"(~?\w+)\s*\(")
NOT_NAMES = {"if", "for", "while", "return", "sizeof", "decltype", "static_assert", "alignas"}


def repository_files(root: Path) -> list[str]:
    """Tracked files below root, as sorted POSIX paths.

    Only tracked files, so a scratch file never reaches the map and fails CI's ``--check``; a new
    file shows once it is added (``git add``). ``-z`` keeps non-ASCII paths unquoted.
    """
    output = subprocess.run(
        ["git", "-C", str(root), "ls-files", "-z", "--cached"],
        check=True,
        capture_output=True,
        text=True,
    ).stdout
    return sorted({path for path in output.split("\0") if path and (root / path).is_file()})


def excluded(path: str) -> bool:
    return path.startswith(EXCLUDED_DIRS)


def shorten(text: str) -> str:
    """One line of plain text: links unwrapped, the first sentence, at most SUMMARY_LIMIT."""
    text = MARKDOWN_LINK.sub(r"\1", " ".join(text.split()))
    text = SENTENCE_END.split(text, maxsplit=1)[0]
    if len(text) > SUMMARY_LIMIT:
        text = text[: SUMMARY_LIMIT - 1].rsplit(" ", 1)[0] + "…"
    return text.replace("|", "\\|")


def navigation_line(line: str) -> bool:
    """Whether a line holds nothing but links (a navigation line or a directory-guide line)."""
    rest = MARKDOWN_LINK.sub("", line)
    return rest != line and (not rest.strip(" ·,.") or rest.startswith("Directory guide"))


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
        if stripped.startswith(("#", "|", "```", "<", "- ", "!")) or navigation_line(stripped):
            if paragraph:
                break
            continue
        paragraph.append(stripped)
    return shorten(" ".join(paragraph))


def skip_balanced(text: str, start: int, opening: str, closing: str) -> int:
    """The index just past the bracket that closes the one at ``start``, or len(text)."""
    depth = 0
    for index in range(start, len(text)):
        if text[index] == opening:
            depth += 1
        elif text[index] == closing:
            depth -= 1
            if depth == 0:
                return index + 1
    return len(text)


def strip_heads(text: str) -> str:
    """The declaration without its leading ``template <...>`` heads and ``requires`` clauses."""
    while True:
        text = text.lstrip()
        if match := re.match(r"template\s*<", text):
            text = text[skip_balanced(text, match.end() - 1, "<", ">") :]
        elif match := re.match(r"requires\b\s*", text):
            text = text[match.end() :]
            while True:  # one constraint after another, joined by && or ||
                if text.startswith("("):
                    text = text[skip_balanced(text, 0, "(", ")") :]
                elif constraint := re.match(r"[\w:]+\s*", text):
                    text = text[constraint.end() :]
                    if text.startswith("<"):
                        text = text[skip_balanced(text, 0, "<", ">") :]
                text = text.lstrip()
                if not text.startswith(("&&", "||")):
                    break
                text = text[2:].lstrip()
        else:
            return text


def strip_template_arguments(text: str) -> str:
    """The text without template argument lists, so ``std::array<T, n.size()> x`` reads as ``x``.

    Only a ``<`` right after a name opens a list; innermost lists go first, so nested ones go too.
    """
    while True:
        stripped = re.sub(r"(?<=\w)\s*<[^<>]*>", "", text)
        if stripped == text:
            return text
        text = stripped


def declared_name(declaration: str) -> tuple[str, bool] | None:
    """(name, whether it is a type) of a C++ declaration, or None for an operator or none.

    ``declaration`` runs from its first line up to the first ``{`` or ``;``, template heads
    and ``requires`` clauses included.
    """
    line = strip_heads(re.sub(r"\[\[[^\]]*\]\]", "", " ".join(declaration.split())))
    if match := ALIAS.match(line):
        return match.group(1), True
    if match := TYPE_DECLARATION.match(line) or TYPE_DECLARATION.search(line.split("(", 1)[0]):
        return match.group(1), True
    if "operator" in line.split("(", 1)[0]:
        return None
    line = strip_template_arguments(line)
    paren, equals = line.find("("), line.find("=")
    if equals >= 0 and (paren < 0 or equals < paren):
        if match := re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)?$", line[:equals]):
            return match.group(1), False  # a constant: the name before `=`, not a call after it
    if match := FUNCTION.search(line):
        return (None if match.group(1) in NOT_NAMES else (match.group(1), False))
    if match := re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)?$", line):
        return match.group(1), False  # a variable cut at its `{` initializer or its `;`
    return None


def header_declarations(text: str) -> list[tuple[str, str, bool]]:
    """(name, summary, is a type) of each column-0 declaration with a ``///`` summary, in order.

    A summary above the first ``namespace`` line, before any declaration, describes the whole
    file: its name is empty. A declaration may span lines (a template head, a ``requires``
    clause, a return type on its own line): its lines are joined up to the first ``{`` or ``;``.
    """
    found: list[tuple[str, str, bool]] = []
    lines = text.splitlines()
    comment: list[str] = []
    index = 0
    while index < len(lines):
        line = lines[index]
        index += 1
        if line.startswith("///"):
            comment.append(line[3:].strip())
            continue
        if not comment:
            continue
        if not line.strip() or line.startswith("//"):
            continue  # a blank line or a plain comment between the summary and its line
        summary = " ".join(part for part in comment if part)
        comment = []
        if line.startswith("namespace"):
            if not found:
                found.append(("", summary, False))
            continue
        if line[0].isspace():
            continue
        parts = [line]
        while not re.search(r"[{;]", parts[-1]) and index < len(lines) and len(parts) < 8:
            if lines[index].startswith("///"):
                break
            parts.append(lines[index])
            index += 1
        declaration = re.split(r"[{;]", " ".join(parts), maxsplit=1)[0]
        if named := declared_name(declaration):
            found.append((named[0], summary, named[1]))
    return found


def header_line(path: str, text: str) -> str | None:
    """The map line of a header, or None when it has no documented declaration."""
    declarations = header_declarations(text)
    if not declarations:
        return None
    names: list[str] = []
    for name, _, _ in declarations:
        if name and name not in names:
            names.append(name)
    stem = Path(path).stem.replace("_", "").lower()
    # The file's own summary, else the one of the declaration named like the file, else the
    # first type's, else the first one's: a header usually opens with its main type.
    main = next((summary for name, summary, _ in declarations if not name), None)
    main = main or next((summary for name, summary, _ in declarations if name.lower() == stem), None)
    main = main or next((summary for _, summary, is_type in declarations if is_type), declarations[0][1])
    if not names:
        return f"- `{path}` — {shorten(main)}"
    shown = ", ".join(names[:NAME_LIMIT]) + (f", +{len(names) - NAME_LIMIT}" if len(names) > NAME_LIMIT else "")
    return f"- `{path}` — {shorten(main)} Names: {shown}."


def python_summary(text: str) -> str:
    """The first sentence of the module docstring's first paragraph."""
    try:
        docstring = ast.get_docstring(ast.parse(text)) or ""
    except SyntaxError:
        return ""
    return shorten(docstring.split("\n\n", 1)[0])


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
        elif path.endswith(".md"):  # a top-level, docs/ or .agents/ page, or a module's own page
            if name not in ("CHANGELOG.md", "LICENSE.md"):
                found["Documents"].append(entry(path, markdown_summary(read(root, path))))
        elif path.endswith(HEADER_SUFFIXES):
            if line := header_line(path, read(root, path)):
                found["Headers"].append(line)
        elif path.endswith(TOOL_SUFFIXES) and path.startswith("tools/") and "tests" not in parts:
            text = read(root, path)
            found["Tools"].append(entry(path, python_summary(text) if path.endswith(".py") else shell_summary(text)))
    found["Wiki pages"] = wiki_pages(root)
    return {title: lines for title, lines in found.items() if lines}


def docs_branch() -> str:
    """The wiki branch's name, from wiki_publish.py beside this script."""
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    sys.dont_write_bytecode = True
    from wiki_publish import DOCS_BRANCH

    return DOCS_BRANCH


def wiki_pages(root: Path) -> list[str]:
    """One line per page of ``origin/<wiki branch>``; none when that ref is absent."""
    ref = f"origin/{docs_branch()}"

    def git(*args: str) -> subprocess.CompletedProcess[str]:
        return subprocess.run(["git", "-C", str(root), *args], capture_output=True, text=True, encoding="utf-8", errors="replace")

    if git("rev-parse", "--verify", "--quiet", f"{ref}^{{commit}}").returncode != 0:
        return []
    names = git("ls-tree", "-r", "--name-only", ref).stdout.splitlines()
    pages = sorted(
        name
        for name in names
        if name.endswith(".md")
        and not name.rpartition("/")[2].startswith("_")
        and not any(part.startswith(".") or part == "moved" for part in name.split("/")[:-1])
    )
    return [entry(name[: -len(".md")], markdown_summary(git("show", f"{ref}:{name}").stdout)) for name in pages]


def read(root: Path, path: str) -> str:
    return (root / path).read_text(encoding="utf-8", errors="replace")


def slug(title: str) -> str:
    return re.sub(r"[^a-z0-9 -]", "", title.lower()).replace(" ", "-")


def script_path(root: Path) -> str:
    """This script's path from root: ``tools/agent_map.py``, or in Lab ``external/Kinetra/...``."""
    relative = Path(os.path.relpath(Path(__file__).resolve(), root)).as_posix()
    return "tools/agent_map.py" if relative.startswith("..") else relative


def render(root: Path, output: str) -> str:
    """The whole map as Markdown."""
    found = sections(root, output)
    script = script_path(root)
    out_dir = (root / output).parent
    navigation = []
    for label, target, page in NAVIGATION:
        if (root / target).is_file() and target != output:
            navigation.append(f"[{label}]({Path(os.path.relpath(root / target, out_dir)).as_posix()})")
        elif root.resolve() == REPOSITORY:
            navigation.append(f"[{label}]({WIKI_URL}{page})")
    lines = [
        "# Agent map",
        "",
        "One line per document, module, header, tool and skill: where to look before opening anything. "
        f"Generated by `{script}` from the README first lines, the headers' `///` summaries, "
        "the tools' docstrings and the skills' descriptions; do not edit it by hand, rerun the script. "
        "Read a section by its heading, not a whole file.",
        "",
        "## Table of contents",
        "",
        *[f"- [{title}](#{slug(title)})" for title in found],
        "",
    ]
    if navigation:
        lines += [" · ".join(navigation), ""]
    for title, entries in found.items():
        lines += [f"## {title}", ""]
        if title == "Wiki pages":
            branch = docs_branch()
            lines += [f"The explaining pages, on the `{branch}` branch: read one with `git show origin/{branch}:<path>.md`.", ""]
        lines += [*entries, ""]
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
            print(f"{args.output} is stale: run python3 {script_path(root)} and commit the result.", file=sys.stderr)
            return 1
        print(f"{args.output} is up to date.")
        return 0
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_text(text, encoding="utf-8")
    print(f"Wrote {args.output} ({len(text)} characters, about {len(text) // 4} tokens).")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
