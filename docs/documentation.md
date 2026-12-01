# Documentation guide

How Kinetra and Kinetra-Lab are documented. Documentation exists to give insight into the purpose of the code, how it works and why it works that way. Navigation is only the means to reach that insight.

## Table of contents

- [What goes where](#what-goes-where)
- [The wiki](#the-wiki)
- [Module README template](#module-readme-template)
- [Skill README template](#skill-readme-template)
- [Roadmap](#roadmap)
- [Code comments](#code-comments)
- [Diagrams](#diagrams)
- [Page layout](#page-layout)
- [Style and maintenance](#style-and-maintenance)
- [Open points](#open-points)

[Project overview](../README.md) · [Documentation index](README.md) · [Agent rules](../.agents/README.md)

## What goes where

| Question a reader has | Where the answer lives |
| --- | --- |
| What is this project and how do I start it? | Root `README.md`: introduction, quick start, links |
| What does this module do, how does it work, how do I change it? | The module README ([template](#module-readme-template)) |
| What exactly does this function or type promise? | `///` summary in the header |
| Why is this line or algorithm written this way? | *Why*-comment in the `.cpp` |
| How do modules depend on each other; who owns what? | `docs/architecture.md` |
| What is the contract of an engine subsystem? | `docs/engine/*.md` |
| Why was a boundary chosen? | ADR in `docs/decisions/` |
| What was changed in a branch, and why? | Design document in `docs/design/`; for a docs-only change, its pull request |
| What still has to be done, and which ideas are waiting? | `docs/roadmap.md` ([format](#roadmap)) |
| Which skill fits my situation, and what will it do? | The skill's `README.md` ([template](#skill-readme-template)); all skills in the [skills overview](../.agents/skills/README.md) |
| How do we work? | The [agent guide](../.agents/README.md), [workflow](workflow.md), [conventions](conventions.md), [testing](testing.md) and this page |
| What must an agent read, and which rules hold? | `.agents/`: the [agent guide](../.agents/README.md) and the skills. The root `AGENTS.md` only points there |
| Where do I read all of this? | The repository's [wiki](#the-wiki), published from these files |

Every row is a file in the repository, also when people read it in the wiki. The root holds only the project `README.md`, the `AGENTS.md` pointer and the files whose tools look for them there (CMake, clang-format, clang-tidy, clangd, the licence, Git and agent settings).

Modules are engine subsystems (simulation, runtime, launcher), Lab applications (Demo, Dotio, i4sim), the bundled launcher and test suites. A subdirectory such as `include/`, `src/` or `tests/` gets its own README only when it has something to say beyond its parent, for example a non-obvious file layout or a contract of its own. Third-party directories keep a short provenance README.

## The wiki

Each repository's GitHub wiki shows all of its documentation: [Kinetra's](https://github.com/SMB-M87/Kinetra/wiki) and [Kinetra-Lab's](https://github.com/SMB-M87/Kinetra-Lab/wiki). The repository stays the source, so a documentation change is reviewed in a pull request, checked by CI and committed with the code it describes; a wiki is a separate Git repository without either.

```mermaid
flowchart LR
    Files["Markdown in the repository"] -->|pull request, check_docs.py| Main["main"]
    Main -->|wiki-history workflow| Pub["wiki_publish.py: current pages"]
    Main -->|wiki-history workflow| Hist["wiki_history.py: finished designs, outbox"]
    Pub --> Wiki["wiki: Home, sidebar, a folder per section"]
    Hist --> Wiki
```

*Takeaway:* nothing is written in the wiki by hand; everything there comes from `main`.

| Kind of page | In the repository | In the wiki |
| --- | --- | --- |
| Current: guides, module READMEs, decisions, skills, agent guide, roadmap | Where the table above puts it | A copy, rewritten after every merge to `main` ([publisher](../tools/README.md#wiki_publishpy)) |
| Finished design documents, and `docs/wiki/` pages such as review lessons | Removed after the merge that finishes them | The only copy, in the folders `design/` and `history/` ([mover](../tools/README.md#wiki_historypy)) |

- **Sidebar.** Sections *Overview*, *Modules and tools*, *Architecture and guides* and *Way of working* are open; *Skills*, *Decisions*, *Design documents* and *History* are folded. GitHub's own *Pages* list cannot be hidden; use the sidebar.
- **Page names** come from the path ([rule](../tools/README.md#wiki_publishpy)). A new page needs a `# ` title, and its path must give a free name; `check_docs.py` fails otherwise.
- **Links.** Write relative links between files as always: the publisher turns them into links between pages, also into the other repository's wiki. Links to code and images point at `main` on GitHub.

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

Sections without content are left out. A module README that only lists files and links is not finished.

## Skill README template

Each skill directory in `.agents/skills/` holds two files for two readers:

| File | Reader | Content |
| --- | --- | --- |
| `SKILL.md` | The agent that runs the skill | Frontmatter for discovery, then the steps to carry out |
| `README.md` | A person choosing a skill or reviewing its work | What the skill is for, use cases, limits and how it fits the cycle |

The README explains the skill; it does not copy the steps, because `SKILL.md` stays the one authoritative procedure. The [skills overview](../.agents/skills/README.md) lists every skill in one line and links its README.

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

## Roadmap

Each repository keeps one backlog in `docs/roadmap.md`: work that is wanted but not finished, from agreed follow-ups to loose ideas. Kinetra's roadmap holds engine work; Kinetra-Lab's holds applications, tools and the build. Work that needs both gets an item in each, linked to the other. The `roadmap` skill adds, shapes and closes items.

A roadmap and a design document divide the work by time. The roadmap holds what has not started or is waiting; once a branch starts, its design document holds the scope, decisions and history, and the roadmap item only links to it; a docs-only change has no design document, and its pull request takes that part. A merged item is removed: its design document, in the wiki once the `wiki-history` workflow moved it, or for a docs-only change its pull request, is the record.

### Sections

| Section | Holds | An item moves on when |
| --- | --- | --- |
| **Now** | Items with a branch or an open pull request | Its pull request merges: the item is removed |
| **Next** | Agreed and shaped: the goal and a first step are clear, nothing blocks it | Someone starts it: it moves to Now with its branch and its design document, if it has one |
| **Later** | Wanted, but large, blocked or not yet shaped | It is shaped and unblocked: it moves to Next |
| **Ideas** | Brainstorm and wishes, not agreed. Raw notes and questions are fine | The user agrees to pursue it: it moves to Later or Next |

### Item format

One list item of at most three lines per piece of work, so the page stays easy to scan and reorder:

```markdown
- **<Short title>** · <area> · added YYYY-MM-DD
  <What and why, in one or two sentences.>
  Next step: <the first concrete action>. Depends on: <items or nothing>. Where: <link>.
```

- *Area* names the module or theme (`i4sim`, `runtime`, `build`, `docs`, `3D`, …); for cross-repository work, also the other repository.
- *Where* links the design document, branch, pull request or source of the idea. Detail (findings, measurements, lists of parts) lives there, not in the item.
- Leave out what has nothing to say. An idea may be only a title and a sentence.
- Within a section, order by priority: the first item is picked up first.
- Open points of a page stay on that page. They become roadmap items only when someone intends to act on them; the item then links the open point.

## Code comments

### Header summaries (`///`)

Every public type, function and non-trivial data member gets a `///` summary. The first sentence says what it is or does. The following lines give the contract, as far as it is not obvious from the signature:

- units and coordinate space
- ownership and lifetime of borrowed objects
- preconditions and behavior on invalid input (ignored, clamped, or throws)
- invariants and ordering guarantees
- thread-safety, when relevant

Plain sentences are preferred. Doxygen commands (`@param`, `@return`) are allowed when a function has several non-obvious parameters.

Before:

```cpp
struct Mover {
    bool blocked{}, moving{}, junction_waiting{}, corridor_waiting{};
    float speed{2};
    std::vector<Vec2> route;
};
std::vector<Vec2> plan_route(Vec2 from, Vec2 to) const;
```

After:

```cpp
/// Autonomous transport agent that carries one product at a time between producers.
/// Owned by Simulation. Positions are in millimeters in factory coordinates.
struct Mover {
    /// Lifecycle phase; transitions are shown in the i4sim README state diagram.
    MoverState state{MoverState::parked};
    /// Maximum speed in millimeters per tick. Always positive.
    float max_speed{2};
    /// Remaining waypoints, ending at the current destination. Empty while parked.
    std::vector<Vec2> route;
};

/// Plans a route over the weighted grid from `from` to `to` (both in millimeters).
/// Returns waypoints excluding `from` and ending at `to`, or an empty route when
/// `to` is unreachable. Never throws.
std::vector<Vec2> plan_route(Vec2 from, Vec2 to) const;
```

### Implementation comments

In `.cpp` files, explain *why*: the reason behind an algorithm, an invariant being preserved, a workaround, or a tuning value. Do not narrate what the code visibly does.

```cpp
// Brake before the junction, not at it: a mover that enters at full speed cannot
// stop inside the conflict zone once another mover has been admitted.
const float braking_distance = speed * speed / max_force;
```

Larger algorithms get a short block comment above the function that names the approach and the trade-off, and links the README section that explains it in depth.

## Diagrams

Use Mermaid, which GitHub renders. Pick the form that explains the local code best:

| Question | Diagram |
| --- | --- |
| Which modules or targets depend on which? | `flowchart` component/dependency diagram |
| Which types own or use which? | `classDiagram` (composition is not inheritance) |
| Who calls whom, in what order? | `sequenceDiagram` |
| Which states exist and what moves between them? | `stateDiagram-v2` |
| How does an algorithm decide? | `flowchart` |

Every diagram reflects implemented code, labels its relationships, and is followed or preceded by one sentence that states its takeaway. Keep diagrams focused on the page's subject and link the architecture page for the big picture. No diagrams for trivial functions or one per class.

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

- Write in English, in short paragraphs, tables and lists. Concise means no filler; it does not mean leaving out the explanation a reader needs.
- Say what is implemented, and mark anything planned as planned.
- One authoritative place per concept: explain it there and link from elsewhere. Explain locally what the local reader needs, then link for depth.
- Replace outdated text; do not append corrections below it.
- Run `python3 tools/check_docs.py` after every documentation change (in Lab: `python3 external/Kinetra/tools/check_docs.py`).
- Update docs in the same commit as the behavior they describe.

## Open points

- Doxygen HTML output from the `///` summaries is possible later; the comment style is chosen to be compatible with it.
