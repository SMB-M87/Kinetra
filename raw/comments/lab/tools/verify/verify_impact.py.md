# Comments of tools/verify/verify_impact.py

Raw material, not published: the comments removed from `tools/verify/verify_impact.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 42

````python
"""A table or pattern file that cannot be read."""
````

Before: `@dataclass(frozen=True)`

## Line 67

````python
"""One changed path and what it calls for."""
````

Before: `path: str`

## Line 104

````python
"""`*` within a directory, `**` across directories, `?` one character."""
````

Before: `out = []`

## Line 134

````python
"""Split a Markdown table line on `|`, keeping `\\|` as a literal pipe."""
````

Before: `body = line.strip()`

## Line 143

````python
"""Parse the one table whose header is HEADER."""
````

Before: `lines = text.splitlines()`

## Line 185

````python
"""The build-free regexes of needs_build.sh, as `name='(...)'` lines."""
````

Before: `patterns = {}`

## Line 197

````python
"""A moved Kinetra pointer: its range, or why it could not be read."""
````

Before: `old: str`

## Line 247

````python
# Lab's own rows can name Kinetra paths that a Lab test reads, such as its README.
````

Before: `lab = [row for row in rows if row.applies(f"{KINETRA}/{kpath}")]`

## Line 269

````python
# The option that runs an optional command, such as "--graphics"; empty when it always runs.
````

Before: `optional: str = ""`

## Line 286

````python
# A fuzz build needs Clang with libFuzzer, so the fuzz preset runs only when asked.
````

Before: `skipped = "--fuzz" if preset == "fuzz" and not fuzz else ""`

## Line 340

````python
"""Committed, uncommitted and untracked paths, both sides of a rename."""
````

Before: `committed = git("diff", "--no-renames", "--name-only", merge_base, "HEAD")`

## Line 399

````python
# Tests of a build that failed would only repeat the failure.
````

Before: `break`

## Line 454

````python
# The plan piped into head or less that closed early.
````

Before: `sys.exit(0)`
