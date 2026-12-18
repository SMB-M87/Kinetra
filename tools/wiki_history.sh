#!/usr/bin/env bash
# Keeps this repository's GitHub wiki current. It moves the pages in the docs/wiki/ outbox
# to the wiki (tools/wiki_history.py move), writes a page for every merged pull request
# (tools/wiki_design.py record), publishes the documentation and the design indexes
# (tools/wiki_publish.py publish, with the pages of the wiki branch when origin has it) and
# pushes the wiki. Then it opens a pull request from
# chore/wiki-history that removes the moved files and relinks, and turns on auto-merge, so
# GitHub merges it once CI passes.
# .github/workflows/wiki-history.yml runs it in Kinetra and in Kinetra-Lab after each push
# to main or to the wiki branch, hourly and by hand, always from a checkout of main.
#
# Usage: wiki_history.sh [--dry-run]   (from the repository root, at the commit to publish)
#   --dry-run  clone both wikis, say what would move, be recorded and be published, write and
#              push nothing.
# Environment:
#   REPO        OWNER/NAME of this repository (the workflow's github.repository).
#   OTHER_REPO  OWNER/NAME of the other repository, whose wiki is read for its links.
#   WIKI_TOKEN  a token that may write contents and pull requests in REPO; not read in a dry run.
#   WIKI_PUSH_TOKEN  pushes the wiki; default WIKI_TOKEN. The workflow passes its own token
#               with contents: write, which GitHub lets push to the repository's wiki.
#   GH_TOKEN    a token that reads REPO's pull requests (the workflow's own).
#   GITHUB_SERVER_URL  default https://github.com; Actions sets it.
# Needs bash, git, gh, jq and Python 3.
#
# The wiki is pushed before the pull request opens, so a link it adds always has its page.
# While its own pull request or Lab's pointer pull request (chore/kinetra-pointer, opened by
# tools/lab_pointer.sh, which relinks the same files) is open, it moves nothing: that one
# merges first, and a later run moves what was finished since. It still publishes. Every
# failure stops it with a non-zero status.
set -euo pipefail

repo=${REPO:?REPO is OWNER/NAME of this repository}
other=${OTHER_REPO:?OTHER_REPO is OWNER/NAME of the other repository}
branch=chore/wiki-history
dry_run=false
case ${1:-} in
    --dry-run) dry_run=true ;;
    '') ;;
    *) echo "usage: $0 [--dry-run]" >&2; exit 2 ;;
esac

tool=tools/wiki_history.py
[[ -f $tool ]] || tool=external/Kinetra/tools/wiki_history.py

note() {
    echo "$*"
    if [[ -n ${GITHUB_STEP_SUMMARY:-} ]]; then echo "$*" >> "$GITHUB_STEP_SUMMARY"; fi
}

move=true
if [[ $dry_run != true ]]; then
    : "${WIKI_TOKEN:?WIKI_TOKEN is needed to push the wiki and open the pull request}"
    for head in "$branch" chore/kinetra-pointer; do
        open=$(gh api "repos/$repo/pulls?state=open&head=${repo%%/*}:$head" --jq '.[0].number // empty')
        if [[ -n $open && $move == true ]]; then
            note "Waiting: $repo#$open ($head) merges first; a later run moves what was finished since."
            move=false
        fi
    done
fi

