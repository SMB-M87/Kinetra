# The tools that take over repeated work

A lot of small work comes back with every change: checking links, updating the icon, telling the games about a new engine version, putting a page in the wiki. Whatever a program can do should not cost a person or an agent any time. This page introduces the scripts that do that work, for Kinetra and Kinetra-Lab together, and links the page that explains each one.

[Project overview](Project-overview) · [Documentation index](Home)

Subpages: [Checking the documentation](Tools-check-docs) · [The small checks](Tools-checks) · [Preparing a session](Tools-session) · [The browser smoke test](Tools-web-smoke) · [Generated icon, font and cards](Tools-generated) · [CMake helpers](Tools-cmake) · [Merging, and a red main](Tools-merge) · [Keeping Lab in step](Tools-lab) · [Writing the roadmap board](Tools-board) · [Collecting the usage ledger](Tools-ledger) · [Alerts, branches and discussions](Tools-github) · [How the wiki is published](Tools-wiki) · [Page names, links and the sidebar](Tools-wiki-pages) · [Testing and verification](Tools-testing) · [Core tests](Tools-tests)

## Table of contents

- [One change, and the scripts it meets](#one-change-and-the-scripts-it-meets)
- [Docs and checks](#docs-and-checks)
- [Generated assets and CMake helpers](#generated-assets-and-cmake-helpers)
- [GitHub and process](#github-and-process)
- [Wiki](#wiki)
- [Open points](#open-points)

## One change, and the scripts it meets

You renamed something in the engine and open a pull request. Before a person looks at it, scripts check the links in the documentation, look for the old name in other pages, and read whether you described what you did. When all is green, another script merges it. That merge sets the rest going.

```mermaid
flowchart LR
    You["your change"] --> Check["checks: links, names,<br/>comments, description"]
    Check --> Merge["the merge"]
    Merge --> Lab["Lab moves to<br/>the new engine"]
    Merge --> Wiki["the change becomes<br/>a page in the wiki"]
    Merge --> Board["the board shows<br/>the issue as done"]
    Merge --> Watch["main is watched:<br/>red becomes an issue"]
```

*Takeaway:* you do the change and the scripts do what follows from it.

Most scripts are Python and need nothing but Python 3 and Git. `python3 tools/<name>.py --help` gives the exact options; these pages say what a script is for and what to watch. The scripts that talk to GitHub usually run in a workflow, with rights that an agent's session does not have ([the automation](Work-automation)). Most of them have `--dry-run`, which says what would happen and writes nothing.

## Docs and checks

Each of these looks for one kind of mistake.

### check_docs.py

Finds links that lead nowhere, on `main` and on the branch of the wiki, and more that can go wrong with a page: [checking the documentation](Tools-check-docs).

### check_copies.py

Finds the places that still use a name you removed: [old names left behind](Tools-checks#old-names-left-behind).

### check_comments.py

Fails on a comment in the code: [no comments in the code](Tools-checks#no-comments-in-the-code).

### strip_comments.py

Removes what `check_comments.py` reports, and proves that only comments changed: [the same section](Tools-checks#no-comments-in-the-code).

### check_test_input.py

Finds a test that fakes a key press by hand: [input in tests](Tools-checks#input-in-tests).

### check_record.py

Reads whether a pull request says what it did and how that was checked: [the description of a pull request](Tools-checks#the-description-of-a-pull-request).

### verify/impact.md

Not a script but a table: which tests go with which file. [The table of targeted tests](Tools-checks#the-table-of-targeted-tests).

### agent_map.py

Writes a map of the repository, one line per file, so that an agent finds the right one: [the map of the repository](Tools-session#the-map-of-the-repository).

### web_smoke.mjs

Opens the web build in a real browser and tries it, also with two fingers: [the browser smoke test](Tools-web-smoke).

## Generated assets and CMake helpers

Some files are written by a script and then committed, so that building needs no Python. CI checks that they still match their source.

### make_icon.py

Draws the Kinetra icon: [the icon](Tools-generated#the-icon).

### make_font.py

Turns the font into a picture that stays sharp at many sizes: [the font](Tools-generated#the-font).

### make_cards.py

Compiles the explanations a game shows on screen into the game: [the explain cards](Tools-generated#the-explain-cards).

### CMake helpers

Functions that give a program its tests, its warnings, its icon and its web page: [CMake helpers](Tools-cmake).

## GitHub and process

These do what follows from a merge, or what an agent's session [cannot do itself](Work-github-sessions).

### merge_pr.py

Merges a pull request after asking whether it may, and can [wait for the checks of `main`](Tools-merge#waiting-for-mains-own-checks) before or after it: [merging](Tools-merge).

### red_main_watch.py

Makes an issue of a broken `main`, and closes it when it is repaired: [watching main](Tools-merge#watching-main).

### lab_pointer.sh

Moves Lab to the newest engine: [moving the pointer](Tools-lab#moving-the-pointer).

### lab_ref.py

Picks the version of Lab that a change to the engine is built against: [which Lab to build against](Tools-lab#which-lab-to-build-against).

### project_sync.py

Fills the roadmap board from the issues: [writing the roadmap board](Tools-board).

### usage_ledger.py

Adds up what the work of agents costs: [collecting the usage ledger](Tools-ledger).

### alert_mirror.py

Turns a security alert into an issue: [alerts become issues](Tools-github#alerts-become-issues).

### prune_branches.py

Removes branches that nobody ever used: [empty branches](Tools-github#empty-branches-are-removed).

### discussion.py

Posts in a discussion for a session: [posting in a discussion](Tools-github#posting-in-a-discussion).

### cloud_setup.sh

Gets a fresh machine in the cloud ready to build: [preparing a session](Tools-session).

## Wiki

You are reading a copy. The pages are written on a branch of the repository, and these scripts bring them here. Never edit the wiki itself, because the next run undoes it.

### wiki_history.py

Moves finished pages into the wiki and repairs the links to them. It is part of [how the wiki is published](Tools-wiki).

### wiki_design.py

Makes a page of every merged change: [a page for every merged change](Tools-wiki#a-page-for-every-merged-change).

### wiki_publish.py

Copies the current pages, with the right names and links: [page names, links and the sidebar](Tools-wiki-pages).

### format_changes.sh

Formats the code again after a link in it became longer: [finished pages move](Tools-wiki#finished-pages-move-out-of-the-repository).

## Open points

- Nothing checks yet that every module has a page with real content.
- `check_test_input.py` and `check_copies.py` have blind spots, which are named [with each of them](Tools-checks).
