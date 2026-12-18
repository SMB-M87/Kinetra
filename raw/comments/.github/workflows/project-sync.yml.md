# Comments of .github/workflows/project-sync.yml

Raw material, not published: the comments removed from `.github/workflows/project-sync.yml` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````yaml
# Keeps the Projects board "Kinetra roadmap" in step with the issues of Kinetra and
````

Before: `name: Project sync`

## Line 2

````yaml
# Kinetra-Lab. When an issue here is opened, closed, reopened, moved or deleted, after a
````

Before: `name: Project sync`

## Line 3

````yaml
# change to a milestone, every hour (to catch up with Lab's issues and after a skipped or
````

Before: `name: Project sync`

## Line 4

````yaml
# failed run) and when a session starts it, tools/project_sync.py puts every open
````

Before: `name: Project sync`

## Line 5

````yaml
# issue of both repositories on the board and sets each item's Status from the issue's
````

Before: `name: Project sync`

## Line 6

````yaml
# label, its Horizon (Sprint, Next version, Backlog, Released) from the milestone, and its
````

Before: `name: Project sync`

## Line 7

````yaml
# Order in the sprint from the list in the sprint milestone's description. It ends with the board as a table in the log and on the run's summary page: an
````

Before: `name: Project sync`

## Line 8

````yaml
# agent's cloud session cannot open a board and reads its state there. See
````

Before: `name: Project sync`

## Line 9

````yaml
# https://github.com/SMB-M87/Kinetra/wiki/Tools#project_syncpy and https://github.com/SMB-M87/Kinetra/wiki/Work-github#planning-by-version.
````

Before: `name: Project sync`

## Line 10

````yaml
#
````

Before: `name: Project sync`

## Line 11

````yaml
# Needs the repository secret PROJECT_TOKEN: a classic personal access token of the board's
````

Before: `name: Project sync`

## Line 12

````yaml
# owner with the scope project and nothing else. The board belongs to an account, which the
````

Before: `name: Project sync`

## Line 13

````yaml
# workflow's own token cannot reach. GitHub turns off the hourly run after 60 days without
````

Before: `name: Project sync`

## Line 14

````yaml
# activity in this repository; an issue event above or a manual run still works.
````

Before: `name: Project sync`

## Line 18

````yaml
# Not on a label or milestone change: those come in bursts (247 issue events in 30 bursts,
````

Before: `issues:`

## Line 19

````yaml
# up to 78 in one, and 196 of 300 runs cancelled as a waiting run replaced, measured on
````

Before: `issues:`

## Line 20

````yaml
# 2026-12-18, #435). The session that relabels dispatches the sync once, at the end.
````

Before: `issues:`

## Line 23

````yaml
# A milestone's description holds the sprint's order, and closing one releases a version.
````

Before: `milestone:`

## Line 35

````yaml
# A pull request that changes this workflow or its script runs it as a dry run.
````

Before: `pull_request:`

## Line 44

````yaml
# Runs that write wait for each other. GitHub keeps one waiting run per group, so a burst
````

Before: `concurrency:`

## Line 45

````yaml
# of issue events or dispatches ends in one sync that sees them all.
````

Before: `concurrency:`
