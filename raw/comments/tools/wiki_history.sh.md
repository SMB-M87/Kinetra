# Comments of tools/wiki_history.sh

Raw material, not published: the comments removed from `tools/wiki_history.sh` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Keeps this repository's GitHub wiki current. It moves the pages in the docs/wiki/ outbox
````

Before: `set -euo pipefail`

## Line 3

````bash
# to the wiki (tools/wiki_history.py move), writes a page for every merged pull request
````

Before: `set -euo pipefail`

## Line 4

````bash
# (tools/wiki_design.py record), publishes the documentation and the design indexes
````

Before: `set -euo pipefail`

## Line 5

````bash
# (tools/wiki_publish.py publish, with the pages of the wiki branch when origin has it) and
````

Before: `set -euo pipefail`

## Line 6

````bash
# pushes the wiki. Then it opens a pull request from
````

Before: `set -euo pipefail`

## Line 7

````bash
# chore/wiki-history that removes the moved files and relinks, and turns on auto-merge, so
````

Before: `set -euo pipefail`

## Line 8

````bash
# GitHub merges it once CI passes.
````

Before: `set -euo pipefail`

## Line 9

````bash
# .github/workflows/wiki-history.yml runs it in Kinetra and in Kinetra-Lab after each push
````

Before: `set -euo pipefail`

## Line 10

````bash
# to main or to the wiki branch, hourly and by hand, always from a checkout of main.
````

Before: `set -euo pipefail`

## Line 11

````bash
#
````

Before: `set -euo pipefail`

## Line 12

````bash
# Usage: wiki_history.sh [--dry-run]   (from the repository root, at the commit to publish)
````

Before: `set -euo pipefail`

## Line 13

````bash
#   --dry-run  clone both wikis, say what would move, be recorded and be published, write and
````

Before: `set -euo pipefail`

## Line 14

````bash
#              push nothing.
````

Before: `set -euo pipefail`

## Line 15

````bash
# Environment:
````

Before: `set -euo pipefail`

## Line 16

````bash
#   REPO        OWNER/NAME of this repository (the workflow's github.repository).
````

Before: `set -euo pipefail`

## Line 17

````bash
#   OTHER_REPO  OWNER/NAME of the other repository, whose wiki is read for its links.
````

Before: `set -euo pipefail`

## Line 18

````bash
#   WIKI_TOKEN  a token that may write contents and pull requests in REPO; not read in a dry run.
````

Before: `set -euo pipefail`

## Line 19

````bash
#   WIKI_PUSH_TOKEN  pushes the wiki; default WIKI_TOKEN. The workflow passes its own token
````

Before: `set -euo pipefail`

## Line 20

````bash
#               with contents: write, which GitHub lets push to the repository's wiki.
````

Before: `set -euo pipefail`

## Line 21

````bash
#   GH_TOKEN    a token that reads REPO's pull requests (the workflow's own).
````

Before: `set -euo pipefail`

## Line 22

````bash
#   GITHUB_SERVER_URL  default https://github.com; Actions sets it.
````

Before: `set -euo pipefail`

## Line 23

````bash
# Needs bash, git, gh, jq and Python 3.
````

Before: `set -euo pipefail`

## Line 24

````bash
#
````

Before: `set -euo pipefail`

## Line 25

````bash
# The wiki is pushed before the pull request opens, so a link it adds always has its page.
````

Before: `set -euo pipefail`

## Line 26

````bash
# While its own pull request or Lab's pointer pull request (chore/kinetra-pointer, opened by
````

Before: `set -euo pipefail`

## Line 27

````bash
# tools/lab_pointer.sh, which relinks the same files) is open, it moves nothing: that one
````

Before: `set -euo pipefail`

## Line 28

````bash
# merges first, and a later run moves what was finished since. It still publishes. Every
````

Before: `set -euo pipefail`

## Line 29

````bash
# failure stops it with a non-zero status.
````

Before: `set -euo pipefail`

## Line 64

````bash
# Both repositories are public, so the wikis clone without a token; this one pushes with it.
````

Before: `server=${GITHUB_SERVER_URL:-https://github.com}`

## Line 78

````bash
# The pull requests of the last updates; an hourly run never misses a hundred merges.
````

Before: `if gh api "repos/$repo/pulls?state=closed&sort=updated&direction=desc&per_page=100" > "$work/pulls.json"; then`

## Line 87

````bash
# The explaining pages come from the wiki branch when origin has it; without it, from main.
````

Before: `docs=()`

## Line 103

````bash
# Publishes from this commit, which still holds the files just moved: the publisher skips
````

Before: `python3 "$(dirname "$tool")/wiki_publish.py" publish --repo "$repo" --wiki "$work/wiki" \`

## Line 104

````bash
# a page that is history already.
````

Before: `python3 "$(dirname "$tool")/wiki_publish.py" publish --repo "$repo" --wiki "$work/wiki" \`

## Line 109

````bash
# The lines are on the log already; the run's summary gets them too.
````

Before: `if [[ -n ${GITHUB_STEP_SUMMARY:-} ]]; then`

## Line 133

````bash
# A wiki URL in place of a path can overflow a comment line; format as CI checks.
````

Before: `bash "$(dirname "$tool")/format_changes.sh" .`

## Line 146

````bash
# shellcheck disable=SC2016 # the backticks are Markdown, not a command
````

Before: `body="Removes the pages of \'docs/wiki/\', which are now pages of the [wiki](https://github.com/$repo/wiki) (a dated one under [Design documents](https://github.com/$repo/wiki/Design-documents)), and points every link to them at the wiki. Moved from ${sha:0:7}:`

## Line 156

````bash
# A branch left by a closed pull request is this script's own; start it again.
````

Before: `if git ls-remote --exit-code --heads origin "$branch" > /dev/null; then`
