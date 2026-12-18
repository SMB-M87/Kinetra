# Comments of tools/capture/releases/v0_3_0/footage.sh

Raw material, not published: the comments removed from `tools/capture/releases/v0_3_0/footage.sh` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Records the footage of the v0.3.0 video so far: runs the release-shot checks of this build first,
````

Before: `set -euo pipefail`

## Line 3

````bash
# applies the v0.2.0 video's director to Evo for this build only, films the shots of shoot.sh and
````

Before: `set -euo pipefail`

## Line 4

````bash
# takes the director off again. See README.md.
````

Before: `set -euo pipefail`

## Line 5

````bash
#
````

Before: `set -euo pipefail`

## Line 6

````bash
# Usage: footage.sh BUILD-DIRECTORY OUTPUT-DIRECTORY [SHOT...]
````

Before: `set -euo pipefail`

## Line 15

````bash
# The release-shot checks grow the scenes headless with Evo as it is, without the director, and
````

Before: `cmake --build "$build" --target kinetra_evo --parallel 3`

## Line 16

````bash
# require what the shots show; they test the choice of scene, so they run here and in no CI run.
````

Before: `cmake --build "$build" --target kinetra_evo --parallel 3`

## Line 30

````bash
# The schools read the blueprints from the repository.
````

Before: `cd "$repo"`
