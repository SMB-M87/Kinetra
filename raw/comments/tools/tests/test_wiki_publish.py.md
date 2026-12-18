# Comments of tools/tests/test_wiki_publish.py

Raw material, not published: the comments removed from `tools/tests/test_wiki_publish.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests of tools/wiki_publish.py on temporary repositories and wiki clones; no network.

Run: python3 -m unittest discover -s tools/tests
As in test_wiki_history.py, fixture designs are dated 2000 and outbox pages start with
Fixture-, so a relink of this repository never matches them.
"""
````

Before: `from __future__ import annotations`

## Line 21

````python
# noqa: E402  (shared fixtures)
````

Before: `TOOL = Path(__file__).resolve().parents[1] / "wiki_publish.py"`

## Line 135

````python
# The wiki before its first publication: history next to Home, and an old page.
````

Before: `(self.wiki / "Home.md").write_text("Welcome\n")`

## Line 192

````python
# History pages move into their day folder unchanged; the hand-kept index is replaced.
````

Before: `self.assertEqual((self.wiki / "design/2000-01/2000-01-01/2000-01-01-first.md").read_text(), "# First\n\nStatus: implemented\n")`

## Line 308

````python
"""export writes the wiki branch; publish --docs mirrors it beside the files that stay on main."""
````

Before: `def setUp(self) -> None:`

## Line 382

````python
# A page of the wiki branch is copied as it is, under a banner that sends edits there.
````

Before: `lines = (after / "guides/Architecture.md").read_text().splitlines()`

## Line 387

````python
# The files that stay on main are still published from it; the record pages stay.
````

Before: `self.assertIn("Edit it there", (after / "skills/Skill-x-steps.md").read_text())`

## Line 408

````python
# Only the banner changes: it names the page's new path on the branch.
````

Before: `self.assertIn("1 pages written and 0 removed", out)`

## Line 425

````python
# A page at the branch's root still takes its sidebar section's folder.
````

Before: `self.assertTrue((wiki / "guides/Architecture.md").is_file())`

## Line 429

````python
# Tester's case (#437): the wiki branch lists Engine first in its sidebar, as it does since #487.
````

Before: `(self.docs / "_Sidebar.md").write_text(`

## Line 443

````python
# A page at the branch's root under Engine goes to the Engine folder, not the wiki's root.
````

Before: `self.assertTrue((wiki / "engine/Sim.md").is_file())`

## Line 473

````python
"""Tester's cases: the branch export writes passes its own docs check, and main keeps no page that moves (#436)."""
````

Before: `def test_an_exported_branch_passes_the_docs_check(self) -> None:`

## Line 488

````python
# CONTRIBUTING.md stays as GitHub's community file, a paragraph and a link; its page is the branch's.
````

Before: `self.assertEqual(moving, ["CONTRIBUTING.md"])`

## Line 493

````python
# Tester's case (#437): the 17 pages #487 renamed keep only a stub under moved/ on the wiki
````

Before: `moved = (`

## Line 494

````python
# branch; main links their new names, also in a link built from github.repository. A whole-name match, so Engine-runtime is no hit.
````

Before: `moved = (`
