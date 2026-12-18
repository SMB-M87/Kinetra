# Comments of .github/workflows/prune-branches.yml

Raw material, not published: the comments removed from `.github/workflows/prune-branches.yml` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````yaml
# Prunes branches that hold no commits of their own (SMB-M87/Kinetra#443). A branch disappears
````

Before: `name: Prune branches`

## Line 2

````yaml
# when its pull request merges; one pushed without commits and never given a pull request stays,
````

Before: `name: Prune branches`

## Line 3

````yaml
# and agent sessions cannot delete it (their proxy refuses a branch delete). Kinetra's
````

Before: `name: Prune branches`

## Line 4

````yaml
# tools/prune_branches.py, at the commit Lab records, deletes a branch only when it is not the
````

Before: `name: Prune branches`

## Line 5

````yaml
# default branch and not protected, no open pull request has it as its head or base, it is 0
````

Before: `name: Prune branches`

## Line 6

````yaml
# commits ahead of the default branch, and its head commit is older than 7 days. See Kinetra's
````

Before: `name: Prune branches`

## Line 7

````yaml
# docs/github.md#what-a-cloud-session-reaches and tools/README.md#prune_branchespy.
````

Before: `name: Prune branches`

## Line 8

````yaml
#
````

Before: `name: Prune branches`

## Line 9

````yaml
# Weekly, and by hand with dry_run (true by default for a run by hand). A pull request that
````

Before: `name: Prune branches`

## Line 10

````yaml
# changes this workflow or moves the external/Kinetra pointer runs it as a dry run, so a new
````

Before: `name: Prune branches`

## Line 11

````yaml
# version of the script is tried in Lab before its weekly run.
````

Before: `name: Prune branches`

## Line 28

````yaml
# contents: write deletes a branch; pull-requests: read lists the open pull requests whose heads
````

Before: `permissions:`

## Line 29

````yaml
# and bases are kept.
````

Before: `permissions:`
