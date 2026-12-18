# Comments of tools/capture/releases/v0_2_0/film.sh

Raw material, not published: the comments removed from `tools/capture/releases/v0_2_0/film.sh` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Produces the v0.2.0 video from source: the directed Evo build records the footage, Kokoro
````

Before: `set -euo pipefail`

## Line 3

````bash
# speaks the script, and edit.py cuts picture, labels, voice and music together. See README.md.
````

Before: `set -euo pipefail`

## Line 4

````bash
#
````

Before: `set -euo pipefail`

## Line 5

````bash
# Usage: film.sh BUILD-DIRECTORY OUTPUT.mp4 VOICE-DIRECTORY
````

Before: `set -euo pipefail`

## Line 6

````bash
#   The title, description, transcript, subtitles and thumbnail go next to OUTPUT under its name.
````

Before: `set -euo pipefail`

## Line 7

````bash
#   KINETRA_FILM_WORK, when set, keeps the footage and the voice between runs.
````

Before: `set -euo pipefail`

## Line 27

````bash
# The director is a patch on Evo's recording loop, applied for this build only.
````

Before: `undo() {`
