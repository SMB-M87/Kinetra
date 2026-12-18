# Comments of .github/workflows/lab-pointer.yml

Raw material, not published: the comments removed from `.github/workflows/lab-pointer.yml` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````yaml
# Moves Kinetra-Lab's submodule pointer to Kinetra main. After each push to main, every hour
````

Before: `name: Lab pointer`

## Line 2

````yaml
# (to catch up after a skipped or failed run) and by hand, tools/lab_pointer.sh opens Lab's
````

Before: `name: Lab pointer`

## Line 3

````yaml
# pointer-only pull request, or adds a commit to the open one, and turns on auto-merge, so
````

Before: `name: Lab pointer`

## Line 4

````yaml
# GitHub merges it once Lab's CI passes. It waits while another Lab pull request records its
````

Before: `name: Lab pointer`

## Line 5

````yaml
# own pointer. See https://github.com/SMB-M87/Kinetra/wiki/Work-workflow#changes-across-kinetra-and-lab.
````

Before: `name: Lab pointer`

## Line 6

````yaml
#
````

Before: `name: Lab pointer`

## Line 7

````yaml
# Needs the repository secret LAB_POINTER_TOKEN: a fine-grained token for Kinetra-Lab only,
````

Before: `name: Lab pointer`

## Line 8

````yaml
# with Contents and Pull requests read and write. The workflow's own token cannot write to
````

Before: `name: Lab pointer`

## Line 9

````yaml
# another repository, and a pull request opened with it would not start Lab's CI. GitHub
````

Before: `name: Lab pointer`

## Line 10

````yaml
# turns off the hourly run after 60 days without activity in this repository; a push to
````

Before: `name: Lab pointer`

## Line 11

````yaml
# main or a manual run still works.
````

Before: `name: Lab pointer`

## Line 20

````yaml
# A pull request that changes this workflow or its script runs it as a dry run.
````

Before: `pull_request:`

## Line 31

````yaml
# Runs that write wait for each other, so two of them never open two pull requests.
````

Before: `concurrency:`
