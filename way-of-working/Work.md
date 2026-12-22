# How people and agents work on Kinetra

Kinetra and Kinetra-Lab are built by one person and a changing number of AI agents. An agent forgets everything when its session ends, so the way of working has to do what a team's memory does elsewhere: say who does what, what must be checked, and where the result is written down. These pages explain it. They hold for people and agents alike.

## Table of contents

- [The map](#the-map)
- [Reading order](#reading-order)
- [Your first change](#your-first-change)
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

*Takeaway:* a change runs from a role through one pull request and the gate to the automation and a release. Its records, its cost, its story and its rules each have a page beside that path.

## Reading order

New here? Follow the map from left to right, and then read the pages beside it:

1. [Roles](Work-roles): who does what, who tests a pull request, the life of a worker.
2. [One change](Work-workflow): how one issue becomes one merged pull request, and how a change crosses into Lab.
3. [Where what lives](Work-github): issues, versions, the board and the wiki, and what each holds.
4. [The gate](Work-gate): what must be green before a merge, and what happens when `main` is red.
5. [The automation](Work-automation): what runs by itself around a change.
6. [Previews and releases](Work-releases): how a sprint becomes a version, with its video and its review.
7. [Tokens, effort and limits](Work-usage): what a session costs and how much work fits in a week.
8. [How agents work here](Work-agents): one real day, who decides what, and how a lesson is kept.

Behind all of them stands the [agent guide](Work-agent-guide), with every rule and its reason. Look a rule up there when a page names it.

## Your first change

1. **Search first.** An idea or a bug starts as an issue, after a search of the issues of [Kinetra](https://github.com/SMB-M87/Kinetra/issues) and [Kinetra-Lab](https://github.com/SMB-M87/Kinetra-Lab/issues). Use the *Idea* or *Bug* form. Something about a game belongs in Kinetra-Lab. A vulnerability never goes in public: see the [security policy](SECURITY).
2. **Get it to build,** with [development and verification](Work-development).
3. **Make the change** as [one change](Work-workflow) describes, in code that follows the [conventions](Work-conventions) and with [tests](Tools-testing).
4. **Open the pull request** with a [description](Work-workflow-description) that says what and why.

An agent follows the [agent guide](Work-agent-guide) and its skills too, and leaves [a trail](Work-usage-tracing).

## Pages by task

- You write or build code: [C++ conventions](Work-conventions), [Files, layers and CMake](Work-conventions-layout), [Development and verification](Work-development).
- You write a page or a diagram, or wonder where a comment's content goes: [Documentation guide](Work-documentation).
- You want to know what a run did: [Finding out what a run did](Work-workbench).

## What Lab adds

Kinetra-Lab works by these pages too. Three parts are its own:

- [Lab's way of working](https://github.com/SMB-M87/Kinetra-Lab/wiki/Work#what-is-labs-own): what Lab adds, such as the recordings for a version's video and the pointer to Kinetra.
- [Lab's releases](https://github.com/SMB-M87/Kinetra-Lab/wiki/Releases): the steps from a version's last merge to its tag.
- **Verification in Lab,** with a script that names the tests a change needs and its risk level ([verify_impact.py](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-verify)).
