# Comments of .github/workflows/usage.yml

Raw material, not published: the comments removed from `.github/workflows/usage.yml` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````yaml
# Keeps the usage ledger (SMB-M87/Kinetra#262). Every 6 hours and by hand,
````

Before: `name: Usage ledger`

## Line 2

````yaml
# tools/usage_ledger.py reads the hidden usage blocks under the effort lines of agent posts in
````

Before: `name: Usage ledger`

## Line 3

````yaml
# Kinetra and Kinetra-Lab (issues, pull requests, reviews, discussions), adds them to
````

Before: `name: Usage ledger`

## Line 4

````yaml
# usage/ledger.jsonl in this repository's wiki, and writes the wiki page "Usage" from it. See
````

Before: `name: Usage ledger`

## Line 5

````yaml
# https://github.com/SMB-M87/Kinetra/wiki/Work-github#the-usage-ledger and https://github.com/SMB-M87/Kinetra/wiki/Tools#usage_ledgerpy.
````

Before: `name: Usage ledger`

## Line 6

````yaml
#
````

Before: `name: Usage ledger`

## Line 7

````yaml
# Needs no secret: both repositories are public, so the workflow's own token reads them, and
````

Before: `name: Usage ledger`

## Line 8

````yaml
# with contents: write it pushes this repository's wiki, as wiki-history does. The data lives
````

Before: `name: Usage ledger`

## Line 9

````yaml
# in the wiki's Git repository and not on a branch of this one, so no pull request and no CI
````

Before: `name: Usage ledger`

## Line 10

````yaml
# run is needed to store it. GitHub turns off the scheduled run after 60 days without activity
````

Before: `name: Usage ledger`

## Line 11

````yaml
# in this repository; a manual run still works.
````

Before: `name: Usage ledger`

## Line 23

````yaml
# A pull request that changes this workflow or its script runs it as a dry run: it reads the
````

Before: `pull_request:`

## Line 24

````yaml
# last 7 days on top of the published ledger, writes the page into the run's summary, and
````

Before: `pull_request:`

## Line 25

````yaml
# pushes nothing. A full read stays a manual run with "rebuild", so a dry run costs a few calls.
````

Before: `pull_request:`

## Line 37

````yaml
# Runs that write wait for each other, so two of them never push the ledger at once.
````

Before: `concurrency:`

## Line 63

````yaml
# The repository is public, so its wiki clones without a token.
````

Before: `git clone -q "$server/$REPO.wiki.git" "$wiki"`

## Line 65

````yaml
# In the clone's config, so the commit and the rebase of a retry both have an identity.
````

Before: `git -C "$wiki" config user.name 'github-actions[bot]'`

## Line 68

````yaml
# The script prints its calls and the remaining hourly budgets, and stops without failing
````

Before: `flags=()`

## Line 69

````yaml
# at its reserve (https://github.com/SMB-M87/Kinetra/wiki/Work-github#api-budget).
````

Before: `flags=()`

## Line 87

````yaml
# wiki-history pushes the same wiki; on a lost race, rebase onto its push and retry.
````

Before: `for attempt in 1 2 3; do`
