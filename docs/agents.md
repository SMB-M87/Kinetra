# How agents work here

The story of how agent sessions and the user build Kinetra and Kinetra-Lab together, from an idea to a release. This page explains who does what and why, and links each rule to the one page that holds it; it copies no rule.

## Table of contents

- [In short](#in-short)
- [Who is who](#who-is-who)
- [One change, from issue to merge](#one-change-from-issue-to-merge)
- [A sprint](#a-sprint)
- [One real day](#one-real-day)
- [Deciding and asking](#deciding-and-asking)
- [Previews and releases](#previews-and-releases)
- [Limits, effort and usage](#limits-effort-and-usage)
- [Learning](#learning)
- [Where to find what](#where-to-find-what)
- [Open points](#open-points)

[Documentation index](README.md) · [Agent guide](../.agents/README.md) · [Skills overview](../.agents/skills/README.md)

## In short

- **An agent** is an AI coding session (Claude Code, Codex) that works in a cloud container on one task, through Git and GitHub's REST API, and follows the [agent guide](../.agents/README.md).
- **The user** sets the goals and the boundaries, answers the questions that are theirs in forms, sets every tag, and tries what was built.
- **The work** runs as issues, one pull request each; a sprint runs many of them at once, with one orchestrator session and a worker session per issue.
- **GitHub is the memory**: what was decided and why lives in issues, pull requests, discussions and the wiki, never only in a chat.
- **Start reading** with [one change](#one-change-from-issue-to-merge), then [a sprint](#a-sprint); each chapter links where its rules live.

## Who is who

```mermaid
flowchart TD
    U["The user: the session starter"] -->|"goals, boundaries,<br/>answers in forms"| O[Orchestrator]
    O -->|"a brief per issue"| W1[Worker]
    O -->|"a brief per issue"| W2[Worker]
    W1 -->|pull request| G["GitHub: issues, pull requests,<br/>discussions, the board, the wiki"]
    W2 -->|pull request| G
    O -->|"review, merge, sprint log"| G
    PR["pr-review: an independent reviewer"] -->|findings| G
    RR["release-review: a newcomer's review"] -->|"review, bug issues"| G
    G -->|"what the next session reads"| O
```

*Takeaway:* sessions do not share memory with each other; they share GitHub, so everything that must outlive a session is written there.

- **The user** decides what only they can decide ([deciding and asking](#deciding-and-asking)) and checks merged work afterwards.
- **The orchestrator** plans a sprint, starts workers, merges each code pull request once the reviewer session its worker started approves; it writes no product code ([orchestrate, roles](../.agents/skills/orchestrate/SKILL.md#0-roles)).
- **A worker** takes one issue or one step to a merged pull request, with the [worker](../.agents/skills/worker/README.md) and [feature](../.agents/skills/feature/README.md) skills.
- **A manager** is a worker for a task of several steps: it runs each step in a subagent in its own worktree, in the manager's container, with a notes file they share, and at most two steps as sessions ([how you manage](../.agents/skills/worker/SKILL.md#how-you-manage)). A worker, a manager and the worker sessions under it make one **workstream**; a sprint runs at most three.
- **Subagents** do work inside one pull request's session that would grow its context: a step, a measurement, a broad search. A task smaller than a start-up the session does itself ([session, subagent or yourself](../.agents/skills/worker/SKILL.md#session-subagent-or-yourself)).
- **A tester** is a session that did not build the work and tests it before the review: for a code pull request in a sprint its worker has one by the pull request's risk level, with the [tester](../.agents/skills/tester/README.md) skill: at *Full* a tester session, before a reviewer session; at *Targeted* one fresh subagent of the worker that tests and then reviews in one pass; at *Docs* none (SMB-M87/Kinetra#431). It puts critical tests on the worker's branch and reports its findings, and the worker fixes them.
- **Reviewers** are sessions that did not build the work: [pr-review](../.agents/skills/pr-review/README.md) on the user's request or, for a code pull request in a sprint, in reviewer mode started by its worker, [release-review](../.agents/skills/release-review/README.md) for a released version.
- **GitHub** holds each kind of record in its own part ([what each part holds](github.md#what-each-part-holds)); what a cloud session can and cannot reach there is [measured](github.md#what-a-cloud-session-reaches).

## One change, from issue to merge

```mermaid
flowchart TD
    I["Issue, labelled next"] -->|"claim: label now,<br/>start project-sync"| C[A session takes it]
    C --> D{"A design choice?"}
    D -->|yes| P["Plan first: a draft pull request<br/>with problem, decisions, test plan"]
    D -->|no| B[Build]
    P -->|"decisions settled"| B
    B --> V["Verify at the lowest level<br/>that covers the change"]
    V --> S["The author reviews its own diff<br/>and fixes what it finds"]
    S --> PR["Pull request: what and why,<br/>verification, review notes"]
    PR --> CI{"CI gate green on the head,<br/>threads resolved?"}
    CI -->|no| F[Fix in new commits]
    F --> CI
    CI -->|yes| M["Merge commit on main:<br/>Kinetra before Lab"]
    M --> L["lab-pointer moves Lab's submodule"]
    M --> W["wiki-history: the description<br/>becomes a design page"]
```

*Takeaway:* one issue becomes one pull request, and the pull request is the record: its description is what the wiki keeps after the merge.

- Claiming tells other sessions the issue is taken ([claiming an issue](github.md#claiming-an-issue)).
- Only a design choice needs a plan first; a bug fix does not ([the cycle](workflow.md#the-cycle), [the description's template](workflow.md#the-pull-request-description)).
- The verification level follows the impact of the change ([verification levels](testing.md#verification-levels), `verify` skill).
- The merge rule, the commit rules and "never force-push" are in the [agent guide's Git section](../.agents/README.md#git); an issue is one pull request, and a [stack](workflow.md#stacked-pull-requests) only where a split pays.
- A change in both repositories goes through Kinetra first ([changes across Kinetra and Lab](workflow.md#changes-across-kinetra-and-lab)).

## A sprint

A sprint makes one version with many workers at once. Its milestone holds the issues; a **sprint issue** is the log, and each **milestone of work** (a piece that can be tried as a whole) has an epic issue ([set up the sprint](../.agents/skills/orchestrate/SKILL.md#1-set-up-the-sprint)).

```mermaid
flowchart LR
    V["Version milestone, such as v0.3.0"] --> S["Sprint issue: the log"]
    S --> E1["Epic: milestone of work 1"]
    S --> E2["Epic: milestone of work 2"]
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

- The orchestrator checks in about every half hour and posts the course in the sprint issue; a large deviation is a course change for the user ([track the course](../.agents/skills/orchestrate/SKILL.md#7-track-the-course)).
- Related pull requests ride one `integration/<concept>` branch with one CI run; independent ones merge alone ([merge alone or by train](../.agents/skills/orchestrate/SKILL.md#5-merge-alone-or-by-train)).
- Every worker gets a one-line [brief](../.agents/skills/orchestrate/brief-template.md) that invokes the [worker skill](../.agents/skills/worker/README.md); it reads the skill and the [pitfalls](../.agents/skills/orchestrate/pitfalls.md) itself, and its reviewer runs [pr-review in reviewer mode](../.agents/skills/pr-review/SKILL.md#reviewer-mode).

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

- The list of the user's decisions is the orchestrator's [decide or ask](../.agents/skills/orchestrate/SKILL.md#2-decide-or-ask); several open decisions at once are settled with [grilling](../.agents/skills/grilling/README.md).
- Questions go through the interactive form tool, never as prose ([session answers](documentation.md#session-answers)).
- A chat is never the only place a decision lives ([the trail of a change](github.md#the-trail-of-a-change)).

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
    O -->|every milestone approved| V["vX.Y.0: the last preview<br/>plus the final feedback"]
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

- The rules are the orchestrator's [previews and the release](../.agents/skills/orchestrate/SKILL.md#8-previews-and-the-release) and the [release-review](../.agents/skills/release-review/README.md) skill.
- What Lab adds (the release workflow, the Windows zip, the capture tools) is on [Lab's agents page](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/agents.md).

## Limits, effort and usage

Work is delivered and never cut off halfway, so the usage limits decide how much may start. A session sees only a status, never a percentage, so the orchestrator asks the user.

```mermaid
flowchart TD
    S{Rate limit status} -->|allowed| A[Up to three workstreams]
    S -->|"a warning, or unsure"| Q["A form to the user:<br/>% used of the 5-hour and weekly limit"]
    Q -->|below 80%| B[Continue, no new large tasks]
    Q -->|80 to 95%| C["Finish running work,<br/>at most one small new worker"]
    Q -->|above 95%| D[Hand-over state, then stop]
```

*Takeaway:* below the warning the orchestrator plans ahead; from the warning on, the user's percentage decides.

- The step rule is the orchestrator's [usage limits](../.agents/skills/orchestrate/SKILL.md#9-usage-limits-the-most-important-rule).
- Every post an agent makes ends with its [effort line](github.md#the-effort-line): what the session cost. How work is traced to its sessions is in [tracing the work of agents](github.md#tracing-the-work-of-agents).
- The chat shows Mermaid as source, not as a picture, so agents answer in the chat with small text diagrams and keep Mermaid for GitHub ([form per medium](documentation.md#form-per-medium)).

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

- The orchestrator's [learn and adapt](../.agents/skills/orchestrate/SKILL.md#10-learn-and-adapt) and [retro](../.agents/skills/orchestrate/SKILL.md#11-retro); the [worker pitfalls](../.agents/skills/orchestrate/pitfalls.md); the [review checklist](../.agents/skills/pr-review/checklist.md).
- Each worker's *For the next worker* notes, in its pull request's review notes, feed the pitfalls ([close a worker](../.agents/skills/orchestrate/SKILL.md#6-close-a-worker)).
- **Own code first:** what can reasonably be built is built here, because the project is the place to learn it ([engineering rules](../.agents/README.md#engineering-rules)).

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
| Which rules hold, and what do I read for my task? | [Rule kernel](../AGENTS.md#read-for-your-task) |
| Which skill fits my situation? | [Skills overview](../.agents/skills/README.md) |
| How does one change move to a merge? | [Workflow](workflow.md) |
| Where does each kind of record live on GitHub? | [GitHub in the process](github.md) |
| Which checks does a change need? | [Testing](testing.md#verification-levels) |
| How do I run a sprint? | [orchestrate](../.agents/skills/orchestrate/SKILL.md) |
| How do I work as a worker in a sprint? | [worker](../.agents/skills/worker/SKILL.md) |
| How do I write a page or a diagram? | [Documentation guide](documentation.md) |
| What does Lab add? | [Lab's agents page](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/agents.md) |

## Open points

- A usage ledger next to the effort line is being added (SMB-M87/Kinetra#262); this page links its section once it exists.
