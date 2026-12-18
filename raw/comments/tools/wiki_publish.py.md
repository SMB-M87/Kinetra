# Comments of tools/wiki_publish.py

Raw material, not published: the comments removed from `tools/wiki_publish.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 50

````python
# no __pycache__ in the checkout
````

Before: `import wiki_design as design  # noqa: E402`

## Line 52

````python
# noqa: E402  (sibling scripts, not a package)
````

Before: `DOCS_BRANCH = "wiki"`

## Line 54

````python
# The branch that holds the explaining pages in the wiki's layout, mirrored to the wiki; the one
````

Before: `DOCS_BRANCH = "wiki"`

## Line 55

````python
# place its name is written (check_docs.py imports it; workflows name it in one env var).
````

Before: `DOCS_BRANCH = "wiki"`

## Line 57

````python
# Never published: the agents' entry stub, third-party provenance and the wiki outbox.
````

Before: `EXCLUDED_FILES = {"AGENTS.md", "CLAUDE.md"}`

## Line 60

````python
# What leaves main for the wiki branch besides docs/ (#436); every other file that is a page stays.
````

Before: `MOVED_FILES = {"CONTRIBUTING.md", "tests/README.md", "tools/README.md", ".agents/README.md", ".agents/skills/README.md"}`

## Line 64

````python
# Files with a name of their own; every other name comes from the path (page_name).
````

Before: `SPECIAL_NAMES = {`

## Line 71

````python
# Directories a module path starts with that would only repeat itself in every name.
````

Before: `CONTAINERS = ("docs", "src", "labs")`

## Line 88

````python
# In sidebar order. Design documents and History hold pages that are not published from the
````

Before: `SECTIONS = [`

## Line 89

````python
# repository: those of wiki_design.py and wiki_history.py, and the generated design indexes.
````

Before: `SECTIONS = [`

## Line 111

````python
"""The wiki page of a Markdown path in its repository, or None when it is not published.

    Names come from the path, not the title, so that another repository can link a page
    without reading it: docs/engine/navigation.md is Engine-navigation, src/runtime/README.md
    is Runtime, a dated design document keeps its file name, as in the wiki's history.
    """
````

Before: `if excluded(path):`

## Line 138

````python
"""Whether a published file leaves main for the wiki branch: an explaining page, not a file a
    tool, a test or a skill loader reads, and not a design document (wiki_history.py moves those)."""
````

Before: `if page_name(path) is None or path.startswith("docs/design/"):`

## Line 149

````python
"""The sidebar section of a published path: a lab, a tool and a release each have their own."""
````

Before: `if path in OVERVIEW_PAGES:`

## Line 196

````python
"""Name clashes and missing titles that would break the published wiki."""
````

Before: `found = []`

## Line 212

````python
"""The body with note after its '# ' title, blank lines at the top dropped."""
````

Before: `lines = body.splitlines(keepends=True)`

## Line 228

````python
"""The list items of a sidebar by the title of the section they are in."""
````

Before: `found: dict[str, list[str]] = {}`

## Line 242

````python
"""Rewrites the checkout's Markdown into the pages of one wiki clone."""
````

Before: `def __init__(self, root: Path, repo: str, wiki: Path | None, others: list[str], docs: Path | None = None):`

## Line 252

````python
# Links resolve against every page, also one that the wiki branch now publishes.
````

Before: `self.by_source = {page.source: page for page in self.pages}`

## Line 257

````python
# Links.
````

Before: `def page_url(self, repo: history.Repository, page: str, anchor: str) -> str:`

## Line 263

````python
"""The page of a path in repo, for a file or a directory with a README."""
````

Before: `if repo is self.context.own:`

## Line 293

````python
# main, not a commit: every merge republishes, so main is what the page describes.
````

Before: `ref = "main"`

## Line 303

````python
"""A github.com URL of a published Markdown file of a known repository, as its page."""
````

Before: `match = BLOB_MD.fullmatch(url)`

## Line 313

````python
"""Link targets in prose and HTML attributes; code blocks and spans stay as written."""
````

Before: `out = []`

## Line 347

````python
# Pages.
````

Before: `def content(self, page: Page) -> str:`

## Line 350

````python
"""The page's text with its links rewritten and its front matter's description as a quote."""
````

Before: `text = (self.root / page.source).read_text(encoding="utf-8")`

## Line 370

````python
"""A page of the wiki branch as it is (`source`: its path on the branch), under the mark and a
        banner that says where to edit it."""
````

Before: `repo = self.context.own.name`

## Line 381

````python
"""(page, title) of the history pages that are no design document, such as review lessons."""
````

Before: `found = []`

## Line 386

````python
# the hand-kept index that arrange() removes
````

Before: `continue`

## Line 413

````python
"""The sidebar's list items by section title: a directory guide before its pages.

        With docs (the wiki branch's sidebar by section), its items come first in each section, and
        a skill's files from main join the line of its guide there.
        """
````

Before: `docs = docs or {}`

## Line 427

````python
# One line per skill: its guide, then its steps and other files.
````

Before: `skills: dict[str, list[Page]] = {}`

## Line 452

````python
"""The wiki branch's pages (name -> path on the branch, text) and its sidebar's items by
        section title."""
````

Before: `assert self.docs is not None`

## Line 465

````python
"""Write the pages of the files that leave main in the wiki branch's layout."""
````

Before: `pages = [page for page in self.pages if moves(page.source)]`

## Line 480

````python
# A current design whose page is history already (moved, its removal not merged yet).
````

Before: `moved = {path.stem for path in history.wiki_pages(self.wiki) if not history.is_published(path)}`

## Line 495

````python
# A page in a folder of the branch keeps it; one at its root takes its sidebar section's.
````

Before: `folder = posixpath.dirname(source) or ("" if name == "Home" else folders.get(name, ""))`
