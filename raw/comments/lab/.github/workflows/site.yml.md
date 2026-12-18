# Comments of .github/workflows/site.yml

Raw material, not published: the comments removed from `.github/workflows/site.yml` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````yaml
# Publishes the whole GitHub Pages site: the web build of main's newest merge at the root
````

Before: `name: Site`

## Line 2

````yaml
# (SMB-M87/Kinetra-Lab#1013), the progress page at /progress/ (SMB-M87/Kinetra-Lab#503), main's
````

Before: `name: Site`

## Line 3

````yaml
# coverage report at /coverage/ (SMB-M87/Kinetra-Lab#530) and the experiment history at /bench/
````

Before: `name: Site`

## Line 4

````yaml
# (SMB-M87/Kinetra-Lab#531). Pages holds one site and every deploy replaces all of it, so this
````

Before: `name: Site`

## Line 5

````yaml
# is the only workflow that deploys: from after-ci.yml when CI's run of a push to main
````

Before: `name: Site`

## Line 6

````yaml
# completes, about 20 minutes after the merge, which brings its web build, its coverage report
````

Before: `name: Site`

## Line 7

````yaml
# and, appended to the branch bench-data just before, its experiment point; and from
````

Before: `name: Site`

## Line 8

````yaml
# release.yml after a version attached its web zip, which brings the version's notes into the
````

Before: `name: Site`

## Line 9

````yaml
# progress page. Not on the push itself: a merge publishes once, after its CI run
````

Before: `name: Site`

## Line 10

````yaml
# (SMB-M87/Kinetra-Lab#1001). See tools/progress/README.md.
````

Before: `name: Site`

## Line 11

````yaml
#
````

Before: `name: Site`

## Line 12

````yaml
# This workflow needs no write access to the repository: release.yml calls it with contents:
````

Before: `name: Site`

## Line 13

````yaml
# read, and GitHub refuses a called workflow whose jobs ask for more than the caller grants.
````

Before: `name: Site`

## Line 14

````yaml
# The one job that writes, bench-data, lives in after-ci.yml.
````

Before: `name: Site`

## Line 15

````yaml
#
````

Before: `name: Site`

## Line 16

````yaml
# - The game is the kinetra-lab-web artifact of CI's newest green run of a push to main, stamped
````

Before: `name: Site`

## Line 17

````yaml
#   with its commit and time by tools/progress/main_page.py; a version keeps its own page as
````

Before: `name: Site`

## Line 18

````yaml
#   Kinetra-Lab-web.zip on its release (the user on 2026-12-18, SMB-M87/Kinetra-Lab#1013).
````

Before: `name: Site`

## Line 19

````yaml
#   Without such a build, the newest release's Kinetra-Lab-web.zip stands in; without that
````

Before: `name: Site`

## Line 20

````yaml
#   either, the run builds the site but deploys nothing, so the published game never goes
````

Before: `name: Site`

## Line 21

````yaml
#   offline.
````

Before: `name: Site`

## Line 22

````yaml
# - The job that picks the game, builds the page and deploys is one unit in the concurrency
````

Before: `name: Site`

## Line 23

````yaml
#   group pages, so a run that picked an older game can never deploy after a newer one; a
````

Before: `name: Site`

## Line 24

````yaml
#   waiting run is replaced by a newer one, which picks the game again.
````

Before: `name: Site`

## Line 25

````yaml
# - The page is built from main, also when a version's run calls this workflow.
````

Before: `name: Site`

## Line 26

````yaml
# - The coverage report is the coverage-report artifact of the newest CI run of a push to main
````

Before: `name: Site`

## Line 27

````yaml
#   in this repository that has one (kept 90 days), never a pull request's or a fork's; it is
````

Before: `name: Site`

## Line 28

````yaml
#   unzipped into /coverage/ as data, and nothing in it runs. Without one, the site is published
````

Before: `name: Site`

## Line 29

````yaml
#   without /coverage/, with a notice, and the progress page does not link it.
````

Before: `name: Site`

## Line 30

````yaml
# - Nothing deploys until the user switched Pages on with the source "GitHub Actions"
````

Before: `name: Site`

## Line 31

````yaml
#   (tools/release/README.md#the-web-page); before that, a notice, nothing is built, and the
````

Before: `name: Site`

## Line 32

````yaml
#   run stays green. Asked in a job of its own, so that no run before the switch makes the
````

Before: `name: Site`

## Line 33

````yaml
#   github-pages environment.
````

Before: `name: Site`

## Line 34

````yaml
# - workflow_dispatch publishes the site again by hand.
````

Before: `name: Site`

## Line 39

````yaml
# From release.yml after a version attached its web zip, and from after-ci.yml when CI's run
````

Before: `workflow_call:`

## Line 40

````yaml
# of a push to main completed, which made main's coverage report and experiment point; the
````

Before: `workflow_call:`

## Line 41

````yaml
# switch job's if lets only such a run of CI through.
````

