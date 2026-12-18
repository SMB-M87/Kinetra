# Comments of tools/release/needs_build.sh

Raw material, not published: the comments removed from `tools/release/needs_build.sh` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Decides whether the build of Lab can differ between two commits. ci.yml's "changes" job
````

Before: `set -uo pipefail`

## Line 3

````bash
# skips the build and tests of a pull request when it cannot, and the release workflow skips
````

Before: `set -uo pipefail`

## Line 4

````bash
# the cross build of the Windows zip. See tools/release/README.md.
````

Before: `set -uo pipefail`

## Line 5

````bash
#
````

Before: `set -uo pipefail`

## Line 6

````bash
# Usage: tools/release/needs_build.sh <base> <head>
````

Before: `set -uo pipefail`

## Line 7

````bash
#   Run from a Lab checkout of <head> with full history. Prints "false" only when every
````

Before: `set -uo pipefail`

## Line 8

````bash
#   changed Lab path is Markdown, docs/, .agents/ or an issue form (.github/ISSUE_TEMPLATE/),
````

Before: `set -uo pipefail`

## Line 9

````bash
#   except the three below, and, for a
````

Before: `set -uo pipefail`

## Line 10

````bash
#   moved external/Kinetra pointer, every path of that Kinetra range is Markdown, docs/,
````

Before: `set -uo pipefail`

## Line 11

````bash
#   .agents/, .claude/, .codex/config.toml, .github/ or tools/, except the two below.
````

Before: `set -uo pipefail`

## Line 12

````bash
#   Prints "true" otherwise and on any doubt: a missing or unrelated base, a failed
````

Before: `set -uo pipefail`

## Line 13

````bash
#   diff, or a Kinetra clone that does not answer. The reason goes to stderr.
````

Before: `set -uo pipefail`

## Line 14

````bash
#
````

Before: `set -uo pipefail`

## Line 15

````bash
# Neither the build, the tests nor the zip read these paths, with five exceptions that
````

Before: `set -uo pipefail`

## Line 16

````bash
# always build: kinetra_capture_tests reads README.md and checks docs/media/, in Lab and in
````

Before: `set -uo pipefail`

## Line 17

````bash
# Kinetra (the shared-UI GIFs), and the labs/i4sim/blueprints/ directory, its README
````

Before: `set -uo pipefail`

## Line 18

````bash
# included, is copied next to every executable and into the zip. Lab's .github/ is not among
````

Before: `set -uo pipefail`

## Line 19

````bash
# the paths because it is Lab's own CI, apart from GitHub's issue forms, which no workflow reads; Kinetra's .claude/ and .codex/config.toml hold agent
````

Before: `set -uo pipefail`

## Line 20

````bash
# session settings, its .github/ is Kinetra's CI, and its tools/ hold helpers that no
````

Before: `set -uo pipefail`

## Line 21

````bash
# build step runs (CI's docs check, which runs on every pull
````

Before: `set -uo pipefail`

## Line 22

````bash
# request, uses check_docs.py). The zip's own README comes from
````

Before: `set -uo pipefail`

## Line 23

````bash
# tools/release/README-windows.txt. A new input under these paths comes out of the filter:
````

Before: `set -uo pipefail`

## Line 24

````bash
# a Lab path into read_anyway, a Kinetra path into kinetra_read_anyway, since read_anyway
````

Before: `set -uo pipefail`

## Line 25

````bash
# sees only Lab's own paths.
````

Before: `set -uo pipefail`

## Line 34

````bash
# ^$ keeps the empty line of an empty diff out of the paths that are left.
````

Before: `docs='(\.md$|^docs/|^\.agents/|^\.github/ISSUE_TEMPLATE/|^$)'`

## Line 50

````bash
# --no-renames: a rename lists its old and its new path, so a source moved into docs/ or
````

Before: `files="$(git diff --no-renames --name-only "$base" "$head")" || build "git diff $base $head failed"`

## Line 51

````bash
# renamed to .md still counts as a source change.
````

Before: `files="$(git diff --no-renames --name-only "$base" "$head")" || build "git diff $base $head failed"`

## Line 55

````bash
# The decision fails closed: grep's status 1 means "no line", and any other failure, such as a
````

Before: `left=""`

## Line 56

````bash
# broken pattern, builds. Here-strings instead of pipes, so no SIGPIPE can read as "no line".
````

Before: `left=""`

## Line 58

````bash
# Sets $left to the lines of $2 that match none of the pattern $1.
````

Before: `left=""`

## Line 66

````bash
# Succeeds when a line of $2 matches the pattern $1, fails when none does, and builds on an error.
````

Before: `has_match() {`
