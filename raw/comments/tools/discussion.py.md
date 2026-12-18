# Comments of tools/discussion.py

Raw material, not published: the comments removed from `tools/discussion.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 46

````python
# What a discussion's text may hold, as the agent knows GitHub (an issue's text holds 65,536
````

Before: `DISCUSSION_TEXT_LIMIT = 60_000`

## Line 47

````python
# characters); a longer release text gets a discussion of its short text.
````

Before: `DISCUSSION_TEXT_LIMIT = 60_000`

## Line 49

````python
# The line `announce` adds to a release's text when it opened the discussion itself.
````

Before: `RELEASE_LINK_MARK = "**Discussion:**"`

## Line 54

````python
"""GitHub refused a call, or what was asked for does not exist."""
````

Before: `class GitHub:`

## Line 58

````python
"""REST and GraphQL with one token."""
````

Before: `def __init__(self, token: str) -> None:`

## Line 120

````python
"""The repository's node ID and its discussion categories."""
````

Before: `owner, name = split_repo(repo)`

## Line 127

````python
"""The category named `wanted`, by name or slug and in any case; Refused lists the others."""
````

Before: `for node in nodes:`

## Line 136

````python
"""A discussion's number, given as itself or as the tag of the release that links it."""
````

Before: `if target.isdigit():`

## Line 149

````python
"""The text as written, and a line that names the run that posted it."""
````

Before: `body = body.rstrip()`

## Line 177

````python
"""Gives the release of `tag` its discussion and returns the discussion's link."""
````

Before: `release = github.rest(f"repos/{repo}/releases/tags/{tag}")`

## Line 189

````python
# GitHub opens the discussion with the release's text and links it from the release.
````

Before: `updated = github.rest(f"repos/{repo}/releases/{release['id']}", {"discussion_category_name": category}, "PATCH")`

## Line 201

````python
"""Equal apart from line endings and trailing white space, which GitHub may change."""
````

Before: `return left.replace("\r\n", "\n").rstrip() == right.replace("\r\n", "\n").rstrip()`

## Line 206

````python
"""Gives the discussion the release links the release's title and text, where they differ.

    GitHub copies a release's title and text into its discussion once, when it opens it; a
    release made by hand gets its text later, from the release workflow (SMB-M87/Kinetra-Lab#764).
    A text too long for a discussion, or an empty one, is left as it is.
    """
````

Before: `text = release.get("body") or ""`

## Line 249

````python
# Nothing here may fail a release: an unreadable file or an answer of another shape
````

Before: `try:`

## Line 250

````python
# warns like a refusal.
````

Before: `try:`
