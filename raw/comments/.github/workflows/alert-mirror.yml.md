# Comments of .github/workflows/alert-mirror.yml

Raw material, not published: the comments removed from `.github/workflows/alert-mirror.yml` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````yaml
# Mirrors code-scanning alerts into issues (SMB-M87/Kinetra#227). Agent sessions get 403 on
````

Before: `name: Alert mirror`

## Line 2

````yaml
# the alerts API, so tools/alert_mirror.py keeps one issue per open alert on main, with the
````

Before: `name: Alert mirror`

## Line 3

````yaml
# labels area:ci and next and the milestone of the version in the making, and closes it when the
````

Before: `name: Alert mirror`

## Line 4

````yaml
# alert is fixed or dismissed. It never dismisses an alert: that stays with the user. Alerts in
````

Before: `name: Alert mirror`

## Line 5

````yaml
# vendored code (third_party/) are left out: not ours to fix. See
````

Before: `name: Alert mirror`

## Line 6

````yaml
# https://github.com/SMB-M87/Kinetra/wiki/Work-github#code-scanning and https://github.com/SMB-M87/Kinetra/wiki/Tools#alert_mirrorpy.
````

Before: `name: Alert mirror`

## Line 7

````yaml
#
````

Before: `name: Alert mirror`

## Line 8

````yaml
# CodeQL runs through GitHub's default setup, a workflow GitHub keeps itself named "CodeQL"
````

Before: `name: Alert mirror`

## Line 9

````yaml
# (dynamic/github-code-scanning/codeql), so this one starts when a run of it on main completes.
````

Before: `name: Alert mirror`

## Line 10

````yaml
# (code_scanning_alert is a webhook event, not a workflow trigger.) Every run syncs all alerts
````

Before: `name: Alert mirror`

## Line 11

````yaml
# of main, so the daily run also catches an analysis that did not start it, and a pull request
````

Before: `name: Alert mirror`

## Line 12

````yaml
# that changes the mirror runs it as a dry run.
````

Before: `name: Alert mirror`

## Line 33

````yaml
# Runs wait for each other, so two of them never open an issue for the same alert.
````

Before: `concurrency:`
