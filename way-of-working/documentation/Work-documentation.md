# Documentation guide: what to write where

Code tells what a program does. It does not tell why it does it that way, or where a newcomer should begin. That is what these pages are for. This guide says what belongs where, why the code itself holds no comments, and how a page stays true when the code changes.

## Table of contents

- [What goes where](#what-goes-where)
- [Code comments](#code-comments)
- [Writing to teach](#writing-to-teach)
- [Where a page lives and how it changes](#where-a-page-lives-and-how-it-changes)
- [Module README template](#module-readme-template)
- [Card blocks](#card-blocks)
- [Style and maintenance](#style-and-maintenance)

[Project overview](Project-overview) · [Documentation index](Home) · [Agent rules](Work-agent-guide)

Subpages: [Writing to teach](Work-documentation-writing) · [Changing a wiki page](Work-documentation-wiki) · [Templates for pages](Work-documentation-templates) · [Explain cards](Work-documentation-cards)

## What goes where

Someone who wants to know something should have one place to look. Follow a newcomer. They start at the project's `README.md`: what is this, and how do I run it? Then they open the wiki. The [architecture](Engine-architecture) shows how the parts fit together, and each part has a page of its own that explains what it does, how it works and how to change it. Want to help? [Way of working](Work) shows how.

Other questions have a place outside the pages:

| Question | Where the answer is |
| --- | --- |
| Why was this built this way? | *Decisions* in the pull request that did it, kept in the wiki under [design documents](https://github.com/SMB-M87/Kinetra/wiki/Design-documents) |
| What is still to be done? | The issues of the repository, planned on the [board](Work-github-board) |
| What must an agent read and obey? | [AGENTS.md](https://github.com/SMB-M87/Kinetra/blob/main/AGENTS.md), with the reasons in the [agent guide](Work-agent-guide) |
| Which skill do I use, and what does it do? | [Skills](Skills) |
| What do I fill in for an issue or a pull request? | The forms in the browser ([templates](Work-github-linking#templates-and-community-files)) |
| How do I report a vulnerability? | The [security policy](SECURITY) |

**A decision that remains a rule is written twice, on purpose:** in the pull request, with the reason, and as a rule in the architecture, the conventions or the page of the module. The first is history, the second is what holds today.

A *module* is a part of the engine, a game in Lab, the launcher, or a set of tests. Each has one page. A folder inside a module gets a page only when it has something to say that its parent does not. Third-party folders keep a short note on where they came from.

## Code comments

There are none. The project's own code holds no comments, in any language. The code has to explain itself, and what it cannot say is here.

*Why:* a comment is a second truth beside the code. When the code changes and the comment does not, it misleads, and an agent believes it. So what a comment used to carry has moved:

- **What something is:** into its name, and the page of its module under *Concepts*.
- **A unit, who owns something, what may not be passed in:** into the name or a small type when that works (`distance_mm`, `NotNull<T>`), and otherwise under *Invariants and contracts*.
- **Why an algorithm or a number is as it is:** under *How it works*.
- **Why an approach was chosen:** into *Decisions* of the pull request.

[A check](Tools-checks#no-comments-in-the-code) fails on any comment. It lets through instructions to a tool, such as `NOLINT`, and license lines. Configuration files, such as the issue forms and `.clang-tidy`, keep their comments.

## Writing to teach

Everything this project writes should teach: pages, skills, issues, videos, and the answers of an agent. A reader should come away knowing *what* happens and *why*, and be able to go on alone. Show it before you explain it, say why before how, and prefer one real example to an abstract rule. [Writing to teach](Work-documentation-writing) holds the rules, the shape of a page and what a diagram must look like.

## Where a page lives and how it changes

These pages are files on a branch of their own, `wiki`. You change one with a pull request against that branch, and never in the wiki itself. The author of a code change does not write the page: after the merge a [writer](Skill-writer) does. The steps are in [changing a wiki page](Work-documentation-wiki).

## Module README template

A page about a module answers the same questions each time, in the same order, so a reader knows where to look. The [templates](Work-documentation-templates#a-page-about-a-module) give the sections for a module and for a skill.

## Card blocks

A game can explain itself on the screen with small cards. Each is written once, as a block in a Markdown file: [explain cards](Work-documentation-cards).

## Style and maintenance

- **Write in English,** in short paragraphs, with a diagram where it helps. Concise means no filler. It does not mean leaving out the explanation someone needs.
- **Say what exists.** Mark what is only planned as planned.
- **One place per fact.** Explain it there and link to it from elsewhere. Say locally what the local reader needs, and link for the rest.
- **Replace what is no longer true.** Do not add a correction below it.
- **Every copy changes with the original,** in the same commit. [A script](Tools-checks#old-names-left-behind) finds the copies.
- **Run `python3 tools/check_docs.py`** after every change to the documentation (in Lab `python3 external/Kinetra/tools/check_docs.py`).
