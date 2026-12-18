# Comments of tools/progress/main_page.py

Raw material, not published: the comments removed from `tools/progress/main_page.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 32

````python
# Shown until the first key, click or touch elsewhere, as head.html's "What is new", so that it
````

Before: `SHOW_UNTIL_FIRST_INPUT = """<script>`

## Line 33

````python
# never covers a lab; not when the query opens a lab directly (?arg=...).
````

Before: `SHOW_UNTIL_FIRST_INPUT = """<script>`

## Line 53

````python
"""A page or a value that this script refuses to stamp."""
````

Before: `def check_commit(commit: str) -> str:`

## Line 63

````python
"""GitHub's time of a run, such as 2026-12-18T12:37:05Z, in UTC."""
````

Before: `if not re.fullmatch(r"\d{4}-\d\d-\d\dT\d\d:\d\d:\d\dZ", built):`

## Line 68

````python
# the form is right, the date is not, such as 2026-02-30
````

Before: `raise PageError(f"not a real time: {built!r}") from error`

## Line 73

````python
"""A JavaScript string literal of `text` that is safe inside a <script> element."""
````

Before: `escaped = text.replace("\\", "\\\\").replace("'", "\\'").replace("<", "\\x3c")`

## Line 79

````python
"""The page with the commit and the time in its title and in its badge."""
````

Before: `short = commit[:7]`

## Line 96

````python
"""Stamps site/index.html; raises PageError and changes nothing when the page or a value is
    not as expected."""
````

Before: `commit = check_commit(commit)`
