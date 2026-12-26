# The worker skill

In a sprint every issue gets a session of its own: a worker. It takes that one issue to a merged pull request and reports in one line at each milestone. It keeps its memory small, because every step costs as much as there is to remember. For a task of several steps the worker is a manager, which gives each step to a fresh helper.

## Table of contents

- [Use cases](#use-cases)
- [When not to use it](#when-not-to-use-it)
- [How it works](#how-it-works)
- [Related skills](#related-skills)

[Skills overview](Skills) · [Instructions for agents](Skill-worker-steps) · [Project overview](Project-overview) · [Documentation index](Home)

## Use cases

| Situation | Example request | Result |
| --- | --- | --- |
| The orchestrator starts a small docs task | "/worker SMB-M87/Kinetra#\<n>, branch docs/\<n>-worker-skill, small, verify docs, report to session_…" | A pull request that closes the issue, merged by the worker once CI is green, and one line `merged #<n>` |
| The orchestrator starts a code change with a design choice | "/worker SMB-M87/Kinetra-Lab#\<n>, branch feat/\<n>-x, plan first, verify lab, report to session_…" | "plan ready", then after "go" a pull request checked by risk level (one check subagent at Targeted, a tester subagent and then a reviewer session at Full), started by the worker, and `CI green on <sha>, approved` |
| A task has several steps, one pull request each | "/worker SMB-M87/Kinetra#\<n>, branch docs/\<n>-plan, manager, verify code, report to session_…" | A plan pull request, a step subagent per step in a worktree that carries its pull request to the merge, and one report per closed issue |

## When not to use it

- For a change you ask for yourself in a session: that is [feature](Skill-feature), which a worker also runs.
- To run a sprint: that is [orchestrate](Skill-orchestrate), which writes the briefs.

## How it works

```mermaid
flowchart LR
    B["One-line brief:<br/>issue, branch, mode, block"] --> W[worker]
    W -->|reads| P[pitfalls]
    W -->|runs| F[feature]
    F --> PR[Pull request]
    W -->|"Targeted: check subagent;<br/>Full: starts first"| T[tester]
    T -->|"tests pushed sha: findings"| W
    W -->|"Full: then starts"| R["pr-review,<br/>reviewer mode"]
    R -->|"approve, or changes: …"| W
    W -->|"one line: plan ready, PR opened,<br/>CI green, merged"| O[Orchestrator]
    W -->|"at the merge"| WR[writer]
```

*Takeaway:* the brief names the task, the skill holds the rules, and everything else goes into the pull request and one-line reports.

- It holds the worker's rule set: report moments, claim and close rules, merging a docs-only pull request itself, checking a code pull request by risk level (a check subagent at Targeted, a tester subagent and then a reviewer session at Full), the effort line and the pull request description.
- The reviewer starts without waiting for CI and builds nothing. The worker's local run, with its commands and results in *Verification*, is its build evidence, and the worker answers its `run: <command>` with the result. On a [train step](Work-workflow-lab#merge-trains) it is the only evidence, because CI builds nothing there.
- It keeps the context small: start from the agent map, read a section by its heading, cap outputs, read no file twice, commit early, end a turn without a recap. A session's cost is its turns times its context.
- As a manager it writes the plan, runs one step subagent at a time with a step prompt (at most two steps as sessions, with a step brief); each subagent opens, checks and merges its step by risk level, a Full step comes back to the manager, and the manager reports one line per closed issue.
- At the merge (for a change across both repositories, the last one) it starts the [writer](Skill-writer) in the background with a 20-minute timer, posts `Writer: <line>, <k> tokens` on its pull request and reports `merged #<n>, writer done`, or `writer late on #<n>`; a manager starts one writer per merged step.
- It holds the verification blocks the brief names: Kinetra docs, Kinetra code, Kinetra-Lab.

## Related skills

[orchestrate](Skill-orchestrate) writes the brief ([its forms](Skill-orchestrate-brief-template)); [feature](Skill-feature) runs the change; [tester](Skill-tester) tests a code pull request before its review; [pr-review](Skill-pr-review) reviews it in reviewer mode; [writer](Skill-writer) updates the pages after the merge; [verify](Skill-verify) chooses checks beyond the block.
