# Comments of tools/build.sh

Raw material, not published: the comments removed from `tools/build.sh` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Builds and tests Kinetra and Lab, and cross-builds the Windows executables when MinGW-w64, Ninja and ccache are present.
````

Before: `set -euo pipefail`

## Line 5

````bash
# Work from the repository root, one level above this script, so any directory works.
````

Before: `cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.."`

## Line 16

````bash
# Only discard generated configuration; never remove the build directory.
````

Before: `rm -f -- "$cache"`

## Line 22

````bash
# Prints the tools the Windows cross build needs but cannot find; empty when all are present.
````

Before: `missing_windows_tools() {`

## Line 25

````bash
# The `windows` preset uses the MinGW-w64 toolchain file, Ninja and ccache.
````

Before: `for tool in x86_64-w64-mingw32-g++ ninja ccache; do`

## Line 29

````bash
# `:-` keeps an empty array valid under `set -u` in bash before 4.4.
````

Before: `echo "${missing[*]:-}"`

## Line 48

````bash
# Windows executables are only built, not tested: the tests would run through
````

Before: `missing="$(missing_windows_tools)"`

## Line 49

````bash
# WSL interop and open graphics windows on the Windows desktop.
````

Before: `missing="$(missing_windows_tools)"`
