# Comments of tools/tests/test_merge_pr.py

Raw material, not published: the comments removed from `tools/tests/test_merge_pr.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests for tools/merge_pr.py: the effort line, the placeholder, the checks and a merge against a
fake GitHub; no network.

Run: python3 -B -m unittest discover -s tools/tests -p test_merge_pr.py
"""
````

Before: `from __future__ import annotations`

## Line 32

````python
"""record_after: the check-run reads after a PATCH until the record run it starts ends;
        None starts no run."""
````

Before: `self.pull = {"state": "open", "merged": False, "head": {"sha": SHA}, "mergeable": True,`

## Line 144

````python
"""The effort line edits the description, which starts a new record run (#361)."""
````

Before: `def test_waits_for_the_new_record_run_and_merges(self):`

## Line 199

````python
"""A red main stops the next merge until its repair merges (SMB-M87/Kinetra#429)."""
````

Before: `def fake(self, body: str = BODY, runs: list[dict] | None = None, issues: list[dict] | None = None,`

## Line 262

````python
"""A fake that answers the issue list as GitHub does: by its state and creator filters."""
````

Before: `def __call__(self, method: str, path: str, fields: dict | None = None) -> object:`

## Line 277

````python
"""The tester's cases for SMB-M87/Kinetra#429, from the issue and the tool's README."""
````

Before: `def fake(self, body: str = BODY, runs: list[dict] | None = None, issues: list[dict] | None = None,`

## Line 315

````python
# GitHub links a closing keyword followed by the issue's URL as well.
````

Before: `body = BODY.replace("Closes #1", f"Closes https://github.com/{REPO}/issues/970")`

## Line 376

````python
# Tester view (SMB-M87/Kinetra#430): --role tester --model lands in the description's block.
````

Before: `fake = FakeGitHub()`
