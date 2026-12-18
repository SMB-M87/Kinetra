# Comments of .github/workflows/shorts.yml

Raw material, not published: the comments removed from `.github/workflows/shorts.yml` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````yaml
# Renders a version's vertical shorts (tools/capture/shorts/<version>/) and attaches them to the
````

Before: `name: Shorts`

## Line 2

````yaml
# version's DRAFT release "Video vX.Y.Z", beside its tour video, from which the user downloads
````

Before: `name: Shorts`

## Line 3

````yaml
# them on a phone and posts them by hand on X and YouTube Shorts. See
````

Before: `name: Shorts`

## Line 4

````yaml
# tools/capture/shorts/README.md and tools/release/README.md#versions.
````

Before: `name: Shorts`

## Line 5

````yaml
#
````

Before: `name: Shorts`

## Line 6

````yaml
# - workflow_dispatch renders the chosen version's shorts from the chosen branch: "shorts" names
````

Before: `name: Shorts`

## Line 7

````yaml
#   them ("01", "01 02 05", or "all"). Each renders in a job of its own, side by side. Run by
````

Before: `name: Shorts`

## Line 8

````yaml
#   hand while a version is prepared, to watch the shorts before the tag.
````

Before: `name: Shorts`

## Line 9

````yaml
# - A tag v* renders all of that version's shorts from the tagged commit, so the draft holds the
````

Before: `name: Shorts`

## Line 10

````yaml
#   shorts of what was released; a version without a folder of shorts gets none. A preview tag,
````

Before: `name: Shorts`

## Line 11

````yaml
#   whose patch number is not 0 (v0.2.1), gets none either: the run says so
````

Before: `name: Shorts`

## Line 12

````yaml
#   (tools/release/README.md#previews).
````

Before: `name: Shorts`

## Line 13

````yaml
# - The release stays a draft and is never published: a draft is seen only by people with push
````

Before: `name: Shorts`

## Line 14

````yaml
#   access, and its tag is not created until it is published. A run replaces the files of the
````

Before: `name: Shorts`

## Line 15

````yaml
#   shorts it rendered and the shorts' section of the text (the posting schedule); the tour's
````

Before: `name: Shorts`

## Line 16

````yaml
#   files and section and the files of shorts it did not render stay.
````

Before: `name: Shorts`

## Line 17

````yaml
#
````

Before: `name: Shorts`

## Line 60

````yaml
# A preview gets no video (tools/release/README.md#previews), as release.yml tells
````

Before: `if [[ $GITHUB_REF_TYPE == tag && ! $VERSION =~ ^v[0-9]+\.[0-9]+\.0$ ]]; then`

## Line 61

````yaml
# previews apart: a patch number other than 0.
````

Before: `if [[ $GITHUB_REF_TYPE == tag && ! $VERSION =~ ^v[0-9]+\.[0-9]+\.0$ ]]; then`

## Line 93

````yaml
# A short renders in some fifteen minutes after the build; the limit leaves room.
````

Before: `timeout-minutes: 90`

## Line 137

````yaml
# The shorts that rendered are attached even when another failed.
````

Before: `if: ${{ !cancelled() && needs.render.result != 'skipped' }}`

## Line 143

````yaml
# tour.yml writes the same draft: one at a time.
````

Before: `concurrency:`

## Line 164

````yaml
# The shorts' section of the text: every render writes the same, for all the shorts.
````

Before: `url=$(tools/release/video_draft.sh put "$VERSION" shorts dist/shorts-release.md dist/[0-9][0-9]-* | tail -1)`
