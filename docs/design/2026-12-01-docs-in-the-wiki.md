# All documentation in the wiki, the repository as its source

Status: implemented · Branch: `ccr-ed2aa283-6blyda` in Kinetra and Kinetra-Lab · Related: [wiki_history.py](../../tools/README.md#wiki_historypy), the Kinetra-Lab pull request of the same branch

Every guide, module README, decision, skill and the roadmap becomes readable in the GitHub wiki of its repository, ordered in a sidebar with folded sections, while the repository stays the one place where documentation is written and reviewed. The agents' rules move from the root `AGENTS.md` into `.agents/`, and Lab's `build.sh` and its scattered media get one place each.

[Directory guide](README.md) · [Documentation index](../README.md)

## Problem

The user wants to read all documentation in one place and finds the repositories untidy:

- The wiki holds only history: 57 finished design documents in Kinetra's wiki and 115 in Lab's, plus *Review lessons* and *Performance log*. Everything current (`docs/`, module READMEs, ADRs, skills, roadmap) is only in the repositories.
- The wiki's *Pages* list is flat and alphabetical, so pages named `2026-…` come before *Home* and *Design documents*: the list is a wall of design documents. There is no `_Sidebar.md`.
- The ADRs were not moved: [`wiki_history.py`](../../tools/wiki_history.py) moves only designs with status implemented or abandoned and the `docs/wiki/` outbox. ADRs stay current reference: their status lines are amended when a later decision supersedes them.
- The root of each repository mixes the agents' rules (`AGENTS.md`, 120 lines in Kinetra, with Lab's functionality index in Lab's) with tool files that must stay there (`CMakeLists.txt`, `CMakePresets.json`, `.clang-format`, `.clang-tidy`, `.clangd`, `.codex/`, `.claude/`, `LICENSE`, `.gitmodules`, `.git-blame-ignore-revs`). Lab also has `build.sh` at the top, and its media are spread over `docs/media/`, `docs/design/assets/` and `docs/design/media/`.

Goals:

1. Every maintained Markdown file of both repositories is a wiki page after the merge that changes it, with links between pages, into the other repository's wiki, and to code and images on GitHub.
2. The wiki has a sidebar with one section per kind of page; design documents, decisions and skills are folded; the wiki repository keeps its files in a folder per section, also the history pages.
3. The repository stays the source: a documentation change is still reviewed in its pull request, checked by CI and committed with the code it describes.
4. Agent rules and indexes live in `.agents/`; the root `AGENTS.md` only points there. Lab's `build.sh` lives in `tools/`, and its media in `docs/media/`.

Non-goals: hiding GitHub's own *Pages* list (GitHub offers no setting; the sidebar is the overview), editing documentation in the wiki, Doxygen output, and renaming the 172 history pages (their URLs are linked from code comments and both repositories).

## Decisions

| Decision | Choice | Why |
| --- | --- | --- |
| Source of the text | The repository; the `wiki-history` workflow publishes it to the wiki after each push to `main` | Settled with the user. The wiki is a separate Git repository without pull requests or CI: as the source it would break "docs in the same commit as the behavior", skip review and `check_docs.py`, and every skill would have to clone it |
| What is published | Everything: `docs/` with the ADRs, roadmap and way of working, every module README, the skills and the agent guide | Settled with the user: "in the wiki I want to see and read everything" |
| Module READMEs | Stay complete next to the code, and are also published | Settled with the user: who works in the code has the explanation at hand |
| Root and agent files | Rules, routing table and functionality index to `.agents/README.md`; a short root `AGENTS.md`; Lab's `build.sh` to `tools/build.sh`; Lab's design screenshots to `docs/media/` | Settled with the user. Codex reads `AGENTS.md` only in the root, so a pointer stays; the other root files are where their tools look |
| Page names | From the path, not the title: `docs/engine/navigation.md` is `Engine-navigation`, `src/runtime/README.md` is `Runtime`, a dated design keeps its file name ([rule](../../tools/README.md#wiki_publishpy)) | Lab links Kinetra's pages through `external/Kinetra` and must know a page's name without reading the file; a path changes less often than a title. `check_docs.py` fails on a clash |
| Wiki layout | A folder per section (`overview/`, `modules/`, `guides/`, `working/`, `skills/`, `decisions/`, `design/`, `history/`), `Home` from `docs/README.md`, a generated `_Sidebar.md` with `<details>` sections | GitHub serves a page by its file name from any folder, so folders tidy the wiki repository without changing a URL; the sidebar is the only grouping GitHub renders |
| Ownership of pages | Published pages start with a hidden mark; only marked pages are rewritten or removed; history pages from `wiki_history.py` are never touched, but move into `design/` and `history/` | The two tools share one wiki; the mark makes a stale published page removable without a manifest |
| Links to code and images | `github.com/<repo>/blob/main/…` and `…/raw/main/…`, not a commit | Every merge republishes, so `main` is what a page describes; pinned links would rewrite every page at every merge and bury real changes in the wiki's history |
| Current design documents | Published under their own name; skipped once their page is history | A design moved by `wiki_history.py` is still in `main` until its removal merges; publishing it then would give two pages one name |

How it works:

```mermaid
flowchart LR
    Main[push to main] --> Move[wiki_history.py move: finished designs, outbox]
    Move --> Arrange[history pages into design/ and history/]
    Arrange --> Publish[wiki_publish.py publish: every other page, Home, _Sidebar]
    Publish --> Push[push the wiki]
    Push --> PR[pull request that removes the moved files]
```

*Takeaway:* one run brings the wiki up to date; the repository never needs a hand edit in the wiki.

## Test plan

| Goal or scenario | Check | Level |
| --- | --- | --- |
| 1. Names from paths, unpublished files | New `PageNameTest` in `tools/tests/test_wiki_publish.py` | Docs |
| 1. Links: page, anchor, code, directory, image, HTML `src`, other repository, submodule, code spans kept | New `test_home_links`, `test_images_and_front_matter`, `test_links_through_a_submodule` | Docs |
| 2. Folder layout, history pages arranged and kept, `Home`, sidebar sections and order | New `test_layout`, `test_sidebar`, and `test_history_at_the_top_of_the_wiki_moves_into_folders` in `test_wiki_history.py` | Docs |
| 2. A removed source removes its page; a second run changes nothing; a dry run writes nothing | New `test_removed_source_removes_its_page`, `test_second_run_changes_nothing`, `test_dry_run_writes_nothing` | Docs |
| 1. Name clashes and missing titles fail the docs check | New `CheckTest`; `python3 tools/check_docs.py` in both repositories | Docs |
| 2. The real wikis | `wiki_publish.py publish` on clones of both wikis; read the sidebar and pages | Manual |
| 3. Existing history moves keep working | The existing tests of `test_wiki_history.py`, with the pages now in `design/` and `history/` | Docs |
| 4. No link to the old places | `check_docs.py`, `check_copies.py` and `git grep` for `AGENTS.md`, `build.sh` and `docs/design/assets` in both repositories | Docs |
| The workflow end to end | The `wiki-history` dry run on this pull request; the first real run after the merge | CI |

## Open points

- GitHub's own *Pages* list beside the sidebar stays flat and alphabetical, with the dated design documents first; GitHub has no setting to hide it.
- A page edited in the wiki is overwritten at the next run; the line under each title says so.
