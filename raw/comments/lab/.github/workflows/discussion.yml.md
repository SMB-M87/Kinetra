# Comments of .github/workflows/discussion.yml

Raw material, not published: the comments removed from `.github/workflows/discussion.yml` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````yaml
# Writes in this repository's Discussions for an agent: an agent's cloud session reads
````

Before: `name: Discussion`

## Line 2

````yaml
# discussions but cannot write them, and may start this workflow. Kinetra's tools/discussion.py,
````

Before: `name: Discussion`

## Line 3

````yaml
# at the commit Lab records, does
````

Before: `name: Discussion`

## Line 4

````yaml
# the work with the workflow's own token, so a post appears as github-actions[bot] and never
````

Before: `name: Discussion`

## Line 5

````yaml
# under a person's name. The run's log and summary name who started it and link the post.
````

Before: `name: Discussion`

## Line 6

````yaml
# See https://github.com/SMB-M87/Kinetra/wiki/Tools#discussionpy and https://github.com/SMB-M87/Kinetra/wiki/Work-github.
````

Before: `name: Discussion`

## Line 7

````yaml
#
````

Before: `name: Discussion`

## Line 8

````yaml
# Start it from a session, with the text in a file:
````

Before: `name: Discussion`

## Line 9

````yaml
#   gh api -X POST repos/<owner>/<repo>/actions/workflows/discussion.yml/dispatches \
````

Before: `name: Discussion`

## Line 10

````yaml
#     -f ref=main -f inputs[action]=comment -f inputs[target]=v0.2.0 -F inputs[text]=@review.md
````

Before: `name: Discussion`

## Line 11

````yaml
# Kinetra has the same file; keep the two the same, apart from where the tool comes from.
````

Before: `name: Discussion`

## Line 69

````yaml
# The inputs reach the tool as environment variables and a file, never as part of a
````

Before: `- name: Post`

## Line 70

````yaml
# command, so a text cannot run as code.
````

Before: `- name: Post`
