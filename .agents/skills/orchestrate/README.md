# orchestrate

Use `orchestrate` to run a sprint or a version with one orchestrator session and a worker session per issue or step. You get merged pull requests one by one, a sprint issue that logs the course and the cost, and lessons that make the next worker faster.

## Table of contents

- [Use cases](#use-cases)
- [When not to use it](#when-not-to-use-it)
- [How it works](#how-it-works)
- [Related skills](#related-skills)

[Skills overview](../README.md) · [Instructions for agents](SKILL.md) · [Project overview](../../../README.md) · [Documentation index](../../../docs/README.md)

## Use cases

| Situation | Example request | Result |
| --- | --- | --- |
| A version has a milestone of ten issues | “/orchestrate v0.4.0” | A sprint issue as the log, workers started one per issue in a planned order with a short brief, each code pull request checked by risk level (one check subagent at Targeted, a tester and then a reviewer session at Full), started by its worker, each merged in one step. |
| The milestone is done, the orchestrator's context is large (230k–300k), or the user asks for a hand-over | “Milestone 1 is klaar” | A handover comment in the sprint log; the orchestrator starts the next orchestrator itself, with the model and effort the user chose, and that one reads only the handover. |
| An issue's plan has several steps | “Orkestreer #701” | One manager session that writes the plan, runs each step in a subagent, merges each and reports `merged #<n>` per step; no context grows across steps and no step pays a session's start-up. |
| Two steps touch the same files | “Orkestreer #651 stap 3 en 4” | Both pull requests ride one merge train on `integration/<concept>` with one CI run, then one merge to `main`. |
| The weekly limit is close | “Hoeveel kunnen we nog doen?” | A form that asks the percentage used, and a plan that only finishes running work to a mergeable state. |
| A milestone is done | “Milestone 1 is klaar” | A proposal for a preview (v0.2.1 while v0.3.0 is made) in a form, with the limit percentages; the tag only after the user says go, and the sprint goes on meanwhile; after the tag, the agent's review and the user's roast in its discussion become issues. |
| Lab needs a small Kinetra change | “Die engine-fix moet ook mee” | An issue in Kinetra and its own worker there; Lab's pull request follows after the Kinetra merge. |

## When not to use it

A single change, even a large one, runs with [feature](../feature/README.md) in one session. A question about the plan is [grilling](../grilling/README.md); shaping the backlog is [roadmap](../roadmap/README.md).

## How it works

```mermaid
sequenceDiagram
    participant U as Session starter
    participant O as Orchestrator
    participant W as Worker
    participant R as Check or reviewer
    participant G as GitHub
    U->>O: sprint goal and boundaries
    O->>G: claim the issue: now label, project-sync
    O->>W: short brief: issue, branch, what differs
    W->>G: reads the brief template and pitfalls
    W->>O: plan ready, then ends its turn
    O->>W: go, with points
    W->>G: pull request
    W->>R: by risk level: a check subagent (Targeted),<br/>or a tester and a reviewer session (Full)
    R->>G: tests and findings
    R->>W: approve, or changes in one line
    W->>G: fixes in new commits, CI green
    W->>O: CI green on the sha
    O->>G: merge_pr.py: effort line, merge
    O->>G: sprint log, pitfalls
    O->>U: what to try now, in 2 to 3 lines
```

*Takeaway:* the orchestrator never writes or reads the code; it starts, steers and merges, the check or the reviewer reads the code, and a docs-only pull request skips them and is merged by its worker.

- The orchestrator decides inside the boundaries; look and feel, course changes, irreversible steps outside the repositories and changed defaults go to the user in a form. A push notification goes out when the session waits on the user or a long task finishes while they may be away, never for routine progress.
- A new screen, panel, menu or way of operating is seen before built: the orchestrator puts two or three sketches to the user in a form, and the issue carries *Seen by the user* before a worker starts. At an unsure choice of look or UX on the way, the worker makes 2–3 mockups and reports "mockups ready".
- Usage limits come first: work is delivered, never cut off halfway, and the user's percentage decides how much may still start. The sprint log records every worker's dollars and duration, and the retro turns them into "a release costs X dollars and Y% of a week".
- Only `vX.Y.0` is official. Previews are public releases on the previous version's number, published only when the user says go on a proposal, which the user plays and roasts; the version is the last preview plus its feedback, with the videos picked from a shot list that every pull request feeds ([step 8](SKILL.md#8-previews-and-the-release)).
- Every post ends with a compact [effort line](../../../docs/github.md#the-effort-line) (tokens written, tokens read and dollars of the session that wrote it) and its hidden block; the posting tool adds the only footer.
- The orchestrator keeps its context lean, because every tool call reads it again: short briefs by reference, verdicts instead of diffs, a merge in one call ([merge_pr.py](../../../tools/README.md#merge_prpy)), and one orchestrator per milestone with a handover in the sprint log.
- Every lesson goes somewhere: [pitfalls.md](pitfalls.md) for workers, a skill (often the [worker skill](../worker/README.md)) for recurring work, and a form to the user for the orchestrator's own boundaries.
- It never merges against the [merge rule](../../README.md#git) and never force-pushes.

## Related skills

Each worker runs [feature](../feature/README.md), with [verify](../verify/README.md), and [pr-feedback](../pr-feedback/README.md) for feedback on GitHub. Each worker has its code pull request checked by risk level: at Targeted one subagent runs [tester](../tester/README.md) and then reviews; at Full a tester session runs [tester](../tester/README.md), and then a reviewer session runs [pr-review](../pr-review/README.md). The orchestrator asks the user like [grilling](../grilling/README.md) does, and keeps issues with [roadmap](../roadmap/README.md).
