# Finished history to the wiki

Status: implemented · Branch: `ccr-b073bd11-llfvei` in Kinetra and Kinetra-Lab · Related: [roadmap item](../roadmap.md#now), Lab's item *Lean process and documentation reset*, [decisions of 2026-11-30](https://github.com/SMB-M87/Kinetra-Lab/pull/227)

The third step of the *Lean process and documentation reset*. After every merge, a workflow in each repository copies the finished design documents to that repository's GitHub wiki and opens a pull request that removes them, with every link to them pointing at the wiki. GitHub merges that pull request once CI passes. The review lessons' history and Lab's measurement log go the same way, through an outbox, `docs/wiki/`, that the workflow empties into the wiki.

[Directory guide](README.md) · [Documentation index](../README.md)

## Problem

- **Finished designs cost every search.** `docs/design/` holds 55 finished design documents in Kinetra and 115 in Lab, all implemented or abandoned. An agent searching for a topic (`git grep`, the index) reads through them, and only the one or two documents of its own branch are current ([AGENTS.md](../../AGENTS.md#development-cycle)).
- **History pages that grow.** `docs/review-lessons.md` in both repositories and the *Measured changes* table and finished hotspots of Lab's `docs/performance.md` record what happened. Agents read the checklist and the open hotspots, not this history. The reset decided that both move to the wiki ([decisions](https://github.com/SMB-M87/Kinetra-Lab/pull/227)).
- **Links hold the history in place.** Outside `docs/design/`, 26 lines in Kinetra and 88 in Lab link a design document, three of them comments in Lab's tests (`labs/dotio/tests/dotio_tests.cpp:701`). Lab links 59 times into `external/Kinetra/docs/design/`, and Kinetra links 34 times to `Kinetra-Lab/blob/main/docs/design/`. Deleting a document breaks every one of them, and the relative ones fail `check_docs.py`.
- **A pull request opened by a workflow's own token starts no CI.** Both repositories protect `main` with the required check `checks`, so such a pull request never merges. `lab-pointer` solves the same problem with a token of its own ([workflow](../../.github/workflows/lab-pointer.yml)).

Goals:

- After a merge to `main` in either repository, every design document there with status implemented or abandoned is in that repository's wiki, and a pull request with auto-merge on removes it, its index row and every link to its old path.
- A moved page reads as it did. Its links to repository files point at the commit it was moved from, and its links to other moved designs point at their wiki pages, in both wikis.
- A link to a design in the other repository becomes a wiki link once that design is in the other wiki. When `lab-pointer` moves Lab's pointer past a Kinetra design's removal, its pointer commit carries Lab's rewritten links, so Lab's docs check passes.
- Kinetra's and Lab's review lessons, and Lab's measured changes and finished hotspots, are wiki pages, and the repository keeps only current text.

Non-goals:

- One roadmap in Lab, the reset's last step.
- A browsable copy of the current pages, which stays the idea *Documentation as a site*.
- ADRs, which stay in `docs/decisions/`.

## Decisions

| Decision | Choice | Why |
| --- | --- | --- |
| Token | A fine-grained token per repository with Contents and Pull requests read and write on that repository only, as the secret `WIKI_TOKEN`, for the branch and the pull request; the wiki is pushed with the workflow's own token (`contents: write`) | A pull request opened with it starts CI. A token per repository limits what a leaked one reaches. GitHub's documentation does not say that a fine-grained token reaches a wiki; the workflow's token with `contents: write` is what wiki-publishing actions use |
| What moves | Design documents with status implemented or abandoned | Both are finished history; only draft and accepted are current |
| Lab's links into Kinetra's designs | `lab_pointer.sh` rewrites them in the pointer commit that moves past their removal, with both wikis as Lab's own run would; the pointer pull request and Lab's wiki-history pull request never are open together | The pull request that would break the links repairs them. Both rewrite the same lines, so one open at a time keeps them free of conflicts |
| Lab's performance history | The *Measured changes* table and the finished hotspots move; the summary, the method, the profiles and the open hotspots stay | The open hotspots and the method are what an optimization reads |
| The bulk move | The workflow's first run after these pull requests merge, as an automatic pull request per repository | It shows the workflow works, and keeps these pull requests reviewable |
| Where the logic lives | `tools/wiki_history.py` in Kinetra, Python 3 and Git only and no network, tested offline; the workflows clone, push and open pull requests | Lab runs the same script from `external/Kinetra`, as it runs `check_docs.py` |
| Link targets | A moved design gets `https://github.com/<repo>/wiki/<file name without .md>`. A moved page's other relative links get `https://github.com/<repo>/blob/<commit>/<path>` at the commit it was moved from, or the Kinetra commit Lab's pointer records | A link pinned to the commit keeps working when files later move or go |
| Wiki layout | One page per design, named as its file; a page *Design documents* with the moved index rows, newest first, linked from `Home`; *Review lessons*, and in Lab *Performance log* | The index stays where agents and people look for a design |
| How the one-time pages reach the wiki | An outbox: the workflow moves every `docs/wiki/<Page>.md` to the wiki page `<Page>` and relinks; these pull requests move the review lessons and Lab's performance log into it | An agent session cannot push to a wiki (its Git proxy covers only the repositories). The outbox also serves later history without a manual push |
| Where code mentions a design | Bare paths in code and other text files become the wiki URL; Markdown changes only link targets and URLs, outside code | The three test comments keep a working reference; code spans in Markdown quote paths on purpose |

Cosmetic, proposed and accepted by silence: the branch `chore/wiki-history`, the page names, a moved page's first line naming its old path and commit.

```mermaid
flowchart TD
    M[push to main, hourly, by hand] --> O{own or Lab's pointer pull request open?}
    O -->|yes| W[wait: it merges first]
    O -->|no| S[wiki_history.py move]
    S --> C[copy finished designs to the wiki clone, rewrite their links]
    S --> R[remove them and their index rows, rewrite links in the repository]
    C --> P[push the wiki]
    P --> PR[commit on chore/wiki-history, open the pull request, auto-merge]
    R --> PR
```

*Takeaway:* the wiki is pushed before the pull request opens, so a link in the repository never points at a page that does not exist yet.

- `wiki_history.py move --repo <owner/name> --sha <commit> --wiki <owner/name>=<dir>...` finds `Status: implemented` or `abandoned` (also the old `**Status**` form) in each `docs/design/*.md` but `README.md`, writes each as a wiki page, merges its index row into the wiki's *Design documents*, removes the file and its row, and then relinks.
- `wiki_history.py relink --repo <owner/name> --wiki <owner/name>=<dir>...` only rewrites links. A link becomes a wiki link when its target is `docs/design/<name>.md` of a repository whose wiki clone has `<name>.md`, whether it is relative (also through a submodule such as `external/Kinetra`) or a `github.com/<repo>/blob/<ref>/` URL. It is idempotent: a second run changes nothing.
- `move` also moves every `docs/wiki/<Page>.md` (not `README.md`) to the wiki page `<Page>`, replacing one of that name, and links to `docs/wiki/<Page>.md` follow as links to designs do.
- `wiki-history.yml` in each repository runs `move` on a push to `main`, hourly and by hand, with the other repository's wiki cloned read-only, so links to its designs follow. A pull request that changes the workflow or the script runs it as a dry run, which prints the files it would move and changes nothing.
- `lab_pointer.sh` checks out Lab at the commit it builds on, clones both wikis, runs `relink` and adds every changed file to the pointer commit's tree. It waits while Lab's `chore/wiki-history` pull request is open, and `wiki_history.sh` waits while a `chore/kinetra-pointer` one is.

## Test plan

| Goal or scenario | Check | Level |
| --- | --- | --- |
| A finished design moves; draft and accepted stay | `tools/tests/test_wiki_history.py`: a temporary repository with an implemented, an abandoned, an old-form and a draft design | Targeted |
| A moved page's links: a sibling moved design, a design that stays, a file, a directory, an anchor, a URL, a code span, a link through the submodule | Same, the page's text compared line by line | Targeted |
| Inbound links: a Markdown link from another directory, a code comment, a `blob/main` URL of the other repository, a link inside a code span left alone | Same | Targeted |
| The index row moves into the wiki's index, newest first, rows of one date in the repository's order, and leaves the repository's | Same | Targeted |
| An outbox page moves, its links follow, inbound links from Markdown and a script follow, the empty outbox goes | Same | Targeted |
| A second run changes nothing; a run with nothing to move changes nothing | Same, the tree compared after each run | Targeted |
| The real repositories: every finished design moves, every remaining link resolves, also after Lab's pointer passes Kinetra's move | `move` on scratch copies of both repositories, then `check_docs.py` in each, with Lab's submodule at Kinetra before and after its move, and `git grep` for old paths | Targeted |
| `wiki_history.sh` pushes the wiki, then the branch, and opens the pull request | A run against local bare repositories through `GITHUB_SERVER_URL` with a stub `gh` | Targeted |
| `lab_pointer.sh` adds Lab's relinked files to the pointer commit | `--dry-run` against a local copy of Lab and a simulated Kinetra wiki; the payload of the tree call built with `jq` | Targeted |
| The workflows and the script in `lab_pointer.sh` | `actionlint` and `bash -n`; the dry run on the pull requests; the first real run after the merge | Full |

## Open points

- The workflows need the secrets `WIKI_TOKEN` in Kinetra and in Lab, which only the owner can create; until then a run fails with a message naming the secret.
- The wiki is a separate repository without pull requests: a mistake there is fixed by a push to the wiki.
