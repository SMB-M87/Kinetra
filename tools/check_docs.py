#!/usr/bin/env python3
"""Check relative Markdown links and heading anchors in a Git repository.

Usage: python3 tools/check_docs.py [repository-root]

Scans tracked and untracked-but-not-ignored ``*.md`` files (submodule contents are
not scanned, but links into a checked-out submodule are resolved). Reports links
whose target file is missing and ``#anchor`` fragments that match no heading,
using GitHub's heading slug rules. External URLs are not fetched. Then runs the check of
``wiki_publish.py``: no two files may get the same wiki page, and every published file
needs a ``# `` title. Last, every ``*.yml`` and ``*.yaml`` file in ``.github/ISSUE_TEMPLATE``
must parse as YAML, or GitHub silently stops offering that form. The parse needs PyYAML:
without it the check is skipped with a note, except under CI (``CI`` set), where it fails.
Last, the size budget: each file that ``.agents/budget.txt`` names (``<path> <limit in bytes>``
per line, ``#`` starts a comment) must exist and stay within its limit, so the reading every
session must do stays small (SMB-M87/Kinetra#433). Without that file the budget is not checked.
Exit status: 0 when every link resolves and the wiki, form and budget checks pass, 1 otherwise.
"""

from __future__ import annotations

import os
import re
import subprocess
import sys
from pathlib import Path
from urllib.parse import unquote

LINK = re.compile(r"!?\[(?:[^\[\]]|\[[^\]]*\])*\]\((<[^>]+>|[^)\s]+)(?:\s+\"[^\"]*\")?\)")
HEADING = re.compile(r"^ {0,3}(#{1,6})\s+(.*?)\s*#*\s*$")
FENCE = re.compile(r"^ {0,3}(`{3,}|~{3,})")
INLINE_CODE = re.compile(r"(`+)(?:(?!\1).)+?\1")
EXTERNAL = ("http://", "https://", "mailto:", "ftp://")
BUDGET = Path(".agents") / "budget.txt"


def markdown_files(root: Path) -> list[Path]:
    """Tracked plus untracked, non-ignored Markdown files below root."""
    output = subprocess.run(
        ["git", "-C", str(root), "ls-files", "--cached", "--others", "--exclude-standard", "--", "*.md"],
        check=True,
        capture_output=True,
        text=True,
    ).stdout
    return sorted({root / line for line in output.splitlines() if line and (root / line).is_file()})


def prose_lines(text: str):
    """Yield (line number, line) outside fenced code blocks, with inline code removed."""
    fence = None
    for number, line in enumerate(text.splitlines(), start=1):
        match = FENCE.match(line)
        if match:
            marker = match.group(1)
            if fence is None:
                fence = marker[0] * len(marker)
            elif marker.startswith(fence):
                fence = None
            continue
        if fence is None:
            yield number, INLINE_CODE.sub("", line)


def slug(heading: str) -> str:
    """GitHub-style anchor for a heading's rendered text."""
    text = re.sub(r"!?\[([^\]]*)\]\([^)]*\)", r"\1", heading)  # links -> their text
    text = text.replace("`", "")
    text = re.sub(r"<[^>]+>", "", text)  # inline HTML
    text = re.sub(r"[*~]{1,3}(\S(?:.*?\S)?)[*~]{1,3}", r"\1", text)  # emphasis markers
    # An underscore inside a word is no emphasis on GitHub: `check_test_input.py` keeps both.
    text = re.sub(r"(?<!\w)_{1,3}(\S(?:.*?\S)?)_{1,3}(?!\w)", r"\1", text)
    text = text.strip().lower()
    text = re.sub(r"[^\w\- ]", "", text)
    return text.replace(" ", "-")


_anchor_cache: dict[Path, set[str]] = {}


def anchors(path: Path) -> set[str]:
    """All heading anchors of a Markdown file, including GitHub's -1, -2 suffixes."""
    if path not in _anchor_cache:
        seen: dict[str, int] = {}
        result: set[str] = set()
        for _, line in prose_lines(path.read_text(encoding="utf-8")):
            match = HEADING.match(line)
            if not match:
                continue
            base = slug(match.group(2))
            count = seen.get(base, 0)
            seen[base] = count + 1
            result.add(base if count == 0 else f"{base}-{count}")
        _anchor_cache[path] = result
    return _anchor_cache[path]


