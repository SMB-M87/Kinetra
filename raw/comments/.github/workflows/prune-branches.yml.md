# Comments of .github/workflows/prune-branches.yml

Raw material, not published: the comments removed from `.github/workflows/prune-branches.yml` at `f4c327b` (SMB-M87/Kinetra#438).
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
# and agent sessions cannot delete it (their proxy refuses a branch delete). tools/prune_branches.py
````

Before: `name: Prune branches`

## Line 4

````yaml
# deletes a branch only when it is not the default branch and not protected, no open pull request
````

Before: `name: Prune branches`

## Line 5

````yaml
# has it as its head or base, it is 0 commits ahead of the default branch, and its head commit is older
````

Before: `name: Prune branches`

## Line 6

````yaml
# than 7 days. See https://github.com/SMB-M87/Kinetra/wiki/Work-github#what-a-cloud-session-reaches and https://github.com/SMB-M87/Kinetra/wiki/Tools#prune_branchespy.
````

Before: `name: Prune branches`

## Line 7

````yaml
#
````

Before: `name: Prune branches`

## Line 8

````yaml
# Weekly, and by hand with dry_run (true by default for a run by hand). A pull request that
````

Before: `name: Prune branches`

## Line 9

````yaml
# changes the workflow or the script runs it as a dry run.
````

Before: `name: Prune branches`

## Line 26

````yaml
# contents: write deletes a branch; pull-requests: read lists the open pull requests whose heads
````

Before: `permissions:`

## Line 27

````yaml
# are kept.
````

Before: `permissions:`
