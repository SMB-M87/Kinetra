# Comments of .github/workflows/labeler.yml

Raw material, not published: the comments removed from `.github/workflows/labeler.yml` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````yaml
# Gives every pull request its labels from the paths it changes and its branch's type, by the
````

Before: `name: Labeler`

## Line 2

````yaml
# rules in ../labeler.yml, so that a version's generated release notes (../release.yml) and the
````

Before: `name: Labeler`

## Line 3

````yaml
# board group the pull requests by area. See tools/release/README.md#release-notes.
````

Before: `name: Labeler`

## Line 4

````yaml
#
````

Before: `name: Labeler`

## Line 5

````yaml
# pull_request, not the pull_request_target that actions/labeler suggests: on this repository
````

Before: `name: Labeler`

## Line 6

````yaml
# every pull_request_target run ended as startup_failure before a job started, while the same
````

Before: `name: Labeler`

## Line 7

````yaml
# job on pull_request labels (#967). The pull requests come from branches of this repository,
````

Before: `name: Labeler`

## Line 8

````yaml
# so the job's token may label them; a fork's pull request gets a read-only token and its run
````

Before: `name: Labeler`

## Line 9

````yaml
# fails without labels, which blocks nothing (no required check). The rules are read from the
````

Before: `name: Labeler`

## Line 10

````yaml
# pull request's merge commit, so a change to ../labeler.yml labels its own pull request.
````

Before: `name: Labeler`
