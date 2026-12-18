# Documentation

Where each question about Kinetra is answered. Module guides explain the code they sit next to; the pages in this directory cover what spans modules: architecture, engine contracts, decisions and the way of working. All of them, with the design pages of merged pull requests, can be read in the [wiki](https://github.com/SMB-M87/Kinetra/wiki), where this page is the home page; they are written here ([how](Work-documentation#the-wiki)).

## Table of contents

- [Modules](#modules)
- [Engine contracts](#engine-contracts)
- [Design and workflows](#design-and-workflows)
- [Applications](#applications)
- [Decisions](#decisions)

[Project overview](Project-overview)

Directory guide: [media](Engine-media).

## Modules

| Question | Authoritative page |
| --- | --- |
| What does the headless simulation contain, and how does it work? | [Simulation](Engine-simulation) |
| How are a candidate and a baseline compared over seeded runs? | [Experiment](Engine-experiment) |
| How does a program drive a run by text: pause, step, set a row, inspect, send input? | [Control](Engine-control) |
| How do the window, sessions, overlays and launcher work? | [Runtime and launcher](Engine-runtime-module) |
| Which test suites exist, and how does the external consumer work? | [Core tests](Tools-tests) |
| Which file or module holds a name or a capability, in one line each? | The agent map, `docs/agent-map.md`, written at a session's start by [agent_map.py](Tools#agent_mappy) |
| What exactly does one function promise? | The `///` summary in its header in [include/kinetra](https://github.com/SMB-M87/Kinetra/tree/main/include/kinetra) |
| What depends on what? Who owns objects? | [Architecture](Engine-architecture) |

## Engine contracts

The detailed behavior of each subsystem: units, limits, edge cases and the reasons behind them.

| Question | Authoritative page |
| --- | --- |
| What are the geometry and physics contracts? | [Math and physics](Engine-math-physics) |
| How do pathfinding, steering, avoidance and traffic admission cooperate? | [Navigation](Engine-navigation) |
| How do window, input, rendering and timing work? | [Runtime](Engine-runtime) |
| How do sessions, the launcher and the overlays work? | [Launcher, sessions and overlays](Engine-launcher-overlays) |
| What do the launcher and the overlays look like, and when are their GIFs refreshed? | [Shared UI in GIFs](Engine-media) |

## Design and workflows

| Question | Authoritative page |
| --- | --- |
| How does a change move from idea to commit? | [Workflow](Work-workflow) |
| How do issues, versions, discussions, the board, checks and releases fit together, and how is the work of agents traced? | [GitHub in the process](Work-github) |
| How do I report a vulnerability? | [Security policy](SECURITY) |
| How is C++ and CMake written here? | [Conventions](Work-conventions) |
| What do I test, and which checks does a change need? | [Testing](Tools-testing) |
| How do I build with presets, set up clangd/clang-tidy, or run graphics or consumer checks? | [Development](Work-development) |
| How do I find out what a run did, from its log? | [Troubleshooting as an agent](Work-workbench) |
| What does CI check on a pull request? | [Testing: continuous integration](Tools-testing#continuous-integration) |
| How are READMEs, diagrams and `///` comments written? | [Documentation guide](Work-documentation) |
| What is being changed now, and why? | The open pull requests, and issues labelled `now`; earlier changes under [Design documents](https://github.com/SMB-M87/Kinetra/wiki/Design-documents) in the wiki |
| What is planned next, and which ideas are waiting? | The [issues](https://github.com/SMB-M87/Kinetra/issues), by label `next`, `later` and `idea`, planned by version on the board [Kinetra roadmap](https://github.com/users/SMB-M87/projects/8) |
| How do agents and the user work together, from an idea to a release? | [How agents work here](Work-agents) |
| What rules must agents follow? | [Agent guide](Work-agent-guide) and [agent skills](Skills) |
| Which mistakes did reviews find before? | The [review checklist](Skill-pr-review-checklist); its history in the [review lessons](https://github.com/SMB-M87/Kinetra/wiki/Review-lessons) |
| Which skill fits my situation, and what will it do? | [Skills overview](Skills) and each skill's README ([template](Work-documentation#skill-readme-template)) |
| Which development scripts exist? | [Tools](Tools) |

## Applications

Application behavior, concrete launcher registration and application tests are documented in [Kinetra-Lab](https://github.com/SMB-M87/Kinetra-Lab).

## Decisions

A rule that holds is in the current documentation: the [architecture](Engine-architecture), the [conventions](Work-conventions) and the engine contracts. Why it was chosen is in the *Decisions* of the pull request that chose it, which becomes a design document in the [wiki](https://github.com/SMB-M87/Kinetra/wiki/Design-documents) after the merge. The architecture decision records (ADRs) written until 2026-12 are design documents there too ([index](https://github.com/SMB-M87/Kinetra/wiki/2026-12-01-decision-index)).
