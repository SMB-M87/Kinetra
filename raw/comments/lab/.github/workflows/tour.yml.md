# Comments of .github/workflows/tour.yml

Raw material, not published: the comments removed from `.github/workflows/tour.yml` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````yaml
# Renders the tour video with its voice, its title and its description, and attaches them to
````

Before: `name: Tour`

## Line 2

````yaml
# the version's DRAFT release "Video vX.Y.Z", beside the version's shorts (shorts.yml). From
````

Before: `name: Tour`

## Line 3

````yaml
# there the user downloads the video, on a phone too, and uploads it to YouTube by hand. The
````

Before: `name: Tour`

## Line 4

````yaml
# public release holds only the zip and the text (release.yml). See
````

Before: `name: Tour`

## Line 5

````yaml
# tools/release/README.md#versions and tools/capture/README.md#the-tour-video.
````

Before: `name: Tour`

## Line 6

````yaml
#
````

Before: `name: Tour`

## Line 7

````yaml
# - workflow_dispatch renders the chosen branch into the draft of its "version" input: the
````

Before: `name: Tour`

## Line 8

````yaml
#   preview to watch and approve before the version is tagged ("Video preview" without one). For
````

Before: `name: Tour`

## Line 9

````yaml
#   a version whose published release already holds the tour, such as v0.2.0, it copies that
````

Before: `name: Tour`

## Line 10

````yaml
#   video into the draft instead: a released version keeps the video that was approved.
````

Before: `name: Tour`

## Line 11

````yaml
# - A preview tag, whose patch number is not 0 (v0.2.1), gets no video: the run says so and
````

Before: `name: Tour`

## Line 12

````yaml
#   renders nothing (tools/release/README.md#previews).
````

Before: `name: Tour`

## Line 13

````yaml
# - A tag v* keeps the draft's tour when it was rendered from the tagged commit, so the version
````

Before: `name: Tour`

## Line 14

````yaml
#   gets the video that was approved; otherwise it renders the tagged commit into the draft.
````

Before: `name: Tour`

## Line 15

````yaml
# - The draft is never published: a draft is seen only by people with push access, and its tag
````

Before: `name: Tour`

## Line 16

````yaml
#   is not created until it is published. The public pre-release "tour-preview" of the versions
````

Before: `name: Tour`

## Line 17

````yaml
#   before is removed by the first run by hand.
````

Before: `name: Tour`

## Line 18

````yaml
#
````

Before: `name: Tour`

## Line 19

````yaml
# A render plays the whole tour offscreen with software OpenGL; with the build and the voice a
````

Before: `name: Tour`

## Line 20

````yaml
# run takes some forty minutes on a hosted runner. Two renders of one commit give the same
````

Before: `name: Tour`

## Line 21

````yaml
# frames.
````

Before: `name: Tour`

## Line 22

````yaml
#
````

Before: `name: Tour`

## Line 38

````yaml
# A newer render of the same branch or tag replaces the one still running.
````

Before: `concurrency:`

## Line 47

````yaml
# Whether to render: the draft may already hold this commit's tour, or the version may be
````

Before: `source:`

## Line 48

````yaml
# released with its tour. Listing drafts needs write access; nothing here runs the code.
````

Before: `source:`

## Line 74

````yaml
# A preview tag gets no video (tools/release/README.md#previews), as release.yml tells
````

Before: `- name: Keep the approved tour, or copy the released one`

## Line 75

````yaml
# previews apart: a patch number other than 0.
````

Before: `- name: Keep the approved tour, or copy the released one`

## Line 76

````yaml
# On a tag, the draft's tour counts as this version's video when it was rendered from this
````

Before: `- name: Keep the approved tour, or copy the released one`

## Line 77

````yaml
# commit: the draft is the version's own, so its texts name this version. Any doubt renders.
````

Before: `- name: Keep the approved tour, or copy the released one`

## Line 78

````yaml
# By hand, a version that is already released keeps its published video.
````

Before: `- name: Keep the approved tour, or copy the released one`

## Line 112

````yaml
# A run takes some forty minutes; the limit leaves room for a slow runner.
````

Before: `timeout-minutes: 120`

## Line 121

````yaml
# The fonts are for the motion graphics of a version's video (tools/capture/releases).
````

Before: `- name: Install the build tools, software OpenGL, ffmpeg and the fonts`

## Line 128

````yaml
# ccache: the graphics preset compiles through it.
````

Before: `sudo apt-get install -y --no-install-recommends \`

## Line 158

````yaml
# After a render, or without one when the released tour was copied.
````

Before: `if: >-`

## Line 167

````yaml
# shorts.yml writes the same draft: one at a time.
````

Before: `concurrency:`

## Line 174

````yaml
# Checked by the source job's first step.
````

Before: `VERSION: ${{ github.ref_type == 'tag' && github.ref_name || inputs.version }}`

## Line 178

````yaml
# Only what writes the draft and its text: the scripts and the versions' pages.
````

Before: `- uses: actions/checkout@v7`

## Line 212

````yaml
# The text the version's release gets, to read with the video before the tag.
````

Before: `if [[ -n $VERSION && $GITHUB_REF_TYPE != tag && $COPIED != true ]] &&`

## Line 225

````yaml
# The versions before v0.3.0 waited for approval in a public pre-release; its place is the
````

Before: `- name: Remove the public pre-release tour-preview`

## Line 226

````yaml
# draft now. A release deleted on GitHub's page leaves its tag, so the tag goes as well.
````

Before: `- name: Remove the public pre-release tour-preview`
