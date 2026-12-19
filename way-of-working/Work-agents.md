# How agents work here

The story behind the theme's pages: one real day of a sprint, which decisions are the user's and which the agent's, and how a lesson reaches the next session. The [way of working](Work) maps the pages that hold each part.

## Table of contents

- [One real day](#one-real-day)
- [Deciding and asking](#deciding-and-asking)
- [Learning](#learning)

[Documentation index](Home) · [Way of working](Work) · [Agent guide](Work-agent-guide) · [Skills overview](Skills)

## One real day

```mermaid
sequenceDiagram
    participant U as User
    participant O as Orchestrator
    participant W as Worker
    participant C as Check subagent
    participant G as GitHub
    O->>G: issue labelled now, project-sync dispatched
    O->>W: create the session with the short brief
    W->>O: plan ready, then ends its turn
    O->>W: go, with points
    W->>G: branch pushed, pull request opened
    W->>O: PR opened, what to look at
    W->>C: check prompt, at risk level Targeted
    C->>G: tests pushed, Agent review comment
    C-->>W: checked, approve or changes
    W->>G: fixes in new commits, replies under the review
    G-->>W: CI green on the head
    W->>O: CI green on the sha, approved
    O->>G: merge_pr.py merges and fills the effort line
    G-->>G: wiki-history publishes, lab-pointer opens Lab's pull request
    W->>G: the writer's line, once the wiki is up to date
    O->>W: archived
    O->>U: what to try now, in two or three lines
```

*Takeaway:* every step leaves an artifact on GitHub, so the user can follow a day without reading a single chat.

This day is a code pull request at risk level *Targeted*; who tests at the other levels, and who merges a docs-only pull request, is on [Roles](Work-roles#who-tests-a-pull-request).

## Deciding and asking

```mermaid
flowchart TD
    D{A decision} -->|"look and feel, a course change,<br/>an irreversible step outside the repositories,<br/>a changed default, or truly theirs"| A["Ask the user in a form"]
    D -->|"everything else"| S[The agent decides]
    A --> R{Where it is recorded}
    S --> R
    R --> R1["The issue: Decided with the user on date"]
    R --> R2["The pull request's Decisions"]
    R --> R3["A decisions file,<br/>when the brief names one"]
```

*Takeaway:* five kinds of decision are the user's and the rest are the agent's, but every decision is written where the next reader looks.

- The list of the user's decisions is the orchestrator's [decide or ask](Skill-orchestrate-steps#2-decide-or-ask); several open decisions at once are settled with [grilling](Skill-grilling).
- Questions go through the interactive form tool, never as prose ([session answers](Work-documentation#session-answers)).
- A chat is never the only place a decision lives ([one change](Work-workflow#from-issue-to-merge)).

## Learning

```mermaid
flowchart TD
    L["A delivery, a report, a review or the retro"] --> K{What was learned}
    K -->|"a lesson a tool can check"| T["The tool: check_docs.py,<br/>check_record.py, a test, a CI job"]
    K -->|"a lesson for any worker"| P["pitfalls.md"]
    K -->|"a mistake a review found"| C["The review checklist"]
    K -->|"recurring work"| S["A new or better skill,<br/>through a pull request"]
    K -->|"the orchestrator's own boundaries"| U["A form to the user first"]
    P --> N["What the next session<br/>reads or runs"]
    C --> N
    S --> N
    T --> N
```

*Takeaway:* a lesson only counts once it is written where the next session meets it, and a tool that checks it is better than a line of prose.

- **Lessons become checks:** what a tool can check goes into the tool, and its pitfall or checklist line leaves the prose; the pitfalls and the checklist only shrink at a retro.
- The orchestrator's [learn and adapt](Skill-orchestrate-steps#10-learn-and-adapt) and [retro](Skill-orchestrate-steps#11-retro); the [worker pitfalls](Skill-orchestrate-pitfalls); the [review checklist](Skill-pr-review-checklist).
- Each worker's *For the next worker* notes, in its pull request's review notes, feed the pitfalls ([close a worker](Skill-orchestrate-steps#6-close-a-worker)).
- **Own code first:** what can reasonably be built is built here, because the project is the place to learn it ([engineering rules](Work-agent-guide#engineering-rules)).
