# Comments of tools/check_copies.py

Raw material, not published: the comments removed from `tools/check_copies.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 44

````python
# hits listed per name; the rest are counted
````

Before: `@dataclass`

## Line 49

````python
"""One removed name: what it is, where it left, and how its copies read."""
````

Before: `kind: str`

## Line 58

````python
# errors="replace": an undecodable byte, as in a binary file or a text file that is not
````

Before: `result = subprocess.run(`

## Line 59

````python
# UTF-8, becomes a replacement character instead of stopping the check.
````

Before: `result = subprocess.run(`

## Line 87

````python
"""Job ids directly under a workflow's top-level ``jobs:`` key."""
````

Before: `ids, inside = set(), False`

## Line 100

````python
"""Inline code spans outside fenced blocks."""
````

Before: `spans, fence = set(), None`

## Line 138

````python
"""Every name some changed file had at the merge base and no longer has."""
````

Before: `removed: dict[tuple[str, str], Removed] = {}`

## Line 148

````python
# A NUL byte marks a binary file, such as a deleted video: its decoded bytes would
````

Before: `if not before or "\0" in before:`

## Line 149

````python
# only produce chance matches, like a "-D" flag in a run of random characters.
````

Before: `if not before or "\0" in before:`
