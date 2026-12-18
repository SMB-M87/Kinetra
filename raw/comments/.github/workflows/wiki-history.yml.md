# Comments of .github/workflows/wiki-history.yml

Raw material, not published: the comments removed from `.github/workflows/wiki-history.yml` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````yaml
# Keeps this repository's wiki current. After each push to main, after each push to the wiki
````

Before: `name: Wiki history`

## Line 2

````yaml
# branch (whose pages it publishes as they are) once that push's Docs check passed, every hour
````

Before: `name: Wiki history`

## Line 3

````yaml
# (to catch up after a skipped or failed run) and by hand, tools/wiki_history.sh copies the
````

Before: `name: Wiki history`

## Line 4

````yaml
# designs with status implemented or abandoned, and the pages in docs/wiki/, to the wiki,
````

Before: `name: Wiki history`

## Line 5

````yaml
# publishes the rest of the documentation there (tools/wiki_publish.py), and opens a pull request
````

Before: `name: Wiki history`

## Line 6

````yaml
# that removes the moved files and points every link at the wiki, with auto-merge on, so GitHub
````

Before: `name: Wiki history`

## Line 7

````yaml
# merges it once CI passes. Kinetra-Lab runs the same script in a workflow of its own. See
````

Before: `name: Wiki history`

## Line 8

````yaml
# https://github.com/SMB-M87/Kinetra/wiki/Tools#wiki_historypy and https://github.com/SMB-M87/Kinetra/wiki/Tools#wiki_publishpy.
````

Before: `name: Wiki history`

## Line 9

````yaml
#
````

Before: `name: Wiki history`

## Line 10

````yaml
# A push to the wiki branch cannot start this workflow itself: a push runs the workflows of the
````

Before: `name: Wiki history`

## Line 11

````yaml
# pushed commit, and that branch holds only Docs check. So Docs check finishing on that push
````

Before: `name: Wiki history`

## Line 12

````yaml
# starts it (workflow_run, which reads this file from main).
````

Before: `name: Wiki history`

## Line 13

````yaml
#
````

Before: `name: Wiki history`

## Line 14

````yaml
# Needs the repository secret WIKI_TOKEN: a fine-grained token for this repository only, with
````

Before: `name: Wiki history`

## Line 15

````yaml
# Contents and Pull requests read and write, which pushes the pull request's branch and opens
````

Before: `name: Wiki history`

## Line 16

````yaml
# it. A pull request opened with the workflow's own token would not start CI and so could
````

Before: `name: Wiki history`

## Line 17

````yaml
# never merge. The wiki is pushed with the workflow's own token. GitHub turns off the hourly
````

Before: `name: Wiki history`

## Line 18

````yaml
# run after 60 days without activity in this repository; a push to main or a manual run
````

Before: `name: Wiki history`

## Line 19

````yaml
# still works.
````

Before: `name: Wiki history`

## Line 26

````yaml
# The wiki branch's check (its name in tools/docs_branch/docs-check.yml) and the wiki branch
````

Before: `workflows: [Docs check]`

## Line 27

````yaml
# (DOCS_BRANCH in tools/wiki_publish.py); a test keeps both equal.
````

Before: `workflows: [Docs check]`

## Line 34

````yaml
# A pull request that changes this workflow or its scripts runs it as a dry run.
````

Before: `pull_request:`

## Line 45

````yaml
# contents: write lets the workflow's own token push the wiki; WIKI_TOKEN opens the pull request.
````

Before: `permissions:`

## Line 50

````yaml
# Runs that write wait for each other, so two of them never open two pull requests.
````

Before: `concurrency:`

## Line 57

````yaml
# Only a Docs check that passed on a push to the wiki branch publishes it, not a pull request's.
````

Before: `if: >-`

## Line 65

````yaml
# After the wiki branch's check, publish it with main's tools and files.
````

Before: `ref: ${{ github.event_name == 'workflow_run' && 'main' || '' }}`

## Line 67

````yaml
# The script pushes with WIKI_TOKEN; a stored checkout token would be sent as well.
````

Before: `persist-credentials: false`
