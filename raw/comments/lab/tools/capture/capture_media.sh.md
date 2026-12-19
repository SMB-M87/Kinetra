# Comments of tools/capture/capture_media.sh

Raw material, not published: the comments removed from `tools/capture/capture_media.sh` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Refreshes docs/media: renders every screenshot and clip with kinetra_capture, turns the
````

Before: `set -euo pipefail`

## Line 3

````bash
# clips into looping GIFs with ffmpeg and copies the results into docs/media, and the
````

Before: `set -euo pipefail`

## Line 4

````bash
# shared-UI clips of Kinetra's README into external/Kinetra/docs/media.
````

Before: `set -euo pipefail`

## Line 5

````bash
# Rebuilds the capture tool before recording the launcher, so it shows the stills that
````

Before: `set -euo pipefail`

## Line 6

````bash
# capture_stills.sh refreshed.
````

Before: `set -euo pipefail`

## Line 7

````bash
#
````

Before: `set -euo pipefail`

## Line 8

````bash
# Usage: tools/capture/capture_media.sh [build-directory] [scene...]
````

Before: `set -euo pipefail`

## Line 9

````bash
#   build-directory  a configured build with the runtime, relative to the current directory
````

Before: `set -euo pipefail`

## Line 10

````bash
#                    (default: build-graphics in the repository)
````

Before: `set -euo pipefail`

## Line 11

````bash
#   scene            only these scenes (default: all; see `kinetra_capture --help`)
````

Before: `set -euo pipefail`

## Line 12

````bash
# Needs bash, CMake, ffmpeg and a kinetra_capture binary in the build directory. The tool renders
````

Before: `set -euo pipefail`

## Line 13

````bash
# offscreen with software Mesa, so it needs no display and gives the same pixels every run.
````

Before: `set -euo pipefail`

## Line 57

````bash
# A launcher refresh can follow a change to an embedded still (capture_stills.sh).
````

Before: `cmake --build "$build" --target kinetra_capture`

## Line 59

````bash
# The default capture may already have frames with the old images. Render the clip
````

Before: `rm -rf -- "$work/kinetra/ui-launcher"`

## Line 60

````bash
# into an empty directory so it cannot inherit frames from that first pass.
````

Before: `rm -rf -- "$work/kinetra/ui-launcher"`

## Line 67

````bash
# Turns every clip directory in $1 into $1/<clip>.gif. A clip directory holds the frames and
````

Before: `encode_clips() {`

## Line 68

````bash
# the rate the tool wrote; the tool's kinetra/ subdirectory is a gallery, not a clip.
````

Before: `encode_clips() {`

## Line 74

````bash
# The frames already have the GIF's size; one palette for the whole clip (palettegen)
````

Before: `ffmpeg -loglevel error -y -framerate "$(< "$clip/framerate")" -i "$clip/frame-%04d.png" \`

## Line 75

````bash
# is applied without dithering, because the applications draw flat colors, and only
````

Before: `ffmpeg -loglevel error -y -framerate "$(< "$clip/framerate")" -i "$clip/frame-%04d.png" \`

## Line 76

````bash
# the changed rectangle of each frame is stored.
````

Before: `ffmpeg -loglevel error -y -framerate "$(< "$clip/framerate")" -i "$clip/frame-%04d.png" \`

## Line 83

````bash
# Copies the PNGs and GIFs of $1 into the directory $2 and lists them with their sizes.
````

Before: `copy_media() {`

## Line 97

````bash
# An empty submodule directory would take the GIFs outside any Kinetra checkout.
````

Before: `if [[ ! -d $kinetra_media ]]; then`