Before: `workflow_call:`

## Line 49

````yaml
# From CI, only a run of a push to main in this repository: a pull request's or a fork's
````

Before: `if: >-`

## Line 50

````yaml
# run never starts a deploy.
````

Before: `if: >-`

## Line 67

````yaml
# A 404 means Pages is off.
````

Before: `source="$(gh api "repos/$GITHUB_REPOSITORY/pages" --jq .build_type 2> /dev/null)" || source=off`

## Line 83

````yaml
# Main's coverage report, from CI's artifacts.
````

Before: `actions: read`

## Line 87

````yaml
# Picking the game and deploying it are one unit: one run at a time, and a newer waiting run
````

Before: `concurrency:`

## Line 88

````yaml
# replaces an older waiting one.
````

Before: `concurrency:`

## Line 99

````yaml
# The page lists the merges since the last version tag and the clips by their last
````

Before: `- uses: actions/checkout@v7`

## Line 100

````yaml
# change: the whole history and the tags, of Lab and of the Kinetra submodule, but
````

Before: `- uses: actions/checkout@v7`

## Line 101

````yaml
# only the blobs of main's tree.
````

Before: `- uses: actions/checkout@v7`

## Line 115

````yaml
# The game: the kinetra-lab-web artifact of CI's newest green run of a push to main in this
````

Before: `- name: Unpack main's newest web build`

## Line 116

````yaml
# repository (kept 14 days; a docs-only push builds none, so an older merge's stays), never
````

Before: `- name: Unpack main's newest web build`

## Line 117

````yaml
# a pull request's or a fork's (SMB-M87/Kinetra-Lab#1013). The artifact is data: unzipped
````

Before: `- name: Unpack main's newest web build`

## Line 118

````yaml
# into a folder of its own, nothing in it runs, and main_page.py from main checks the run's
````

Before: `- name: Unpack main's newest web build`

## Line 119

````yaml
# commit and time before it writes them into the page. A build that fails to download or
````

Before: `- name: Unpack main's newest web build`

## Line 120

````yaml
# stamp is cleared and the next older run is tried. Without any, the newest release's
````

Before: `- name: Unpack main's newest web build`

## Line 121

````yaml
# Kinetra-Lab-web.zip stands in, which never expires, so the site never freezes; without
````

Before: `- name: Unpack main's newest web build`

## Line 122

````yaml
# that either, the run deploys nothing and the published site stays.
````

Before: `- name: Unpack main's newest web build`

## Line 161

````yaml
# Only CI's runs of a push to main in this repository, newest first; the first with an
````

Before: `- name: Unpack main's coverage report`

## Line 162

````yaml
# unexpired report. The artifact is data: unzipped into site/coverage/, nothing in it runs.
````

Before: `- name: Unpack main's coverage report`

## Line 163

````yaml
# Any failure here (a lookup or the download) warns and publishes the site without
````

Before: `- name: Unpack main's coverage report`

## Line 164

````yaml
# /coverage/: the game and the progress page matter more.
````

Before: `- name: Unpack main's coverage report`

## Line 177

````yaml
# A failed download publishes the site without the report rather than not at all.
````

Before: `if gh run download "$run" --repo "$GITHUB_REPOSITORY" --name coverage-report --dir "$RUNNER_TEMP/coverage" \`

## Line 191

````yaml
# The data branch bench-data holds only what append_point.py checked; without it, no
````

Before: `- name: Build the experiment history page`

## Line 192

````yaml
# /bench/ and no link to it.
````

Before: `- name: Build the experiment history page`

## Line 210

````yaml
# The artifact deploy-pages publishes; without a game, the site to look at. Named per
````

Before: `- uses: actions/upload-pages-artifact@v5`

## Line 211

````yaml
# attempt: deploy-pages lists every artifact of the run by name and refuses two, so with
````

Before: `- uses: actions/upload-pages-artifact@v5`

## Line 212

````yaml
# one name a re-run always failed on the first attempt's artifact (SMB-M87/Kinetra-Lab#957).
````

Before: `- uses: actions/upload-pages-artifact@v5`

## Line 219

````yaml
# deploy-pages lists the run's artifacts once, without retrying, about half a second
````

Before: `- name: Publish the site`

## Line 220

````yaml
# after the upload finalized, and the list can lag behind: on 2026-12-16 it found none in
````

Before: `- name: Publish the site`

## Line 221

````yaml
# about half the day's runs, with upload-pages-artifact and deploy-pages at v4 and v5 alike
````

Before: `- name: Publish the site`

## Line 222

````yaml
# (SMB-M87/Kinetra-Lab#957). So a failed publish waits and is tried once more. It fails
````

Before: `- name: Publish the site`

## Line 223

````yaml
# in that lookup before it makes a deployment, so the second try starts clean; a failure
````

Before: `- name: Publish the site`

## Line 224

````yaml
# of the second try fails the job.
````

Before: `- name: Publish the site`
