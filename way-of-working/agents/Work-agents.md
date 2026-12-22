# How agents build Kinetra: one day of work

What does it look like when a handful of AI agents build a program together, with one person steering? This page tells it as a story: one day of work, who decides what along the way, and how something learned today is still known tomorrow by a session that was not there.

## Table of contents

- [One real day](#one-real-day)
- [Deciding and asking](#deciding-and-asking)
- [Learning](#learning)

[Documentation index](Home) · [Way of working](Work) · [Agent guide](Work-agent-guide) · [Skills overview](Skills)

## One real day

The orchestrator hands out the work, a worker builds one change, and a check subagent tries to find fault with it. Read the picture from top to bottom:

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

*Takeaway:* every step leaves something on GitHub, so the user can follow a day without reading a single chat.

This is a change to the code with an average risk, the level *Targeted*. Who checks and merges at the other levels is on [roles](Work-roles#who-tests-a-pull-request).

## Deciding and asking

An agent that asks about everything is no help, and one that never asks builds the wrong thing. So it is settled which decisions are the user's.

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

*Takeaway:* five kinds of decision are the user's, the rest are the agent's, and every one is written where the next reader looks.

- The orchestrator's skill has the exact list ([decide or ask](Skill-orchestrate-steps#2-decide-or-ask)). When several decisions are open at once, [grilling](Skill-grilling) settles them in rounds.
- A question goes through the [form tool](Work-documentation-writing#session-answers), never as a sentence in the text.
- A chat is never the only place where a decision is kept, because the next session cannot read it.

## Learning

A session that ends takes its experience with it. Only what was written down in the right place comes back.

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

*Takeaway:* a lesson counts once the next session meets it, and a tool that checks it is better than a sentence that asks for it.

- **Lessons become checks.** When a tool can check something, the rule goes into the tool and its line leaves the text. At the *retro*, the look back after a sprint, the [pitfalls](Skill-orchestrate-pitfalls) and the [review checklist](Skill-pr-review-checklist) only get shorter.
- **Each worker leaves notes** under *For the next worker* in its pull request. The orchestrator takes the pitfalls from them when it [closes the worker](Skill-orchestrate-steps#6-close-a-worker).
- **How the orchestrator learns** is in [learn and adapt](Skill-orchestrate-steps#10-learn-and-adapt) and [retro](Skill-orchestrate-steps#11-retro).
- **Own code first.** What can reasonably be built is built here, because the project is the place to learn it ([engineering rules](Work-agent-guide#engineering-rules)).
