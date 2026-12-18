#!/usr/bin/env bash
set -euo pipefail

kinetra_repo=${KINETRA_REPO:-SMB-M87/Kinetra}
lab_repo=${LAB_REPO:-SMB-M87/Kinetra-Lab}
branch=chore/kinetra-pointer
dry_run=false
case ${1:-} in
    --dry-run) dry_run=true ;;
    '') ;;
    *) echo "usage: $0 [--dry-run]" >&2; exit 2 ;;
esac

as_lab() { if [[ -n ${LAB_TOKEN:-} ]]; then GH_TOKEN=$LAB_TOKEN "$@"; else "$@"; fi; }
as_kinetra() { if [[ -n ${KINETRA_TOKEN:-} ]]; then GH_TOKEN=$KINETRA_TOKEN "$@"; else "$@"; fi; }

note() {
    echo "$*"
    if [[ -n ${GITHUB_STEP_SUMMARY:-} ]]; then echo "$*" >> "$GITHUB_STEP_SUMMARY"; fi
}

target=$(as_kinetra gh api "repos/$kinetra_repo/commits/main" --jq .sha)
current=$(as_lab gh api "repos/$lab_repo/contents/external/Kinetra?ref=main" --jq .sha)
if [[ $current == "$target" ]]; then
    note "Lab main already records Kinetra main ${target:0:7}: nothing to do."
    exit 0
fi

status=$(as_kinetra gh api "repos/$kinetra_repo/compare/$current...$target" --jq .status)
if [[ $status != ahead ]]; then
    echo "::error title=Pointer not behind Kinetra main::Lab records ${current:0:7}, which is not an ancestor of Kinetra main ${target:0:7} (compare: $status). Move the pointer by hand."
    exit 1
fi

own=$(as_lab gh api "repos/$lab_repo/pulls?state=open&head=${lab_repo%%/*}:$branch" --jq '.[0].number // empty')

numbers=$(as_lab gh api --paginate "repos/$lab_repo/pulls?state=open&per_page=100" --jq '.[].number')
wiki_pr=$(as_lab gh api "repos/$lab_repo/pulls?state=open&head=${lab_repo%%/*}:chore/wiki-history" --jq '.[0].number // empty')
if [[ -n $wiki_pr ]]; then
    note "Waiting: $lab_repo#$wiki_pr moves pages to Lab's wiki and relinks the same files; a later run moves the pointer to ${target:0:7}."
    exit 0
fi
for number in $numbers; do
    [[ $number == "$own" ]] && continue
    files=$(as_lab gh api --paginate "repos/$lab_repo/pulls/$number/files?per_page=100" --jq '.[].filename')
    if grep -q -x 'external/Kinetra' <<< "$files"; then
        note "Waiting: $lab_repo#$number changes external/Kinetra and merges first; a later run moves the pointer to ${target:0:7}."
        exit 0
    fi
done

