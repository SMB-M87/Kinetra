#!/usr/bin/env python3
"""Check relative Markdown links and heading anchors in a Git repository.

Usage: python3 tools/check_docs.py [--pages <dir>] [repository-root]
       python3 tools/check_docs.py --wiki <dir>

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
Last, the wiki branch (``wiki_publish.DOCS_BRANCH``), taken from ``origin/<branch>`` or, with
``--pages <dir>``, from a checkout of it: a link to ``https://github.com/SMB-M87/Kinetra/wiki/<Page>``
must name a page of the branch, a page published from a file that stays on main, or one of the
wiki's record pages (``RECORD_PAGES``, ``Design-*`` and dated design documents), and its
``#anchor`` a heading of that page (a record page's headings are not checked). When the root is
this script's own repository, the branch's pages must also pass the ``--wiki`` check against the
root's files, so a change on main that removes a file a page links fails here. Without the ref
the wiki checks are skipped with a note, except under CI, where they fail.

With ``--wiki <dir>`` it checks a checkout of the wiki branch instead: ``<Page>.md`` files and
``_Sidebar.md`` in the wiki's layout. Every page needs a ``# `` title (``_Sidebar`` and other
``_`` pages excepted), page names are unique ignoring case, a wiki link ``[x](Page)`` or
``[x](Page#anchor)`` names a page and heading that exist on the branch or among the pages
published from main's staying files (a record page's headings are not checked), and a
``https://github.com/SMB-M87/Kinetra/blob/main/<path>`` link names a file of the checkout this
script runs from.
Exit status: 0 when every link resolves and the wiki, form and budget checks pass, 1 otherwise.
"""

from __future__ import annotations

import io
import os
import re
import subprocess
import sys
import tarfile
import tempfile
from pathlib import Path
from urllib.parse import unquote

LINK = re.compile(r"!?\[(?:[^\[\]]|\[[^\]]*\])*\]\((<[^>]+>|[^)\s]+)(?:\s+\"[^\"]*\")?\)")
HEADING = re.compile(r"^ {0,3}(#{1,6})\s+(.*?)\s*#*\s*$")
FENCE = re.compile(r"^ {0,3}(`{3,}|~{3,})")
INLINE_CODE = re.compile(r"(`+)(?:(?!\1).)+?\1")
EXTERNAL = ("http://", "https://", "mailto:", "ftp://")
BUDGET = Path(".agents") / "budget.txt"
REPOSITORY = Path(__file__).resolve().parents[1]
GITHUB = "https://github.com/SMB-M87/Kinetra/"
BLOB_MAIN = GITHUB + "blob/main/"
WIKI_URL = GITHUB + "wiki"
# Addresses under /wiki/ that are no page: the wiki's history, page list and new-page form.
WIKI_SPECIAL = {"_history", "_pages", "_new", "_compare"}
# The wiki's record pages, which no branch holds: tools write them into the wiki itself (the usage
# report, pages moved from docs/wiki/, the design indexes and the dated design documents).
RECORD_PAGES = {"usage", "review-lessons"}
RECORD_NAME = re.compile(r"(?:design-.+|\d{4}-\d{2}-\d{2}-.+)", re.IGNORECASE)


def record_page(name: str) -> bool:
    return name.lower() in RECORD_PAGES or RECORD_NAME.fullmatch(name) is not None


def main_pages(root: Path) -> dict[str, Path]:
    """The pages published from main's files that stay there (lowercase name -> file); {} outside Git."""
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    sys.dont_write_bytecode = True
    import wiki_publish

    try:
        pages = wiki_publish.pages_of(root)
    except subprocess.CalledProcessError:
        return {}
    return {page.name.lower(): root / page.source for page in pages if not wiki_publish.moves(page.source)}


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


def links(text: str):
    """Yield (line number, link target) of every Markdown link outside code."""
    for number, line in prose_lines(text):
        for match in LINK.finditer(line):
            yield number, match.group(1).strip("<>")


def wiki_page_of(url: str) -> tuple[str, str] | None:
    """The page and fragment a wiki URL names; None for the wiki's root or a special address."""
    if not url.startswith(WIKI_URL + "/"):
        return None
    rest, _, fragment = url[len(WIKI_URL) + 1 :].partition("#")
    page = unquote(rest.split("?", 1)[0].split("/", 1)[0])
    if not page or page in WIKI_SPECIAL:
        return None
    return page, fragment


def docs_branch() -> str:
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    sys.dont_write_bytecode = True
    from wiki_publish import DOCS_BRANCH

    return DOCS_BRANCH


def docs_tree(root: Path, into: Path) -> Path | None:
    """Write origin's wiki branch into `into` and return it, or None when that ref is absent."""
    ref = f"origin/{docs_branch()}"
    found = subprocess.run(
        ["git", "-C", str(root), "rev-parse", "--verify", "--quiet", f"{ref}^{{commit}}"],
        capture_output=True,
        text=True,
    )
    if found.returncode != 0:
        return None
    archive = subprocess.run(["git", "-C", str(root), "archive", "--format=tar", ref], check=True, capture_output=True)
    with tarfile.open(fileobj=io.BytesIO(archive.stdout)) as tar:
        tar.extractall(into, filter="data")
    return into


