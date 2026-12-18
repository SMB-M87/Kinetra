# worker

Use `worker` for a session that an orchestrator or a manager starts for one issue or one plan step. The session takes it to a merged pull request, reports in one line at each milestone, and keeps its context small so each tool call costs little. As a manager it runs a task of several steps, with one fresh session per step.

## Table of contents

- [Use cases](#use-cases)
- [When not to use it](#when-not-to-use-it)
- [How it works](#how-it-works)
- [Related skills](#related-skills)

[Skills overview](../README.md) · [Instructions for agents](SKILL.md) · [Project overview](../../../README.md) · [Documentation index](../../../docs/README.md)

## Use cases

| Situation | Example request | Result |
| --- | --- | --- |
| The orchestrator starts a small docs task | "/worker SMB-M87/Kinetra#297, branch docs/297-worker-skill, small, verify docs, report to session_…" | A pull request that closes the issue, merged by the worker once CI is green, and one line `merged #<n>` |
| The orchestrator starts a code change with a design choice | "/worker SMB-M87/Kinetra-Lab#700, branch feat/700-x, plan first, verify lab, report to session_…" | "plan ready", then after "go" a pull request checked by risk level (one check subagent at Targeted, a tester and then a reviewer session at Full), started by the worker, and `CI green on <sha>, approved` |
| A task has several steps, one pull request each | "/worker SMB-M87/Kinetra#294, branch docs/294-plan, manager, verify code, report to session_…" | A plan pull request, a step subagent per step in a worktree, each step merged and reported as `merged #<n>` |

## When not to use it

- For a change you ask for yourself in a session: that is [feature](../feature/README.md), which a worker also runs.
- To run a sprint: that is [orchestrate](../orchestrate/README.md), which writes the briefs.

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
```

*Takeaway:* the brief names the task, the skill holds the rules, and everything else goes into the pull request and one-line reports.

- It holds the worker's rule set: report moments, claim and close rules, merging a docs-only pull request itself, checking a code pull request by risk level (a check subagent at Targeted, the tester and then the reviewer at Full), the effort line and the pull request description.
- It keeps the context small: start from the agent map, read a section by its heading, cap outputs, read no file twice, commit early, end a turn without a recap. A session's cost is its turns times its context.
- As a manager it writes the plan, runs one step subagent at a time with a step prompt (at most two steps as sessions, with a step brief), merges each step and reports per step.
- It holds the verification blocks the brief names: Kinetra docs, Kinetra code, Kinetra-Lab.

## Related skills

[orchestrate](../orchestrate/README.md) writes the brief ([its forms](../orchestrate/brief-template.md)); [feature](../feature/README.md) runs the change; [tester](../tester/README.md) tests a code pull request before its review; [pr-review](../pr-review/README.md) reviews it in reviewer mode; [verify](../verify/README.md) chooses checks beyond the block.
