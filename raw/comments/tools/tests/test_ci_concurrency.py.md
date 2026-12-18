# Comments of tools/tests/test_ci_concurrency.py

Raw material, not published: the comments removed from `tools/tests/test_ci_concurrency.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests of the concurrency group of .github/workflows/ci.yml (SMB-M87/Kinetra#394).

Every run on main must finish: two runs on main never share a group, so neither cancels the
other. Runs of one pull request do share a group, so a newer push cancels the run before it,
and they never share one with a run on main or of another pull request. The tests evaluate the
workflow's own ``concurrency.group`` expression with a small evaluator of GitHub's expression
language, so they hold for any expression that keeps that behaviour.

Run: python3 -B -m unittest discover -s tools/tests -p test_ci_concurrency.py
"""
````

Before: `from __future__ import annotations`

## Line 58

````python
# GitHub compares strings case-insensitively, and other values after coercing to number.
````

Before: `if isinstance(left, str) and isinstance(right, str):`

## Line 65

````python
"""A recursive-descent evaluator of the subset of GitHub's expressions that a
    concurrency group uses: literals, context lookups, !, ==, !=, &&, ||, () and format()."""
````

Before: `def __init__(self, text: str, context: dict) -> None:`

## Line 158

````python
"""Renders a value with ${{ }} parts the way the runner does."""
````

Before: `return re.sub(`

## Line 224

````python
# Also a pull request whose branch is called main, from a fork.
````

Before: `for branch in ("feature/x", "main"):`

## Line 230

````python
# Groups are shared across the repository's workflows: another workflow's group must not
````

Before: `for context in (push_to_main("5001"), pull_request(7, "5002")):`

## Line 231

````python
# collide with CI's.
````

Before: `for context in (push_to_main("5001"), pull_request(7, "5002")):`

## Line 239

````python
# The pull request says the tidy base of a manual run is not needed because ci.yml has no
````

Before: `triggers = self.workflow.get("on", self.workflow.get(True))`

## Line 240

````python
# workflow_dispatch and no clang-tidy job (#394). A trigger added later must revisit the
````

Before: `triggers = self.workflow.get("on", self.workflow.get(True))`

## Line 241

````python
# concurrency group and that base, so this test names it.
````

Before: `triggers = self.workflow.get("on", self.workflow.get(True))`
