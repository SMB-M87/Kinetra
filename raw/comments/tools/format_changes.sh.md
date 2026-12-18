# Comments of tools/format_changes.sh

Raw material, not published: the comments removed from `tools/format_changes.sh` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Formats the C and C++ files that differ from HEAD in a checkout, with the clang-format
````

Before: `set -euo pipefail`

## Line 3

````bash
# version CI checks with (clang_format_version in tools/cloud_setup.sh). wiki_history.sh and
````

Before: `set -euo pipefail`

## Line 4

````bash
# lab_pointer.sh run it after a relink: a wiki URL in place of a path lengthens a comment,
````

Before: `set -euo pipefail`

## Line 5

````bash
# and CI's format check would fail on the line it overflows.
````

Before: `set -euo pipefail`

## Line 6

````bash
#
````

Before: `set -euo pipefail`

## Line 7

````bash
# Usage: format_changes.sh CHECKOUT
````

Before: `set -euo pipefail`

## Line 8

````bash
# Installs that clang-format from PyPI into a temporary virtual environment when PATH does
````

Before: `set -euo pipefail`

## Line 9

````bash
# not find it. Needs bash, git and Python 3 with venv.
````

Before: `set -euo pipefail`

## Line 27

````bash
# Each file finds the .clang-format of its own repository.
````

Before: `(cd "$checkout" && "$formatter" -i -- "${files[@]}")`
