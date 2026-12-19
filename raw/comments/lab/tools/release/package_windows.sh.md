# Comments of tools/release/package_windows.sh

Raw material, not published: the comments removed from `tools/release/package_windows.sh` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Packages a Windows cross build (the "windows" CMake preset) into a zip that runs
````

Before: `set -euo pipefail`

## Line 3

````bash
# without installing anything: the launcher (kinetra.exe, which starts every lab),
````

Before: `set -euo pipefail`

## Line 4

````bash
# SDL2.dll, the i4sim blueprints and the licenses. The standalone lab executables stay
````

Before: `set -euo pipefail`

## Line 5

````bash
# out of the zip (#934). See tools/release/README.md.
````

Before: `set -euo pipefail`

## Line 6

````bash
#
````

Before: `set -euo pipefail`

## Line 7

````bash
# Usage: tools/release/package_windows.sh <build-dir> <output.zip>
````

Before: `set -euo pipefail`
