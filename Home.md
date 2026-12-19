# Documentation

Where each question about Kinetra is answered. Module guides explain the code they sit next to; the pages in this directory cover what spans modules: architecture, engine contracts, decisions and the way of working. All of them, with the design pages of merged pull requests, can be read in the [wiki](https://github.com/SMB-M87/Kinetra/wiki), where this page is the home page; they are written here ([how](Work-documentation#the-wiki)).

## Table of contents

- [Map](#map)
- [Engine](#engine)
- [Way of working](#way-of-working)
- [Tools and tests](#tools-and-tests)
- [Planned work](#planned-work)
- [Applications](#applications)
- [Decisions](#decisions)

[Project overview](Project-overview)

## Map

```mermaid
flowchart LR
    Home --> Engine["Engine: architecture,<br/>modules, guides"]
    Home --> Work["Way of working:<br/>workflow, conventions, agents"]
    Home --> Tools["Tools and tests"]
    Engine -->|built and checked with| Tools
    Work -->|runs| Tools
```

*Takeaway:* three themes, one sidebar group each. Start with the [architecture](Engine-architecture) for the code, the [workflow](Work-workflow) for a change.

## Engine

- **What depends on what, who owns objects, how a frame runs:** [Architecture](Engine-architecture).
- **A module, when you change it** (its concepts, invariants and tests): [Simulation](Engine-simulation), the headless world; [Experiment](Engine-experiment), a candidate against a baseline over seeded runs; [Control](Engine-control), driving a run by text; [Runtime and launcher](Engine-runtime-module), window, sessions, overlays and launcher.
- **A guide, when you follow one mechanism across modules** (units, limits, edge cases and why): [Math and physics](Engine-math-physics); [Navigation and steering](Engine-navigation), pathfinding, steering, avoidance and traffic; [Runtime and rendering](Engine-runtime), window, input, drawing and timing; [Launcher, sessions and overlays](Engine-launcher-overlays), [UI kit and view helpers](Engine-ui); [Shared UI in GIFs](Engine-media).
- **What one function promises:** the `///` summary in its header in [include/kinetra](https://github.com/SMB-M87/Kinetra/tree/main/include/kinetra).
- **Which file or module holds a name:** the agent map, `docs/agent-map.md`, written at a session's start by [agent_map.py](Tools#agent_mappy).

## Way of working

- **A change from idea to commit:** [Workflow](Work-workflow); C++ and CMake in the [conventions](Work-conventions); presets, clangd and graphics checks in [development](Work-development); READMEs, diagrams and `///` comments in the [documentation guide](Work-documentation).
- **Issues, versions, the board and checks:** [Where what lives](Work-github).
- **A sprint's course, previews, versions, their videos and the release review:** [Previews and releases](Work-releases).
- **How agents' work is traced, what a session costs, and the usage limits:** [Tokens, effort and limits](Work-usage).
- **What must be green before a merge, and the workflows that run around a change:** [the gate](Work-gate) and [the automation](Work-automation).
- **Agents:** [How agents work here](Work-agents), the rules in the [agent guide](Work-agent-guide), the [skills](Skills) with each skill's README, the [review checklist](Skill-pr-review-checklist) (its history in the [review lessons](https://github.com/SMB-M87/Kinetra/wiki/Review-lessons)), and [troubleshooting a run from its log](Work-workbench).
- **A vulnerability:** the [security policy](SECURITY).

## Tools and tests

- **What to test and which checks a change needs:** [Testing](Tools-testing), with what CI checks under [continuous integration](Tools-testing#continuous-integration).
- **The test suites and the external consumer:** [Core tests](Tools-tests).
- **The development scripts:** [Tools](Tools).

## Planned work

What is changing now is in the open pull requests and the issues labelled `now`; earlier changes are [design documents](https://github.com/SMB-M87/Kinetra/wiki/Design-documents). What comes next is in the [issues](https://github.com/SMB-M87/Kinetra/issues), labelled `next`, `later` and `idea`, planned by version on the [Kinetra roadmap](https://github.com/users/SMB-M87/projects/8).

## Applications

Application behavior, concrete launcher registration and application tests are documented in [Kinetra-Lab](https://github.com/SMB-M87/Kinetra-Lab).

## Decisions

A rule that holds is in the current documentation: the [architecture](Engine-architecture), the [conventions](Work-conventions) and the engine contracts. Why it was chosen is in the *Decisions* of the pull request that chose it, which becomes a design document in the [wiki](https://github.com/SMB-M87/Kinetra/wiki/Design-documents) after the merge. The architecture decision records (ADRs) written until 2026-12 are design documents there too ([index](https://github.com/SMB-M87/Kinetra/wiki/2026-12-01-decision-index)).
