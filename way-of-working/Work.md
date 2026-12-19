# Way of working

How a change gets into Kinetra and Kinetra-Lab, for people and agents alike: which page explains which part, in what order a newcomer reads them, and what Lab adds.

## Table of contents

- [The map](#the-map)
- [Reading order](#reading-order)
- [Pages by task](#pages-by-task)
- [What Lab adds](#what-lab-adds)

[Documentation index](Home) · [Agent guide](Work-agent-guide) · [Skills overview](Skills)

## The map

```mermaid
flowchart LR
    R["Roles:<br/>who does what"] -->|"a worker takes an issue"| C["One change:<br/>issue to merge"]
    C -->|"must be green first"| G[The gate]
    G -->|"merged, workflows run"| A[The automation]
    A -->|"merges add up to"| V[Previews and releases]
    C -->|"its records live in"| W[Where what lives]
    R -->|"every session costs"| U["Tokens, effort and limits"]
    U -->|"the limit decides how much starts"| R
    D["How agents work here:<br/>a day, deciding, learning"] -->|"tells the story of"| C
    K["Agent guide:<br/>each rule and its reason"] -->|"binds"| R
```

*Takeaway:* a change runs from a role through one pull request and the gate to the automation and a release; its records, its cost, its story and its rules each have a page beside that path.

The way of working itself is written in the skills and the workflows on `main`; these pages explain it and link there. Each concept has one page, so a page that needs another concept links to it instead of repeating it.

## Reading order

A newcomer follows the map's path from left to right, then reads the pages beside it:

1. [Roles](Work-roles): who does what, who tests a pull request, the life of a worker.
2. [One change](Work-workflow): how one issue becomes one merged pull request, and how a change crosses into Lab.
3. [Where what lives](Work-github): issues, milestones, the board, pull requests and the wiki, and what each holds.
4. [The gate](Work-gate): what must be green before a merge, and what happens when `main` is red.
5. [The automation](Work-automation): each workflow, what starts it and what it writes.
6. [Previews and releases](Work-releases): a sprint's course, previews, a version, its video and the release review.
7. [Tokens, effort and limits](Work-usage): what a session costs, the effort line, the usage ledger and the weekly limit.
8. [How agents work here](Work-agents): one real day, deciding and asking, and how lessons are kept.

The [agent guide](Work-agent-guide) stands behind all of them: each rule of the kernel with its reason. Look a rule up there when a page names it.

## Pages by task

- You make your first change: [Contributing](Work-contributing).
- You write or build code: [C++ and CMake conventions](Work-conventions), [Development and verification](Work-development).
- You write a README, a wiki page or a diagram, or wonder where a comment's content goes: [Documentation guide](Work-documentation).
- You find out what a run did: [Troubleshooting as an agent](Work-workbench).

## What Lab adds

Kinetra-Lab works by these pages too. Three parts are its own and are explained on Lab's side:

- **Its agents page**, [How agents work in Lab](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/agents.md): what Lab adds to this theme, such as the captures for a version's video and the pointer to Kinetra.
- **Its release process**, in [Lab's releases README](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/releases/README.md): the steps from a version's last merge to its tag, whose course [Previews and releases](Work-releases) explains.
- **Verification in Lab**, with `tools/verify/verify_impact.py`: it names the targets a change must build and test and the pull request's risk level, where Kinetra uses the table of the [verify skill](Skill-verify).

These parts are written under [SMB-M87/Kinetra-Lab#1003](https://github.com/SMB-M87/Kinetra-Lab/issues/1003).