def page_files(wiki: Path) -> dict[str, Path]:
    """The pages of a wiki checkout by lowercase name."""
    return {path.stem.lower(): path for path in wiki_pages(wiki)}


def wiki_url_problems(root: Path, pages: dict[str, Path] | None) -> list[str]:
    """Links from main's Markdown to a wiki page or heading that the wiki branch does not hold."""
    if pages is None:
        return []
    staying = main_pages(root)
    problems = []
    for source in markdown_files(root):
        for number, target in links(source.read_text(encoding="utf-8")):
            named = wiki_page_of(target)
            if named is None or record_page(named[0]):
                continue
            where = f"{source.relative_to(root)}:{number}"
            linked = pages.get(named[0].lower()) or staying.get(named[0].lower())
            if linked is None:
                problems.append(f"{where}: no page {named[0]} on the wiki branch")
            elif named[1] and unquote(named[1]).lower() not in anchors(linked):
                problems.append(f"{where}: no heading #{named[1]} in {named[0]}")
    return problems


def wiki_pages(wiki: Path) -> list[Path]:
    """The Markdown pages of a wiki checkout, outside hidden directories such as .git."""
    return sorted(
        path
        for path in wiki.rglob("*.md")
        if not any(part.startswith(".") for part in path.relative_to(wiki).parts[:-1])
    )


def wiki_problems(wiki: Path, main_root: Path = REPOSITORY) -> list[str]:
    """Titles, unique names, wiki links and blob/main links of a checkout of the wiki branch."""
    problems: list[str] = []
    pages = wiki_pages(wiki)
    by_name: dict[str, Path] = {}
    for page in pages:
        key = page.stem.lower()
        if key in by_name:
            problems.append(
                f"{page.relative_to(wiki)}: page name {page.stem} is already used by {by_name[key].relative_to(wiki)}"
            )
        else:
            by_name[key] = page
    staying = main_pages(main_root)
    for page in pages:
        text = page.read_text(encoding="utf-8")
        name = page.relative_to(wiki)
        titled = any(HEADING.match(line) and line.lstrip().startswith("# ") for _, line in prose_lines(text))
        if not page.stem.startswith("_") and not titled:
            problems.append(f"{name}: no '# ' title")
        for number, target in links(text):
            where = f"{name}:{number}"
            if target.startswith(BLOB_MAIN):
                path = unquote(target[len(BLOB_MAIN) :].split("#", 1)[0].split("?", 1)[0])
                if not (main_root / path).exists():
                    problems.append(f"{where}: no file {path} on main")
                continue
            named = wiki_page_of(target)
            if named is None and target.startswith(EXTERNAL + ("data:",)):
                continue
            if named is None:
                path_part, _, fragment = target.partition("#")
                named = (unquote(path_part), fragment)
            if not named[0]:
                linked = page
            elif "." in named[0] and (page.parent / named[0]).exists():
                continue  # a file kept beside the pages, such as an image
            else:
                linked = by_name.get(named[0].lower()) or staying.get(named[0].lower())
            if linked is None and record_page(named[0]):
                continue  # kept by the wiki itself; its headings cannot be checked here
            if linked is None:
                problems.append(f"{where}: no page {named[0]}")
            elif named[1] and unquote(named[1]).lower() not in anchors(linked):
                problems.append(f"{where}: no heading #{named[1]} in {named[0]}")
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
    if len(argv) > 1 and argv[1] == "--wiki":
        if len(argv) != 3 or not Path(argv[2]).is_dir():
            print("usage: check_docs.py --wiki <dir of the wiki branch's pages>", file=sys.stderr)
            return 2
        wiki = Path(argv[2]).resolve()
        problems = wiki_problems(wiki)
        for problem in problems:
            print(problem)
        count = len(wiki_pages(wiki))
        if problems:
            print(f"{len(problems)} problem(s) in {count} wiki pages under {wiki}")
            return 1
        print(f"All links resolve in {count} wiki pages under {wiki}")
        return 0
    arguments = argv[1:]
    pages_dir = None
    if arguments[:1] == ["--pages"]:
        if len(arguments) < 2 or len(arguments) > 3 or not Path(arguments[1]).is_dir():
            print("usage: check_docs.py --pages <dir of the wiki branch's pages> [repository-root]", file=sys.stderr)
            return 2
        pages_dir = Path(arguments[1]).resolve()
        arguments = arguments[2:]
    root = Path(arguments[0] if arguments else ".").resolve()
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
    with tempfile.TemporaryDirectory() as scratch:
        wiki = pages_dir or docs_tree(root, Path(scratch))
        own = root == REPOSITORY.resolve()
        if wiki is not None:
            problems += wiki_url_problems(root, page_files(wiki))
            if own:
                label = str(pages_dir) if pages_dir else f"origin/{docs_branch()}"
                problems += [f"{label}: {problem}" for problem in wiki_problems(wiki, root)]
        elif own and os.environ.get("CI"):
            branch = docs_branch()
            problems.append(
                f"no origin/{branch} ref, so the wiki checks cannot run; "
                f"fetch it first: git fetch --depth 1 origin {branch}:refs/remotes/origin/{branch}"
            )
        else:
            print(f"note: no origin/{docs_branch()} ref; the wiki checks were skipped", file=sys.stderr)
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
