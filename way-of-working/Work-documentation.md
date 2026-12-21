# Documentation guide

How Kinetra and Kinetra-Lab are documented. Documentation exists to give insight into the purpose of the code, how it works and why it works that way. Navigation is only the means to reach that insight.

## Table of contents

- [What goes where](#what-goes-where)
- [The wiki](#the-wiki)
- [Where a page lives and how it changes](#where-a-page-lives-and-how-it-changes)
- [Module README template](#module-readme-template)
- [Skill README template](#skill-readme-template)
- [Code comments](#code-comments)
- [Writing to teach](#writing-to-teach)
- [Page layout](#page-layout)
- [Style and maintenance](#style-and-maintenance)

[Project overview](Project-overview) · [Documentation index](Home) · [Agent rules](Work-agent-guide)

## What goes where

| Question a reader has | Where the answer lives |
| --- | --- |
| What is this project and how do I start it? | Root `README.md`: introduction, quick start, links |
| What does this module do, how does it work, how do I change it? | The module README ([template](#module-readme-template)) |
| What exactly does this function or type promise? | Its name and types, then the module page's *Invariants and contracts* |
| Why is this line or algorithm written this way? | The module page's *How it works* ([no code comments](#code-comments)) |
| How do modules depend on each other; who owns what? | `docs/architecture.md` |
| What is the contract of an engine subsystem? | `docs/engine/*.md` |
| Why was a boundary chosen? | The *Decisions* of the pull request that chose it, a design document in the wiki after the merge; the ADRs written until 2026-12 are design documents there too ([index](https://github.com/SMB-M87/Kinetra/wiki/2026-12-01-decision-index)). A rule that keeps holding is also written into the architecture, the conventions or a contract page |
| What changed in a pull request, and why? | Its description, with a plan for a design choice ([template](Work-workflow#the-pull-request-description)); after the merge, its page under *Design documents* in the wiki |
| What still has to be done, and which ideas are waiting? | The repository's GitHub issues, by label `now`, `next`, `later` or `idea` (`roadmap` skill), planned by version on the board [Kinetra roadmap](https://github.com/users/SMB-M87/projects/8) |
| How do issues, versions, discussions, the board and pull requests link, and where does the work of an agent leave its trace? | [Where what lives](Work-github) |
| What does a person fill in when opening an issue or a pull request in the browser? | The forms in `.github/ISSUE_TEMPLATE/` and `.github/pull_request_template.md`, copies of the rules in [Where what lives](Work-github#templates-and-community-files) and the [description's template](Work-workflow#the-pull-request-description) |
| How is a vulnerability reported? | Root `SECURITY.md` |
| How can someone contribute? | Root `CONTRIBUTING.md`, which only points to the pages above |
| Which skill fits my situation, and what will it do? | The skill's `README.md` ([template](#skill-readme-template)); all skills in the [skills overview](Skills) |
| How do we work? | The [agent guide](Work-agent-guide), [workflow](Work-workflow), [conventions](Work-conventions), [testing](Tools-testing) and this page |
| What must an agent read, and which rules hold? | The root [`AGENTS.md`](https://github.com/SMB-M87/Kinetra/blob/main/AGENTS.md), the rule kernel under a size budget; `.agents/` holds the [agent guide](Work-agent-guide) with each rule's detail, and the skills |
| Where do I read all of this? | The repository's [wiki](#the-wiki), published from these files |

Every row but the last two is a file in the repository, also when people read it in the wiki. The root holds only the project `README.md`, the `AGENTS.md` rule kernel and the files whose tools look for them there (CMake, clang-format, clang-tidy, clangd, the licence, Git and agent settings, and GitHub's `SECURITY.md` and `CONTRIBUTING.md`).

Modules are engine subsystems (simulation, runtime, launcher), Lab applications (Demo, Dotio, i4sim), the bundled launcher and test suites. A subdirectory such as `include/`, `src/` or `tests/` gets its own README only when it has something to say beyond its parent, for example a non-obvious file layout or a contract of its own. Third-party directories keep a short provenance README.

## The wiki

Each repository's GitHub wiki shows all of its documentation: [Kinetra's](https://github.com/SMB-M87/Kinetra/wiki) and [Kinetra-Lab's](https://github.com/SMB-M87/Kinetra-Lab/wiki). The repository stays the source: `main` and the [`wiki` branch](#where-a-page-lives-and-how-it-changes), so a documentation change is reviewed in a pull request and checked by CI; a wiki is a separate Git repository without either.

```mermaid
flowchart LR
    Files["Markdown in the repository"] -->|pull request, check_docs.py| Main["main"]
    Pages["Pages on the wiki branch"] -->|pull request, docs-check| Docs["wiki"]
    Docs -->|wiki-history workflow| Pub
    Main -->|wiki-history workflow| Pub["wiki_publish.py: current pages, design indexes"]
    Main -->|wiki-history workflow| Rec["wiki_design.py: a page per merged pull request"]
    Main -->|wiki-history workflow| Hist["wiki_history.py: the docs/wiki outbox"]
    Pub --> Wiki["wiki: Home, sidebar, a folder per section"]
    Rec --> Wiki
    Hist --> Wiki
```

*Takeaway:* nothing is written in the wiki by hand; everything there comes from `main` or the `wiki` branch.

| Kind of page | In the repository | In the wiki |
| --- | --- | --- |
| Current: guides, module READMEs, skills, agent guide | A page on the `wiki` branch; a skill's `SKILL.md`, the checklist and the impact table on `main` | A copy, rewritten after every merge to `main` or `wiki` ([publisher](Tools#wiki_publishpy)) |
| Design documents: the description of each merged pull request with impact (none against `wiki`, from a `docs/` branch or moving only Lab's Kinetra pointer), and the design documents and ADRs written before 2026-12 | The pull request | The only copy, in `design/<month>/<day>/`, with an index per month, week and day ([record](Tools#wiki_designpy)) |
| Other history, such as review lessons and measurement logs | `docs/wiki/<Page>.md` until the merge | The only copy, in `history/` ([mover](Tools#wiki_historypy)) |

- **Sidebar.** The `wiki` branch's `_Sidebar.md` holds one section per theme folder (*Engine*, *Way of working*, *Tools*, *Skills*), each opening with the theme's index page and listing its pages by a short label; the publisher adds the pages that come from `main` (a skill's files join its line) and the *Design documents* and *History* sections. A section without pages is left out. GitHub's own *Pages* list cannot be hidden; use the sidebar.
- **Page names** come from the path ([rule](Tools#wiki_publishpy)). A new page needs a `# ` title, and its path must give a free name; `check_docs.py` fails otherwise.
- **Links.** Write relative links between files as always: the publisher turns them into links between pages, also into the other repository's wiki. Links to code and images point at `main` on GitHub.

## Where a page lives and how it changes

Since #436 an explaining page (a guide, a module README, a skill's README, the agent guide) no longer lives on `main`: it is a `<folder>/<Page>.md` on the `wiki` branch, in the wiki's own layout (one file per page under its wiki name, in its theme folder, `_Sidebar.md`, and the one workflow `docs-check.yml`). `main` keeps what a build, a test or a tool reads: `AGENTS.md`, the skills' `SKILL.md` files and what they load, the impact table, the card blocks in `tools/cards/`, the media, the root `README.md` and GitHub's community files.

- **Change a page** by one pull request against `wiki`, never by a commit to `main` or an edit in the wiki. The check `docs-check` (`check_docs.py --wiki` from `main`) must pass: titles, unique page names, wiki links and their anchors, and `blob/main` links to files that exist. After the merge, `wiki-history` mirrors the branch to the wiki.
- **Links.** Between pages, a wiki link by page name (`[navigation](Engine-navigation#seek-and-avoid-steering)`); from a page to code or media, an absolute `https://github.com/SMB-M87/Kinetra/blob/main/<path>` link; from `main` to a page, `https://github.com/SMB-M87/Kinetra/wiki/<Page>#<anchor>`, which `check_docs.py` checks against `origin/wiki`.
- **Folders and names.** A page lives in its theme's folder, which `.docs-themes` on the branch lists as `<folder>: <prefix> <index page>`: `engine/` (`Engine-…`, index `Engine`), `tools/` (`Tools-…`, index `Tools`), `way-of-working/` (`Work-…`, index `Work`) and `skills/` (`Skill-…`, index `Skills`); `Home` stays at the root. A wiki's page names are one namespace, so the prefix keeps them unique; the sidebar and the index pages show the short label. `check_docs.py --wiki` fails a page without its folder's prefix, a page in an unlisted folder and a folder without its index. The publisher keeps a page's folder in the wiki.
- **Rename a page** with a stub under its old name in `moved/`: the old page's headings, each linking to the same heading on the new page, so links from `main`, Lab, issues and pull requests keep working (a wiki has no redirects). The prefix rule skips `moved/`. Then move `main`'s links in a pull request of their own.
- **Read the pages** as an agent from a worktree, `git fetch origin wiki && git worktree add ../Kinetra-wiki origin/wiki`, or a shallow clone of the wiki, `git clone --depth 1 https://github.com/SMB-M87/Kinetra.wiki.git`. The agent map lists each page by one line.
- **Kinetra-Lab** keeps its pages the same way since SMB-M87/Kinetra-Lab#1078: a `wiki` branch with its own `docs-check`, page files under their wiki names at the root (no theme folders yet), the history logs in `history/`, and `.docs-baseline`, the diagram and table failures known when the branch began, a list that only shrinks. Lab's `main` keeps what a build or a test reads, plus `CONTRIBUTING.md` as a pointer, and links a page as `https://github.com/SMB-M87/Kinetra-Lab/wiki/<Page>`. Lab's CI checks those links against Lab's `wiki` branch and Kinetra's (`check_docs.py --other-pages`), and `wiki-history` publishes both of Lab's branches ([Lab's pages](https://github.com/SMB-M87/Kinetra-Lab/wiki/Work-agent-guide#documentation-in-lab)).
- **A code change and its page** go in two pull requests, the page's against `wiki`, each linking the other; the page merges after the code. The author does not write the page: its description names what a reader must learn, and after the merge a [writer](Skill-writer) subagent changes the pages and merges them (SMB-M87/Kinetra#439). A module's first or deep page is [doc-module](Skill-doc-module)'s.

## Module README template

```markdown
# <Module name>

<One paragraph: what this module is for and who uses it.>

## Table of contents
<local heading links>

[Parent guide](../README.md) · [Project overview](<root>/README.md) · [Documentation index](<root>/docs/README.md)

## Purpose and scope
The problem it solves. What it deliberately does not do, and where that lives instead.

## Concepts
| Term | Meaning |
Domain vocabulary, including units and coordinate spaces.

## Structure
A component or class diagram, with one sentence on what it shows.
| File | Responsibility |

## How it works
Data flow and lifecycle (sequence or state diagram). The key algorithms,
with the reasoning and the trade-offs that were considered.

## Invariants and contracts
What must always hold: ownership, units, determinism, ordering.

## Changing this module
Recipes such as "to add X, change Y and Z, and test with W". Known pitfalls.

## Tests
What is covered and what is not, and the commands to run them.

## Open points
Known gaps, questions and planned work.
```

Sections without content are left out. A module README that only lists files and links is not finished. A module with [explain cards](#card-blocks) keeps them in a cards file (Kinetra: `tools/cards/<module>.md`), linked from the README's "What you see" or "On screen" section.

## Skill README template

Each skill directory in `.agents/skills/` holds two files for two readers:

| File | Reader | Content |
| --- | --- | --- |
| `SKILL.md` | The agent that runs the skill | Frontmatter for discovery, then the steps to carry out |
| `README.md` | A person choosing a skill or reviewing its work | What the skill is for, use cases, limits and how it fits the cycle |

The README explains the skill; it does not copy the steps, because `SKILL.md` stays the one authoritative procedure. The [skills overview](Skills) lists every skill in one line and links its README.

```markdown
# <skill>

<One or two sentences: what the skill does, and what you have when it finishes.>

## Table of contents
<local heading links>

[Skills overview](../README.md) · [Instructions for agents](SKILL.md) · [Project overview](../../../README.md) · [Documentation index](../../../docs/README.md)

## Use cases
| Situation | Example request | Result |
Three to five concrete situations from Kinetra or Kinetra-Lab, each with the
words that start the skill and what you get back: files, commits, questions.

## When not to use it
Situations that look similar but belong to another skill, or need no skill.

## How it works
The main steps as a short list or flowchart: what the skill reads, what it
changes, what it asks the user, and what it never does (merge, push to main).

## Related skills
Which skills it calls, and which skills call it.
```

## Code comments

There are none: own source holds no comments, in any language (C++, CMake, Python, shell, JavaScript and workflow YAML). The code explains itself; whoever does not understand it falls back on the wiki (decided by the user on 2026-12-18, #428 and #438). A comment held a second truth beside the code, and an agent that trusts it is misled when the two part.

What a comment used to carry goes elsewhere:

| What | Where now |
| --- | --- |
| What a type or function is and does | Its name, and the module page's *Concepts* |
| Units, coordinate space, ownership, preconditions, invalid input | A name or a small type where it fits (`distance_mm`, `NotNull<T>`); otherwise the module page's *Invariants and contracts* |
| Why an algorithm, a workaround or a tuning value is as it is | The module page's *How it works* |
| Why a boundary or an approach was chosen | The pull request's *Decisions*, its design page after the merge |

[`tools/check_comments.py`](https://github.com/SMB-M87/Kinetra/blob/main/tools/check_comments.py) fails a pull request on any comment and names the file and line; CI runs it on the lines a pull request adds, and on the whole tree once the mechanical removal of #438 has merged. Its exceptions, kept in that file only: a bare tool directive (`NOLINT`, `clang-format off/on`, `IWYU pragma`, a shebang, `noqa`, `type: ignore`, a coding line, `shellcheck`) with no reason after it, a license line, a `# v<version>` after a `uses:` pinned to a 40-character commit SHA (#567), and a Python module docstring the program shows as its `--help`. Third-party and generated files are skipped. Config files keep their comments: the issue forms, `dependabot.yml`, `tools/docs_branch/docs-check.yml`, `.gitignore`, `.clang-tidy`, `.clangd`, `.codex/config.toml`, `.agents/budget.txt` and `.git-blame-ignore-revs`.

The comments removed by #438 from Kinetra's source, and those removed from Kinetra-Lab's by SMB-M87/Kinetra-Lab#1002, were taken in by the pages of each repository (#440, SMB-M87/Kinetra-Lab#1003); no raw material is kept on this branch.

## Writing to teach

Everything this project writes should teach: documentation, agent instructions and skills, issue and pull request text, release videos, and an agent's answers in a session. The reader should come away knowing *what* happens and *why*, and be able to find their own way from there. This section holds the rules; other pages link here.

```mermaid
flowchart TD
    Q{"What does the reader need?"} -->|"how something flows, decides,<br/>changes state or depends"| D["A diagram first,<br/>prose around it"]
    Q -->|"a value to look up:<br/>options, fields, numbers"| T[A table]
    Q -->|a new concept| E["One concrete example,<br/>then the rule"]
    D --> W[The why before the how]
    T --> W
    E --> W
```

*Takeaway:* pick the form by what the reader needs; a process is drawn, a lookup is a table, a concept gets an example.

### Visual first

Use a schema, flow, sequence or state diagram wherever it explains faster than text: processes, data flow, lifecycles, decisions, ownership. Put the diagram first and the prose around it: the prose names the takeaway and what the picture cannot show.

### Tables for reference

Tables stay where they work best: real reference material such as command-line options, file fields, measured numbers, routing tables like [What goes where](#what-goes-where), and the *Decisions* table of a pull request. Do not use a table to describe a process or a relationship: steps in rows hide the order, the branches and the loops back. A table is a short lookup inside a page, not the page: `check_docs.py --wiki` fails a wiki page whose table rows are more than half of its non-empty lines (`table-page`) with "draw it or split it". Draw what the rows describe, or move the lookup to a page of its own with prose around it.

### Teacher tone

- Short. The *why* before the *how*.
- Explain a new concept once, with an example, and link to that explanation afterwards.
- Prefer one concrete example over an abstract rule.

### Form per medium

```mermaid
flowchart LR
    C[Content to explain] --> G["GitHub: docs, READMEs, skills,<br/>issues, pull requests"]
    C --> S[An agent's chat answer]
    C --> V[A video]
    G --> GM["Mermaid source:<br/>GitHub renders it"]
    S --> ST["A text diagram in a code block:<br/>arrows, trees, boxes"]
    V --> VC["A picture plus a short<br/>caption per step"]
```

*Takeaway:* the chat shows Mermaid as source, so chat answers draw with text; GitHub renders Mermaid, so GitHub pages use it.

### Session answers

An agent's answer in a session is short, gives the why, explains one concept when it is new, and adds a small text diagram when that is faster than sentences:

```text
issue --claim--> worker --PR--> review --green CI--> merge
                   ^                |
                   +---- fixes -----+
```

Questions to the user go through the interactive form tool (`AskUserQuestion` in Claude Code, `request_user_input` in Codex), never as prose.

### Existing tables

Convert a table that describes a process only when its page is touched anyway. There is no separate clean-up pass.

### Before and after

A process as a table hides its order and its loops:

| Step | Who | Next |
| --- | --- | --- |
| Open the pull request | Author | Review |
| Review | Reviewer | Fix, or merge |
| Fix | Author | Review |
| Merge | Author | Done |

The same process as a flowchart shows them at a glance:

```mermaid
flowchart LR
    O[Author opens the pull request] --> R[Review]
    R -->|findings| F[Author fixes in new commits]
    F --> R
    R -->|approved, checks green| M[Author merges]
```

### Diagrams

Use Mermaid on GitHub pages. Pick the form that explains the local code best:

| Question | Diagram |
| --- | --- |
| Which modules or targets depend on which? | `flowchart` component/dependency diagram |
| Which types own or use which? | `classDiagram` (composition is not inheritance) |
| Who calls whom, in what order? | `sequenceDiagram` |
| Which states exist and what moves between them? | `stateDiagram-v2` |
| How does an algorithm or a process decide? | `flowchart` |

Every diagram reflects implemented code or the process as it runs, labels its relationships, and is followed or preceded by one sentence that states its takeaway. Keep diagrams focused on the page's subject and link the architecture page for the big picture. No diagrams for trivial functions or one per class. Quote a label that holds parentheses, slashes or `<br/>` (`A["one<br/>two"]`), because GitHub's renderer breaks on them otherwise.

### Diagrams the check holds

`check_docs.py --wiki` parses every Mermaid block of a wiki page with its own parser (SMB-M87/Kinetra#437), so a diagram that fails there fails the `docs-check` gate:

- **Four kinds:** `flowchart` (or `graph`), `sequenceDiagram`, `stateDiagram-v2` and `classDiagram`. Another kind fails with "use one of these four".
- **Small:** at most 12 nodes in a flowchart, state or class diagram, at most 8 participants in a sequence diagram (`diagram-size`): 12 fit one screen without scrolling. A larger diagram is two questions; split it, or draw the overview and link a page for each part. The limit rests on the 2026-12-18 measurement (6 of 42 flowcharts above it); the v0.3.0 retro looks again.
- **Connected:** a flowchart node on no edge fails (`loose-node`); a subgraph title does not count. A loose node is a box the reader must place themselves.
- **What it cannot catch:** Mermaid's full grammar (styles, `classDef`, click handlers and directives are skipped), label text Mermaid's lexer rejects, layout, and a diagram that parses but renders wrong. Look at the page on GitHub after a large change.

A failure that is older than the check is named in `.docs-baseline` on the `wiki` branch, one `<page>: <check>` per line. The list only shrinks: fix the page, then remove its line; a line that no longer fails is reported as stale.

### Screenshots

A screenshot explains faster than a diagram where the reader must recognise something on screen: a panel, an overlay, a menu. Take it with Kinetra-Lab's [capture tool](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-capture) from a named seed, so the next person can take it again, and commit the image on the `wiki` branch beside the page that shows it. Give it a caption sentence that says what to look at; a screenshot without one is decoration.

### Card blocks

An explain card is what the UI kit's explain mode shows when the pointer rests on something: what it is, why it behaves so, and what to try. Each card is written once, as a card block in a cards file that holds only blocks, one `##` section per part of the screen: Kinetra's in `tools/cards/<module>.md` on `main`, an application's in its own cards file. The blocks are build input, so they stay beside the code while the page that explains the module, which keeps one sentence on explain mode, lives in the wiki. [make_cards.py](Tools#make_cardspy) compiles every block into the application, so the cards file and the screen never say different things.

````markdown
```card id=demo.layer.velocity
title: Velocity
what: Where each agent goes, and how fast.
why: The arrow's length is its share of MAX SPEED.
try: Turn on FORCES and see which push wins.
```
````

GitHub and the wiki show the block as plain text, so it reads as part of the page.

| Part | Rule |
| --- | --- |
| Opening line | `card id=<lab>.<kind>.<name>`: three lowercase parts of letters, digits and `_`, such as `demo.layer.velocity` or `i4sim.panel.throughput`. Each id is used once across all pages |
| `title` | The concept's name as the screen shows it; at most 40 characters |
| `what` | What the reader sees, in one sentence; at most 160 characters |
| `why` | Why it looks or behaves so: the mechanism, not a repeat of *what*; at most 160 characters |
| `try` | One thing to do that shows the mechanism at work; at most 160 characters |
| Source | Not written: the tool records the cards file and the heading the block stands under, such as `tools/cards/view.md#layers`, so a card links back to where it is written |

All four fields are required, each on one line and given once; any other line is an error. Keep to the characters the UI font holds (ASCII, Latin-1 and a few typographic marks, see [make_font.py](Tools#make_fontpy)): an arrow or `≥` draws as a missing glyph. The [teacher tone](#teacher-tone) holds: say what happens and why, plainly, without filler. A card block shown as an example, like the one above, sits inside a fence of four backticks, which the tool skips.

## Page layout

Every maintained Markdown page has this shape:

```markdown
# Title

One or two sentences on what this page answers.

## Table of contents

- [First section](#first-section)
- [Second section](#second-section)

[Parent guide](../README.md) · [Project overview](../README.md) · [Documentation index](README.md)

Directory guides: [child](child/README.md).
```

- The table of contents is an explicit list, because GitHub does not render `[TOC]`.
- The navigation line comes directly below the table of contents. Leave out links that would point to the page itself, and name each target once: when the parent guide is also the documentation index, link it only as the documentation index. The *Directory guides* line lists only direct child guides.
- No separate "Navigation" section and no link footer at the end of the page.

## Style and maintenance

- Write in English, in short paragraphs, diagrams, lists and reference tables ([writing to teach](#writing-to-teach)). Concise means no filler; it does not mean leaving out the explanation a reader needs.
- Say what is implemented, and mark anything planned as planned.
- One authoritative place per concept: explain it there and link from elsewhere. Explain locally what the local reader needs, then link for depth.
- Replace outdated text; do not append corrections below it.
- Run `python3 tools/check_docs.py` after every documentation change (in Lab: `python3 external/Kinetra/tools/check_docs.py`).
- Update docs in the same commit as the behavior they describe.
