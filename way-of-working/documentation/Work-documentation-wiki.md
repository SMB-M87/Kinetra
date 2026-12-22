# Changing a wiki page

You found a mistake on a page, or want to add one. The wiki has an edit button, but what you change there is gone the next time the pages are published. The pages have their real home in the repository, where a change is reviewed and checked. This page shows the way from there to here.

## Table of contents

- [Two branches and a copy](#two-branches-and-a-copy)
- [Changing a page](#changing-a-page)
- [Links](#links)
- [Folders, groups and titles](#folders-groups-and-titles)
- [Moving or renaming a page](#moving-or-renaming-a-page)
- [Code and its page](#code-and-its-page)
- [In Kinetra-Lab](#in-kinetra-lab)

[Documentation guide](Work-documentation) · [Documentation index](Home)

## Two branches and a copy

The explaining pages are files on the branch `wiki`, one file per page. `main` keeps the Markdown that a build, a test or a tool reads: `AGENTS.md`, the steps of the skills, the table of targeted tests, the project's `README.md` and the files GitHub looks for. The wiki shows both.

```mermaid
flowchart LR
    Files["Markdown on main"] -->|pull request, checked| Main["main"]
    Pages["pages on the wiki branch"] -->|pull request, checked| Docs["wiki"]
    Docs --> Pub["published by a workflow"]
    Main --> Pub
    Main -->|"a page per merged<br/>pull request"| Pub
    Pub --> Wiki["the wiki you read"]
```

*Takeaway:* nothing is written in the wiki by hand; everything there comes from `main` or from the `wiki` branch.

Three kinds of pages come together there:

- **Current pages,** which describe how things are. The wiki's copy is written again after every merge.
- **Design documents,** one for each merged pull request that matters, in folders by day. The wiki has the only copy.
- **History,** such as logs of measurements and lessons from reviews. A finished page passes through `docs/wiki/` and then lives only in the wiki.

How the publishing works is on [how the wiki is published](Tools-wiki).

## Changing a page

Get the pages next to your checkout:

```sh
git fetch origin wiki && git worktree add ../Kinetra-wiki origin/wiki
```

Change the page and check it with `python3 tools/check_docs.py --wiki ../Kinetra-wiki`. Then open one pull request against `wiki`. The check there, *Docs check*, must pass: titles, names, links, diagrams and the sidebar. After the merge a workflow brings the page to the wiki.

Agents read the pages from the same worktree. The [map of the repository](Tools-session#the-map-of-the-repository) has one line about each page, to find the right one.

## Links

- **From page to page:** the page's name, `[the gate](Work-gate#when-main-is-red)`.
- **From a page to code or a picture:** the full address, `https://github.com/SMB-M87/Kinetra/blob/main/<path>`.
- **From `main` to a page:** `https://github.com/SMB-M87/Kinetra/wiki/<Page>#<heading>`.

All three are checked, headings included.

## Folders, groups and titles

Every page is in the folder of its theme, and its name begins with that theme: `engine/Engine-…`, `tools/Tools-…`, `way-of-working/Work-…`, `skills/Skill-…`. Each folder has one index page, such as [Engine](Engine). `Home` is at the root. The names need the prefix because all pages of a wiki share one list of names. The file `.docs-themes` holds the list of folders.

A reader finds a page on the same shelf in the branch and in the sidebar. A theme's folder is one section of `_Sidebar.md`, and a subfolder is one group in that section:

```text
tools/                        section "Tools"
  Tools.md                      its index page, first
  wiki-and-docs/                group "Wiki and documentation"
    Tools-wiki.md                 "How the wiki is published"
    Tools-check-docs.md           "Checking the documentation for broken links"
```

- **A group holds at least two pages,** and there are no groups inside a group.
- **A title stands alone.** Search results and links show it without its folder, so it names the subject: "How the simulation library is tested", not "Tests". No other page has the same title.
- **The sidebar shows that title,** word for word.

So a new page also needs a line in `_Sidebar.md`, `- [its title](Its-page)`, in the group of its folder. A new subfolder needs a group, and stays out of `.docs-themes`: a folder listed there is a theme with a section of its own. When you change a title, change its line too. The [check](Tools-check-docs#what-it-checks-on-the-wiki-branch) refuses a page that breaks one of these rules and says how to mend it.

## Moving or renaming a page

A wiki cannot send a reader on from an old address. So leave a small page under the old name in `moved/`: the old headings, each with a link to where that text is now. Links from issues, from old pull requests and from the other repository then still arrive somewhere. Move the links on `main` afterwards, in a pull request of their own; until then the check only [notes them](Tools-check-docs#links-into-the-wiki).

## Code and its page

A change to the code and the change to its page are two pull requests that link each other, and the page merges after the code.

You do not write the page yourself. In the description of your pull request you say what a reader must now learn. After the merge a [writer](Skill-writer) changes the pages. A page for a new module, or a much deeper one, is the work of [doc-module](Skill-doc-module).

## In Kinetra-Lab

Lab works the same way, with its own `wiki` branch and its own folders ([Lab's rules](https://github.com/SMB-M87/Kinetra-Lab/wiki/Work-agent-guide#documentation-in-lab)). Its check also looks at the links into Kinetra's pages. An address there starts with `https://github.com/SMB-M87/Kinetra-Lab/wiki/`.
