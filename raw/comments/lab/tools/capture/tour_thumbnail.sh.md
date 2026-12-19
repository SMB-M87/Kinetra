# Comments of tools/capture/tour_thumbnail.sh

Raw material, not published: the comments removed from `tools/capture/tour_thumbnail.sh` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Makes the README thumbnail of the tour video: four moments of the tour (Demo, Dotio, i4sim
````

Before: `set -euo pipefail`

## Line 3

````bash
# and Evo) in a 2 x 2 mosaic, with a play button in the middle.
````

Before: `set -euo pipefail`

## Line 4

````bash
#
````

Before: `set -euo pipefail`

## Line 5

````bash
# Usage: tools/capture/tour_thumbnail.sh [video] [output-file]
````

Before: `set -euo pipefail`

## Line 6

````bash
#   video        the tour video (default: .docs/kinetra-lab-tour.mp4, where capture_tour.sh
````

Before: `set -euo pipefail`

## Line 7

````bash
#                writes it)
````

Before: `set -euo pipefail`

## Line 8

````bash
#   output-file  the PNG to write (default: the README's docs/media/kinetra-lab-tour-thumbnail.png
````

Before: `set -euo pipefail`

## Line 9

````bash
#                for the default video, and the video's name with -thumbnail.png for any other,
````

Before: `set -euo pipefail`

## Line 10

````bash
#                so a trial render leaves the README's picture alone)
````

Before: `set -euo pipefail`

## Line 11

````bash
# Needs bash and ffmpeg with ffprobe. capture_tour.sh runs it after encoding a new video; run it
````

Before: `set -euo pipefail`

## Line 12

````bash
# on its own to refresh only the thumbnail. The moments are times in the tour, so after a change
````

Before: `set -euo pipefail`

## Line 13

````bash
# to the tour script, look at the thumbnail: every tile should still show its application.
````

Before: `set -euo pipefail`

## Line 20

````bash
# Resolved paths, so a relative spelling of the default video still updates the README's picture.
````

Before: `if [[ $(realpath -m "$video") == "$(realpath -m "$default_video")" ]]; then`

## Line 28

````bash
# Seconds into the tour, one per tile, left to right and top to bottom: Demo's agents heading
````

Before: `moments=(245 444 633 700)`

## Line 29

````bash
# for one clicked goal (CLICK SETS GOAL), Dotio zoomed out with its AI states, the i4sim floor
````

Before: `moments=(245 444 633 700)`

## Line 30

````bash
# with its debug layers, and Evo's meadow with its three tribes.
````

Before: `moments=(245 444 633 700)`

## Line 33

````bash
# The filter graph below stacks exactly four tiles.
````

Before: `if [[ ${#moments[@]} -ne 4 ]]; then`

## Line 39

````bash
# Half the source's 1920 x 1080, so four tiles make a 1280 x 720 picture: sharp on high-density
````

Before: `tile_width=640`

## Line 40

````bash
# screens at GitHub's README width, and still small as a PNG.
````

Before: `tile_width=640`

## Line 55

````bash
# A seek past the end gives ffmpeg no frame, so check the moments against the video first.
````

Before: `duration=$(ffprobe -v error -show_entries format=duration -of csv=p=0 "$video")`

## Line 64

````bash
# The play button: a dark translucent disc with a white triangle pointing right, drawn per pixel
````

Before: `radius=90`

## Line 65

````bash
# on a transparent layer the size of the mosaic and centered where the four tiles meet.
````

Before: `radius=90`

## Line 86

````bash
# Replace the output only with a picture, so a failed run leaves the previous thumbnail.
````

Before: `if [[ ! -s $work/thumbnail.png ]]; then`
