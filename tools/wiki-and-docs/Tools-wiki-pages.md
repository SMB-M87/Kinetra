# How a file becomes a wiki page

A file in the repository and a page in the wiki are not the same thing. A file sits in a folder and links to other files by their path; a wiki knows only page names. This page tells how one becomes the other: how a page gets its name, what happens to its links, and which files are pages at all.

## Table of contents

- [How a page gets its name](#how-a-page-gets-its-name)
- [What happens to links](#what-happens-to-links)
- [The sidebar](#the-sidebar)
- [Which files stay on main](#which-files-stay-on-main)
- [How the two branches come together](#how-the-two-branches-come-together)
- [Trying it](#trying-it)

[Tools](Tools) · [Documentation index](Home)

## How a page gets its name

On the `wiki` branch it is simple: the file name is the page name. `tools/Tools-merge.md` is the page `Tools-merge`.

A Markdown file that stays on `main` gets its name from its path. The title plays no part, so another repository can link to a page without opening it. `docs/`, `src/` and `labs/` are left out, a `README` takes the name of its folder, and the first letter becomes a capital. So `tools/verify/impact.md` is [Tools-verify-impact](Tools-verify-impact), and `resources/fonts/README.md` is [Resources-fonts](Resources-fonts).

All pages of a wiki share one list of names, whatever folder they are in. Two files with the same name, a name that is reserved (`Design-…`, or one that starts with `_`), or a file without a `# ` title stop the check.

## What happens to links

[wiki_publish.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/wiki_publish.py) copies the pages of the `wiki` branch as they are; they already link by page name. For a file from `main` it rewrites the links:

- a link to another published file becomes a link to its page, also in the other repository's wiki;
- a link to code or to a folder becomes an address on GitHub, on `main` and not at one commit. Every merge publishes again, and `main` is what the page describes;
- what stands inside code stays as it is.

Each page gets a banner or a hidden mark that names its source and tells where to change it. A published page whose source is gone is removed.

## The sidebar

The list at the side of the wiki has sections, such as Tools, that fold open into groups, such as "Wiki and documentation". It comes from two places. The `wiki` branch's `_Sidebar.md` holds the sections, groups and pages of that branch. The publisher keeps them in their order and adds the pages that come from `main` and the lists of designs and history. The readme and the security policy stand in their own section, "Readme and policies".

The number behind a section or a group is counted by the publisher. Do not write one in `_Sidebar.md`: it would go stale, and is ignored.

When you add a page, add its line there, in the [group of its folder](Work-documentation-wiki#folders-groups-and-titles).

## Which files stay on main

The rule is short: a file that a build, a test, a tool or a skill reads stays on `main`. Every other page lives on the `wiki` branch. The list of files that stay is `STAYS` in the script, one list per repository. A new Markdown file that is not on it is expected on the `wiki` branch.

- **In Kinetra:** `README.md`, `SECURITY.md`, the files a skill loads, the table of targeted tests, the explain cards in `tools/cards/` and the page on the fonts.
- **In Kinetra-Lab:** `README.md`, `SECURITY.md`, the texts of the releases, the pages with the media, the games' explain cards, the study of Evo's interface, the page on i4sim's blueprints and the table of targeted tests.

`CONTRIBUTING.md` is on `main` in both, but only as a paragraph with a link, because GitHub looks for it there.

Some Markdown is never a page: `AGENTS.md`, the issue forms, third-party code, and `docs/wiki/`, which holds pages [on their way out](Tools-wiki#finished-pages-move-out-of-the-repository).

## How the two branches come together

`publish --docs <checkout>` takes the pages of the branch and the files that stayed on `main`, and joins the two sidebars, the branch's lines first. A page keeps the folder it has on the branch. If the wiki still holds an older page of the same name in another folder, that one is removed.

Pages that exist only in the wiki are kept: the usage page, the review lessons and the designs. The name of the branch is written in one place, `DOCS_BRANCH`, and the other tools take it from there. The workflows cannot read it, so a test checks that they use the same name.

`export` once wrote the first version of the `wiki` branch from the files on `main`. It also writes the branch's own workflow, from [docs-check.yml](https://github.com/SMB-M87/Kinetra/blob/main/tools/docs_branch/docs-check.yml), so change that workflow there.

## Trying it

```sh
python3 tools/wiki_publish.py check
python3 tools/wiki_publish.py publish --repo SMB-M87/Kinetra --wiki ../Kinetra.wiki --other SMB-M87/Kinetra-Lab --dry-run
```
