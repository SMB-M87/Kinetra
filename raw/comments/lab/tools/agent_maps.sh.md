# Comments of tools/agent_maps.sh

Raw material, not published: the comments removed from `tools/agent_maps.sh` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Writes the agent maps of Lab and of the Kinetra submodule with Kinetra's tools/agent_map.py.
````

Before: `set -uo pipefail`

## Line 3

````bash
# .claude/settings.json runs it as a SessionStart hook after tools/cloud_setup.sh, in one
````

Before: `set -uo pipefail`

## Line 4

````bash
# command, because an event's hooks run in parallel and the submodule may not be loaded yet.
````

Before: `set -uo pipefail`

## Line 5

````bash
#
````

Before: `set -uo pipefail`

## Line 6

````bash
# Usage: tools/agent_maps.sh
````

Before: `set -uo pipefail`

## Line 7

````bash
#   Writes docs/agent-map.md and external/Kinetra/docs/agent-map.md, both gitignored. Skips
````

Before: `set -uo pipefail`

## Line 8

````bash
#   with one line when the submodule lacks the tool. Always exits 0.
````

Before: `set -uo pipefail`
