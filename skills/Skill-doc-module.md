# The doc-module skill

A module has a page that only lists its files, or none at all, and you want someone to understand it. This skill reads the whole module and writes the page: what it is for, how it works, what a caller must know and what must stay true. The code itself holds no comments, so this page is where that belongs.

## Table of contents

- [Use cases](#use-cases)
- [When not to use it](#when-not-to-use-it)
- [How it works](#how-it-works)
- [Related skills](#related-skills)

[Skills overview](Skills) · [Instructions for agents](Skill-doc-module-steps) · [Project overview](Project-overview) · [Documentation index](Home)

## Use cases

| Situation | Example request | Result |
| --- | --- | --- |
| A newcomer needs to trace one i4sim tick | “/doc-module labs/i4sim — leg de simulatiestap uit.” | A guide that traces the tick through the real types, states the invariants and points to tests. |
| Callers need the simulation API's units and preconditions | “/doc-module src/simulation — documenteer de publieke contracten.” | A simulation guide whose contracts cover units, inputs and outcomes supported by the implementation. |
| The launcher guide mostly lists directories | “/doc-module launcher — beschrijf hoe een sessie start.” | A module README explaining application registration and session startup, with links repaired when navigation-only pages are folded in. |

## When not to use it

Use the skill README template for a guide to an agent skill. Use `feature` when implementing a change to a module's behavior; the [writer](Skill-writer) then brings the module's page up to date after the merge, and names this skill as a follow-up when the page is missing or only lists files.

## How it works

1. The agent reads the module headers, implementation, tests and existing decisions. When the sources leave a design choice unexplained, the agent asks you or records an open question.
2. It documents public contracts in the module README and explains the data flow, diagrams, change recipes and test coverage in the module README. A suspected defect becomes an open point.
3. It checks names and diagrams against the implementation, runs the Docs check and commits the documentation.

## Related skills

[Writer](Skill-writer) names this skill as a follow-up when a merged change meets a missing or thin module page. [Verify](Skill-verify) checks the resulting documentation.
