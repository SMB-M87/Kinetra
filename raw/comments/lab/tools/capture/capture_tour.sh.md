# Comments of tools/capture/capture_tour.sh

Raw material, not published: the comments removed from `tools/capture/capture_tour.sh` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Renders the tour video: kinetra_capture plays the tour through the launcher, its three
````

Before: `set -euo pipefail`

## Line 3

````bash
# applications and Evo, ffmpeg encodes its frames as H.264, and tour_voice.py speaks the tour's
````

Before: `set -euo pipefail`

## Line 4

````bash
# lines with a generated voice, at the frames the tour kept free for them. Next to the video it
````

Before: `set -euo pipefail`

## Line 5

````bash
# writes the title and the description for the upload, with the chapter list (tour_text.py), and
````

Before: `set -euo pipefail`

## Line 6

````bash
# the tour's transcript they come from. Then tour_thumbnail.sh makes the README thumbnail in
````

Before: `set -euo pipefail`

## Line 7

````bash
# docs/media, or next to a video written elsewhere. The video itself goes to YouTube, not into
````

Before: `set -euo pipefail`

## Line 8

````bash
# the repository: its default place is the ignored .docs/ directory, and .gitignore keeps *.mp4
````

Before: `set -euo pipefail`

## Line 9

````bash
# out of Git.
````

Before: `set -euo pipefail`

## Line 10

````bash
#
````

Before: `set -euo pipefail`

## Line 11

````bash
# Usage: tools/capture/capture_tour.sh [--silent] [--version V] [--voice DIRECTORY]
````

Before: `set -euo pipefail`

## Line 12

````bash
#                                      [build-directory] [output-file]
````

Before: `set -euo pipefail`

## Line 13

````bash
#   --silent         leave the voice out: a trial of the picture, not a video to publish
````

Before: `set -euo pipefail`

## Line 14

````bash
#   --version V      the release the video shows, such as v0.1.0, named in title and description
````

Before: `set -euo pipefail`

## Line 15

````bash
#   --voice DIR      the voice that setup_voice.sh set up (default: .docs/voice in the repository)
````

Before: `set -euo pipefail`

## Line 16

````bash
#   build-directory  a configured build with the runtime, relative to the current directory
````

Before: `set -euo pipefail`

## Line 17

````bash
#                    (default: build-graphics in the repository)
````

Before: `set -euo pipefail`

## Line 18

````bash
#   output-file      the video to write (default: .docs/kinetra-lab-tour.mp4); the texts go next
````

Before: `set -euo pipefail`

## Line 19

````bash
#                    to it under its name: -title.txt, -description.txt and -transcript.json
````

Before: `set -euo pipefail`

## Line 20

````bash
# Needs bash, python3, ffmpeg with libx264 and a kinetra_capture binary in the build directory,
````

Before: `set -euo pipefail`

## Line 21

````bash
# and for the voice one run of tools/capture/setup_voice.sh. The tool renders offscreen with
````

Before: `set -euo pipefail`

## Line 22

````bash
# software Mesa, so it needs no display. Two renders give the same frames, Dotio's part
````

Before: `set -euo pipefail`

## Line 23

````bash
# included, whose player reacts to the enemies.
````

Before: `set -euo pipefail`

## Line 69

````bash
# Before the long render: a video to publish has its voice.
````

Before: `if ! $silent; then`

## Line 80

````bash
# The work folder sits next to the output and comes first: when the output folder cannot be
````

Before: `mkdir -p "$(dirname "$output")"`

## Line 81

````bash
# made or written, the run stops here instead of after the long render, when the EXIT trap
````

Before: `mkdir -p "$(dirname "$output")"`

## Line 82

````bash
# would delete the video. The final mv is then a rename on one file system, not a copy.
````

Before: `mkdir -p "$(dirname "$output")"`

## Line 87

````bash
# The tool says how large its raw frames are and how many there are per second.
````

Before: `read -r size rate < <("$tool" --tour-format)`

## Line 90

````bash
# Raw RGB frames through a pipe: some forty thousand of them, 6 MB each. yuv420p and fast
````

Before: `"$tool" --tour - --transcript "$work/transcript.json" 2> >(grep -v '^MESA' >&2) |`

## Line 91

````bash
# start make the file play in browsers; flat colors compress well at this quality.
````

Before: `"$tool" --tour - --transcript "$work/transcript.json" 2> >(grep -v '^MESA' >&2) |`

## Line 96

````bash
# The texts first: a chapter list the platform would not show stops the run before the voice.
````

Before: `python3 "$tools/tour_text.py" title "$work/transcript.json" ${version:+--version "$version"} > "$work/title.txt"`

## Line 106

````bash
# The picture is copied, not encoded again. The voice comes out some 8 dB quieter than
````

Before: `ffmpeg -loglevel error -y -i "$work/picture.mp4" -i "$work/voice.wav" -map 0:v -map 1:a \`

## Line 107

````bash
# videos usually are, so it is brought to -16 LUFS, and becomes AAC at the 48 kHz players
````

Before: `ffmpeg -loglevel error -y -i "$work/picture.mp4" -i "$work/voice.wav" -map 0:v -map 1:a \`

## Line 108

````bash
# expect.
````

Before: `ffmpeg -loglevel error -y -i "$work/picture.mp4" -i "$work/voice.wav" -map 0:v -map 1:a \`

## Line 123

````bash
# A new video gets a matching thumbnail, so the README never shows frames of an older tour; a
````

Before: `"$tools/tour_thumbnail.sh" "$output"`

## Line 124

````bash
# trial render to another file gets its own thumbnail next to it (tour_thumbnail.sh).
````

Before: `"$tools/tour_thumbnail.sh" "$output"`
