# How agents work here

The story of how agent sessions and the user build Kinetra and Kinetra-Lab together, from an idea to a release. This page explains who does what and why, and links each rule to the one page that holds it; it copies no rule.

## Table of contents

- [Roles and one change](#roles-and-one-change)
- [A sprint](#a-sprint)
- [One real day](#one-real-day)
- [Deciding and asking](#deciding-and-asking)
- [Previews and releases](#previews-and-releases)
- [Limits, effort and usage](#limits-effort-and-usage)
- [Learning](#learning)
- [Where to find what](#where-to-find-what)
- [Open points](#open-points)

[Documentation index](Home) · [Agent guide](Work-agent-guide) · [Skills overview](Skills)

## Roles and one change

Who does what, who tests a pull request and the life of a worker are on [Roles](Work-roles).
How one issue becomes one merged pull request, and how a change crosses into Kinetra-Lab, is on [One change](Work-workflow).

## A sprint

A sprint makes one version with many workers at once. Its milestone holds the issues; a **sprint issue** is the log, and each **epic** (a piece that can be tried as a whole) has an epic issue ([set up the sprint](Skill-orchestrate-steps#1-set-up-the-sprint)).

```mermaid
flowchart LR
    V["Version milestone, such as v0.3.0"] --> S["Sprint issue: the log"]
    S --> E1["Epic 1"]
    S --> E2["Epic 2"]
    E1 --> I1[Issue] --> W1["Worker: one pull request"]
    E1 --> I2[Issue] --> W2["Worker: one pull request"]
    E2 --> I3[Issue] --> W3["Worker: one pull request"]
```

*Takeaway:* every worker owns exactly one issue, so every pull request can be reviewed, merged and costed on its own.

A worker moves through fixed states, and reports at five moments: plan ready, PR opened, CI red twice, blocked, merged.

```mermaid
stateDiagram-v2
    [*] --> Claimed
    Claimed --> Planning: brief sent
    Planning --> WaitingForGo: reports plan ready, ends its turn
    WaitingForGo --> Building: go, with points
    Building --> InReview: reports PR opened
    InReview --> Building: findings, fixed in new commits
    InReview --> Mergeable: CI green on the current head
    Building --> Blocked: blocked, or CI red twice
    Blocked --> Building: unblocked
    Mergeable --> Merged: merge
    Merged --> [*]: archived, cost in the sprint log
```

*Takeaway:* a message reaches a session only when its turn ends, so a worker ends its turn after every report that waits for an answer.

- The orchestrator checks in about every half hour and posts the course in the sprint issue; a large deviation is a course change for the user ([track the course](Skill-orchestrate-steps#7-track-the-course)).
- Related pull requests ride one `integration/<concept>` branch with one CI run; independent ones merge alone ([merge alone or by train](Skill-orchestrate-steps#5-merge-alone-or-by-train)).
- Every worker gets a one-line [brief](Skill-orchestrate-brief-template) that invokes the [worker skill](Skill-worker); it reads the skill and the [pitfalls](Skill-orchestrate-pitfalls) itself, and its reviewer runs [pr-review in reviewer mode](Skill-pr-review-steps#reviewer-mode).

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

## Previews and releases

Only `vX.Y.0` is an official version. While it is made, work is tried as a public **preview**, numbered on the previous version: `v0.2.1`, `v0.2.2` and on while `v0.3.0` is made. The user decides when a preview is published (set by the user on 2026-12-16): the orchestrator may propose one at any time, in a form, and tags only after the user says go, because a tag is public and cannot be undone. The sprint does not wait for the user's review; it carries on with other work.

```mermaid
flowchart TD
    M[Work goes on] --> Y{"A preview proposed, in a form"}
    Y -->|no go yet| M
    Y -->|"the user says go"| P["Preview tag v0.2.x"]
    P --> D["Its release and its discussion"]
    D --> A["release-review: an agent's review"]
    D --> R["The user's roast"]
    A --> O[The orchestrator]
    R --> O
    O -->|"issues, priorities,<br/>course changes with a yes"| M
    O -->|every epic approved| V["vX.Y.0: the last preview<br/>plus the final feedback"]
```

*Takeaway:* the user tries the work in public, when the user chooses, before it counts, and the official version is the last preview plus its feedback.

Each pull request with something to film names a shot for the video in its *Release video* section (the others leave the section out); the orchestrator collects them into a shot list, and the videos follow it in a fixed order.

```mermaid
flowchart LR
    PR["Pull request: Release video"] --> SL["Shot list in the release issue"]
    SL --> H["The user's own review"]
    H --> T["The tour, in the draft release"]
    T --> YT["The user posts it on YouTube"]
    YT --> SH["Shorts and post texts"]
```

*Takeaway:* the video is planned while the work is built, and every public post is the user's.

- The rules are the orchestrator's [previews and the release](Skill-orchestrate-steps#8-previews-and-the-release) and the [release-review](Skill-release-review) skill.
- What Lab adds (the release workflow, the Windows zip, the capture tools) is on [Lab's agents page](https://github.com/SMB-M87/Kinetra-Lab/wiki/Agents).

## Limits, effort and usage

Work is delivered and never cut off halfway, so the usage limits decide how much may start. A session sees only a status, never a percentage, so the orchestrator asks the user.

```mermaid
flowchart TD
    S{Rate limit status} -->|allowed| A[Up to three workstreams]
    S -->|"a warning, or unsure"| Q["A form to the user:<br/>% used of the weekly limit"]
    Q -->|"below 97% of the week"| B["Work goes on,<br/>new workers included"]
    Q -->|"97% of the week"| D["Finish what runs, hand over, stop"]
```

*Takeaway:* below the warning the orchestrator plans ahead; from the warning on, the user's percentage decides.

- The step rule is the orchestrator's [usage limits](Skill-orchestrate-steps#9-usage-limits-the-most-important-rule).
- Every post an agent makes ends with its [effort line](Work-github#the-effort-line): what the session cost. How work is traced to its sessions is in [tracing the work of agents](Work-github#tracing-the-work-of-agents).
- The chat shows Mermaid as source, not as a picture, so agents answer in the chat with small text diagrams and keep Mermaid for GitHub ([form per medium](Work-documentation#form-per-medium)).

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

## Where to find what

```mermaid
flowchart LR
    G[This page] --> AG["Agent guide:<br/>the rules"]
    G --> SK["Skills: the procedures"]
    AG --> WF["Workflow: one change"]
    AG --> GH["GitHub in the process"]
    AG --> TS["Testing: verification"]
    AG --> DC["Documentation guide"]
    SK --> FE[feature]
    SK --> OR[orchestrate]
    SK --> WK[worker]
    SK --> RV["pr-review, release-review"]
    G --> LAB["Lab's agents page"]
```

*Takeaway:* this page tells the story; the rules live in the agent guide and its pages, the procedures in the skills.

| Question | Page |
| --- | --- |
| Which rules hold, and what do I read for my task? | [Rule kernel](https://github.com/SMB-M87/Kinetra/blob/main/AGENTS.md#read-for-your-task) |
| Which skill fits my situation? | [Skills overview](Skills) |
| How does one change move to a merge? | [One change](Work-workflow) |
| Where does each kind of record live on GitHub? | [GitHub in the process](Work-github) |
| Which checks does a change need? | [Testing](Tools-testing#verification-levels) |
| How do I run a sprint? | [orchestrate](Skill-orchestrate-steps) |
| How do I work as a worker in a sprint? | [worker](Skill-worker-steps) |
| How do I write a page or a diagram? | [Documentation guide](Work-documentation) |
| What does Lab add? | [Lab's agents page](https://github.com/SMB-M87/Kinetra-Lab/wiki/Agents) |

## Open points

- A usage ledger next to the effort line is being added (SMB-M87/Kinetra#262); this page links its section once it exists.
