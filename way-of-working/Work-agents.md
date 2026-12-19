# How agents work here

The story of how agent sessions and the user build Kinetra and Kinetra-Lab together, from an idea to a release. This page explains who does what and why, and links each rule to the one page that holds it; it copies no rule.

## Table of contents

- [Roles and one change](#roles-and-one-change)
- [Sprints and releases](#sprints-and-releases)
- [One real day](#one-real-day)
- [Deciding and asking](#deciding-and-asking)
- [Limits, effort and usage](#limits-effort-and-usage)
- [Learning](#learning)

[Documentation index](Home) · [Agent guide](Work-agent-guide) · [Skills overview](Skills)

## Roles and one change

Who does what, who tests a pull request and the life of a worker are on [Roles](Work-roles).
How one issue becomes one merged pull request, and how a change crosses into Kinetra-Lab, is on [One change](Work-workflow).

## Sprints and releases

How a sprint runs its course, and how its work becomes previews, a version, a video and a review: [Previews and releases](Work-releases).

## One real day

```mermaid
sequenceDiagram
    participant U as User
    participant O as Orchestrator
    participant W as Worker
    participant G as GitHub
    O->>G: issue labelled now, project-sync started
    O->>W: create the session with the brief and the pitfalls
    W->>W: reads the pages the brief names
    W->>O: plan ready, then ends its turn
    O->>W: go, with points
    W->>G: branch pushed, draft pull request with the plan
    W->>O: PR opened, what to look at
    O->>G: review comments on the diff
    W->>G: fixes in new commits
    G-->>W: CI checks green on the head
    W->>O: CI green on the sha, please merge
    O->>G: merge commit on main
    G-->>G: wiki-history publishes, lab-pointer opens Lab's pull request
    O->>G: sprint log comment, and the worker's effort line on its pull request
    O->>W: archived
    O->>U: what to try now, in two or three lines
```

*Takeaway:* every step leaves an artifact on GitHub, so the user can follow a day without reading a single chat.

## Deciding and asking

```mermaid
flowchart TD
    D{A decision} -->|"look and feel, a course change,<br/>an irreversible step outside the repositories,<br/>a changed default, or truly theirs"| A["Ask the user in a form"]
    D -->|"everything else"| S[The agent decides]
    A --> R{Where it is recorded}
    S --> R
    R --> R1["The issue: Decided with the user on date"]
    R --> R2["The pull request's Decisions"]
    R --> R3["A rule that keeps holding: architecture,<br/>conventions or a contract page"]
```

*Takeaway:* five kinds of decision are the user's and the rest are the agent's, but every decision is written where the next reader looks.

- The list of the user's decisions is the orchestrator's [decide or ask](Skill-orchestrate-steps#2-decide-or-ask); several open decisions at once are settled with [grilling](Skill-grilling).
- Questions go through the interactive form tool, never as prose ([session answers](Work-documentation#session-answers)).
- A chat is never the only place a decision lives ([one change](Work-workflow#from-issue-to-merge)).

## Limits, effort and usage

What a session costs, how each post records it and how the user's weekly limit decides how much work may start: [Tokens, effort and limits](Work-usage).

## Learning

```mermaid
flowchart TD
    L["A delivery, a report, a review or the retro"] --> K{What was learned}
    K -->|"a lesson for any worker"| P["pitfalls.md"]
    K -->|"a mistake a review found"| C["The review checklist"]
    K -->|"recurring work"| S["A new or better skill,<br/>through a pull request"]
    K -->|"the orchestrator's own boundaries"| U["A form to the user first"]
    P --> N[The next worker's brief]
    C --> N
    S --> N
```

*Takeaway:* a lesson only counts once it is written where the next session reads it.

- The orchestrator's [learn and adapt](Skill-orchestrate-steps#10-learn-and-adapt) and [retro](Skill-orchestrate-steps#11-retro); the [worker pitfalls](Skill-orchestrate-pitfalls); the [review checklist](Skill-pr-review-checklist).
- Each worker's *For the next worker* notes, in its pull request's review notes, feed the pitfalls ([close a worker](Skill-orchestrate-steps#6-close-a-worker)).
- **Own code first:** what can reasonably be built is built here, because the project is the place to learn it ([engineering rules](Work-agent-guide#engineering-rules)).
