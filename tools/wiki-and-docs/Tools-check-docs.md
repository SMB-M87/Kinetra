# Checking the documentation for broken links

Documentation breaks silently. Someone renames a heading, and ten links elsewhere now lead nowhere; no compiler complains. One script reads every page and reports such breaks before a change can merge. This page explains what it looks at, why it runs on two branches, and what its messages mean.

## Table of contents

- [Two branches that check each other](#two-branches-that-check-each-other)
- [What it checks on main](#what-it-checks-on-main)
- [Links into the wiki](#links-into-the-wiki)
- [What it checks on the wiki branch](#what-it-checks-on-the-wiki-branch)
- [Which repository it thinks it is in](#which-repository-it-thinks-it-is-in)
- [Running it](#running-it)

[Tools](Tools) · [Documentation index](Home)

## Two branches that check each other

The explaining pages live on a branch of their own, `wiki`; the code and the files that tools read live on `main` ([where a page lives](Work-documentation-wiki#two-branches-and-a-copy)). They link to each other all the time. So a page can break by a change on `main`, and a link on `main` can break by a change to a page.

```mermaid
flowchart LR
    MainPR["pull request on main"] --> A["links, issue forms,<br/>size budget"]
    MainPR --> B["main's links into the wiki,<br/>and the pages' links to files"]
    WikiPR["pull request on wiki"] --> C["titles, names, links,<br/>diagrams, tables,<br/>folders, sidebar"]
    WikiPR --> D["main's links into<br/>the changed pages"]
```

*Takeaway:* a pull request on either branch fails when it breaks a link the other branch holds.

The script is [check_docs.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/check_docs.py). It builds nothing and fetches nothing from the internet, so it takes seconds and is the whole **Docs** [verification level](Tools-testing#verification-levels).

## What it checks on main

- **Links between files.** Every Markdown file that Git tracks, or would track, is read. A link to a file that does not exist fails, and so does a `#heading` that no heading matches by GitHub's own rules. Links inside code are skipped, so a template may hold placeholders. External addresses are not opened. Submodules are not read, but a link into one is followed.
- **Issue forms.** GitHub silently drops a form whose YAML is wrong, usually because of an unquoted `: ` in a value. The script therefore parses every form. That needs PyYAML (`python3-yaml`): without it the check is skipped with a note on your machine, and fails in CI.
- **The size budget.** Every agent session has to read a few files before it starts, and every byte is paid for again on each call. `.agents/budget.txt` gives each of those files a limit in bytes. A file that is missing or over its limit fails. A repository without that file has no budget.
- **Page names.** Two published files that would get the same page name, or a published file without a `# ` title, would break the wiki ([naming](Tools-wiki-pages#how-a-page-gets-its-name)).

## Links into the wiki

A link on `main` such as `https://github.com/SMB-M87/Kinetra/wiki/Work-gate#when-main-is-red` must name a page and a heading that exist on the wiki branch. The script reads that branch from `origin/wiki`, or from a checkout you name with `--pages`.

Renaming a page would otherwise be impossible in one step: the pages and `main` change in two pull requests, and one has to go first. The way out is a *stub*, a small file under `moved/` that says where the page went. With `--pages`, which the rename's own pull request uses, a link to a stub is only a note, so the rename can merge. After that, `main`'s own check fails on the same link and names the new page, so the link follows. A page or heading that is simply gone fails in both.

A few pages are never checked, because tools write them straight into the wiki and no branch holds them: `Usage`, the review lessons, the design indexes and the dated designs.

When `origin/wiki` is missing, the wiki checks are skipped with a note, except in CI in the script's own repository, where they fail. With `--other-pages <dir>` the links into the other repository's wiki are checked too.

## What it checks on the wiki branch

With `--wiki <dir>` it checks a checkout of the pages instead. Every page needs a title and a unique name, every link between pages must name a page and heading, and every `blob/main/…` link must name a file on `main`. Then come the checks on how a page is written:

- **Diagrams:** each must parse, stay small and have no box standing loose ([the rules](Work-documentation-writing#diagrams-the-check-holds)).
- **Tables:** a page where more than half of the lines are table rows fails, with the advice to draw it or split it.
- **Folders:** `.docs-themes` lists each folder with its prefix and its index page. A page in `tools/` must be named `Tools-…`; an unlisted folder, or one without its index page, fails.
- **Titles:** a title that says nothing outside its folder, such as "Overview" or "The rules", fails, and so do two pages with the same title. The script knows a fixed list of such words; whether another title is clear is for the reviewer.
- **The sidebar:** every page is listed in `_Sidebar.md` exactly once, under its own title, in the section and group of its folder ([the rules](Work-documentation-wiki#folders-groups-and-titles)). An entry that names no page of the branch fails too.
- **Shape:** a page gets a warning when it has more than 2,000 words, a paragraph of more than 150, an issue number in the text, or a code name in its opening ([why](Work-documentation-writing#the-shape-of-a-page)). A warning does not fail the check. History pages and stubs are free.

The rules for folders, titles and the sidebar hold on a branch that has `.docs-themes`. `Home` and the stubs in `moved/` are exempt from them; any other page at the root fails.

Faults older than a check are listed in `.docs-baseline`, one `<page>: <check>` per line. A listed fault does not fail, and a listed warning is silent. A line whose fault is gone does, and so does a repeated line, so the list can only get shorter. Links, titles, folders and the sidebar cannot be put on it.

## Which repository it thinks it is in

Kinetra-Lab runs the same script from its copy of Kinetra. There it must check Lab's links, not Kinetra's. So it looks at the `origin` of the checkout. When that is a local clone, it follows it to that clone's own origin. Without an origin it assumes Kinetra. An origin that names no GitHub repository stops it with an error: guessing "Kinetra" there would check the wrong links and still pass.

## Running it

```sh
python3 tools/check_docs.py                    # in Kinetra
python3 external/Kinetra/tools/check_docs.py   # in Kinetra-Lab
python3 tools/check_docs.py --wiki ../pages    # a checkout of the wiki branch
python3 tools/check_docs.py --pages ../pages   # main's links against those pages
python3 tools/check_docs.py --other-pages ../lab-wiki   # links into Lab's wiki too
```

Each finding is one line, `path:line: problem`. The exit status is 0 when everything is right, 1 when something is not, and 2 when the command itself makes no sense, such as `--wiki` together with `--pages`.

Before you rename a heading, run `--pages` yourself: it is the check that catches a link on `main` to the old name. In CI it runs on every pull request to either branch. On the wiki branch that is the workflow *Docs check*, which uses `main`'s copy of the script; in Lab it takes the copy in `external/Kinetra` and passes Kinetra's pages as `--other-pages`.
