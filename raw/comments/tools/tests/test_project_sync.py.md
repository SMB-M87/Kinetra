# Comments of tools/tests/test_project_sync.py

Raw material, not published: the comments removed from `tools/tests/test_project_sync.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests of tools/project_sync.py against a board and repositories held in memory; no network.

Run: python3 -m unittest discover -s tools/tests
"""
````

Before: `from __future__ import annotations`

## Line 95

````python
# done in the sprint
````

Before: `self.assertEqual(horizon(issue(1, "next", milestone="v0.4.0")), "Next version")`

## Line 132

````python
# SMB-M87/Kinetra#302: no number twice in the sprint, Done first, then Now, then Next.
````

Before: `sprint = lambda number, label="next", **extra: issue(number, label, milestone="v0.3.0", description="1. #6\n2. #5\n3. #4\n4. #3", **extra)`

## Line 140

````python
# SMB-M87/Kinetra#476: the latest finished work tops Done under the board's one ascending sort.
````

Before: `listing = "1. #2\n2. #4\n3. #6\n4. #5"`

## Line 141

````python
# The list names closed #2 and #4 first; Done ignores it and goes by closing time, a tie by key.
````

Before: `listing = "1. #2\n2. #4\n3. #6\n4. #5"`

## Line 158

````python
# Without the closed issues, Now and Next keep their relative order; with them, they only move up by Done's size.
````

Before: `without = project_sync.orders(open_issues, "v0.3.0")`

## Line 167

````python
# #3 closed after #2, so it takes 1 and #2 moves down; Next's #1 keeps 3.
````

Before: `self.assertEqual(project_sync.plan(issues, items), [Action("set", "Engine#2", "2", "Order"), Action("set", "Engine#3", "Done", "Status"),`

## Line 180

````python
# SMB-M87/Kinetra#476: Done is the closed issues, not every issue that carries a closing time.
````

Before: `listing = "1. #2\n2. #1"`

## Line 181

````python
# A reopened issue still in step with the list ranks by the list in Now, not by when it once closed.
````

Before: `listing = "1. #2\n2. #1"`

## Line 189

````python
# Issues closed in the same second (one pull request closing several) keep a fixed order: by key, #9 before #10.
````

Before: `same = "2026-12-12T08:00:00Z"`

## Line 307

````python
# Lab's releases as the REST API lists them, newest first, with a draft that has no time yet.
````

Before: `RELEASES = [{"tag_name": "untagged-1", "draft": True, "prerelease": False, "published_at": None},`

## Line 326

````python
# Kinetra-Lab#578: milestone v0.2.0, closed after v0.2.0 was published.
````

Before: `self.assertEqual(project_sync.release_of(issue(578, state="closed", milestone="v0.2.0", closed="2026-12-06T00:00:00Z"), self.released), "v0.2.0")`

## Line 331

````python
# Milestone v0.3.0 has no release yet; v0.2.1 is a preview published while it is open.
````

Before: `self.assertEqual(project_sync.release_of(issue(1, state="closed", milestone="v0.3.0", closed="2026-12-06T00:00:00Z"), self.released), "v0.2.1 (preview)")`

## Line 365

````python
"""A board and two repositories in memory, with the calls project_sync makes."""
````

Before: `def __init__(self, options: tuple[str, ...], issues: dict[str, list[dict]], items: list[dict], horizon: tuple[str, ...] | None = None,`

## Line 369

````python
# Options by field id: F1 is Status, F2 is Horizon when the board has it.
````

Before: `self.fields = {"F1": ("Status", {name: f"o-{name}" for name in options})}`

## Line 373

````python
# the number field Order
````

Before: `self.releases = RELEASES`

## Line 375

````python
# more fields, as the board describes them
````

Before: `self.issues = issues`

## Line 377

````python
# {"id", "repo", "number", "closed", "status", "horizon"}
````

Before: `self.writes: list[tuple] = []`

## Line 431

````python
# an item whose option is gone loses its value
````

Before: `entry[attribute] = entry.get(attribute) if entry.get(attribute) in options else None`

## Line 466

````python
# closed #7 comes first in Done, then the listed #9 in Next
````

Before: `RELEASED = {"Engine#7": "v0.2.0", "Engine#5": "v0.1.0"}`

## Line 467

````python
# both closed on 2026-12-04; #5 in the published v0.1.0
````

Before: `def setUp(self):`

## Line 512

````python
# a pull request is no item
````

Before: `def test_sync_brings_the_board_in_step_and_a_second_run_writes_nothing(self):`

## Line 534

````python
# SMB-M87/Kinetra#476's check after the merge reads the run's board table: the newest closed sprint item has the
````

Before: `listing = "1. #1\n2. #2\n3. #3\n4. #4"`

## Line 535

````python
# lowest Order in Done, whatever the list says, and the open item follows Done. A second sync writes nothing.
````

Before: `listing = "1. #1\n2. #2\n3. #3\n4. #4"`

## Line 549

````python
# Done's rows run newest closed first
````

Before: `self.assertLess(rows[1], rows[2])`

## Line 589

````python
# no field Release is made, so the options come first
````

Before: `status, text = self.run_mode(board, "sync")`

## Line 625

````python
# the closed board does not count
````

Before: `self.assertEqual(status, 1)`

## Line 641

````python
"""What starts the workflow (#435): a round of label changes starts no run of its own."""
````

Before: `def setUp(self):`

## Line 645

````python
# YAML 1.1 reads the key `on` as True.
````

Before: `self.on = workflow.get("on", workflow.get(True))`
