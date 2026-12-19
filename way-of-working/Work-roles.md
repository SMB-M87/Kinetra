# Roles

Who does what when agent sessions and the user build Kinetra and Kinetra-Lab together: the roles, who tests a pull request, where a piece of work runs, and the life of one worker. The rules themselves live in the skills each role runs; this page explains how they fit.

## Table of contents

- [The roles at a glance](#the-roles-at-a-glance)
- [Why roles at all](#why-roles-at-all)
- [Each role](#each-role)
- [Who tests a pull request](#who-tests-a-pull-request)
- [Session, subagent or yourself](#session-subagent-or-yourself)
- [The workstream](#the-workstream)
- [The life of a worker](#the-life-of-a-worker)

[Documentation index](Home) · [Way of working](Work) · [One change](Work-workflow) · [How agents work here](Work-agents) · [Skills overview](Skills)

## The roles at a glance

```mermaid
flowchart TD
    U["The user"] -->|"goals, boundaries,<br/>answers in forms"| O[Orchestrator]
    O -->|"a brief per issue"| W[Worker]
    O -->|"a brief per task of steps"| M[Manager]
    M -->|"a step prompt per step"| S[Step subagent]
    W -->|"Targeted: starts"| C["Check subagent:<br/>tests, then reviews"]
    W -->|"Full: starts first"| T[Tester]
    W -->|"Full: then starts"| R[Reviewer]
    W -->|"at its merge: starts"| WR[Writer]
    W -->|"pull request, one-line reports"| G["GitHub: issues, pull requests, wiki"]
    O -->|"merges, sprint log"| G
    G -->|"what the next session reads"| O
```

*Takeaway:* the user steers, the orchestrator delegates, and each worker carries one pull request from brief to merge, starting its own checks; everything they share passes through GitHub.

## Why roles at all

An agent is an AI coding session (Claude Code, Codex) in a cloud container, and two sessions share no memory: a session knows only what it reads. So the work is cut where a record can carry it across: one issue becomes one pull request, and the pull request, the issue and the wiki hold what was decided ([one change](Work-workflow)).

A role also keeps contexts small. Each tool call rereads a session's whole context, so a session that plans a sprint, writes code and reviews it would pay for all three on every call (SMB-M87/Kinetra#297). Split into roles, the orchestrator reads one-line reports, a worker reads one issue, and a reviewer reads one diff it did not write, which is also why its review is independent.

## Each role

- **The user** sets the goals and the boundaries, answers the questions that are theirs in forms, sets every tag, and tries what was built. Nobody else adds an issue to a sprint.
- **The orchestrator** plans a sprint, starts a worker per issue, merges what its workers report green and keeps the sprint log. It writes no product code: a task smaller than a session's start-up rides along in a running worker of its area as an extra commit ([orchestrate](Skill-orchestrate)).
- **A worker** takes one issue or one plan step to a merged pull request ([worker](Skill-worker), [feature](Skill-feature)). It has its code pull request checked by risk level ([below](#who-tests-a-pull-request)) and merges a docs-only pull request itself. It lives until its pull request merges.
- **A manager** is a worker for a task of several steps, one pull request each. It writes the plan, runs each step in a step subagent, runs the tester and reviewer of a Full step, and reports one line per closed issue; it archives and subscribes to nothing, and the orchestrator archives ([#556](https://github.com/SMB-M87/Kinetra/pull/556)). It runs no sprint: no log, previews, limit forms or release.
- **A step subagent** builds one plan step in its own worktree, inside the manager's container: it builds, verifies and pushes its branch, opens the pull request, waits on CI, merges a docs-only or Targeted step after its check and starts the writer, writes what it learned into the issue's notes file, and returns one line; a Full step it leaves open for the manager.
- **A check subagent** is a fresh subagent a worker starts for a *Targeted* code pull request: it writes tests, then reviews, in one pass, and returns `checked <sha>: …` or `raise to Full: <why>` ([tester](Skill-tester)).
- **A tester** is a session a worker starts for a *Full* code pull request, before the reviewer: it reads the issue's goals, tries to break the change, pushes critical tests on the worker's branch and reports `tests pushed <sha>: …`. The worker fixes the code, never the tests.
- **A reviewer** is a session the worker starts at *Full* once the tester's findings are fixed: it runs [pr-review](Skill-pr-review) in reviewer mode, posts its review and answers `approve` or `changes: …`. The user can also ask for a review of any pull request.
- **A writer** is a subagent a worker starts when its pull request merges: it brings the explaining pages up to date, on the `wiki` branch of Kinetra and of Kinetra-Lab, or says in one line that nothing needs explaining ([writer](Skill-writer), SMB-M87/Kinetra#439). A change across both repositories gets one writer, started by whoever merged last.

A worker's or reviewer's chat is read by nobody (SMB-M87/Kinetra#289): what matters goes in the pull request and in the one-line reports.

## Who tests a pull request

How hard a pull request is checked follows how much it can break. Its **risk level** comes from the paths it changes: in Kinetra-Lab the `Level:` line of `tools/verify/verify_impact.py`, in Kinetra the [verify](Skill-verify) skill's table over the changed paths. A worker may raise the level, never lower it (SMB-M87/Kinetra#431).

| Risk level | Who checks it | Who merges |
| --- | --- | --- |
| Docs | Nobody: CI on the head is enough | The worker, with `merge_pr.py` |
| Targeted | One check subagent: tests, then reviews | The orchestrator, on `CI green on <sha>, approved` |
| Full | A tester session, then a reviewer session | The orchestrator, on `CI green on <sha>, approved` |

A manager merges its own steps by the same table. Lab's release review, a newcomer's look at a released version, is not part of this: the user asks for it ([release-review](Skill-release-review)).

## Session, subagent or yourself

Every start-up costs: a session pays a container, a setup, a build and the mandatory reading, and a subagent starts from an empty context too. A session that asked the user one question held 81k tokens and cost $0.19. So each piece of work goes to the cheapest place that still keeps the caller's context small (SMB-M87/Kinetra#432):

- **Yourself**, for a task smaller than one start-up: a few tool calls, one section of one file.
- **A subagent**, for work inside your pull request whose reading would otherwise stay in your context: a manager's step, a measurement, a broad search, a writer, a Targeted check. You keep only its conclusion.
- **A session**, for each pull request the orchestrator delegates, for the tester and the reviewer of a Full pull request, and for at most two steps under a manager that need a context or a stall of their own.

A subagent that writes on another branch works in a worktree its starter adds (`git worktree add ../wt-<issue>-<step> -b <branch> <base>`). Sessions share no files, but a session and its subagents do: the **notes file** inside `.git`, one per issue, holds the paths, the commands that work, what failed, and each subagent's findings ([worker, session, subagent or yourself](Skill-worker-steps#session-subagent-or-yourself)).

## The workstream

The usage limits count **workstreams**, not sessions: a manager, or a worker alone, with at most two worker sessions under it. Testers, reviewers and subagents do not count. A sprint runs at most three at once, and fewer when the limit is tight ([orchestrate, usage limits](Skill-orchestrate)).

## The life of a worker

```mermaid
stateDiagram-v2
    state "Briefed" as Briefed
    state "Plan ready" as PlanReady
    state "Building" as Building
    state "Pull request open" as Open
    state "Checked" as Checked
    state "Merged" as Merged
    state "Writer" as Writer
    state "Archived" as Archived
    [*] --> Briefed
    Briefed --> PlanReady: plan first
    PlanReady --> Building: go
    Briefed --> Building: small
    Building --> Open: verified, pushed, opened
    Open --> Checked: checked by risk level, CI green
    Open --> Building: findings or red CI
    Checked --> Merged: merged
    Merged --> Writer: starts the writer
    Writer --> Archived: merged and writer done
    Archived --> [*]
```

*Takeaway:* a worker reports at each change of state, waits for `go` only when its brief says plan first, and is archived only after its writer returned.

- **Briefed:** the orchestrator has already claimed the issue (`now`); the brief names the branch, `small`, `plan first` or `manager`, the verification block, and the session to report to.
- **Plan ready:** the plan is a draft pull request; the worker ends its turn and waits, because a message arrives only at a turn's end.
- **Pull request open:** the worker subscribes to its activity, so CI and reviews wake it, and starts its check by risk level. Fixes go in new commits; a red CI for the second time is reported.
- **Merged:** by the worker for docs only, else by the orchestrator. The writer gets 20 minutes; the worker then reports `merged #<n>, writer done` or `writer late on #<n>`, and whoever started it archives it.
- A worker that stops without a pull request puts the issue back to `next` and reports `blocked`.
