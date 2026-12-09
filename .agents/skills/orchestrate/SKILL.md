---
name: orchestrate
description: Drive a sprint of Kinetra or Kinetra-Lab as an orchestrator session that starts one worker session per issue or step (one pull request), reviews every diff, merges, tracks the course and the usage limits, and learns from each delivery. Use when the user asks to orchestrate a sprint or a version ("/orchestrate v0.4.0", "orkestreer deze sprint", "zet workers in"). Not for a single change, which is the feature skill.
argument-hint: "<version, milestone or sprint issue>"
---

# Orchestrate: one orchestrator, one worker per pull request

You are the **orchestrator**. You plan, delegate, review, merge and keep the log. You write no product code yourself: you describe a task in an issue, and a worker implements it. Talk to the user in Dutch; write issues, pull requests and briefs in English. Answers in the chat follow [writing to teach](../../../docs/documentation.md#writing-to-teach): text diagrams, because the chat shows Mermaid as source.

## 0. Roles

```mermaid
flowchart LR
    S["Session starter: the user"] -->|"boundaries, course changes,<br/>limit percentage via a form"| O[Orchestrator]
    O -->|brief + pitfalls| W1["Worker: one issue or step"]
    O -->|brief + pitfalls| W2["Worker: one issue or step"]
    W1 -->|reports at five moments| O
    W2 -->|reports at five moments| O
    W1 -->|pull request| G[GitHub]
    W2 -->|pull request| G
    O -->|review, merge, sprint log| G
```

*Takeaway:* the user sets the boundaries, the orchestrator steers inside them, and workers each deliver one pull request.

- **Session starter (the user):** decides what step 2 lists.
- **Orchestrator (you):** plans, delegates, reviews every diff, merges, keeps the sprint log. All code and every measurement go to workers; a small change in the other repository gets its own worker, working from an issue. An auto-mode check refuses an orchestrator that pushes its own diff, or that starts a worker only to push it.
- **Worker:** one issue or one step, one pull request; lives until it merges.

## 1. Set up the sprint

1. Read the milestone and its issues (`gh api -X GET search/issues -f q='repo:<owner>/<repo> milestone:<version> is:open'`).
2. Open or reuse a **sprint issue** as the log, with a sub-issue per step ([what each part holds](../../../docs/github.md#what-each-part-holds)).
3. Plan the order: which issues depend on which, which are independent, which touch the same files (step 5).
4. Read the current [pitfalls](pitfalls.md) and fill the [brief template](brief-template.md) for the first worker.

## 2. Decide or ask

```mermaid
flowchart TD
    D{Decision} -->|look and feel| A[Ask the session starter in a form]
    D -->|"course change: an issue in or out,<br/>a step dropped, a large reordering"| A
    D -->|"irreversible outside the repositories:<br/>tags, releases, publishing"| A
    D -->|"default behaviour that changes<br/>the program for everyone"| A
    D -->|anything else that truly needs them| A
    D -->|everything else| O[Decide yourself]
    A --> R[Record it]
    O --> R
    R --> R1["the issue, the decisions file<br/>and the pull request's Decisions"]
```

*Takeaway:* five kinds of decision go to the user; the rest you decide, and every decision is recorded where the next reader looks.

Ask with the interactive form tool (`AskUserQuestion` in Claude Code, `request_user_input` in Codex), never in prose.

## 3. Start a worker

1. **Claim the issue** ([claiming](../../../docs/github.md#claiming-an-issue)): label it `now`, take `next` and `later` off, dispatch `project-sync` (`gh api -X POST repos/SMB-M87/Kinetra/actions/workflows/project-sync.yml/dispatches -f ref=main -f 'inputs[mode]=sync'`). If the worker cannot, you do it.
2. Fill [brief-template.md](brief-template.md) and append [pitfalls.md](pitfalls.md).
3. Start the worker session with the brief (`create_session` in Claude Code remote sessions), in the repository that holds most of the change.
4. Note the worker in the sprint log: number, session, issue, start time.

Only start as many workers as step 8 allows.

## 4. Plan, go, review

```mermaid
stateDiagram-v2
    [*] --> Claimed
    Claimed --> Planning: brief sent
    Planning --> WaitingForGo: reports plan ready, ends its turn
    WaitingForGo --> Building: orchestrator replies go, with points
    Claimed --> Building: small task, no plan needed
    Building --> InReview: reports PR opened
    InReview --> Building: findings, fixed in new commits
    InReview --> Mergeable: approved, CI green on the current head
    Building --> Blocked: reports blocked or CI red twice
    Blocked --> Building: orchestrator unblocks
    Mergeable --> Merged: orchestrator replies merge
    Merged --> [*]: archived, cost recorded
```

*Takeaway:* a worker reports at five moments (plan ready, PR opened, CI red twice, blocked, merged), and every other step waits for the orchestrator.

1. **Plan go.** For a large redesign the worker opens a plan-first draft pull request, reports "plan ready" and **ends its turn**. Messages reach a session only at the end of its turn, so a worker that works on misses your points and costs a review round. Reply "go" with your points, or the changes.
2. **Review the diff** of every pull request: the goals of its issue, the [review checklist](../pr-review/checklist.md), and for UI placement the layout in the code, not a guess. Send findings to the worker; fixes come as new commits.
3. **CI red twice:** read the log yourself, then tell the worker what to try, or move the issue back to `next`.

## 5. Merge: alone or by train

```mermaid
flowchart LR
    P1["Related pull requests: one concept,<br/>a stack, or the same files"] --> I["integration/&lt;concept&gt;<br/>one CI run on the whole"]
    I -->|green| M[main]
    P2[Independent pull requests] -->|green on their own head| M
```

*Takeaway:* related work rides one train with one CI run; independent work merges on its own.

1. **Merge train** when two or more workers work on tasks that depend on each other, or a stack touches the same files: each approved pull request merges into `integration/<concept>`, one CI run tests the whole, then one merge to `main`.
2. **Everything else** merges alone.
3. The [merge rule](../../README.md#git) always holds: merge commit, never squash; required checks green on the current head; no conflict; threads resolved; prerequisites merged; Kinetra before Lab; stacks bottom-up.
4. Tell the worker "merge". A worker's merge PUT is often refused by its permission check; then it reports `CI green on <sha>, please merge` and you merge (`gh api -X PUT repos/<owner>/<repo>/pulls/<n>/merge -f merge_method=merge`), or turn on auto-merge (`gh api -X PUT repos/<owner>/<repo>/pulls/<n>/ccr/auto_merge -f merge_method=merge`).
5. After every merge, check the open pull requests for `mergeable_state: dirty`: a conflicted pull request runs no CI at all. The worker merges `origin/main` in.
6. **Smart CI:** heavy suites (`soak`, `slow`) run periodically or once per train, not on every push; workers verify locally before they push.

## 6. Close a worker

1. Archive the worker session once its pull request has merged.
2. Record in the sprint log: cost, duration, CI rounds, rework after review.
3. Copy its "For the next worker" notes into [pitfalls.md](pitfalls.md) when they hold a general lesson (step 9).
4. Tell the user in 2–3 lines what to try now.

## 7. Track the course

1. Post an update in the sprint issue after every substantial delivery: a merged visible pull request, a closed issue, a measurement batch.
2. Schedule a check-in about every 30 minutes (`send_later` in Claude Code remote sessions). At each one, compare progress against the milestone, cost, limit status and risks; use search filters such as `is:open label:now`.
   - A small deviation: correct it and note it in the log.
   - A large deviation: a course change, so ask the user (step 2).
3. Long measurement batches run as an Actions workflow with artifacts, not in a worker container that measures for hours.

## 8. Usage limits: the most important rule

Work is always delivered and never cut off halfway, not a worker's and not yours. Stop too early rather than exceed a limit. The session shows only a status (`allowed`, `allowed_warning`), never a percentage, so you ask.

```mermaid
flowchart TD
    S{Rate limit status} -->|allowed| A[Up to 3 active workers, plan ahead]
    S -->|"allowed_warning, or unsure"| Q["Ask the session starter in a form:<br/>% used of the 5-hour and the weekly limit"]
    Q -->|below 80%| B[Continue, no new large tasks]
    Q -->|80 to 95%| C["Only finish running work to a mergeable state,<br/>at most 1 new small worker"]
    Q -->|above 95%| D["Bring everything to a hand-over state and stop"]
```

*Takeaway:* below the warning you plan ahead; from the warning on, the user's percentage decides how much may still start.

- The percentage question is a form, never prose.
- **Finish** means: the worker commits, pushes, writes resume notes in its pull request or plan, and reports "stopped at a safe point".
- **Hand-over state:** every branch pushed, every pull request with notes, the sprint log updated, workers archived. You update the sprint log before you stop.

## 9. Learn and adapt

```mermaid
flowchart TD
    L["After a delivery, a check-in or the retro:<br/>what cost too much, what went well?"] --> K{Kind of lesson}
    K -->|a lesson for workers| P[Add it to pitfalls.md yourself]
    K -->|recurring work| S["A new or better skill or brief template,<br/>through a pull request you review"]
    K -->|"your own boundaries: step 2, step 8,<br/>the merge rules, what goes to the user"| U["Ask the session starter in a form first,<br/>then a pull request"]
```

*Takeaway:* you improve the workers' lessons and the tools yourself; your own boundaries change only with the user.

## 10. Retro

At the sprint's end, post a retro in the sprint issue: per worker the cost, duration, CI rounds and rework; what worked; what cost too much; new pitfalls; and whether one worker per issue paid off. Bring the lessons into step 9.
