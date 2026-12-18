# Comments of tools/wiki_history.py

Raw material, not published: the comments removed from `tools/wiki_history.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 41

````python
# Where design documents lived until 2026-12; links to them are still relinked.
````

Before: `DESIGN_DIR = "docs/design"`

## Line 44

````python
# The design index that tools/wiki_publish.py generates; an older hand-kept copy is dropped.
````

Before: `INDEX_PAGE = "Design-documents"`

## Line 46

````python
# Wiki folders of the history pages; tools/wiki_publish.py lists them in the sidebar.
````

Before: `DESIGN_FOLDER = "design"`

## Line 49

````python
# Wiki pages that GitHub or tools/wiki_publish.py keep at the top of the wiki.
````

Before: `TOP_PAGES = {"Home", "_Sidebar", "_Footer"}`

## Line 51

````python
# The first line of a page that tools/wiki_publish.py wrote; arrange() leaves those alone.
````

Before: `PUBLISHED_MARK = "<!-- wiki_publish:"`

## Line 55

````python
# A path in a repository that becomes a wiki page; group 1 or 2 is the page name.
````

Before: `MOVABLE = rf"(?:{DESIGN_DIR}/({NAME})|{OUTBOX_DIR}/(?!README\.md)({PAGE}))\.md"`

## Line 58

````python
# "Status: implemented · ..." or the older "**Status** Implemented · ...", near the top.
````

Before: `STATUS = re.compile(r"^(?:Status:|\*\*Status:?\*\*:?)\s*([A-Za-z]+)", re.MULTILINE)`

## Line 62

````python
# The target of an inline link or image, and of a reference definition.
````

Before: `LINK_TARGET = re.compile(r"(\]\()(<?)([^)\s>]+)(>?)")`

## Line 68

````python
# A path in code or a text file, read from the repository root.
````

Before: `BARE_PATH = re.compile(rf"(?<![\w/.:-])((?:[\w.-]+/)*{MOVABLE})(#[\w.-]*)?")`

## Line 70

````python
# Cheap test for a file that can hold such a link, also a sibling design's relative one.
````

Before: `MAYBE_LINK = re.compile(rb"\d{4}-\d{2}-\d{2}-[\w.-]+\.md|wiki/[\w-]+\.md")`

## Line 77

````python
"""A GitHub repository, the commit its links point at, and where its wiki is cloned."""
````

Before: `name: str`

## Line 92

````python
"""The checkout being changed, its submodules, and the repositories whose wikis are known."""
````

Before: `def __init__(self, root: Path, repo: str, sha: str | None, wikis: dict[str, Path]):`

## Line 101

````python
# Submodule path -> repository; a link into it points at the commit it records.
````

Before: `self.submodules: dict[str, Repository] = {}`

## Line 117

````python
"""The repository and the path in it of a path relative to the root."""
````

Before: `for sub_path, sub in self.submodules.items():`

## Line 124

````python
"""The wiki URL for a path of repo that is now a page of its wiki, else None."""
````

Before: `match = re.fullmatch(MOVABLE, path)`

## Line 133

````python
"""Every page file of a wiki clone, in any folder."""
````

Before: `return sorted(`

## Line 140

````python
"""The file of a wiki page, in whichever folder it is, or None."""
````

Before: `return next((p for p in wiki_pages(wiki) if p.stem == page), None)`

## Line 150

````python
"""The wiki folder of a history page: a design document's day folder, or history/."""
````

Before: `if re.fullmatch(NAME, page):`

## Line 157

````python
"""The file to write a history page to; removes a copy of it in another folder."""
````

Before: `target = wiki / history_folder(page) / f"{page}.md"`

## Line 167

````python
"""Moves history pages that are not in their folder there; returns their names.

    The hand-kept design index of before 2026-12 is removed: the publisher generates it.
    """
````

Before: `moved = []`

## Line 220

````python
"""A link's target as a path from the root, or None when it leaves the repository."""
````

Before: `joined = posixpath.normpath(posixpath.join(posixpath.dirname(source), target_path))`

## Line 228

````python
"""github.com blob URLs of pages that a known wiki has become wiki URLs."""
````

Before: `def replace(match: re.Match[str]) -> str:`

## Line 240

````python
"""A link target of the Markdown file source, rewritten.

    Designs in a known wiki become wiki URLs. With pin, every other relative target
    becomes a github.com URL at the commit of the repository it lies in.
    """
````

Before: `if target.startswith(SCHEMES):`

## Line 264

````python
"""Link targets and URLs in prose; fenced blocks and code spans stay as written."""
````

Before: `out: list[str] = []`

## Line 297

````python
"""Paths from the root and URLs in a file that is not Markdown, such as a code comment."""
````

Before: `def replace(match: re.Match[str]) -> str:`

## Line 307

````python
"""Tracked regular files; submodules and symbolic links are left out."""
````

Before: `files = []`

## Line 319

````python
"""Rewrite every link to a design in a known wiki; returns the changed paths."""
````

Before: `changed = []`

## Line 325

````python
# Any dated Markdown name can be a design, also a sibling's relative link.
````

Before: `if b"\0" in data or not MAYBE_LINK.search(data):`

## Line 344

````python
"""A repository Markdown file as a wiki page, with a line naming where it came from."""
````

Before: `body = rewrite_markdown(context, source, text, pin=True)`
