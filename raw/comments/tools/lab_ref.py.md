# Comments of tools/lab_ref.py

Raw material, not published: the comments removed from `tools/lab_ref.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 36

````python
# The branch of tools/lab_pointer.sh: its description lists the Kinetra pull requests it brings,
````

Before: `POINTER_BRANCH = "chore/kinetra-pointer"`

## Line 37

````python
# but it is a pointer move, not a fix that belongs to one of them.
````

Before: `POINTER_BRANCH = "chore/kinetra-pointer"`

## Line 46

````python
"""One GET on the REST API; the decoded JSON."""
````

Before: `request = urllib.request.Request(f"https://api.github.com/{path}")`

## Line 57

````python
"""Whether a description links Kinetra pull request `number`: `SMB-M87/Kinetra#n`,
    `Kinetra#n` or its URL. `Kinetra-Lab#n` and `#n` alone are Lab's own numbers."""
````

Before: `owner, name = kinetra.split("/")`

## Line 66

````python
"""Every item of a listing, page by page: `--paginate` style without gh."""
````

Before: `items: list = []`

## Line 80

````python
"""The pull request a commit on main merged, or None for a direct push."""
````

Before: `pulls = api(f"repos/{kinetra}/commits/{sha}/pulls")`

## Line 89

````python
"""Open Lab pull requests from Lab's own branches that link Kinetra pull request `number`
    and move the pointer, newest first. A fork's pull request is never built: see the top."""
````

Before: `found = []`

## Line 106

````python
"""The Lab ref to build: the newest paired Lab pull request, else Lab main."""
````

Before: `result = {"ref": "main", "pull": "", "kinetra_pr": ""}`

## Line 119

````python
# noqa: BLE001 - any read failure falls back to Lab main
````

Before: `note(f"::warning title=Lab pull requests not read::{error}; building Lab main.")`
