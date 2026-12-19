# Comments of tools/cloud_setup.sh

Raw material, not published: the comments removed from `tools/cloud_setup.sh` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Prepares a Claude Code cloud session to build Kinetra-Lab: loads the Kinetra submodule when
````

Before: `set -uo pipefail`

## Line 3

````bash
# the checkout lacks it, then runs Kinetra's tools/cloud_setup.sh with Lab's own package,
````

Before: `set -uo pipefail`

## Line 4

````bash
# nlohmann JSON. .claude/settings.json runs it as a SessionStart hook. See
````

Before: `set -uo pipefail`

## Line 5

````bash
# https://github.com/SMB-M87/Kinetra/wiki/Tools#cloud_setupsh.
````

Before: `set -uo pipefail`

## Line 6

````bash
#
````

Before: `set -uo pipefail`

## Line 7

````bash
# Usage: tools/cloud_setup.sh
````

Before: `set -uo pipefail`

## Line 8

````bash
#   Does nothing outside a cloud session (CLAUDE_CODE_REMOTE other than "true"). Always exits
````

Before: `set -uo pipefail`

## Line 9

````bash
#   0 and prints one line, which Claude Code adds to the agent's context.
````

Before: `set -uo pipefail`

## Line 16

````bash
# Only a checkout without the submodule: on a resumed session the agent may have moved it on
````

Before: `if [[ ! -e external/Kinetra/.git ]]; then`

## Line 17

````bash
# purpose, and git submodule update would reset it to the commit Lab records.
````

Before: `if [[ ! -e external/Kinetra/.git ]]; then`

## Line 27

````bash
# A submodule moved to a Kinetra commit from before the script, or an interrupted checkout.
````

Before: `version=$(sed -n 's/^  CLANG_FORMAT_VERSION: "\(.*\)"$/\1/p' .github/workflows/ci.yml 2> /dev/null)`

## Line 28

````bash
# The version comes from Lab's own CI, which this commit holds, not from a Kinetra page
````

Before: `version=$(sed -n 's/^  CLANG_FORMAT_VERSION: "\(.*\)"$/\1/p' .github/workflows/ci.yml 2> /dev/null)`

## Line 29

````bash
# that an old commit may not have.
````

Before: `version=$(sed -n 's/^  CLANG_FORMAT_VERSION: "\(.*\)"$/\1/p' .github/workflows/ci.yml 2> /dev/null)`

## Line 41

````bash
# i4sim needs nlohmann JSON in every build, headless included. The README's Debian and Ubuntu
````

Before: `exec bash "$kinetra_setup" nlohmann-json3-dev`

## Line 42

````bash
# row and CI's Ubuntu step install Kinetra's set plus the same Lab packages; change all three
````

Before: `exec bash "$kinetra_setup" nlohmann-json3-dev`

## Line 43

````bash
# together.
````

Before: `exec bash "$kinetra_setup" nlohmann-json3-dev`
