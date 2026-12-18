# Documentation

Where each question about Kinetra is answered. Module guides explain the code they sit next to; the pages in this directory cover what spans modules: architecture, engine contracts, decisions and the way of working. All of them, with the design pages of merged pull requests, can be read in the [wiki](https://github.com/SMB-M87/Kinetra/wiki), where this page is the home page; they are written here ([how](documentation.md#the-wiki)).

## Table of contents

- [Modules](#modules)
- [Engine contracts](#engine-contracts)
- [Design and workflows](#design-and-workflows)
- [Applications](#applications)
- [Decisions](#decisions)

[Project overview](../README.md)

Directory guide: [media](media/README.md).

## Modules

| Question | Authoritative page |
| --- | --- |
| What does the headless simulation contain, and how does it work? | [Simulation](../src/simulation/README.md) |
| How are a candidate and a baseline compared over seeded runs? | [Experiment](../src/experiment/README.md) |
| How does a program drive a run by text: pause, step, set a row, inspect, send input? | [Control](../src/control/README.md) |
| How do the window, sessions, overlays and launcher work? | [Runtime and launcher](../src/runtime/README.md) |
| Which test suites exist, and how does the external consumer work? | [Core tests](../tests/README.md) |
| Which file or module holds a name or a capability, in one line each? | The agent map, `docs/agent-map.md`, written at a session's start by [agent_map.py](../tools/README.md#agent_mappy) |
| What exactly does one function promise? | The `///` summary in its header in [include/kinetra](../include/kinetra/) |
| What depends on what? Who owns objects? | [Architecture](architecture.md) |

## Engine contracts

The detailed behavior of each subsystem: units, limits, edge cases and the reasons behind them.

| Question | Authoritative page |
| --- | --- |
| What are the geometry and physics contracts? | [Math and physics](engine/math-physics.md) |
| How do pathfinding, steering, avoidance and traffic admission cooperate? | [Navigation](engine/navigation.md) |
| How do window, input, rendering and timing work? | [Runtime](engine/runtime.md) |
| How do sessions, the launcher and the overlays work? | [Launcher, sessions and overlays](engine/launcher-overlays.md) |
| What do the launcher and the overlays look like, and when are their GIFs refreshed? | [Shared UI in GIFs](media/README.md) |

## Design and workflows

| Question | Authoritative page |
| --- | --- |
| How does a change move from idea to commit? | [Workflow](workflow.md) |
| How do issues, versions, discussions, the board, checks and releases fit together, and how is the work of agents traced? | [GitHub in the process](github.md) |
| How do I report a vulnerability? | [Security policy](../SECURITY.md) |
| How is C++ and CMake written here? | [Conventions](conventions.md) |
| What do I test, and which checks does a change need? | [Testing](testing.md) |
| How do I build with presets, set up clangd/clang-tidy, or run graphics or consumer checks? | [Development](development.md) |
| How do I find out what a run did, from its log? | [Troubleshooting as an agent](workbench.md) |
| What does CI check on a pull request? | [Testing: continuous integration](testing.md#continuous-integration) |
| How are READMEs, diagrams and `///` comments written? | [Documentation guide](documentation.md) |
| What is being changed now, and why? | The open pull requests, and issues labelled `now`; earlier changes under [Design documents](https://github.com/SMB-M87/Kinetra/wiki/Design-documents) in the wiki |
| What is planned next, and which ideas are waiting? | The [issues](https://github.com/SMB-M87/Kinetra/issues), by label `next`, `later` and `idea`, planned by version on the board [Kinetra roadmap](https://github.com/users/SMB-M87/projects/8) |
| How do agents and the user work together, from an idea to a release? | [How agents work here](agents.md) |
| What rules must agents follow? | [Agent guide](../.agents/README.md) and [agent skills](../.agents/skills/README.md) |
| Which mistakes did reviews find before? | The [review checklist](../.agents/skills/pr-review/checklist.md); its history in the [review lessons](https://github.com/SMB-M87/Kinetra/wiki/Review-lessons) |
| Which skill fits my situation, and what will it do? | [Skills overview](../.agents/skills/README.md) and each skill's README ([template](documentation.md#skill-readme-template)) |
| Which development scripts exist? | [Tools](../tools/README.md) |

## Applications

Application behavior, concrete launcher registration and application tests are documented in [Kinetra-Lab](https://github.com/SMB-M87/Kinetra-Lab).

## Decisions

A rule that holds is in the current documentation: the [architecture](architecture.md), the [conventions](conventions.md) and the engine contracts. Why it was chosen is in the *Decisions* of the pull request that chose it, which becomes a design document in the [wiki](https://github.com/SMB-M87/Kinetra/wiki/Design-documents) after the merge. The architecture decision records (ADRs) written until 2026-12 are design documents there too ([index](https://github.com/SMB-M87/Kinetra/wiki/2026-12-01-decision-index)).
