# Comments of .github/workflows/wiki-history.yml

Raw material, not published: the comments removed from `.github/workflows/wiki-history.yml` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````yaml
# Keeps this repository's wiki current. After each push to main, every hour (to catch up
````

Before: `name: Wiki history`

## Line 2

````yaml
# after a skipped or failed run) and by hand, Kinetra's tools/wiki_history.sh copies the
````

Before: `name: Wiki history`

## Line 3

````yaml
# designs with status implemented or abandoned, and the pages in docs/wiki/, to the wiki,
````

Before: `name: Wiki history`

## Line 4

````yaml
# publishes the rest of the documentation there (tools/wiki_publish.py), and opens a pull
````

Before: `name: Wiki history`

## Line 5

````yaml
# request that removes the moved files and points every link at the wiki, with auto-merge
````

Before: `name: Wiki history`

## Line 6

````yaml
# on, so GitHub merges it once CI passes. Kinetra runs the same script in a workflow of its
````

Before: `name: Wiki history`

## Line 7

````yaml
# own. See https://github.com/SMB-M87/Kinetra/wiki/Tools#wiki_historypy and #wiki_publishpy.
````

Before: `name: Wiki history`

## Line 8

````yaml
#
````

Before: `name: Wiki history`

## Line 9

````yaml
# Needs the repository secret WIKI_TOKEN: a fine-grained token for this repository only, with
````

Before: `name: Wiki history`

## Line 10

````yaml
# Contents and Pull requests read and write, which pushes the pull request's branch and opens
````

Before: `name: Wiki history`

## Line 11

````yaml
# it. A pull request opened with the workflow's own token would not start CI and so could
````

Before: `name: Wiki history`

## Line 12

````yaml
# never merge. The wiki is pushed with the workflow's own token. GitHub turns off the hourly
````

Before: `name: Wiki history`

## Line 13

````yaml
# run after 60 days without activity in this repository; a push to main or a manual run
````

Before: `name: Wiki history`

## Line 14

````yaml
# still works.
````

Before: `name: Wiki history`

## Line 23

````yaml
# A pull request that changes this workflow or the Kinetra commit with the scripts runs it
````

Before: `pull_request:`

## Line 24

````yaml
# as a dry run.
````

Before: `pull_request:`

## Line 30

````yaml
# contents: write lets the workflow's own token push the wiki; WIKI_TOKEN opens the pull request.
````

Before: `permissions:`

## Line 35

````yaml
# Runs that write wait for each other, so two of them never open two pull requests.
````

Before: `concurrency:`

## Line 46

````yaml
# The scripts are Kinetra's, at the commit Lab records.
````

Before: `submodules: true`

## Line 48

````yaml
# The script pushes with WIKI_TOKEN; a stored checkout token would be sent as well.
````

Before: `persist-credentials: false`
