# Comments of .github/workflows/alert-mirror.yml

Raw material, not published: the comments removed from `.github/workflows/alert-mirror.yml` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````yaml
# Mirrors code-scanning alerts into issues (SMB-M87/Kinetra#227). Agent sessions get 403 on
````

Before: `name: Alert mirror`

## Line 2

````yaml
# the alerts API, so Kinetra's tools/alert_mirror.py keeps one issue per open alert on main, with
````

Before: `name: Alert mirror`

## Line 3

````yaml
# the labels area:ci and next and the milestone of the version in the making, and closes it when
````

Before: `name: Alert mirror`

## Line 4

````yaml
# the alert is fixed or dismissed. It never dismisses an alert: that stays with the user. Alerts
````

Before: `name: Alert mirror`

## Line 5

````yaml
# in vendored code (third_party/) and in external/Kinetra/ (Kinetra scans it and mirrors its own)
````

Before: `name: Alert mirror`

## Line 6

````yaml
# are left out. See Kinetra's docs/github.md#code-scanning and tools/README.md#alert_mirrorpy.
````

Before: `name: Alert mirror`

## Line 7

````yaml
#
````

Before: `name: Alert mirror`

## Line 8

````yaml
# CodeQL runs through GitHub's default setup, a workflow GitHub keeps itself named "CodeQL",
````

Before: `name: Alert mirror`

## Line 9

````yaml
# so this one starts when a run of it on main completes. Every run syncs all alerts of main, so
````

Before: `name: Alert mirror`

## Line 10

````yaml
# the daily run also catches an analysis that did not start it, and a pull request that changes
````

Before: `name: Alert mirror`

## Line 11

````yaml
# this workflow runs it as a dry run.
````

Before: `name: Alert mirror`

## Line 31

````yaml
# Runs wait for each other, so two of them never open an issue for the same alert.
````

Before: `concurrency:`
