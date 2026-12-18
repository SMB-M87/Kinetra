# Comments of tools/prune_branches.py

Raw material, not published: the comments removed from `tools/prune_branches.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 43

````python
"""GitHub refused a call."""
````

Before: `class GitHub:`

## Line 47

````python
"""REST with one token. ``get`` answers None for a 404."""
````

Before: `def __init__(self, token: str) -> None:`

## Line 77

````python
"""Every page of a list."""
````

Before: `items: list = []`

## Line 90

````python
"""A branch name as one path segment; ``/`` in it is kept, as the refs routes expect."""
````

Before: `return urllib.parse.quote(branch, safe="/")`

## Line 99

````python
"""Whether to delete one branch, and why. ``compare`` is GitHub's answer to
    ``compare/<default>...<branch>``, or None when there is no common ancestor. ``guards`` maps
    the branches an open pull request uses to the reason they are kept."""
````

Before: `name = branch["name"]`

## Line 125

````python
"""Deletes (or in a dry run names) the empty branches; answers their names."""
````

Before: `now = now or datetime.now(timezone.utc)`

## Line 132

````python
# A pull request from a fork has a head of the same name in another repository: only this
````

Before: `guards: dict[str, str] = {}`

## Line 133

````python
# repository's own heads guard a branch. GitHub keeps the owner's and name's case, which
````

Before: `guards: dict[str, str] = {}`

## Line 134

````python
# --repo need not match. A base is always in this repository: a stacked pull request's base
````

Before: `guards: dict[str, str] = {}`

## Line 135

````python
# is a branch that a merge must still find.
````

Before: `guards: dict[str, str] = {}`
