# Comments of tools/capture/capture_stills.sh

Raw material, not published: the comments removed from `tools/capture/capture_stills.sh` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Refreshes the launcher's stills in launcher/previews: kinetra_capture --stills renders the
````

Before: `set -euo pipefail`

## Line 3

````bash
# still of each card of a lab's pages at seed 42, without the lab's own UI, as a 480 x 270 PNG,
````

Before: `set -euo pipefail`

## Line 4

````bash
# and the launcher embeds them when it is built (launcher/EmbedPreviews.cmake). Then rebuilds
````

Before: `set -euo pipefail`

## Line 5

````bash
# the capture tool, so a following capture_media.sh records the launcher with the new stills.
````

Before: `set -euo pipefail`

## Line 6

````bash
#
````

Before: `set -euo pipefail`

## Line 7

````bash
# Usage: tools/capture/capture_stills.sh [build-directory] [still...]
````

Before: `set -euo pipefail`

## Line 8

````bash
#   build-directory  a configured build with the runtime, relative to the current directory
````

Before: `set -euo pipefail`

## Line 9

````bash
#                    (default: build-graphics in the repository)
````

Before: `set -euo pipefail`

## Line 10

````bash
#   still            only these stills, such as demo-gravity (default: every card's, and the
````

Before: `set -euo pipefail`

## Line 11

````bash
#                    stills of cards that are gone are removed)
````

Before: `set -euo pipefail`

## Line 12

````bash
# Needs bash, CMake and a kinetra_capture binary in the build directory. The tool renders
````

Before: `set -euo pipefail`

## Line 13

````bash
# offscreen with software Mesa, so it needs no display and gives the same pixels every run.
````

Before: `set -euo pipefail`
