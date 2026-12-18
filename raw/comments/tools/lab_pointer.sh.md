# Comments of tools/lab_pointer.sh

Raw material, not published: the comments removed from `tools/lab_pointer.sh` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Moves Kinetra-Lab's submodule pointer to Kinetra main: opens Lab's pointer-only pull request,
````

Before: `set -euo pipefail`

## Line 3

````bash
# or adds a commit to the one that is open, and turns on auto-merge, so GitHub merges it once
````

Before: `set -euo pipefail`

## Line 4

````bash
# Lab's CI passes. .github/workflows/lab-pointer.yml runs it after each push to main, hourly
````

Before: `set -euo pipefail`

## Line 5

````bash
# and by hand; the steps it replaces are in https://github.com/SMB-M87/Kinetra/wiki/Work-workflow#changes-across-kinetra-and-lab.
````

Before: `set -euo pipefail`

## Line 6

````bash
#
````

Before: `set -euo pipefail`

## Line 7

````bash
# Usage: tools/lab_pointer.sh [--dry-run]
````

Before: `set -euo pipefail`

## Line 8

````bash
#   --dry-run  read everything and say what it would do, but write nothing.
````

Before: `set -euo pipefail`

## Line 9

````bash
# Environment:
````

Before: `set -euo pipefail`

## Line 10

````bash
#   LAB_TOKEN      a token that may write contents and pull requests in Kinetra-Lab (the
````

Before: `set -euo pipefail`

## Line 11

````bash
#                  workflow passes the LAB_POINTER_TOKEN secret); without it, gh's own login.
````

Before: `set -euo pipefail`

## Line 12

````bash
#   KINETRA_TOKEN  a token that reads Kinetra (the workflow's own); without it, gh's own login.
````

Before: `set -euo pipefail`

## Line 13

````bash
#   KINETRA_REPO, LAB_REPO  default SMB-M87/Kinetra and SMB-M87/Kinetra-Lab.
````

Before: `set -euo pipefail`

## Line 14

````bash
# Needs bash, git, gh, jq and Python 3.
````

Before: `set -euo pipefail`

## Line 15

````bash
#
````

Before: `set -euo pipefail`

## Line 16

````bash
# It writes nothing when Lab main already records Kinetra main, and nothing while another open
````

Before: `set -euo pipefail`

## Line 17

````bash
# Lab pull request changes external/Kinetra: that pull request records the Kinetra commit it was
````

Before: `set -euo pipefail`

## Line 18

````bash
# verified with and merges first, and a later run catches up. Every API failure stops it with a
````

Before: `set -euo pipefail`

## Line 19

````bash
# non-zero status, so a failed run shows in Kinetra's Actions instead of passing as "nothing to do".
````

Before: `set -euo pipefail`

## Line 20

````bash
#
````

Before: `set -euo pipefail`

## Line 21

````bash
# Kinetra's wiki-history workflow removes finished design documents that Lab may still link
````

Before: `set -euo pipefail`

## Line 22

````bash
# to through external/Kinetra. The pointer commit therefore also carries Lab's files with those
````

Before: `set -euo pipefail`

## Line 23

````bash
# links pointing at the wikis (tools/wiki_history.py relink, as Lab's own wiki-history run would
````

Before: `set -euo pipefail`

## Line 24

````bash
# rewrite them), so Lab's docs check passes. It waits while Lab's wiki-history pull request
````

Before: `set -euo pipefail`

## Line 25

````bash
# (chore/wiki-history) is open, which changes the same files.
````

Before: `set -euo pipefail`

## Line 38

````bash
# Each repository is called with its own token: the Lab token may be limited to Kinetra-Lab.
````

Before: `as_lab() { if [[ -n ${LAB_TOKEN:-} ]]; then GH_TOKEN=$LAB_TOKEN "$@"; else "$@"; fi; }`

## Line 42

````bash
# Prints a line, and adds it to the run's summary on GitHub.
````

Before: `note() {`

## Line 55

````bash
# Kinetra main only moves forward. Anything else, such as a pointer to a squashed branch
````

Before: `status=$(as_kinetra gh api "repos/$kinetra_repo/compare/$current...$target" --jq .status)`

## Line 56

````bash
# commit, needs a person.
````

Before: `status=$(as_kinetra gh api "repos/$kinetra_repo/compare/$current...$target" --jq .status)`

## Line 63

````bash
# The open pull request of this script, if any.
````

Before: `own=$(as_lab gh api "repos/$lab_repo/pulls?state=open&head=${lab_repo%%/*}:$branch" --jq '.[0].number // empty')`

## Line 66

````bash
# Wait while another pull request moves the pointer. The file list is read into a variable
````

Before: `numbers=$(as_lab gh api --paginate "repos/$lab_repo/pulls?state=open&per_page=100" --jq '.[].number')`

## Line 67

````bash
# first: grep -q in a pipe could end gh early, and under pipefail that would read as "no".
````

Before: `numbers=$(as_lab gh api --paginate "repos/$lab_repo/pulls?state=open&per_page=100" --jq '.[].number')`

## Line 83

````bash
# The Kinetra pull requests the move brings, for the description.
````

Before: `merged=$(as_kinetra gh api "repos/$kinetra_repo/compare/$current...$target" --jq '`

## Line 108

````bash
# Lab at the commit the pointer commit builds on, with its links to designs in Kinetra's wiki
````

Before: `server=${GITHUB_SERVER_URL:-https://github.com}`

## Line 109

````bash
# rewritten. Both repositories are public, so this reads without a token.
````

Before: `server=${GITHUB_SERVER_URL:-https://github.com}`

## Line 124

````bash
# shellcheck disable=SC2016 # the backticks are Markdown, not a command
````

Before: `body="$body`

## Line 138

````bash
# One commit with the gitlink and the relinked files, made through the API.
````

Before: `entries=$(jq -n --arg sha "$target" '[{path: "external/Kinetra", mode: "160000", type: "commit", sha: $sha}]')`

## Line 147

````bash
# Through standard input: one argument may hold at most 128 KiB, and a page can be larger.
````

Before: `new_tree=$(jq --arg base "$tree" '{base_tree: $base, tree: .}' <<< "$entries" |`

## Line 154

````bash
# The new commit's parent is the branch head, so this is a fast-forward.
````

Before: `as_lab gh api -X PATCH "repos/$lab_repo/git/refs/heads/$branch" -f sha="$commit" -F force=false > /dev/null`

## Line 157

````bash
# A branch left by a closed pull request is this script's own; start it again from main.
````

Before: `if as_lab gh api "repos/$lab_repo/git/ref/heads/$branch" > /dev/null 2>&1; then`
