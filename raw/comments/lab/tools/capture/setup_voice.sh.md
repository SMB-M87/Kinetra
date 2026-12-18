# Comments of tools/capture/setup_voice.sh

Raw material, not published: the comments removed from `tools/capture/setup_voice.sh` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Sets up the voice of the tour video: a Python environment with the kokoro-onnx package and
````

Before: `set -euo pipefail`

## Line 3

````bash
# the Kokoro model files (Apache-2.0), which tour_voice.py speaks the tour's lines with. Run it
````

Before: `set -euo pipefail`

## Line 4

````bash
# once; capture_tour.sh then adds the voice to the video. The files (some 500 MB) go to the
````

Before: `set -euo pipefail`

## Line 5

````bash
# ignored .docs/ directory, never into Git.
````

Before: `set -euo pipefail`

## Line 6

````bash
#
````

Before: `set -euo pipefail`

## Line 7

````bash
# Usage: tools/capture/setup_voice.sh [directory]
````

Before: `set -euo pipefail`

## Line 8

````bash
#   directory  where the environment and the model go (default: .docs/voice in the repository)
````

Before: `set -euo pipefail`

## Line 9

````bash
# Needs bash, python3 with venv, curl and sha256sum, and access to pypi.org and github.com. A
````

Before: `set -euo pipefail`

## Line 10

````bash
# model file that is already there with the expected checksum is kept, so a second run is quick.
````

Before: `set -euo pipefail`

## Line 16

````bash
# The model files of kokoro-onnx's release model-files-v1.0, with their SHA-256 checksums: a
````

Before: `release=https://github.com/thewh1teagle/kokoro-onnx/releases/download/model-files-v1.0`

## Line 17

````bash
# download that is cut off or changed stops here instead of giving the video another voice.
````

Before: `release=https://github.com/thewh1teagle/kokoro-onnx/releases/download/model-files-v1.0`
