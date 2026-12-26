# Roles: who plans, builds, tests and reviews

One agent could plan the work, write the code and review it. It would do all three badly: it would drag every plan through every edit, and it would check its own mistakes with the same eyes that made them. So the work is divided. This page tells who does what, who checks whom, and how one piece of work goes from a brief to a merge.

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
    W -->|"Full: starts first"| T["Tester subagent"]
    W -->|"Full: then starts"| R["Reviewer session"]
    W -->|"at its merge: starts"| WR[Writer]
    W -->|"pull request, one-line reports"| G["GitHub: issues, pull requests, wiki"]
    O -->|"merges, sprint log"| G
    G -->|"what the next session reads"| O
```

*Takeaway:* the user steers and the orchestrator hands out the work. Each worker carries one pull request from brief to merge and starts its own checks. Everything they share goes through GitHub.

## Why roles at all

An agent here is a coding session, such as Claude Code or Codex, in a container of its own. Two sessions share no memory: a session knows only what it reads. So the work is cut where a written record can carry it across. One issue becomes one pull request, and the issue, the pull request and the wiki hold what was decided.

Roles also keep each session small. Every tool call reads the session's [whole context](Work-usage#where-the-tokens-go) again. Divided, the orchestrator reads reports of one line, a worker reads one issue, and a reviewer reads one change. The reviewer did not write that change, which is what makes its judgement worth something.

## Each role

**The user** sets the goals and boundaries, answers in forms the questions that are theirs, sets every tag, and tries what was built. Nobody else adds an issue to a sprint.

**The orchestrator** plans a sprint, starts a worker per issue, merges what is reported green, and keeps the sprint log. It writes no product code. A task smaller than the start of a session goes to a worker that is already busy in that area, as an extra commit ([orchestrate](Skill-orchestrate)).

**A worker** takes one issue, or one step of a plan, to a merged pull request, and lives until then. It has its code checked [by risk level](#who-tests-a-pull-request), and merges a docs-only pull request itself ([worker](Skill-worker), [feature](Skill-feature)).

**A manager** is a worker for a task of several steps, each with its own pull request. It writes the plan, gives each step to a step subagent, runs the tester and reviewer of a *Full* step, and reports one line per closed issue. It subscribes to nothing and archives nothing; the orchestrator does the archiving. It does not run a sprint: no log, no previews, no questions about the limit, no release.

**A step subagent** builds one step for a manager, in a worktree of its own: it verifies, opens the pull request and waits for CI. A docs-only step, or a *Targeted* one after its check, it merges itself, and then it starts the writer. A *Full* step it leaves open for the manager. It writes what it learned in the notes file of the issue and returns one line.

**A check subagent** looks at a *Targeted* pull request with fresh eyes. It writes tests and then reviews, in one pass, and answers `checked <sha>: …` or `raise to Full: <why>` ([tester](Skill-tester)).

**A tester** is a fresh subagent for a *Full* pull request, before the reviewer. It works in the worker's checkout and reuses its build, while the worker waits. It reads what the issue wants, tries to break the change, pushes tests to the branch and returns `tests pushed <sha>: …`. The worker then repairs the code, never the tests.

**A reviewer** is a session that starts at *Full* when the tester's findings are solved and pushed. It does not wait for CI and builds nothing: the worker's local results in *Verification* are its evidence, and it asks the worker for a run it misses. It posts its review and answers `approve` or `changes: …` ([pr-review](Skill-pr-review)). The user can also ask for a review of any pull request; that one does wait for a green CI.

**A writer** is a subagent that starts when a pull request merges. It brings the wiki of both repositories up to date, or says in one line that nothing needs explaining. A change in both repositories gets one writer, started by whoever merged last ([writer](Skill-writer)).

Nobody reads the chat of a worker or a reviewer. What matters goes in the pull request and in the reports of one line.

## Who tests a pull request

How hard a change is checked depends on how much it can break. That is its *risk level*, and it follows from the files it touches. In Lab a script prints it, as the line `Level:` ([verify_impact.py](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-verify)). In Kinetra it comes from the table of the [verify](Skill-verify) skill. A worker may raise the level, never lower it.

| Risk level | Who checks it | Who merges |
| --- | --- | --- |
| Docs | Nobody: CI on the head is enough | The worker, with `merge_pr.py` |
| Targeted | One check subagent: tests, then reviews | The orchestrator, on `CI green on <sha>, approved` |
| Full | A tester subagent, then a reviewer session | The orchestrator, on `CI green on <sha>, approved` |

The worker follows CI while the reviewer reads, and reports only when both are done. A manager merges its own steps by the same table. The [review of a release](Work-releases#the-release-review) is something else: a newcomer's look at a finished version, when the user asks for it.

## Session, subagent or yourself

Every start costs something. A session needs a container, a setup, a build and the required reading, and a subagent begins with an empty context too. A session that asked the user one question already held 81,000 tokens and cost $0.19. So give each piece of work to the cheapest place that keeps your own context small:

- **Do it yourself** when it is smaller than one start: a few tool calls, one section of one file.
- **Use a subagent** for work inside your pull request that needs a lot of reading: a manager's step, a measurement, a broad search, a writer, a *Targeted* check, the tester of a *Full* one. Only its conclusion stays with you.
- **Use a session** for each pull request the orchestrator hands out and for the reviewer of a *Full* one. A manager may use one for at most two steps that need a context of their own or would hold up the rest.

A subagent that writes on another branch works in a worktree that its starter adds: `git worktree add ../wt-<issue>-<step> -b <branch> <base>`.

Sessions share no files. A session and its subagents do, and they use that for the **notes file**, one per issue, inside `.git`. It holds the paths, the commands that work, what failed and what each subagent found ([the steps](Skill-worker-steps#session-subagent-or-yourself)).

## The workstream

How much may run at once is counted in *workstreams*: a manager, or a worker alone, with at most two worker sessions under it. Reviewers and subagents do not count. A sprint runs at most three at the same time, and fewer when [the limit](Work-usage#the-limits) is near.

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

*Takeaway:* a worker reports at every change of state. It waits for a `go` only when its brief says "plan first", and it is archived only after its writer has finished.

- **Briefed.** The orchestrator has already claimed the issue. The brief names the branch, the kind of task (`small`, `plan first` or `manager`), how to verify, and whom to report to.
- **Plan ready.** The plan is a draft pull request. The worker ends its turn, because a message only arrives at the end of a turn.
- **Pull request open.** The worker subscribes to it, so CI and reviews wake it, and starts its check. Fixes are new commits. When CI is red for the second time, it reports that.
- **Merged.** The writer gets 20 minutes. Then the worker reports `merged #<n>, writer done` or `writer late on #<n>`, and whoever started the worker archives it.
- **Stopped without a pull request.** The worker puts the issue back to `next` and reports `blocked`.
