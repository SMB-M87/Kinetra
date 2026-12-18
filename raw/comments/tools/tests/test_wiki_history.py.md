# Comments of tools/tests/test_wiki_history.py

Raw material, not published: the comments removed from `tools/tests/test_wiki_history.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests of tools/wiki_history.py on temporary repositories; no network.

Run: python3 -m unittest discover -s tools/tests
The fixtures' dated pages are dated 2000 and the others start with Fixture-, so a relink
of this repository never matches them.
"""
````

Before: `from __future__ import annotations`

## Line 23

````python
# dataclasses look their module up by name
````

Before: `spec.loader.exec_module(wiki_history)`

## Line 190

````python
# The engine's old design is in its wiki; a missing one is not.
````

Before: `sub_sha = "c" * 40`

## Line 225

````python
# The layouts before the day folders: pages next to Home, or flat in design/.
````

Before: `(self.engine_wiki / "2000-01-01-top.md").write_text("# Top\n")`

## Line 247

````python
"""The wiki-history workflow runs after the wiki branch's Docs check and publishes its pages (#436)."""
````

Before: `def test_the_workflow_names_the_docs_branch_of_wiki_publish(self) -> None:`

## Line 256

````python
# A push to the wiki branch runs only the workflows on that branch, so push names main alone.
````

Before: `self.assertEqual(re.findall(r"branches: \[([^\]]*)\]", push), ["main"])`

## Line 264

````python
# Only a passed check of a push publishes, and with main's tools.
````

Before: `self.assertIn("github.event.workflow_run.conclusion == 'success'", workflow)`