work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
# Both repositories are public, so the wikis clone without a token; this one pushes with it.
server=${GITHUB_SERVER_URL:-https://github.com}
git clone -q "$server/$repo.wiki.git" "$work/wiki"
git clone -q "$server/$other.wiki.git" "$work/other-wiki"

sha=$(git rev-parse HEAD)
flags=()
[[ $dry_run == true ]] && flags=(--dry-run)
: > "$work/moved"
: > "$work/recorded"
if [[ $move == true ]]; then
    python3 "$tool" move --repo "$repo" --sha "$sha" \
        --wiki "$repo=$work/wiki" --wiki "$other=$work/other-wiki" "${flags[@]}" | tee "$work/moved"
fi
# The pull requests of the last updates; an hourly run never misses a hundred merges.
if gh api "repos/$repo/pulls?state=closed&sort=updated&direction=desc&per_page=100" > "$work/pulls.json"; then
    python3 "$(dirname "$tool")/wiki_design.py" record --repo "$repo" --wiki "$work/wiki" \
        --pulls "$work/pulls.json" "${flags[@]}" | tee "$work/recorded"
elif [[ $dry_run == true ]]; then
    echo "Could not read the pull requests; the dry run records none."
else
    exit 1
fi
# The explaining pages come from the wiki branch when origin has it; without it, from main.
docs=()
docs_branch=$(python3 "$(dirname "$tool")/wiki_publish.py" branch)
set +e
git ls-remote --exit-code --heads origin "$docs_branch" > /dev/null
found=$?
set -e
if [[ $found == 0 ]]; then
    git fetch -q --depth 1 origin "$docs_branch"
    mkdir "$work/docs"
    git archive FETCH_HEAD | tar -x -C "$work/docs"
    docs=(--docs "$work/docs")
elif [[ $found != 2 ]]; then
    echo "Could not ask origin for the $docs_branch branch." >&2
    exit 1
fi
# Publishes from this commit, which still holds the files just moved: the publisher skips
# a page that is history already.
python3 "$(dirname "$tool")/wiki_publish.py" publish --repo "$repo" --wiki "$work/wiki" \
    --other "$other" "${docs[@]}" "${flags[@]}" | tee "$work/published"

if [[ $dry_run == true ]]; then
    # The lines are on the log already; the run's summary gets them too.
    if [[ -n ${GITHUB_STEP_SUMMARY:-} ]]; then
        tail -n 1 "$work/moved" >> "$GITHUB_STEP_SUMMARY"
        tail -n 1 "$work/recorded" >> "$GITHUB_STEP_SUMMARY" 2> /dev/null || true
        tail -n 1 "$work/published" >> "$GITHUB_STEP_SUMMARY"
    fi
    exit 0
fi

count=$(grep -c '^move ' "$work/moved" || true)
recorded=$(grep -c '^record ' "$work/recorded" || true)
author=(-c user.name='github-actions[bot]' -c user.email='41898282+github-actions[bot]@users.noreply.github.com')
header() { printf 'http.%s/.extraheader=AUTHORIZATION: basic %s' "$server" "$(printf 'x-access-token:%s' "$1" | base64 -w0)"; }
auth=(-c "$(header "$WIKI_TOKEN")")
wiki_auth=(-c "$(header "${WIKI_PUSH_TOKEN:-$WIKI_TOKEN}")")

git -C "$work/wiki" add -A
if ! git -C "$work/wiki" diff --cached --quiet; then
    git -C "$work/wiki" "${author[@]}" commit -q -m "Publish $repo at ${sha:0:7}; move $count pages, record $recorded pull requests"
    git -C "$work/wiki" "${wiki_auth[@]}" push -q origin HEAD
    note "Published $repo at ${sha:0:7} to its wiki: $(tail -n 1 "$work/published")"
fi

[[ $move == true ]] || exit 0
# A wiki URL in place of a path can overflow a comment line; format as CI checks.
bash "$(dirname "$tool")/format_changes.sh" .
if git diff --quiet; then
    note "Nothing to move and no links to change."
    exit 0
fi

title="docs: move $count finished pages to the wiki"
[[ $count == 0 ]] && title="docs: point links to finished pages at the wiki"
run=""
if [[ -n ${GITHUB_RUN_ID:-} ]]; then
    run=" ([run](${GITHUB_SERVER_URL}/${GITHUB_REPOSITORY}/actions/runs/${GITHUB_RUN_ID}))"
fi
# shellcheck disable=SC2016 # the backticks are Markdown, not a command
body="Removes the pages of \`docs/wiki/\`, which are now pages of the [wiki](https://github.com/$repo/wiki) (a dated one under [Design documents](https://github.com/$repo/wiki/Design-documents)), and points every link to them at the wiki. Moved from ${sha:0:7}:

$(sed -n 's/^move \(.*\) -> wiki page .*/- `\1`/p' "$work/moved")

Opened by the \`wiki-history\` workflow${run}. GitHub merges it with a merge commit once CI passes; it needs no agent review. See https://github.com/SMB-M87/Kinetra/wiki/Tools#wiki_historypy."

git switch -q -C "$branch"
git add -u
git "${author[@]}" commit -q -m "$title"
# A branch left by a closed pull request is this script's own; start it again.
if git ls-remote --exit-code --heads origin "$branch" > /dev/null; then
    git "${auth[@]}" push -q origin --delete "$branch"
fi
git "${auth[@]}" push -q origin "$branch"
number=$(GH_TOKEN=$WIKI_TOKEN gh api "repos/$repo/pulls" -f title="$title" -f head="$branch" -f base=main \
    -f body="$body" --jq .number)
GH_TOKEN=$WIKI_TOKEN gh pr merge "$number" --repo "$repo" --auto --merge
note "$repo#$number removes $count pages now in the wiki; auto-merge is on."