merged=$(as_kinetra gh api "repos/$kinetra_repo/compare/$current...$target" --jq '
    .commits[] | .commit.message | select(test("^Merge pull request #[0-9]+"))
    | split("\n") | "- Kinetra#\(.[0] | capture("#(?<n>[0-9]+)").n): \(.[2] // "")"')
run=""
if [[ -n ${GITHUB_RUN_ID:-} ]]; then
    run=" ([run](${GITHUB_SERVER_URL}/${GITHUB_REPOSITORY}/actions/runs/${GITHUB_RUN_ID}))"
fi
title="chore(external): record Kinetra main at ${target:0:7}"
body="Pointer-only: \`external/Kinetra\` ${current:0:7} → ${target:0:7}, Kinetra \`main\`.

${merged:-- (no merged pull requests listed)}

Opened by Kinetra's \`lab-pointer\` workflow${run}. GitHub merges it with a merge commit once Lab's CI passes; it needs no agent review. A red CI here is fixed like any pointer move."

if [[ -n $own ]]; then
    base=$(as_lab gh api "repos/$lab_repo/git/ref/heads/$branch" --jq .object.sha)
    have=$(as_lab gh api "repos/$lab_repo/contents/external/Kinetra?ref=$base" --jq .sha)
    plan="add a commit to $lab_repo#$own, which records ${have:0:7}"
else
    base=$(as_lab gh api "repos/$lab_repo/git/ref/heads/main" --jq .object.sha)
    have=$current
    plan="open a pull request from $branch"
fi

server=${GITHUB_SERVER_URL:-https://github.com}
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
git init -q "$work/lab"
git -C "$work/lab" fetch -q --depth 1 "$server/$lab_repo.git" "$base"
git -C "$work/lab" -c advice.detachedHead=false checkout -q FETCH_HEAD
git clone -q --depth 1 "$server/$kinetra_repo.wiki.git" "$work/wiki"
git clone -q --depth 1 "$server/$lab_repo.wiki.git" "$work/lab-wiki"
python3 "$(dirname "$0")/wiki_history.py" relink --root "$work/lab" --repo "$lab_repo" \
    --wiki "$kinetra_repo=$work/wiki" --wiki "$lab_repo=$work/lab-wiki" > /dev/null
bash "$(dirname "$0")/format_changes.sh" "$work/lab"
relinked=$(git -C "$work/lab" diff --name-only)
if [[ -n $relinked ]]; then
    plan="$plan, with links to the wikis in $(wc -l <<< "$relinked") files"
    # shellcheck disable=SC2016
    body="$body

Links to pages that moved to [Kinetra's wiki](https://github.com/$kinetra_repo/wiki/Design-documents) or Lab's now point there, in:
$(sed 's/^/- `/; s/$/`/' <<< "$relinked")"
fi

if [[ $dry_run == true ]]; then
    note "Dry run: would $plan, moving the pointer from ${current:0:7} to Kinetra main ${target:0:7}, and turn on auto-merge."
    note "$merged"
    exit 0
fi

if [[ $have != "$target" || -n $relinked ]]; then
    entries=$(jq -n --arg sha "$target" '[{path: "external/Kinetra", mode: "160000", type: "commit", sha: $sha}]')
    while IFS= read -r path; do
        [[ -n $path ]] || continue
        mode=$(git -C "$work/lab" ls-files -s -- "$path" | cut -d' ' -f1)
        entries=$(jq --arg path "$path" --arg mode "$mode" --rawfile content "$work/lab/$path" \
            '. + [{path: $path, mode: $mode, type: "blob", content: $content}]' <<< "$entries")
    done <<< "$relinked"
    tree=$(as_lab gh api "repos/$lab_repo/git/commits/$base" --jq .tree.sha)
    new_tree=$(jq --arg base "$tree" '{base_tree: $base, tree: .}' <<< "$entries" |
        as_lab gh api "repos/$lab_repo/git/trees" --input - --jq .sha)
    commit=$(jq -n --arg message "$title" --arg tree "$new_tree" --arg parent "$base" \
        '{message: $message, tree: $tree, parents: [$parent]}' |
        as_lab gh api "repos/$lab_repo/git/commits" --input - --jq .sha)
    if [[ -n $own ]]; then
        as_lab gh api -X PATCH "repos/$lab_repo/git/refs/heads/$branch" -f sha="$commit" -F force=false > /dev/null
    else
        if as_lab gh api "repos/$lab_repo/git/ref/heads/$branch" > /dev/null 2>&1; then
            as_lab gh api -X DELETE "repos/$lab_repo/git/refs/heads/$branch"
        fi
        as_lab gh api "repos/$lab_repo/git/refs" -f ref="refs/heads/$branch" -f sha="$commit" > /dev/null
    fi
fi

if [[ -n $own ]]; then
    number=$own
    as_lab gh api -X PATCH "repos/$lab_repo/pulls/$number" -f title="$title" -f body="$body" > /dev/null
else
    number=$(as_lab gh api "repos/$lab_repo/pulls" -f title="$title" -f head="$branch" -f base=main \
        -f body="$body" --jq .number)
fi
as_lab gh pr merge "$number" --repo "$lab_repo" --auto --merge
note "$lab_repo#$number records Kinetra main ${target:0:7}; auto-merge is on."
