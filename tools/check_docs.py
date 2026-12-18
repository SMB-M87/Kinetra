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
script runs from. Then the content checks, each with a check id (SMB-M87/Kinetra#437):

- ``mermaid-parse``: every ``mermaid`` block is a ``flowchart`` (or ``graph``, with an optional
  direction), ``sequenceDiagram``, ``stateDiagram-v2`` (or ``stateDiagram``) or ``classDiagram``,
  and a light line parser per kind reads each line as a statement of that kind: flowchart nodes in
  any bracket shape, quoted labels, links (``-->``, ``---``, ``-.->``, ``==>``, ``--o``, ``--x``,
  ``<-->``, ``~~~``) with ``|text|`` or ``-- text -->``, chains and ``&``; sequence participants,
  actors and messages; states, ``[*]``, transitions, ``state`` declarations and composite blocks;
  classes, member blocks, member lines and relations with cardinalities and labels. Styling,
  ``class`` assignments in a flowchart, click handlers, comments, directives, notes, subgraph and
  block headers are skipped, not validated. A line it cannot read fails with its page line. It
  cannot catch the rest of Mermaid's grammar, label text Mermaid's lexer rejects, or a diagram
  that parses but renders wrong.
- ``loose-node``: a flowchart node on no link fails, unless it is the diagram's only node;
  subgraph ids are no nodes.
- ``diagram-size``: more than ``MAX_NODES`` nodes in a flowchart, state or class diagram, or more
  than ``MAX_PARTICIPANTS`` participants in a sequence diagram, fails: split it.
- ``table-page``: a page (not an ``_`` page) whose table rows outside code are more than half of
  its non-empty lines fails: draw it or split it.

A content problem whose page and check id ``.docs-baseline`` names (one ``<page>: <check id>`` per
line, ``#`` starts a comment; an absent file is an empty baseline) does not fail; an entry that
matches no problem fails as stale, so the list only shrinks. The link and title checks cannot be
baselined.

Themes: ``.docs-themes`` at the wiki root lists the theme folders, one ``<folder>: <prefix> <index
page>`` per line (``#`` starts a comment; a folder may be nested, such as ``labs/evo``). A page
under a listed folder (the deepest listed folder that holds it) must be named ``<index page>`` or
start with ``<prefix>-``; a page in a folder that is not listed fails, a listed folder without its
index page fails, and so does a malformed line, with its line number. Pages at the root, ``_``
pages and the stubs under ``moved/`` (renamed pages that keep their old address) are exempt.
Without ``.docs-themes`` the rule is off. It cannot be baselined.

Run without ``--wiki``, the checks of the wiki branch leave the content and theme checks out: they
are the wiki branch's own gate, and nothing on main changes their outcome.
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
# Diagram size limits (decided in SMB-M87/Kinetra#480, Q3): on 2026-12-18 a rough count found 9 of
# the 42 flowcharts on the wiki branch above 12 nodes (this parser counts 6), and the one class
# diagram has 18. The v0.3.0 retro
# looks at the limits again.
MAX_NODES = 12  # flowchart, state and class diagrams
MAX_PARTICIPANTS = 8  # sequence diagrams
DIAGRAM_KINDS = "flowchart, sequenceDiagram, stateDiagram-v2 or classDiagram"
# The wiki branch's list of known failures of the content checks, which may only shrink (#480, Q4).
BASELINE = ".docs-baseline"
BASELINE_CHECKS = ("mermaid-parse", "loose-node", "diagram-size", "table-page")
THEMES = ".docs-themes"
MOVED = "moved"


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
        and path.relative_to(wiki).parts[0] != "raw"
    )


def wiki_problems(wiki: Path, main_root: Path = REPOSITORY, content: bool = True) -> list[str]:
    """Titles, unique names, wiki links and blob/main links of a checkout of the wiki branch, and
    with `content` its diagrams and table pages (``content_problems``)."""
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
    if content:
        problems += theme_problems(wiki, pages)
        problems += content_problems(wiki, pages)
    return problems


def read_themes(wiki: Path) -> tuple[dict[str, tuple[str, str]], list[str]]:
    """The theme folders of ``.docs-themes`` as folder -> (prefix, index page), and its malformed
    lines. No file gives no themes."""
    path = wiki / THEMES
    themes: dict[str, tuple[str, str]] = {}
    problems = []
    if not path.is_file():
        return themes, problems
    for number, raw in enumerate(path.read_text(encoding="utf-8").splitlines(), start=1):
        line = raw.split("#", 1)[0].strip()
        if not line:
            continue
        folder, _, rest = (part.strip() for part in line.partition(":"))
        words = rest.split()
        folder = folder.strip("/")
        if not folder or len(words) != 2 or folder.split("/")[0] in ("", MOVED) or ".." in folder.split("/"):
            problems.append(f"{THEMES}:{number}: '{line}' is not '<folder>: <prefix> <index page>'")
            continue
        if folder in themes:
            problems.append(f"{THEMES}:{number}: folder {folder} is listed twice; name it on one line")
            continue
        themes[folder] = (words[0], words[1])
    return themes, problems


def theme_problems(wiki: Path, pages: list[Path]) -> list[str]:
    """Pages in theme folders without their theme's prefix, pages in unlisted folders and theme
    folders without their index page, after ``.docs-themes``; off without that file."""
    if not (wiki / THEMES).is_file():
        return []
    themes, problems = read_themes(wiki)
    present: set[tuple[str, str]] = set()
    for page in pages:
        relative = page.relative_to(wiki)
        folder = relative.parent.as_posix()
        if folder == "." or relative.parts[0] == MOVED or page.stem.startswith("_"):
            continue
        parents = [folder] + [parent.as_posix() for parent in relative.parent.parents if parent != Path(".")]
        theme = next((parent for parent in parents if parent in themes), None)
        if theme is None:
            problems.append(f"{relative}: folder {folder} is no theme; add the folder to {THEMES}")
            continue
        prefix, index = themes[theme]
        if page.stem == index:
            if folder == theme:
                present.add((theme, index))
        elif not page.stem.startswith(prefix + "-"):
            problems.append(f"{relative}: a page in {theme}/ is named {prefix}-<page> or {index}")
    for folder, (_, index) in themes.items():
        if (folder, index) not in present:
            problems.append(f"{THEMES}: folder {folder} has no index page {folder}/{index}.md")
    return problems


def mermaid_blocks(text: str):
    """Yield (line number of the block's first line, lines) of every fenced ``mermaid`` block."""
    fence = None
    block: tuple[int, list[str]] | None = None
    for number, line in enumerate(text.splitlines(), start=1):
        match = FENCE.match(line)
        if fence is None:
            if match:
                marker = match.group(1)
                fence = marker[0] * len(marker)
                info = line.lstrip()[len(marker) :].split()
                block = (number + 1, []) if info and info[0].lower() == "mermaid" else None
            continue
        if match and match.group(1).startswith(fence) and not line.strip().strip(fence[0]):
            if block is not None:
                yield block
            fence, block = None, None
        elif block is not None:
            block[1].append(line)
    if block is not None:  # an unclosed fence runs to the end of the page
        yield block


class Diagram:
    """What the light parser takes from one Mermaid block: its kind, its nodes (the first line
    each appears on), the nodes on an edge, and the lines it could not parse."""

    def __init__(self, kind: str) -> None:
        self.kind = kind
        self.nodes: dict[str, int] = {}
        self.linked: set[str] = set()
        self.errors: list[tuple[int, str]] = []

    def node(self, name: str, number: int, linked: bool = False) -> None:
        self.nodes.setdefault(name, number)
        if linked:
            self.linked.add(name)


# Flowchart node shapes: an opener and the closers it accepts, longest opener first.
FLOW_SHAPES = (
    ("(((", (")))",)),
    ("([", ("])",)),
    ("[[", ("]]",)),
    ("[(", (")]",)),
    ("((", ("))",)),
    ("{{", ("}}",)),
    ("[/", ("/]", "\\]")),
    ("[\\", ("\\]", "/]")),
    ("[", ("]",)),
    ("(", (")",)),
    ("{", ("}",)),
    (">", ("]",)),
)
FLOW_ID = re.compile(r"\w+")
FLOW_ARROW = re.compile(r"[<xo]?(?:-{2,}|={2,}|-\.+-)[>xo]?|~~~")
# A link with its text between the two halves: -- text -->, -. text .->, == text ==>.
FLOW_TEXT_LINK = {"--": re.compile(r"-{2,}[>xo]?"), "-.": re.compile(r"\.-+[>xo]?"), "==": re.compile(r"={2,}[>xo]?")}
FLOW_DIRECTIONS = {"TB", "TD", "BT", "RL", "LR"}
FLOW_SKIP = {"style", "classdef", "class", "linkstyle", "click", "direction", "end", "acctitle", "accdescr"}
SUBGRAPH = re.compile(r"subgraph\s+(\w+)\s*(?:\[.*\])?\s*$")

SEQUENCE_SKIP = {
    "note", "loop", "alt", "else", "opt", "par", "and", "rect", "critical", "option", "break", "end",
    "autonumber", "activate", "deactivate", "box", "title", "destroy", "link", "links", "properties", "details",
}  # fmt: skip
SEQUENCE_PARTICIPANT = re.compile(r"(?:create\s+)?(?:participant|actor)\s+([^\s:;,]+)(?:\s+as\s+.+)?$")
SEQUENCE_NAME = r"[^\s:;,<>+\-]+"
SEQUENCE_MESSAGE = re.compile(
    rf"({SEQUENCE_NAME})\s*(<<-{{1,2}}>>|-{{1,2}}>>|-{{1,2}}>|-{{1,2}}x|-{{1,2}}\))\s*[+-]?\s*({SEQUENCE_NAME})\s*:.*$"
)

STATE_NAME = r"\[\*\]|[\w.]+"
STATE_SKIP = {"classdef", "class", "style", "direction", "--", "}", "acctitle", "accdescr"}
STATE_TRANSITION = re.compile(rf"({STATE_NAME})\s*-->\s*({STATE_NAME})\s*(?::.*)?$")
STATE_DECLARATION = re.compile(r'state\s+(?:"[^"]*"\s+as\s+(\w+)|(\w+)(?:\s*<<\w+>>)?)\s*\{?\s*$')
STATE_DESCRIPTION = re.compile(r"([\w.]+)\s*:.*$|([\w.]+)$")

CLASS_NAME = r"\w+(?:~[^~]+~)?"
CLASS_SKIP = {
    "note",
    "direction",
    "classdef",
    "style",
    "cssclass",
    "click",
    "callback",
    "link",
    "}",
    "acctitle",
    "accdescr",
}
CLASS_DECLARATION = re.compile(rf'class\s+({CLASS_NAME})\s*(?:\["[^"]*"\])?\s*(?::::\w+)?\s*(\{{.*)?$')
CLASS_RELATION = re.compile(
    rf'({CLASS_NAME})\s*(?:"[^"]*"\s*)?'
    r"(<\|--|<\|\.\.|--\|>|\.\.\|>|\*--|--\*|o--|--o|<--|-->|<\.\.|\.\.>|--|\.\.)"
    rf'\s*(?:"[^"]*"\s*)?({CLASS_NAME})\s*(?::.*)?$'
)
CLASS_MEMBER = re.compile(rf"({CLASS_NAME})\s*:.*$")
CLASS_ANNOTATION = re.compile(r"<<[^>]+>>\s*\w+$")


def flow_node(line: str, at: int) -> tuple[str, int] | None:
    """The flowchart node at `at` (an id with an optional shaped label) and the index after it."""
    match = FLOW_ID.match(line, at)
    if match is None:
        return None
    name, at = match.group(0), match.end()
    for opener, closers in FLOW_SHAPES:
        if not line.startswith(opener, at):
            continue
        start = at + len(opener)
        if line.startswith('"', start):
            end = line.find('"', start + 1)
            if end < 0:
                continue
            rest = end + 1
            while rest < len(line) and line[rest] == " ":
                rest += 1
            closer = next((c for c in closers if line.startswith(c, rest)), None)
            if closer is not None:
                at = rest + len(closer)
                break
            continue
        ends = [(line.find(c, start), c) for c in closers if line.find(c, start) >= 0]
        if ends:
            end, closer = min(ends)
            at = end + len(closer)
            break
    if line.startswith(":::", at):
        style = FLOW_ID.match(line, at + 3)
        at = style.end() if style else at
    return name, at


def flow_group(line: str, at: int) -> tuple[list[str], int] | None:
    """Nodes joined by ``&`` at `at`, and the index after them."""
    names = []
    while True:
        found = flow_node(line, skip_spaces(line, at))
        if found is None:
            return None
        names.append(found[0])
        at = skip_spaces(line, found[1])
        if not line.startswith("&", at):
            return names, at
        at += 1


def flow_link(line: str, at: int) -> int | None:
    """The index after the link at `at` with its optional ``|text|``, or None when none starts there."""
    opener = line[at : at + 2]
    if opener in FLOW_TEXT_LINK and at + 2 < len(line) and line[at + 2] == " ":
        start = skip_spaces(line, at + 2)
        if line.startswith('"', start):
            end = line.find('"', start + 1)
            if end < 0:
                return None
            start = end + 1
        closer = FLOW_TEXT_LINK[opener].search(line, start)
        return closer.end() if closer else None
    match = FLOW_ARROW.match(line, at)
    if match is None:
        return None
    at = skip_spaces(line, match.end())
    if line.startswith("|", at):
        start = at + 1
        if line.startswith('"', start):
            quote = line.find('"', start + 1)
            start = quote + 1 if quote >= 0 else start
        end = line.find("|", start)
        if end < 0:
            return None
        at = end + 1
    return at


def skip_spaces(line: str, at: int) -> int:
    while at < len(line) and line[at] in " \t":
        at += 1
    return at


def flow_statements(line: str) -> list[str]:
    """Split a flowchart line at each ';' outside quotes, brackets and edge labels."""
    parts, depth, quote, label, start = [], 0, False, False, 0
    for at, char in enumerate(line):
        if char == '"':
            quote = not quote
        elif quote:
            continue
        elif char in "([{":
            depth += 1
        elif char in ")]}":
            depth = max(depth - 1, 0)
        elif char == "|" and depth == 0:
            label = not label
        elif char == ";" and depth == 0 and not label:
            parts.append(line[start:at])
            start = at + 1
    parts.append(line[start:])
    return [part.strip() for part in parts if part.strip()]


def flowchart_line(diagram: Diagram, line: str, number: int, subgraphs: set[str]) -> bool:
    """Parse one flowchart statement: groups of nodes joined by links."""
    found = flow_group(line, 0)
    if found is None:
        return False
    groups, at = [found[0]], found[1]
    while at < len(line):
        end = flow_link(line, at)
        if end is None:
            return False
        found = flow_group(line, end)
        if found is None:
            return False
        groups.append(found[0])
        at = found[1]
    linked = len(groups) > 1
    for group in groups:
        for name in group:
            if name not in subgraphs:
                diagram.node(name, number, linked)
    return True


def parse_mermaid(lines: list[str], first: int) -> Diagram:
    """Parse one Mermaid block whose first line is page line `first`; see the module docstring."""
    numbered = [(first + index, line.strip()) for index, line in enumerate(lines)]
    numbered = [(n, s) for n, s in numbered if s and not s.startswith("%%")]
    if numbered and numbered[0][1] == "---":  # front matter, such as a title
        close = next((i for i, (_, s) in enumerate(numbered[1:], 1) if s == "---"), len(numbered) - 1)
        numbered = numbered[close + 1 :]
    if not numbered:
        diagram = Diagram("")
        diagram.errors.append((first, "an empty diagram"))
        return diagram
    number, header = numbered[0]
    words = header.replace(";", " ").split()
    kind = {"graph": "flowchart", "stateDiagram": "stateDiagram-v2"}.get(words[0], words[0])
    diagram = Diagram(kind)
    if kind not in ("flowchart", "sequenceDiagram", "stateDiagram-v2", "classDiagram"):
        diagram.errors.append((number, f"diagram kind {words[0]} is not supported; use {DIAGRAM_KINDS}"))
        return diagram
    if kind == "flowchart" and (len(words) > 2 or (len(words) == 2 and words[1].rstrip(";") not in FLOW_DIRECTIONS)):
        diagram.errors.append(
            (number, f"cannot parse '{header}': a flowchart's direction is one of TB, TD, BT, RL, LR")
        )
    subgraphs: set[str] = set()
    in_block = False  # inside a class's member block or a multi-line state note
    body = numbered[1:]
    if kind == "flowchart":
        body = [(n, part) for n, s in body for part in flow_statements(s)]
    for number, line in body:
        line = line.rstrip(";").strip()
        if not line:
            continue  # a statement that is only ';'
        word = line.split()[0].lower()
        parsed = True
        if kind == "flowchart":
            if word == "subgraph":
                match = SUBGRAPH.match(line)
                if match:
                    subgraphs.add(match.group(1))
                    diagram.nodes.pop(match.group(1), None)
            elif word not in FLOW_SKIP:
                parsed = flowchart_line(diagram, line, number, subgraphs)
        elif kind == "sequenceDiagram":
            if word not in SEQUENCE_SKIP:
                participant = SEQUENCE_PARTICIPANT.match(line)
                message = SEQUENCE_MESSAGE.match(line)
                if participant:
                    diagram.node(participant.group(1), number)
                elif message:
                    diagram.node(message.group(1), number, True)
                    diagram.node(message.group(3), number, True)
                else:
                    parsed = False
        elif kind == "stateDiagram-v2":
            if in_block:
                in_block = word != "end"
            elif word == "note":
                in_block = ":" not in line
            elif word not in STATE_SKIP:
                transition = STATE_TRANSITION.match(line)
                declaration = STATE_DECLARATION.match(line)
                description = STATE_DESCRIPTION.match(line)
                if transition:
                    for name in transition.group(1, 2):
                        if name != "[*]":
                            diagram.node(name, number, True)
                elif word == "state":
                    parsed = declaration is not None
                    if declaration:
                        diagram.node(declaration.group(1) or declaration.group(2), number)
                elif description:
                    diagram.node(description.group(1) or description.group(2), number)
                else:
                    parsed = False
        else:
            if in_block:
                in_block = "}" not in line
            elif word == "namespace":
                pass
            elif word == "class":
                declaration = CLASS_DECLARATION.match(line)
                parsed = declaration is not None
                if declaration:
                    diagram.node(declaration.group(1), number)
                    in_block = bool(declaration.group(2)) and "}" not in declaration.group(2)
            elif word not in CLASS_SKIP and not CLASS_ANNOTATION.match(line):
                relation = CLASS_RELATION.match(line)
                member = CLASS_MEMBER.match(line)
                if relation:
                    diagram.node(relation.group(1), number, True)
                    diagram.node(relation.group(3), number, True)
                elif member:
                    diagram.node(member.group(1), number)
                else:
                    parsed = False
        if not parsed:
            diagram.errors.append((number, f"cannot parse '{line}'"))
    for name in subgraphs:
        diagram.nodes.pop(name, None)
    return diagram


def diagram_problems(name: str, text: str) -> list[tuple[str, str]]:
    """(check id, problem) of the Mermaid blocks of one page: parse, loose nodes and size."""
    problems = []
    for first, lines in mermaid_blocks(text):
        diagram = parse_mermaid(lines, first)
        where = f"{name}:{first - 1}"
        for number, error in diagram.errors:
            problems.append(("mermaid-parse", f"{name}:{number}: mermaid: {error}"))
        if not diagram.kind or diagram.errors and not diagram.nodes:
            continue
        if diagram.kind == "flowchart" and len(diagram.nodes) > 1:
            for node, number in diagram.nodes.items():
                if node not in diagram.linked:
                    problems.append(("loose-node", f"{name}:{number}: node {node} is on no edge"))
        sequence = diagram.kind == "sequenceDiagram"
        limit = MAX_PARTICIPANTS if sequence else MAX_NODES
        if len(diagram.nodes) > limit:
            what = "participants" if sequence else "nodes"
            size = f"{diagram.kind} has {len(diagram.nodes)} {what}, more than {limit}"
            problems.append(("diagram-size", f"{where}: {size}; split it into smaller diagrams"))
    return problems


TABLE_DELIMITER = re.compile(r"^\s*\|?\s*:?-+:?\s*(\|\s*:?-+:?\s*)*\|?\s*$")


def table_cells(line: str) -> int:
    """The number of cells of a table row: its text between unescaped pipes, less outer pipes."""
    inner = line.strip()
    inner = inner[1:] if inner.startswith("|") else inner
    inner = inner[:-1] if inner.endswith("|") and not inner.endswith("\\|") else inner
    return len(re.split(r"(?<!\\)\|", inner))


def table_rows(text: str) -> set[int]:
    """Line numbers of table rows outside code: lines that start with '|', and GFM tables (a header
    row, a delimiter row such as ``--- | ---`` with as many cells, and the rows below them)."""
    lines = list(prose_lines(text))
    rows = {number for number, line in lines if line.lstrip().startswith("|")}
    for index in range(1, len(lines)):
        (above, header), (number, delimiter) = lines[index - 1], lines[index]
        if (
            above + 1 != number
            or "|" not in delimiter
            or not TABLE_DELIMITER.match(delimiter)
            or "|" not in header
            or table_cells(header) != table_cells(delimiter)
        ):
            continue
        rows.update((above, number))
        for (before, _), (next_number, line) in zip(lines[index:], lines[index + 1 :]):
            if next_number != before + 1 or not line.strip() or "|" not in line:
                break
            rows.add(next_number)
    return rows


def table_problems(name: str, text: str) -> list[tuple[str, str]]:
    """(check id, problem) when more than half of a page's non-empty lines are table rows."""
    filled = sum(1 for line in text.splitlines() if line.strip())
    rows = len(table_rows(text))
    if rows * 2 > filled:
        return [("table-page", f"{name}: {rows} of {filled} lines are table rows; draw it or split it")]
    return []


def content_problems(wiki: Path, pages: list[Path]) -> list[str]:
    """The diagram and table checks of the wiki's pages, less what ``.docs-baseline`` excuses."""
    found: list[tuple[str, str, str]] = []
    for page in pages:
        text = page.read_text(encoding="utf-8")
        name = str(page.relative_to(wiki))
        for check_id, problem in diagram_problems(name, text):
            found.append((page.stem.lower(), check_id, problem))
        if not page.stem.startswith("_"):
            for check_id, problem in table_problems(name, text):
                found.append((page.stem.lower(), check_id, problem))
    baseline, problems = read_baseline(wiki)
    failing = {(page, check_id) for page, check_id, _ in found}
    problems += [problem for page, check_id, problem in found if (page, check_id) not in baseline]
    for (page, check_id), (number, entry) in baseline.items():
        if (page, check_id) not in failing:
            problems.append(f"{BASELINE}:{number}: {entry} no longer fails; remove it from {BASELINE}")
    return problems


def read_baseline(wiki: Path) -> tuple[dict[tuple[str, str], tuple[int, str]], list[str]]:
    """The entries of ``.docs-baseline`` by (lowercase page, check id), and its malformed lines."""
    path = wiki / BASELINE
    entries: dict[tuple[str, str], tuple[int, str]] = {}
    problems = []
    if not path.is_file():
        return entries, problems
    for number, raw in enumerate(path.read_text(encoding="utf-8").splitlines(), start=1):
        line = raw.split("#", 1)[0].strip()
        if not line:
            continue
        page, _, check_id = (part.strip() for part in line.partition(":"))
        if not page or check_id not in BASELINE_CHECKS:
            problems.append(
                f"{BASELINE}:{number}: '{line}' is not '<page>: <check>' with a check of {', '.join(BASELINE_CHECKS)}"
            )
            continue
        if (page.lower(), check_id) in entries:
            first = entries[(page.lower(), check_id)][0]
            problems.append(f"{BASELINE}:{number}: '{line}' repeats line {first}; keep one")
            continue
        entries[(page.lower(), check_id)] = (number, f"{page}: {check_id}")
    return entries, problems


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
                problems += [f"{label}: {problem}" for problem in wiki_problems(wiki, root, content=False)]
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
