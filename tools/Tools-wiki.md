# How the wiki is published

What you read here is a copy. The pages are written in the repository, where a change is reviewed and checked, and a program copies them to the wiki. Nobody edits the wiki itself: the next copy would undo it. This page follows a changed page on its way there, and shows what else ends up in the wiki.

## Table of contents

- [The way of a page](#the-way-of-a-page)
- [Finished pages move out of the repository](#finished-pages-move-out-of-the-repository)
- [A page for every merged change](#a-page-for-every-merged-change)
- [When it holds back](#when-it-holds-back)
- [Trying it, and its tokens](#trying-it-and-its-tokens)

[Tools](Tools) · [Documentation index](Home)

## The way of a page

You change a page on the `wiki` branch with a pull request. Its *Docs check* passes and it merges. The check runs once more on the merged branch, and when it passes there, the workflow [wiki-history](Work-automation#wiki-history-the-wiki) starts and publishes the branch.

That detour has a reason. A push starts only the workflows that are in the branch itself, and the `wiki` branch holds nothing but its own check. So the end of that check starts the workflow on `main`. The same workflow runs after every push to `main`, every hour, and by hand.

```mermaid
flowchart TD
    M["push to main, passed check on wiki,<br/>hourly, by hand"] --> O{"its own or Lab's pointer<br/>pull request open?"}
    O -->|no| Move["move finished pages<br/>from docs/wiki/"]
    O -->|yes| Rec
    Move --> Rec["write a page per<br/>merged pull request"]
    Rec --> Pub["publish the current pages,<br/>indexes and sidebar"]
    Pub --> P["push the wiki"]
    P --> F{moved anything?}
    F -->|yes| PR["pull request that removes the<br/>moved files, auto-merge"]
```

*Takeaway:* the wiki is written first and the repository is cleaned up after, so no link ever points at a page that does not exist yet.

The run is [wiki_history.sh](https://github.com/SMB-M87/Kinetra/blob/main/tools/wiki_history.sh). It calls three scripts, one for each step below and one that [publishes the current pages](Tools-wiki-pages).

## Finished pages move out of the repository

Most pages describe how things *are* and change along. Some describe something that *happened*, such as a log of measurements, and never change again. Those do not have to stay in the repository. You put such a page in `docs/wiki/`, and [wiki_history.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/wiki_history.py) moves it into the wiki, which from then on holds the only copy. A dated design goes into the folder of its day, anything else into `history/`. The address of a page does not depend on its folder, so it stays the same.

A move breaks links in two directions, and the script repairs both. Relative links in the moved page become addresses at the commit it left. Links to it, anywhere in the repository, become the address of the wiki page; code examples stay as written.

A web address is longer than the path it replaces, which can push a line of code over the limit of the format check. So [format_changes.sh](https://github.com/SMB-M87/Kinetra/blob/main/tools/format_changes.sh) formats the C and C++ files that changed, with exactly the clang-format version CI uses. You can run it yourself on a checkout: `bash tools/format_changes.sh <checkout>`.

## A page for every merged change

Why does something work the way it does? Often the answer is in the pull request that made it. [wiki_design.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/wiki_design.py) turns the description of every merged pull request into a wiki page, with its number, date and branch. It also makes the indexes: all [design documents](https://github.com/SMB-M87/Kinetra/wiki/Design-documents), and those of each month, week and day.

Some pull requests have no story to keep and get no page: changes to the wiki pages themselves, those from a `docs/` branch, those that only move Lab's pointer, and those of the automation.

## When it holds back

- **While its own cleaning pull request is open,** or Lab's pointer pull request, it moves nothing, because these change the same links. A later run moves what has been finished since. It does publish.
- **It never overwrites a page that belongs to someone else.** Every page it publishes starts with a hidden mark. A page without that mark is history and stays.
- **When something fails, the run is red.** If the secret `WIKI_TOKEN` is missing, the message names it; only the owner of the repository can add it.

## Trying it, and its tokens

```sh
REPO=SMB-M87/Kinetra OTHER_REPO=SMB-M87/Kinetra-Lab bash tools/wiki_history.sh --dry-run
```

This works in copies of both wikis and writes nothing. `OTHER_REPO` is the other repository, whose wiki is read for its links. A pull request that changes these scripts does such a dry run by itself. It needs bash, git, `gh`, `jq` and Python 3.

- `WIKI_TOKEN` opens the cleaning pull request. It is a token for this repository alone, with *Contents* and *Pull requests* on read and write. The workflow's own token will not do: a pull request opened with that one starts no CI, and so could never merge.
- `WIKI_PUSH_TOKEN` pushes the wiki. The workflow passes its own token, which may do that.
- `GH_TOKEN` reads the merged pull requests.