def check(root: Path) -> list[str]:
    problems: list[str] = []
    for source in markdown_files(root):
        text = source.read_text(encoding="utf-8")
        for number, line in prose_lines(text):
            for match in LINK.finditer(line):
                target = match.group(1).strip("<>")
                if target.startswith(EXTERNAL) or target.startswith("data:"):
                    continue
                path_part, _, fragment = target.partition("#")
                resolved = source if not path_part else (source.parent / unquote(path_part)).resolve()
                where = f"{source.relative_to(root)}:{number}"
                if not resolved.exists():
                    problems.append(f"{where}: missing target {target}")
                    continue
                if fragment and resolved.is_file() and resolved.suffix == ".md":
                    if unquote(fragment).lower() not in anchors(resolved):
                        problems.append(f"{where}: missing anchor #{fragment} in {path_part or source.name}")
    return problems


def form_problems(root: Path) -> list[str]:
    """Issue forms under .github/ISSUE_TEMPLATE that do not parse as YAML."""
    forms = sorted(
        path for pattern in ("*.yml", "*.yaml") for path in (root / ".github" / "ISSUE_TEMPLATE").glob(pattern)
    )
    if not forms:
        return []
    try:
        import yaml
    except ImportError:
        if os.environ.get("CI"):
            return ["PyYAML is missing, so the issue forms in .github/ISSUE_TEMPLATE cannot be checked"]
        print("note: PyYAML is missing; the issue forms were not parsed", file=sys.stderr)
        return []
    problems = []
    for form in forms:
        try:
            yaml.safe_load(form.read_text(encoding="utf-8"))
        except UnicodeDecodeError as error:
            problems.append(f"{form.relative_to(root)}: not UTF-8: {error.reason}")
        except yaml.YAMLError as error:
            mark = getattr(error, "problem_mark", None)
            line = f":{mark.line + 1}" if mark else ""
            reason = getattr(error, "problem", None) or str(error).splitlines()[0]
            problems.append(f"{form.relative_to(root)}{line}: not valid YAML: {reason}")
    return problems


def budget_problems(root: Path) -> list[str]:
    """Files of the mandatory reading that are missing or past their limit in .agents/budget.txt."""
    budget = root / BUDGET
    if not budget.is_file():
        return []
    problems = []
    for number, raw in enumerate(budget.read_text(encoding="utf-8").splitlines(), start=1):
        line = re.split(r"(?:^|\s)#", raw, maxsplit=1)[0].strip()
        if not line:
            continue
        where = f"{BUDGET.as_posix()}:{number}"
        parts = line.split()
        if len(parts) != 2 or not parts[1].isdecimal():
            problems.append(f"{where}: expected '<path> <limit in bytes>', got '{line}'")
            continue
        name, limit = parts[0], int(parts[1])
        path = root / name
        if not path.is_file():
            problems.append(f"{where}: missing file {name}")
            continue
        size = path.stat().st_size
        if size > limit:
            problems.append(
                f"{name}: {size} bytes, over its budget of {limit} ({where}); "
                "move what explains to the page that explains it, or raise the limit with its measurement"
            )
    return problems


def main(argv: list[str]) -> int:
    root = Path(argv[1] if len(argv) > 1 else ".").resolve()
    top = subprocess.run(
        ["git", "-C", str(root), "rev-parse", "--show-toplevel"], check=True, capture_output=True, text=True
    ).stdout.strip()
    root = Path(top)
    problems = check(root)
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    sys.dont_write_bytecode = True  # no __pycache__ in the checkout
    import wiki_publish  # a sibling script; imported here so the link check needs no Git history

    problems += wiki_publish.problems(root)
    problems += form_problems(root)
    problems += budget_problems(root)
    for problem in problems:
        print(problem)
    count = len(markdown_files(root))
    if problems:
        print(f"{len(problems)} problem(s) in {count} Markdown files under {root}")
        return 1
    print(f"All links resolve in {count} Markdown files under {root}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
