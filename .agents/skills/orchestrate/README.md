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
| A version has a milestone of ten issues | “/orchestrate v0.4.0” | A sprint issue as the log, workers started one per issue in a planned order, each pull request reviewed and merged. |
| Two steps touch the same files | “Orkestreer #651 stap 3 en 4” | Both pull requests ride one merge train on `integration/<concept>` with one CI run, then one merge to `main`. |
| The weekly limit is close | “Hoeveel kunnen we nog doen?” | A form that asks the percentage used, and a plan that only finishes running work to a mergeable state. |
| A milestone is done | “Milestone 1 is klaar” | A form for the preview tag (v0.2.1 while v0.3.0 is made) and the limit percentages; after the tag, the agent's review and the user's roast in its discussion become issues. |
| Lab needs a small Kinetra change | “Die engine-fix moet ook mee” | An issue in Kinetra and its own worker there; Lab's pull request follows after the Kinetra merge. |

## When not to use it

A single change, even a large one, runs with [feature](../feature/README.md) in one session. A question about the plan is [grilling](../grilling/README.md); shaping the backlog is [roadmap](../roadmap/README.md).

## How it works

```mermaid
sequenceDiagram
    participant U as Session starter
    participant O as Orchestrator
    participant W as Worker
    participant G as GitHub
    U->>O: sprint goal and boundaries
    O->>G: claim the issue: now label, project-sync
    O->>W: brief and pitfalls
    W->>O: plan ready, then ends its turn
    O->>W: go, with points
    W->>G: pull request
    W->>O: PR opened
    O->>W: review findings
    W->>G: fixes in new commits, CI green
    O->>W: merge
    W->>O: merged, For the next worker notes
    O->>G: sprint log, pitfalls
    O->>U: what to try now, in 2 to 3 lines
```

*Takeaway:* the orchestrator never writes the code; it starts, steers and merges, and the worker reports at fixed moments.

- The orchestrator decides inside the boundaries; look and feel, course changes, irreversible steps outside the repositories and changed defaults go to the user in a form. A push notification goes out when the session waits on the user or a long task finishes while they may be away, never for routine progress.
- At a hard design choice of look or UX, the worker makes 2–3 mockups (Kinetra screenshots, or an artifact page) and reports "mockups ready"; the orchestrator puts them to the user in a form.
- Usage limits come first: work is delivered, never cut off halfway, and the user's percentage decides how much may still start. The sprint log records every worker's dollars and duration, and the retro turns them into "a release costs X dollars and Y% of a week".
- Only `vX.Y.0` is official. Each milestone is first a public preview on the previous version's number, which the user plays and roasts; the version is the last preview plus its feedback, with the videos picked from a shot list that every pull request feeds ([step 8](SKILL.md#8-previews-and-the-release)).
- Every post ends with a compact [effort line](../../../docs/github.md#the-effort-line) (tokens written, tokens read and dollars of the session that wrote it) and its hidden block; the posting tool adds the only footer.
- Every lesson goes somewhere: [pitfalls.md](pitfalls.md) for workers, a skill or the [brief template](brief-template.md) for recurring work, and a form to the user for the orchestrator's own boundaries.
- It never merges against the [merge rule](../../README.md#git) and never force-pushes.

## Related skills

Each worker runs [feature](../feature/README.md), with [verify](../verify/README.md), and [pr-feedback](../pr-feedback/README.md) for feedback on GitHub. The orchestrator reviews with the [review checklist](../pr-review/checklist.md), asks the user like [grilling](../grilling/README.md) does, and keeps issues with [roadmap](../roadmap/README.md).
