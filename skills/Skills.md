# Agent skills

Procedures that agents (Claude Code, Codex) load on demand. This page is the overview of all repository skills. Codex reads `.agents/skills/` and Claude Code reads `.claude/skills/`, which is a symlink to this directory. Kinetra-Lab links to the same directory, so both repositories use one set of skills.

Choose a skill below to see example requests and expected results. Each guide links to the agent's procedure in its sibling `SKILL.md`, which follows the [Agent Skills format](https://agentskills.io). [Skill README template](Work-documentation#skill-readme-template) · How the skills fit together in a sprint: [how agents work here](Work-agents)

## Table of contents

- [Skills](#skills)
- [How they fit the cycle](#how-they-fit-the-cycle)
- [Maintenance](#maintenance)

[Agent rules](Work-agent-guide) · [Project overview](Project-overview) · [Documentation index](Home)

## Skills

| Skill | Use | Invoked |
| --- | --- | --- |
| [feature](Skill-feature) | Run a change through the full development cycle, up to an open pull request or a stack of them | At the start of every change, or `/feature` |
| [grilling](Skill-grilling) | Settle open decisions with the user in rounds of forms | On request, or from `feature` |
| [verify](Skill-verify) | Choose checks by impact from the impact tables (in Lab with `verify_impact.py`) and confirm the pull request's gate for full verification | After changes, before committing |
| [doc-module](Skill-doc-module) | Write a module's first or deep README with its contracts | On request, or as the follow-up a `writer` names |
| [refactor](Skill-refactor) | Behavior-preserving restructuring in tested steps | On request, or scheduled by a pull request's plan |
| [pr-feedback](Skill-pr-feedback) | Process feedback already posted on GitHub | In the author’s session once there is feedback to handle |
| [pr-review](Skill-pr-review) | Check an open pull request or stack independently, or in reviewer mode for a worker; holds the [review checklist](Skill-pr-review-checklist) that `feature` reads too | On the user’s request, or in reviewer mode from a worker |
| [release-review](Skill-release-review) | Try a released version as a newcomer would, file its bugs as issues and post a review in the release's discussion | On the user's request after a release, or on a preview tag, or on the draft release's tour before the tag |
| [roadmap](Skill-roadmap) | Keep the backlog in GitHub issues, planned by version: ideas from a brainstorm, issues to pick up, issues closed on merge | On request (`/roadmap`, a brainstorm), or from `feature` and `grilling` |
| [orchestrate](Skill-orchestrate) | Drive a sprint as an orchestrator: one worker session per issue or step, every diff reviewed and merged, the course and the usage limits tracked, lessons kept in its [pitfalls](Skill-orchestrate-pitfalls) | On request (`/orchestrate`, a sprint or a version to run with workers) |
| [tester](Skill-tester) | Test a worker's open code pull request as a session or subagent that did not write the code: critical, durable tests on its branch, each shown to fail on a mutation, and the findings reported to the worker; at the Targeted risk level one subagent also reviews | From a worker, after its code pull request opens: a tester session before the reviewer at Full, a check subagent at Targeted |
| [worker](Skill-worker) | Work as a sprint's worker: one issue or plan step to a merged pull request, with the habits that keep a session's context small; also a manager of several steps | From an orchestrator's or a manager's one-line brief (`/worker <repo>#<n>, …`) |
| [writer](Skill-writer) | Bring the explaining pages up to date after a merged pull request, in one pull request per repository against its docs branch (Kinetra's `wiki`, Lab's `main`) that it merges, or say in one line that nothing needs explaining | From a worker or a manager when a pull request merges, or from the author outside a sprint |

The user's global skill set (book references such as refactoring, clean architecture and a philosophy of software design, plus `teach`, `grill-me` and `code-review`) is installed per machine and is not copied here.

## How they fit the cycle

```mermaid
flowchart LR
    F[feature] --> G[grilling]
    F --> R[refactor]
    F --> V[verify]
    F -->|after the merge| WR[writer]
    WR -->|follow-up| D[doc-module]
    R --> V
    F -->|GitHub feedback| P[pr-feedback]
    P --> V
    U[User requests an independent review] --> PR[pr-review]
    PR -->|findings| P
    P -->|answers| PR
    F --> RM[roadmap]
    G --> RM
    RM -->|item picked up| F
    RR[release-review] -->|bugs as issues, ideas| RM
    O[orchestrate] -->|one brief per issue| WK[worker]
    WK --> F
    WK -->|"Targeted: check subagent;<br/>Full: first"| T[tester]
    T -->|tests, findings| WK
    WK -->|"Full: then reviewer mode"| PR
    O -->|issues, sprint log| RM
```

`feature` drives the [workflow](Work-workflow), including test design, verification and the author’s final review. `roadmap` keeps the issues that supply agreed work and follow-ups. Use `pr-review` on request (in a sprint, in reviewer mode from a worker) and `pr-feedback` for feedback on GitHub. After a release, `release-review` tries it as a newcomer would, and `roadmap` reads its review when the next version is shaped. `orchestrate` runs a sprint above all of this: it starts a worker per issue, each running `worker` and `feature`; a worker starts `tester` and then `pr-review` in reviewer mode for its code pull request, and the orchestrator merges. After each merge the worker starts `writer`, which brings the pages up to date on Kinetra's `wiki` branch and Lab's `main` and hands a module that needs a first or deep page to `doc-module`.

## Maintenance

- Skills follow the rules in the [agent guide](Work-agent-guide) and link to the docs pages instead of copying them, so a rule changes in one place.
- Skill names must not collide with the global skills or with Claude Code built-ins (`code-review`, `simplify`, `init`, …).
- Skills stay agent-neutral, so Claude Code, Codex and other agents can follow them: they name no model, and a step that uses one agent's command or tool names it as an example next to a description of the action, or gives the equivalent for the others.
- A skill that reaches outside the repository (push, PR, network) needs an explicit rule in the agent guide first.
- A change that adds or changes a skill updates its `README.md` and the table on this page in the same commit.
