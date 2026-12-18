# Comments of tools/release/video_draft.sh

Raw material, not published: the comments removed from `tools/release/video_draft.sh` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Writes into a version's draft release "Video vX.Y.Z", which holds the version's tour video and
````

Before: `set -euo pipefail`

## Line 3

````bash
# shorts out of the public's sight; tour.yml and shorts.yml call it. See README.md#versions.
````

Before: `set -euo pipefail`

## Line 4

````bash
#
````

Before: `set -euo pipefail`

## Line 5

````bash
# Usage:
````

Before: `set -euo pipefail`

## Line 6

````bash
#   video_draft.sh put VERSION SECTION NOTES FILE...
````

Before: `set -euo pipefail`

## Line 7

````bash
#       Finds the draft, or creates it, replaces its files named like FILE..., and replaces
````

Before: `set -euo pipefail`

## Line 8

````bash
#       SECTION (tour or shorts) of its text with NOTES, marked with this commit. Prints its link.
````

Before: `set -euo pipefail`

## Line 9

````bash
#   video_draft.sh commit VERSION SECTION
````

Before: `set -euo pipefail`

## Line 10

````bash
#       Prints the commit SECTION of the draft was rendered from, or nothing.
````

Before: `set -euo pipefail`

## Line 11

````bash
#
````

Before: `set -euo pipefail`

## Line 12

````bash
# VERSION may be empty: "Video preview". Needs GH_TOKEN, GH_REPO and GITHUB_SHA, as in a workflow.
````

Before: `set -euo pipefail`

## Line 13

````bash
# The draft is never published: a draft is seen only by people with push access, and its tag is
````

Before: `set -euo pipefail`

## Line 14

````bash
# not created until it is published.
````

Before: `set -euo pipefail`

## Line 23

````bash
# A draft is not found by its tag (GET releases/tags/... returns only published ones), and the
````

Before: `id=$(gh api "repos/$GH_REPO/releases?per_page=100" \`

## Line 24

````bash
# list may give its tag as "untagged-...": it is found by its title, the oldest first.
````

Before: `id=$(gh api "repos/$GH_REPO/releases?per_page=100" \`

## Line 55

````bash
# A file of an earlier render with this name is replaced.
````

Before: `for asset in $(gh api "repos/$GH_REPO/releases/$id/assets?per_page=100" \`
