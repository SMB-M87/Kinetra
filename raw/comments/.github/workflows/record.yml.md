# Comments of .github/workflows/record.yml

Raw material, not published: the comments removed from `.github/workflows/record.yml` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````yaml
# Checks that a pull request carries a complete record before it merges (SMB-M87/Kinetra#230):
````

Before: `name: Record`

## Line 2

````yaml
# the description has its required sections, and agent commits link their session (a warning
````

Before: `name: Record`

## Line 3

````yaml
# only). tools/check_record.py does the checking; run it locally before opening a pull request.
````

Before: `name: Record`

## Line 4

````yaml
# A workflow of its own, not a job in ci.yml: it also runs when the description is edited, which
````

Before: `name: Record`

## Line 5

````yaml
# must not restart the build. It is not part of the required "checks"; merge_pr.py still refuses
````

Before: `name: Record`

## Line 6

````yaml
# to merge while it is red. Dependabot's pull requests and those of the lab-pointer and
````

Before: `name: Record`

## Line 7

````yaml
# wiki-history workflows pass as skipped. Rules: https://github.com/SMB-M87/Kinetra/wiki/Work-github#tracing-the-work-of-agents.
````

Before: `name: Record`

## Line 26

````yaml
# The full history, so the commits between the base and the head can be read.
````

Before: `- uses: actions/checkout@v7`

## Line 31

````yaml
# The description comes from the event payload, never through an expression or a shell.
````

Before: `- name: Check the description and the commits`
