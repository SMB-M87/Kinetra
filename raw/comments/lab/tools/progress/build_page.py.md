# Comments of tools/progress/build_page.py

Raw material, not published: the comments removed from `tools/progress/build_page.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 37

````python
# Lab's pointer-only pull requests, opened by Kinetra's lab-pointer workflow: the page shows the
````

Before: `POINTER_BRANCH = re.compile(r" from \S+/chore/kinetra-pointer\S*$")`

## Line 38

````python
# Kinetra pull requests they bring in instead.
````

Before: `POINTER_BRANCH = re.compile(r" from \S+/chore/kinetra-pointer\S*$")`

## Line 40

````python
# Closing references such as "Closes #5", "Part of SMB-M87/Kinetra#1, #2." or the template's bare
````

Before: `_REFERENCES = (r"(Closes|Fixes|Resolves|Part of)\s*([\w./-]*#\d*(\s*(,|and)\s*[\w./-]*#\d+)*)?")`

## Line 41

````python
# "Closes #": a line of nothing else is dropped, a line with prose behind them keeps the prose.
````

Before: `_REFERENCES = (r"(Closes|Fixes|Resolves|Part of)\s*([\w./-]*#\d*(\s*(,|and)\s*[\w./-]*#\d+)*)?")`

## Line 50

````python
"""One pull request merged into a repository's main, as its first-parent history shows it."""
````

Before: `repo: str`

## Line 59

````python
"""What the page shows of one merged pull request."""
````

Before: `repo: str`

## Line 71

````python
"""A GIF of a docs/media/ folder, with when a commit last changed it."""
````

Before: `path: Path`

## Line 79

````python
"""Its file name on the page; Kinetra's clips start with kinetra-, so names never clash."""
````

Before: `return ("kinetra-" if self.path.parts[0] == "external" else "") + self.path.name`

## Line 85

````python
"""An earlier version: its tag, the date of its commit and how many pull requests it took in."""
````

Before: `tag: str`

## Line 93

````python
# core.quotePath=false: a file name with non-ASCII letters comes out as it is, not quoted.
````

Before: `return subprocess.run(["git", "-C", str(repo), "-c", "core.quotePath=false", *args],`

## Line 99

````python
"""An ISO 8601 time as an aware datetime, so that times with different UTC offsets compare
    by the moment they name, not as text."""
````

Before: `try:`

## Line 109

````python
"""The version tags that HEAD contains, newest first."""
````

Before: `tags = git(root, "tag", "--merged", "HEAD", "--sort=-v:refname", "--list", "v*").split()`

## Line 115

````python
"""The pull requests merged into `repo` from `base` (excluded) to `head`, newest first."""
````

Before: `span = f"{base}..{head}" if base else head`

## Line 127

````python
"""The Kinetra commit that Lab's `revision` points at, or None before the submodule."""
````

Before: `try:`

## Line 135

````python
"""Lab's merges and Kinetra's merges over the range Lab's pointer moved, newest first."""
````

Before: `found = merges(root, LAB_REPO, base, head)`

## Line 145

````python
"""The text under `## <heading>` up to the next level-two heading, or None."""
````

Before: `match = re.search(rf"^##\s+{re.escape(heading)}\s*$(.*?)(?=^##\s|\Z)", body,`

## Line 152

````python
"""The paragraphs of `markdown` as plain text: no comments, code, tables, headings,
    images, list markers, emphasis, or link targets; and no closing lines such as Closes #1."""
````

Before: `text = re.sub(r"<!--.*?-->", "", markdown, flags=re.DOTALL)`

## Line 176

````python
# Emphasis only outside code spans, so that snake_case names keep their underscores.
````

Before: `parts = re.split(r"'([^']*)'", paragraph)`

## Line 187

````python
"""Two or three sentences on what and why: from the description's What and why, else from
    its first paragraphs; at most SENTENCES sentences and about SUMMARY_CHARACTERS characters."""
````

Before: `body = body or ""`

## Line 210

````python
"""A pull request from GitHub through gh api."""
````

Before: `out = subprocess.run(["gh", "api", f"repos/{repo}/pulls/{number}"], check=True,`

## Line 222

````python
# One unreadable pull request costs its text, not the page.
````

Before: `print(f"::warning title=Pull request not read::{merge.repo}#{merge.number}: {error}",`

## Line 234

````python
"""The GIFs of `repo`'s docs/media/ that still exist, by the last commit that changed them,
    newest first; `new` when that commit came after `since`."""
````

Before: `seen, found = set(), []`

## Line 267

````python
"""One entry per version tag, each with the merges since the tag before it."""
````

Before: `made = []`

## Line 277

````python
"""`2026-12-11T21:37:00Z` as `11 Dec 2026`."""
````

Before: `try:`

## Line 340

````python
# Only when site.yml put main's report at /coverage/, so the link is never dead.
````

Before: `+ ('<a href="../coverage/">Test coverage</a>' if coverage else "")`

## Line 342

````python
# Only when site.yml built the experiment history at /bench/.
````

Before: `+ ('<a href="../bench/">Experiment results</a>' if bench else "")`

## Line 383

````python
"""Writes index.html and clips/ into `out` (both replaced) and returns the page's path.
    `coverage` links the coverage report, which the site then has at /coverage/, and `bench`
    the experiment history at /bench/."""
````

Before: `tags = versions(root)`

## Line 393

````python
# Only what this script writes is replaced, so a mistyped --out loses nothing else.
````

Before: `shutil.rmtree(out / "clips", ignore_errors=True)`
