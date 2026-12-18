# Comments of tools/check_record.py

Raw material, not published: the comments removed from `tools/check_record.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````python
"""Checks that a pull request carries a complete record before it merges (SMB-M87/Kinetra#230).

Usage:
  check_record.py --event PATH                     # in CI: the pull_request event payload
  check_record.py --body FILE [--range A..B]       # locally, before opening or updating a PR

The description is the record of a change and becomes its design page in the wiki
(https://github.com/SMB-M87/Kinetra/wiki/Work-workflow#the-pull-request-description). It fails the check when a required section is
missing or empty: ``## What and why``, ``## Verification`` and ``## Review notes``, and with a
``## Problem`` also ``## Decisions`` and ``## Test plan``. Headings inside HTML comments and fenced
code do not count, so the template left unfilled fails. The effort line is not checked: the
placeholder ``Effort: counted by the orchestrator at the merge`` passes.

It warns, without failing, for each commit whose ``Co-Authored-By:`` names an agent but which has
no session trailer (``Claude-Session:`` or another ``*-Session:``), and for agent commits in a
pull request whose ``## Review notes`` have no ``Sessions:`` line (https://github.com/SMB-M87/Kinetra/wiki/Work-github#tracing-the-work-of-agents).
In GitHub Actions the findings become annotations; with ``$GITHUB_STEP_SUMMARY`` set they also go
into the run's summary.

Pull requests the automation opens pass untouched: Dependabot's, and the branches
``chore/kinetra-pointer`` (lab-pointer) and ``chore/wiki-history`` (wiki-history).

Exit status: 0 complete (warnings allowed) or skipped, 1 incomplete, 2 invalid arguments.
"""
````

Before: `from __future__ import annotations`

## Line 44

````python
# Words in a Co-Authored-By trailer that name an agent rather than a person.
````

Before: `AGENT_WORDS = ("claude", "anthropic", "copilot", "codex", "openai", "cursor", "devin", "gemini")`

## Line 51

````python
# Searched in the Review notes only, where the template puts it and the warning says.
````

Before: `SESSIONS_LINE = re.compile(r"^\s*Sessions:", re.MULTILINE)`

## Line 69

````python
"""The level-2 sections of a Markdown body, by heading, with their text stripped.

    HTML comments are removed first and headings inside fenced code are ignored. A repeated
    heading adds to the same section; a ``###`` heading belongs to the section above it.
    """
````

Before: `found: dict[str, list[str]] = {}`

## Line 95

````python
"""The text without its fenced code blocks, fences included."""
````

Before: `kept: list[str] = []`

## Line 111

````python
"""What the description lacks, one line per missing or empty section."""
````

Before: `parts = sections(body)`

## Line 127

````python
"""The trailers of a commit message: the ``Key: value`` lines of its last paragraph."""
````

Before: `paragraphs = [p for p in re.split(r"\n\s*\n", message.strip()) if p.strip()]`

## Line 162

````python
"""Why a pull request opened by the automation is not checked; None for any other."""
````

Before: `if author == "dependabot[bot]" or head.startswith("dependabot/"):`

## Line 176

````python
"""The commits in a range such as ``origin/main..HEAD``, oldest first."""
````

Before: `out = subprocess.run(["git", "log", "--reverse", "--format=%H%x00%B%x1e", revision_range],`
