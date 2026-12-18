# Comments of .github/workflows/record.yml

Raw material, not published: the comments removed from `.github/workflows/record.yml` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````yaml
# Checks that a pull request carries a complete record before it merges (SMB-M87/Kinetra-Lab#829):
````

Before: `name: Record`

## Line 2

````yaml
# the description has its required sections, and agent commits link their session (a warning
````

Before: `name: Record`

## Line 3

````yaml
# only). Kinetra's tools/check_record.py does the checking, at the commit Lab records, so both
````

Before: `name: Record`

## Line 4

````yaml
# repositories hold one rule; run it locally with
````

Before: `name: Record`

## Line 5

````yaml
#   python3 -B external/Kinetra/tools/check_record.py --body FILE --range origin/main..HEAD
````

Before: `name: Record`

## Line 6

````yaml
# A workflow of its own, not a job in ci.yml: it also runs when the description is edited, which
````

Before: `name: Record`

## Line 7

````yaml
# must not restart the build. It is not a required check; merge_pr.py still refuses to merge
````

Before: `name: Record`

## Line 8

````yaml
# while it is red. Dependabot's pull requests and those of the lab-pointer and wiki-history
````

Before: `name: Record`

## Line 9

````yaml
# automation (chore/kinetra-pointer, chore/wiki-history) pass as skipped. Rules: Kinetra's
````

Before: `name: Record`

## Line 10

````yaml
# docs/github.md#tracing-the-work-of-agents.
````

Before: `name: Record`

## Line 29

````yaml
# The full history, so the commits between the base and the head can be read; the
````

Before: `- uses: actions/checkout@v7`

## Line 30

````yaml
# submodule for the script, at the commit Lab records.
````

Before: `- uses: actions/checkout@v7`

## Line 36

````yaml
# The description comes from the event payload, never through an expression or a shell.
````

Before: `- name: Check the description and the commits`
