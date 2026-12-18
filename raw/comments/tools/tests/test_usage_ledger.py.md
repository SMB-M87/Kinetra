# Comments of tools/tests/test_usage_ledger.py

Raw material, not published: the comments removed from `tools/tests/test_usage_ledger.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests for tools/usage_ledger.py: parsing, the author filter, the ledger, the differences, the
totals, the limit windows, the ratio, the page, and collecting against a fake GitHub (the review
batches and the budget guard); no network.

Run: python3 -B -m unittest discover -s tools/tests -p test_usage_ledger.py
"""
````

Before: `from __future__ import annotations`

## Line 50

````python
# The layout of https://github.com/SMB-M87/Kinetra/wiki/Work-github#the-effort-line since 2026-12-09: Sessions, Effort, block; the tool adds its footer.
````

Before: `body = ("text\n\nSessions: [worker](https://claude.ai/code/s1) · [orchestrator](https://claude.ai/code/s0)\n"`

## Line 57

````python
# The old layout, before 2026-12-09: line and block above a typed rule, footer last.
````

Before: `body = ("text\n\n_Effort (...): ..., as measured at 21:40 UTC_\n" + post_block("s1", 2.0, 10, "2026-12-09T21:40:00Z")`

## Line 65

````python
# no usd
````

Before: `'<!-- kinetra-usage {"kind":"other","at":"x"} -->',`

## Line 66

````python
# no week_pct
````

Before: `'<!-- kinetra-usage {"kind":"other","at":"x"} -->',`

## Line 99

````python
# The post was edited: its rows are replaced, not added to.
````

Before: `self.assertEqual(ledger.replace(post("https://x/1", post_block("a", 1.0, 10, "2026-01-01T00:00:00Z"))), 1)`

## Line 132

````python
# The worker's block, quoted at the merge, and quoted again: costs once.
````

Before: `(post_block("w1", 5.0, 3250, "2026-12-09T10:40:00Z"), 2, ""),`

## Line 137

````python
# weekly reset
````

Before: `)`

## Line 165

````python
# 30 dollars bought 6500 + 6500 + 3250 tokens = 25 pages, for 2%.
````

Before: `self.assertAlmostEqual(fit["per_100_pages"], 2 / 25 * 100)`

## Line 204

````python
"""The roles, the model, the findings and the subagents (SMB-M87/Kinetra#430, #447)."""
````

Before: `def test_new_roles_are_known(self):`

## Line 267

````python
"""Tester cases for SMB-M87/Kinetra#430: what the block's keys promise, the page per role and per
    pull request, and the blocks from before the change."""
````

Before: `def costs(self, *posts: tuple[str, int]) -> list[dict]:`

## Line 299

````python
# One tester session across two sprints: each sprint gets the cost posted on its own places.
````

Before: `ledger.replace(post("https://x/a", role_block("t", "tester", 1.0, "2026-12-18T10:00:00Z", found=2), number=5))`

## Line 377

````python
# --- Collecting against a fake GitHub ------------------------------------------------------
````

Before: `class Answer:`

## Line 381

````python
"""A fake HTTP answer: a JSON body and rate limit headers."""
````

Before: `def __init__(self, body: object, remaining: int, resource: str, link: str = "") -> None:`

## Line 408

````python
"""Answers the REST lists empty and the GraphQL queries from `pull_pages`; counts down budgets."""
````

Before: `def __init__(self, pull_pages: list[list[dict]], more_reviews: list[dict] | None = None, rest: int = 900, graphql: int = 4000) -> None:`

## Line 458

````python
# Three REST lists; then the first batch, the rest of #9's reviews, the second batch
````

Before: `self.assertEqual(github.calls, {"core": 3, "graphql": 4})`

## Line 459

````python
# (whose #7 is older than `since`, so no third), and the discussions.
````

Before: `self.assertEqual(github.calls, {"core": 3, "graphql": 4})`

## Line 468

````python
# GraphQL is one call above the reserve: the first batch is read, the second is not.
````

Before: `pages = [[pull(9, "2026-12-09T12:00:00Z", [review("https://x/r9", block)])],`
