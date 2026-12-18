# Comments of tools/release/release_text.sh

Raw material, not published: the comments removed from `tools/release/release_text.sh` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Prints the text of a version's release on GitHub: the version's page in docs/releases without
````

Before: `set -euo pipefail`

## Line 3

````bash
# its title, with its links to files on main pointed at the version's tag, so that they keep
````

Before: `set -euo pipefail`

## Line 4

````bash
# showing the state the text describes. release.yml and tour.yml give it to the release they
````

Before: `set -euo pipefail`

## Line 5

````bash
# create. See tools/release/README.md#versions.
````

Before: `set -euo pipefail`

## Line 6

````bash
#
````

Before: `set -euo pipefail`

## Line 7

````bash
# Usage: tools/release/release_text.sh [--pull-requests] VERSION
````

Before: `set -euo pipefail`

## Line 8

````bash
#   VERSION          the version, such as v0.1.0; its page is docs/releases/VERSION.md
````

Before: `set -euo pipefail`

## Line 9

````bash
#   --pull-requests  also print GitHub's list of the pull requests since the version before,
````

Before: `set -euo pipefail`

## Line 10

````bash
#                    folded below the text; needs gh with a token, and the tag on GitHub
````

Before: `set -euo pipefail`

## Line 11

````bash
# Reads GH_REPO as the repository's owner/name (default SMB-M87/Kinetra-Lab). Exits 1 when the
````

Before: `set -euo pipefail`

## Line 12

````bash
# version has no page, with the reason on stderr.
````

Before: `set -euo pipefail`

## Line 34

````bash
# The release has the version as its title already, so the page's own title and the blank
````

Before: `awk -v main="github.com/$slug/(blob|tree)/main/" -v tag="$version" '`

## Line 35

````bash
# lines after it go. A link to main would show a later state than the one released.
````

Before: `awk -v main="github.com/$slug/(blob|tree)/main/" -v tag="$version" '`

## Line 51

````bash
# GitHub starts the list at the release before this tag; for the first version it is every
````

Before: `list=$(gh api -X POST "repos/$slug/releases/generate-notes" -f tag_name="$version" --jq .body)`

## Line 52

````bash
# pull request so far, which is why it is folded.
````

Before: `list=$(gh api -X POST "repos/$slug/releases/generate-notes" -f tag_name="$version" --jq .body)`
