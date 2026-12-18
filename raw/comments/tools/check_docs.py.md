# Comments of tools/check_docs.py

Raw material, not published: the comments removed from `tools/check_docs.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````python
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
````

Before: `from __future__ import annotations`

## Line 93

````python
# Addresses under /wiki/ that are no page: the wiki's history, page list and new-page form.
````

Before: `WIKI_SPECIAL = {"_history", "_pages", "_new", "_compare"}`

## Line 95

````python
# The wiki's record pages, which no branch holds: tools write them into the wiki itself (the usage
````

Before: `RECORD_PAGES = {"usage", "review-lessons"}`

## Line 96

````python
# report, pages moved from docs/wiki/, the design indexes and the dated design documents).
````

Before: `RECORD_PAGES = {"usage", "review-lessons"}`

## Line 99

````python
# Diagram size limits (decided in SMB-M87/Kinetra#480, Q3): on 2026-12-18 a rough count found 9 of
````

Before: `DIAGRAM_KINDS = "flowchart, sequenceDiagram, stateDiagram-v2 or classDiagram"`

## Line 100

````python
# the 42 flowcharts on the wiki branch above 12 nodes (this parser counts 6), and the one class
````

Before: `DIAGRAM_KINDS = "flowchart, sequenceDiagram, stateDiagram-v2 or classDiagram"`

## Line 101

````python
# diagram has 18. The v0.3.0 retro
````

Before: `DIAGRAM_KINDS = "flowchart, sequenceDiagram, stateDiagram-v2 or classDiagram"`

## Line 102

````python
# looks at the limits again.
````

Before: `DIAGRAM_KINDS = "flowchart, sequenceDiagram, stateDiagram-v2 or classDiagram"`

## Line 103

````python
# flowchart, state and class diagrams
````

Before: `DIAGRAM_KINDS = "flowchart, sequenceDiagram, stateDiagram-v2 or classDiagram"`

## Line 104

````python
# sequence diagrams
````

Before: `DIAGRAM_KINDS = "flowchart, sequenceDiagram, stateDiagram-v2 or classDiagram"`

## Line 106

````python
# The wiki branch's list of known failures of the content checks, which may only shrink (#480, Q4).
````

Before: `BASELINE = ".docs-baseline"`

## Line 118

````python
"""The pages published from main's files that stay there (lowercase name -> file); {} outside Git."""
````

Before: `sys.path.insert(0, str(Path(__file__).resolve().parent))`

## Line 131

````python
"""Tracked plus untracked, non-ignored Markdown files below root."""
````

Before: `output = subprocess.run(`

## Line 142

````python
"""Yield (line number, line) outside fenced code blocks, with inline code removed."""
````

Before: `fence = None`

## Line 158

````python
"""GitHub-style anchor for a heading's rendered text."""
````

Before: `text = text.replace("'", "")`

## Line 159

````python
# links -> their text
````

Before: `text = text.replace("'", "")`

## Line 161

````python
# inline HTML
````

Before: `text = re.sub(r"(?<!\w)_{1,3}(\S(?:.*?\S)?)_{1,3}(?!\w)", r"\1", text)`

## Line 162

````python
# emphasis markers
````

Before: `text = re.sub(r"(?<!\w)_{1,3}(\S(?:.*?\S)?)_{1,3}(?!\w)", r"\1", text)`

## Line 163

````python
# An underscore inside a word is no emphasis on GitHub: `check_test_input.py` keeps both.
````

Before: `text = re.sub(r"(?<!\w)_{1,3}(\S(?:.*?\S)?)_{1,3}(?!\w)", r"\1", text)`

## Line 174

````python
"""All heading anchors of a Markdown file, including GitHub's -1, -2 suffixes."""
````

Before: `if path not in _anchor_cache:`

## Line 212

````python
"""Yield (line number, link target) of every Markdown link outside code."""
````

Before: `for number, line in prose_lines(text):`

## Line 219

````python
"""The page and fragment a wiki URL names; None for the wiki's root or a special address."""
````

Before: `if not url.startswith(WIKI_URL + "/"):`

## Line 238

````python
"""Write origin's wiki branch into `into` and return it, or None when that ref is absent."""
````

Before: `ref = f"origin/{docs_branch()}"`

## Line 254

````python
"""The pages of a wiki checkout by lowercase name."""
````

Before: `return {path.stem.lower(): path for path in wiki_pages(wiki)}`

## Line 259

````python
"""Links from main's Markdown to a wiki page or heading that the wiki branch does not hold."""
````

Before: `if pages is None:`

## Line 279

````python
"""The Markdown pages of a wiki checkout, outside hidden directories such as .git."""
````

Before: `return sorted(`

## Line 289

````python
"""Titles, unique names, wiki links and blob/main links of a checkout of the wiki branch, and
    with `content` its diagrams and table pages (``content_problems``)."""
````

Before: `problems: list[str] = []`

## Line 325

````python
# a file kept beside the pages, such as an image
````

Before: `else:`

## Line 329

````python
# kept by the wiki itself; its headings cannot be checked here
````

Before: `if linked is None:`

## Line 341

````python
"""The theme folders of ``.docs-themes`` as folder -> (prefix, index page), and its malformed
    lines. No file gives no themes."""
````

Before: `path = wiki / THEMES`

## Line 366

````python
"""Pages in theme folders without their theme's prefix, pages in unlisted folders and theme
    folders without their index page, after ``.docs-themes``; off without that file."""
````

Before: `if not (wiki / THEMES).is_file():`

## Line 395

````python
"""Yield (line number of the block's first line, lines) of every fenced ``mermaid`` block."""
````

Before: `fence = None`

## Line 413

````python
# an unclosed fence runs to the end of the page
````

Before: `yield block`

## Line 418

````python
"""What the light parser takes from one Mermaid block: its kind, its nodes (the first line
    each appears on), the nodes on an edge, and the lines it could not parse."""
````

Before: `def __init__(self, kind: str) -> None:`

## Line 433

````python
# Flowchart node shapes: an opener and the closers it accepts, longest opener first.
````

Before: `FLOW_SHAPES = (`

## Line 450

````python
# A link with its text between the two halves: -- text -->, -. text .->, == text ==>.
````

Before: `FLOW_TEXT_LINK = {"--": re.compile(r"-{2,}[>xo]?"), "-.": re.compile(r"\.-+[>xo]?"), "==": re.compile(r"={2,}[>xo]?")}`

## Line 459

````python
# fmt: skip
````

Before: `SEQUENCE_PARTICIPANT = re.compile(r"(?:create\s+)?(?:participant|actor)\s+([^\s:;,]+)(?:\s+as\s+.+)?$")`

## Line 497

````python
"""The flowchart node at `at` (an id with an optional shaped label) and the index after it."""
````

Before: `match = FLOW_ID.match(line, at)`

## Line 530

````python
"""Nodes joined by ``&`` at `at`, and the index after them."""
````

Before: `names = []`

## Line 544

````python
"""The index after the link at `at` with its optional ``|text|``, or None when none starts there."""
````

Before: `opener = line[at : at + 2]`

## Line 578

````python
"""Split a flowchart line at each ';' outside quotes, brackets and edge labels."""
````

Before: `parts, depth, quote, label, start = [], 0, False, False, 0`

## Line 599

````python
"""Parse one flowchart statement: groups of nodes joined by links."""
````

Before: `found = flow_group(line, 0)`

## Line 622

````python
"""Parse one Mermaid block whose first line is page line `first`; see the module docstring."""
````

Before: `numbered = [(first + index, line.strip()) for index, line in enumerate(lines)]`

## Line 625

````python
# front matter, such as a title
````

Before: `close = next((i for i, (_, s) in enumerate(numbered[1:], 1) if s == "---"), len(numbered) - 1)`

## Line 644

````python
# inside a class's member block or a multi-line state note
````

Before: `body = numbered[1:]`

## Line 651

````python
# a statement that is only ';'
````

Before: `word = line.split()[0].lower()`

## Line 723

````python
"""(check id, problem) of the Mermaid blocks of one page: parse, loose nodes and size."""
````

Before: `problems = []`

## Line 749

````python
"""The number of cells of a table row: its text between unescaped pipes, less outer pipes."""
````

Before: `inner = line.strip()`

## Line 757

````python
"""Line numbers of table rows outside code: lines that start with '|', and GFM tables (a header
    row, a delimiter row such as ``--- | ---`` with as many cells, and the rows below them)."""
````

Before: `lines = list(prose_lines(text))`

## Line 780

````python
"""(check id, problem) when more than half of a page's non-empty lines are table rows."""
````

Before: `filled = sum(1 for line in text.splitlines() if line.strip())`

## Line 789

````python
"""The diagram and table checks of the wiki's pages, less what ``.docs-baseline`` excuses."""
````

Before: `found: list[tuple[str, str, str]] = []`

## Line 809

````python
"""The entries of ``.docs-baseline`` by (lowercase page, check id), and its malformed lines."""
````

Before: `path = wiki / BASELINE`

## Line 834

````python
"""Issue forms under .github/ISSUE_TEMPLATE that do not parse as YAML."""
````

Before: `forms = sorted(`

## Line 862

````python
"""Files of the mandatory reading that are missing or past their limit in .agents/budget.txt."""
````

Before: `budget = root / BUDGET`

## Line 920

````python
# no __pycache__ in the checkout
````

Before: `problems += wiki_publish.problems(root)`

## Line 921

````python
# a sibling script; imported here so the link check needs no Git history
````

Before: `problems += wiki_publish.problems(root)`
