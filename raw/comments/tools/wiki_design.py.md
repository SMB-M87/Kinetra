# Comments of tools/wiki_design.py

Raw material, not published: the comments removed from `tools/wiki_design.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 34

````python
# no __pycache__ in the checkout
````

Before: `SINCE = "2026-12-01T11:00:00Z"`

## Line 35

````python
# noqa: E402  (a sibling script, not a package)
````

Before: `SINCE = "2026-12-01T11:00:00Z"`

## Line 37

````python
# Pull requests merged before this had a design document in the repository instead.
````

Before: `SINCE = "2026-12-01T11:00:00Z"`

## Line 39

````python
# Branches of the pull requests that workflows open; their description is no plan.
````

Before: `BOT_BRANCHES = {"chore/wiki-history", "chore/kinetra-pointer"}`

## Line 47

````python
"""A design document page of the wiki: a design document of before 2026-12 or a pull request."""
````

Before: `name: str`

## Line 52

````python
# "#123" with its URL as a link, or ""
````

Before: `@property`

## Line 86

````python
"""Writes a page for each merged pull request without one; returns the new page names."""
````

Before: `have = {path.stem for path in history.wiki_pages(wiki)}`

## Line 106

````python
"""Every design document page of the wiki, newest first."""
````

Before: `found = []`

## Line 154

````python
"""The index pages, by path in the wiki; each starts with the line ``mark``."""
````

Before: `all_designs = designs(wiki)`

## Line 210

````python
"""The sidebar's design lines: the index, then each month, newest first."""
````

Before: `months = group(designs(wiki), lambda d: str(d.day)[:7])`
