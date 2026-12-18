# Comments of tools/tests/check_cloud_setup.sh

Raw material, not published: the comments removed from `tools/tests/check_cloud_setup.sh` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Checks Lab's tools/cloud_setup.sh in a scratch copy of the parts it reads: silent outside a
````

Before: `set -euo pipefail`

## Line 3

````bash
# cloud session, and for a Kinetra commit without its setup script a message that names
````

Before: `set -euo pipefail`

## Line 4

````bash
# CI's clang-format version, or where to find it when the workflow is missing.
````

Before: `set -euo pipefail`

## Line 16

````bash
# A loaded submodule at a commit from before Kinetra's script.
````

Before: `touch "$scratch/external/Kinetra/.git"`
