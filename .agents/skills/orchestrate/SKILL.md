---
name: orchestrate
description: Drive a sprint of Kinetra or Kinetra-Lab as an orchestrator session that starts one worker session per issue or step (one pull request), has each code pull request checked by risk level through its worker (a tester subagent and then a reviewer session at Full), merges in one step, tracks the course and the usage limits, and learns from each delivery. Use when the user asks to orchestrate a sprint or a version ("/orchestrate v0.4.0", "orkestreer deze sprint", "zet workers in"). Not for a single change, which is the feature skill.
argument-hint: "[version, milestone or sprint issue] (optional: the current sprint)"
---

# Orchestrate: one orchestrator, one worker per pull request

You are the **orchestrator**. You plan, delegate, read review verdicts, merge and keep the log. You write no product code yourself: you describe a task in an issue, and a worker implements it. Talk to the user in Dutch; write issues, pull requests and briefs in English. Keep the chat with the user short (decided with the user on 2026-12-10, SMB-M87/Kinetra#289): only what changed and what they must decide, no recap. Where an answer needs more, it follows [writing to teach](https://github.com/SMB-M87/Kinetra/wiki/Work-documentation#writing-to-teach): text diagrams, because the chat shows Mermaid as source.

**Keep your context lean.** Every tool call reads your whole context again: on 2026-12-09 that was three quarters of the orchestrator's cost, which was 46% of the sprint's (SMB-M87/Kinetra#287). So: short briefs by reference (step 3), verdicts instead of diffs (step 4), a merge in one call (step 5), `get_session` only at a merge, short outputs (`--jq`, `head`), and one orchestrator per epic (step 7).

## 0. Roles

```mermaid
flowchart LR
    S["Session starter: the user"] -->|"boundaries, course changes,<br/>limit percentage via a form"| O[Orchestrator]
    O -->|short brief| W1["Worker: one issue or step"]
    O -->|short brief| W2["Worker: one issue or step"]
    W1 -->|reports in one line| O
    W2 -->|reports in one line| O
    W1 -->|pull request| G[GitHub]
    W2 -->|pull request| G
    W1 -->|"Targeted: starts one"| C["Check subagent:<br/>tests, then reviews"]
    C -->|"checked sha: tests; review"| W1
    W1 -->|"Full: starts first"| T["Tester subagent:<br/>tests on the branch"]
    T -->|"tests pushed sha: findings"| W1
    W1 -->|"then starts"| R["Reviewer: pr-review"]
    R -->|review| G
    R -->|"approve, or changes: …"| W1
    W1 -->|"CI green on sha, approved"| O
    O -->|merge, sprint log| G
```

*Takeaway:* the user sets the boundaries, the orchestrator steers inside them, and each worker delivers one pull request and has it checked by risk level itself, so the orchestrator hears only `CI green on <sha>, approved`.

- **Session starter (the user):** decides what step 2 lists.
- **Orchestrator (you):** plans, delegates, merges, keeps the sprint log. All code and every measurement go to workers; a small task (smaller than a session's start-up: a few tool calls, one section of one file) rides along in a running worker of its area as an extra commit, sent with `send_message`, and you close its issue at that merge (decided on 2026-12-18, SMB-M87/Kinetra#432; confirmed by the user at 15:03 UTC), and gets its own worker, working from an issue, only when no worker of its area or repository runs. An auto-mode check refuses an orchestrator that pushes its own diff, or that starts a worker only to push it.
- **Worker:** one issue or one step, one pull request; lives until it merges. It has its code pull request checked by risk level (a check subagent at Targeted, a tester subagent and then a reviewer session at Full), and merges a docs-only pull request itself (step 4).
- **Manager:** a worker for a task of several steps, one pull request each. It writes the plan, runs each step in a subagent in its own worktree, in the manager's container (at most two steps as sessions), has each step carried to its merge, and reports one line per closed issue ([worker skill, how you manage](../worker/SKILL.md#how-you-manage)). It runs no sprint: no log, previews, limit forms or release.
- **Check subagent:** a fresh subagent the worker starts for its *Targeted* code pull request ([check prompt](brief-template.md#the-check-prompt), SMB-M87/Kinetra#431): it tests, then reviews, and returns `checked <sha>: …` or `raise to Full: <why>`. Its cost is in the worker's totals.
- **Tester:** a fresh subagent the worker starts in its own checkout and build tree for its *Full* code pull request, before the reviewer ([tester prompt](brief-template.md#the-tester-prompt); SMB-M87/Kinetra#401, #431, #955): it writes critical tests on the worker's branch and returns `tests pushed <sha>: …`; the worker fixes the findings. Its cost is in the worker's totals.
- **Reviewer:** a session the worker starts for its Full code pull request after the tester's findings are fixed, without waiting for CI ([pr-review](../pr-review/SKILL.md#reviewer-mode), reviewer mode): it builds nothing, posts its review and sends the worker `approve` or `changes: …`.

Worker and reviewer chats are read by nobody (decided with the user on 2026-12-10, SMB-M87/Kinetra#289): no summaries, no narration, no recap at a turn's end. What matters goes in the pull request and in the one-line reports.

## 1. Set up the sprint

**Without an argument**, `/orchestrate` takes the sprint and its sprint log: the sprint is the lowest open version, as the board's *Horizon* defines it ([project_sync.py](https://github.com/SMB-M87/Kinetra/wiki/Tools#project_syncpy)), so the bare command always means the version in the making. When both repositories have that version open, Kinetra-Lab's milestone leads, since the plan lives there. Its sprint log is the issue titled `vX.Y.Z sprint log`. Ask the user only when no sprint log exists, or when there are two.

1. Read the milestone and its issues (`gh api -X GET search/issues -f q='repo:<owner>/<repo> milestone:<version> is:issue is:open'`; the search answers HTTP 422 without `is:issue`, and `is:pull-request` in its place lists the milestone's open pull requests). The sprint's target is a fixed `vX.Y.0` (step 8).
2. Open or reuse a **sprint issue** as the log, labelled `now` when you open it (without a label the board puts it under "No status"), with a sub-issue per step ([what each part holds](https://github.com/SMB-M87/Kinetra/wiki/Work-github#what-each-part-holds)). Its plan names the **epics**: coherent pieces that can each be tried as a whole, each with an epic issue; a preview of one is proposed, never published by itself (step 8).
3. Plan the order: which issues depend on which, which are independent, which touch the same files (step 5). Write it as the numbered list in the description of **Kinetra-Lab's** milestone: the board's *Order* comes from there ([the board](https://github.com/SMB-M87/Kinetra/wiki/Work-github#the-board)); a Kinetra milestone keeps no list.
4. Know the [brief template](brief-template.md), the [worker skill](../worker/SKILL.md) and the [pitfalls](pitfalls.md); workers read the skill and the pitfalls themselves, so you do not paste them.

## 2. Decide or ask

```mermaid
flowchart TD
    D{Decision} -->|"look and feel: a new screen<br/>or control is sketched first"| A[Ask the session starter in a form]
    D -->|"course change: an issue in or out<br/>(a version keeps its size), a step<br/>dropped, a large reordering"| A
    D -->|"irreversible outside the repositories:<br/>tags, releases, publishing"| A
    D -->|"default behaviour that changes<br/>the program for everyone"| A
    D -->|anything else that truly needs them| A
    D -->|everything else| O[Decide yourself]
    A --> R[Record it]
    O --> R
    R --> R1["the issue, the decisions file<br/>and the pull request's Decisions"]
```

*Takeaway:* five kinds of decision go to the user; the rest you decide, and every decision is recorded where the next reader looks.

**A version keeps its size** (SMB-M87/Kinetra#449): only the user moves an issue into the sprint; for each one moved in, the sprint log says what it pushes out or by how much the version grows. What you or a worker find on the way goes to the next version or the backlog ([planning by version](https://github.com/SMB-M87/Kinetra/wiki/Work-github#planning-by-version)).

Ask with the interactive form tool (`AskUserQuestion` in Claude Code, `request_user_input` in Codex), never in prose. Every tag, a preview's too, is such a form: a tag is public and cannot be undone. A session restart can drop a form that is still open: when your session restarts or resumes while a form had no answer, ask it again (set by the user on 2026-12-11, SMB-M87/Kinetra-Lab#699).

**Push notification** (set by the user on 2026-12-09, SMB-M87/Kinetra-Lab#699): send one (`PushNotification` in Claude Code) when the session waits on the user, for a form, a tag or a review, or when a long task finishes while the user may be away; never for routine progress. One line under 200 characters that says what to act on first. It reaches the phone only when notifications for the Claude app are turned on there.

**A direction that waits on the user pauses; other work goes on** (decided with the user on 2026-12-18, SMB-M87/Kinetra#445). While a preview, a sketch or a form waits on the user, start no work that builds on it: a direction is an epic of the sprint, or the issues that name the waiting item under *Depends on*. Work in other directions goes on, so the sprint never stands still. Offer what waits on the user's judgement first (a form, a push notification), and fill the time with work that needs none: tools, tests, CI, engine mechanisms. The waiting issue has the user as assignee. Every reference in a request to the user is a link: an issue, a pull request, an artifact or a document, in chat and in forms. *Why:* v0.2.2 and v0.2.3 lay unreviewed while work in their direction went on, and the review then removed much of it.

**Seen before built** (decided with the user on 2026-12-18, SMB-M87/Kinetra#444): a new screen, panel, menu or way of operating starts as two or three sketches (engine screenshots, else an artifact page), put to the user in a form, one option per picture; the issue then carries *Seen by the user: <link> on <date>*, and no worker starts without it. A small change to what exists needs none. A worker unsure of look or UX on the way reports "mockups ready" with links, and you ask the same way. *Why:* the tour inside the application, the hint strips and Learn, Play and Build were built around 2026-12-10 and removed on 2026-12-16.

**Own code first.** Prefer the project's own code over a third-party library: a worker may propose a library with its trade-off, but what can reasonably be built is built ([engineering rules](https://github.com/SMB-M87/Kinetra/wiki/Work-agent-guide#engineering-rules)). Example: the UI kit is built in Kinetra, not taken from Dear ImGui.

## 3. Start a worker

1. **Claim the issue yourself** before the worker starts ([claiming](https://github.com/SMB-M87/Kinetra/wiki/Work-github#claiming-an-issue)): label it `now`, take `next` and `later` off, dispatch `project-sync` (`gh api -X POST repos/SMB-M87/Kinetra/actions/workflows/project-sync.yml/dispatches -f ref=main -f 'inputs[mode]=sync'`). No label or milestone change starts it by itself (#435): after any round of them, at a release too, dispatch it once, at the end. The brief tells the worker to skip its claim step and to write only `Closes #<its own issue>`.
2. **Shape the issue** into the headings of the *Worker task* form ([worker-brief.yml](../../../.github/ISSUE_TEMPLATE/worker-brief.yml)): goal, scope, out of scope, done when, size and verification, with what was decided. Write a new issue in them, or add the missing headings to an existing one: the issue carries the task, so the brief need not.
   Write the **short brief** ([the form and an example](brief-template.md#the-brief)): one `/worker` line with repository, issue, branch, small task or plan first, the verification block and your session id, and a second line only for what differs from the [worker skill](../worker/SKILL.md). Write it straight into the `create_session` call; never print a brief in your context before you send it.
   **One issue, one pull request** (SMB-M87/Kinetra#446): an issue is split into steps only where [the Git rules](https://github.com/SMB-M87/Kinetra/wiki/Work-agent-guide#git) allow a stack. For a task whose plan has such steps, one pull request each, send a **manager brief** instead ([the form](brief-template.md#the-manager-brief)): the manager runs each step in a subagent, so no context grows across steps and no step pays a session's start-up. A one-PR task keeps one worker.
3. Start the worker session with it (`create_session` in Claude Code remote sessions), in the repository that holds most of the change, with the `model` and `effort` the user chose for workers (step 7.4). Without such a choice, leave the model unset and set `effort` by [the level](brief-template.md#the-brief): `low` or `medium` for docs and small fixes, `medium` for a code step from a plan, `high` for a plan, a design choice or a hard bug.
4. Note the worker in the sprint log: number, session, issue, start time.

Only start as many **workstreams** as step 9 allows.

## 4. Plan, go, review

```mermaid
stateDiagram-v2
    [*] --> Claimed
    Claimed --> Planning: brief sent
    Planning --> WaitingForGo: reports plan ready, ends its turn
    WaitingForGo --> Building: orchestrator replies go, with points
    Claimed --> Building: small task, no plan needed
    Building --> Checking: Targeted, reports PR opened, starts the check subagent
    Checking --> Building: check pushes tests and findings, worker fixes them
    Building --> Mergeable: Targeted, no blocking point open, CI green
    Building --> Testing: Full, reports PR opened, starts the tester
    Testing --> Building: tester pushes tests, worker fixes findings
    Building --> InReview: findings fixed, starts the reviewer
    InReview --> Building: reviewer says changes, fixed in new commits
    InReview --> Mergeable: reviewer approves, CI green, the worker reports it
    Building --> Merged: docs-only, CI green, the worker merges
    Building --> Blocked: reports blocked or CI red twice
    Blocked --> Building: orchestrator unblocks
    Mergeable --> Merged: orchestrator merges with merge_pr.py
    Merged --> [*]: archived, cost recorded
```

*Takeaway:* a worker reports at five moments (plan ready, PR opened, CI red twice, blocked, merged), and every other step waits for the orchestrator.

1. **Plan go.** For a large redesign the worker opens a plan-first draft pull request, reports "plan ready" and **ends its turn**. Messages reach a session only at the end of its turn, so a worker that works on misses your points and costs a review round. Reply "go" with your points, or the changes.
2. **The worker has its code checked by risk level** (decided with the user on 2026-12-18, SMB-M87/Kinetra#431). The level of the pull request (Lab: the `Level:` line of `tools/verify/verify_impact.py`; Kinetra: the verify skill's step-2 table, without the row for a branch's last verification) stands in its *Verification* as `Risk level: <level> (<source>)`; the worker may raise it, never lower it ([worker skill](../worker/SKILL.md#how-you-work)).
   - *Targeted:* one fresh check subagent of the worker, with the [check prompt](brief-template.md#the-check-prompt), tests and then reviews in the worker's checkout ([tester skill](../tester/SKILL.md#targeted-test-then-review)). Only a blocking point gets a second check. When it sees a risk the paths do not show, it returns `raise to Full: <why>`.
   - *Full:* first a fresh tester subagent of the worker, with the [tester prompt](brief-template.md#the-tester-prompt), in the worker's checkout and build tree (decided with the user on 2026-12-26, SMB-M87/Kinetra#955): tests from someone who did not write the code, on the worker's branch, with the findings fixed by the worker before the review. Then the reviewer (decided with the user on 2026-12-10, SMB-M87/Kinetra#289): the worker starts a reviewer session (`create_session`), once those fixes are pushed and without waiting for CI, as the [worker skill](../worker/SKILL.md#how-you-work) says: SMB-M87/Kinetra-Lab as its source, checked with `get_session`, a prompt with context, and a subagent review after about 10 minutes of silence ([reviewer mode](../pr-review/SKILL.md#reviewer-mode): the diff, the worker's verification block as the build evidence, no build of its own, the review on the pull request, one line `approve` or `changes: …` to the worker; [pitfalls](pitfalls.md#reviews-and-ui)).
   - *Both:* the check reads the goals of the issue, the [review checklist](../pr-review/checklist.md), and for UI placement the layout in the code; the worker fixes findings in new commits. You start no checks, testers or reviewers and read no diffs: you hear only `CI green on <sha>, approved`.
   - *The sprint log records each check by kind,* for the first ten pull requests of each kind, as the figure for the retro of v0.3.0: at Targeted the worker's `Check: Targeted, <k> tokens (Agent total), <n> findings` line from *Review notes*; at Full the worker's `Tester: <k> tokens (Agent total), <n> findings` line and the reviewer's cost and findings. Post the first Targeted and the first Full pull request under the new rules as a comment on SMB-M87/Kinetra#431.
3. **Docs PRs merge themselves.** A docs-only pull request (CI's notice *Build and tests skipped*; a train step skips the builds without it) gets no reviewer: the worker merges it once CI is green and reports `merged #<n>`. When its permission check refuses, it reports `CI green on <sha>, docs-only`, and you merge without a review (step 5).
4. **Interrupting a worker:** read its usage with `get_session` first, because the counter restarts with the next turn.
5. **CI red twice:** read the log yourself, then tell the worker what to try, or move the issue back to `next` and dispatch `project-sync`.

## 5. Merge: alone or by train

```mermaid
flowchart LR
    P1["Related pull requests: one concept,<br/>a stack, or the same files"] --> I["integration/&lt;concept&gt;<br/>light checks per step,<br/>full CI after its merge"]
    I -->|"the train's pull request:<br/>reads the last full CI run"| M[main]
    P2[Independent pull requests] -->|green on their own head| M
```

*Takeaway:* related work rides one train, with a full CI run after every step; independent work merges on its own.

1. **Merge train** when two or more workers work on tasks that depend on each other, or a stack touches the same files: each approved pull request, a *train step*, merges into `integration/<concept>`, and every such merge runs the full CI on the branch, which the train's own pull request into `main` reads when it holds the same files, and else runs itself (decided with the user on 2026-12-22 and 2026-12-26, SMB-M87/Kinetra#741 and SMB-M87/Kinetra#955):
   - **A train step** gets only CI's light checks, under the gate `checks (train step)`. Its worker verifies locally, and that run in *Verification* is the build evidence the tester and the reviewer read instead of CI.
   - **After a step's merge**, whoever merged it reads the gate `checks (train)` on the branch's head once that run ends. It blocks no merge into the branch; a red one is repaired in the next step.
   - **Open the train's pull request** once its last step has merged: every step that merges while it is open cancels its run and starts a new one, but never the branch's own run.
   - **A train step moved to `main`**, also by GitHub when its integration branch is deleted, has no build on its head: `merge_pr.py` refuses it until its worker merges `main` in and pushes. Never merge it another way: GitHub misses the required `checks` too, but an admin can bypass that.
2. **Everything else** merges alone.
3. The [merge rule](https://github.com/SMB-M87/Kinetra/wiki/Work-agent-guide#git) always holds: merge commit, never squash; required checks green on the current head (for a train step its light checks); no conflict; threads resolved; prerequisites merged; Kinetra before Lab; stacks bottom-up; no merge on a red `main` but its repair, docs-only (not a train step) or pointer-only.
4. **Merge in one step** with [merge_pr.py](https://github.com/SMB-M87/Kinetra/wiki/Tools#merge_prpy) when the worker reports `CI green on <sha>`: one `get_session` with the worker's id for its usage, then `python3 tools/merge_pr.py --repo <owner>/<repo> --pr <n> --sha <sha> --session <worker id> --written <output_tokens> --read <input+cache tokens> --usd <cost_usd> --model <family of its configured_model> --at <time of the call>`, plus `--role manager` when that session is a manager (default `worker`). It checks the head and its checks, refuses while `main` is red (the watch's issue is open) unless the pull request is its repair, docs-only (not a train step) or pointer-only, fills the worker's effort line, merges with a merge commit and prints one line. For a Lab pull request, run Kinetra's copy (`external/Kinetra/tools/merge_pr.py`).
   - **One merge into `main` after another** waits for `main`'s own CI: add `--after-main`. It merges once every check on the head of `main` has ended well, and otherwise merges nothing and names the red check or what did not finish. A repair of a red `main` merges without it.
   - **After a merge into `main`**, `python3 tools/merge_pr.py --repo <owner>/<repo> --report-main <merge sha>` waits for that commit's CI and prints the tally, each red check with its link and the open watch issue; act on red at once.
   - Both wait up to `--main-wait` seconds (7200): run them in the background. They replace the scripts `after_main.sh` and `watch_main.sh` of the v0.3.0 handovers (SMB-M87/Kinetra#974).
5. **Dependabot's pull requests** (the weekly `ci(deps): …` update of the Actions) you merge yourself once CI is green on their head: `python3 tools/merge_pr.py --repo <owner>/<repo> --pr <n> --sha <sha>`, without `--session`. No worker, no review and no effort line; the `Record` check skips them ([Dependabot](https://github.com/SMB-M87/Kinetra/wiki/Work-github#dependabot), decided with the user on 2026-12-11).
6. After every merge, check the open pull requests for `mergeable_state: dirty`: a conflicted pull request runs no CI at all. The worker merges `origin/main` in.
7. **Smart CI:** heavy suites (`soak`, `slow`) run periodically or once per train, not on every push; workers verify locally before they push.

## 6. Close a worker

1. Archive sessions in one `Agent` subagent per batch on the haiku model, never one call at a time in your own context (SMB-M87/Kinetra#554): a manager archives nothing. Archive the worker session once its pull request has merged and it has posted its writer's line on it (`Writer: …`, SMB-M87/Kinetra#439), or reported the writer late. The writers' `Agent` totals in those lines give the sprint log the writer's median cost.
2. Record in the sprint log: cost in dollars, duration, CI rounds, rework after review. A worker's own `get_session` shows no usage, so its pull request description ends with the placeholder `Effort: counted by the orchestrator at the merge`. `merge_pr.py` replaces it with the worker's [effort line](https://github.com/SMB-M87/Kinetra/wiki/Work-usage#the-effort-line) and its [usage block](https://github.com/SMB-M87/Kinetra/wiki/Work-usage#the-usage-ledger) at the merge (step 5); call `get_session` only then. No separate comment: the cost reaches the wiki's history page with the merge. Add the numbers up in the sprint log.
3. Copy its pull request's *Release video* (what to film, with which seed, and why it explains something) into the **shot list** in the release issue, under its lab and with a priority (step 8). A pull request without the section has nothing to film: nothing to copy.
4. Copy its "For the next worker" notes into [pitfalls.md](pitfalls.md) when they hold a general lesson (step 10).
5. Tell the user in 2–3 lines what to try now.

## 7. Track the course

1. Post an update in the sprint issue after every substantial delivery: a merged visible pull request, a closed issue, a measurement batch. Each update lists **what waits on the user** and which issues it holds back (step 2), so the user sees what an answer releases. An update or a handover records what the user decided or asked as the decision, the option chosen, its date and link, in English and in your own reading; never the user's sentence or form answer as typed (SMB-M87/Kinetra#650).
2. **React to reports, not to the clock** (SMB-M87/Kinetra#448): every turn reads your whole context again, and orchestrators were 13.5% of the ledger's cost on 2026-12-18. A worker's report wakes you, so the reports are your check-ins. What a check-in did goes to its moment:
   - **At a merge:** the open pull requests that went `dirty`, and the open Dependabot pull requests (`is:pr is:open author:app/dependabot`) to merge (step 5).
   - **At a report or a merge:** the rate-limit status (step 9), progress against the epic, cost and risks. A small deviation you correct and note in the log; a large one is a course change, so ask the user (step 2).
   - **The reports you get** from a worker or a manager: plan ready, one line per closed issue, blocked, and done ([worker skill](../worker/SKILL.md#how-you-manage)); a report per step costs as much as one per issue.
   - **A safety net:** one `send_later` about every 2 hours, which looks only for a worker that went silent (`list_sessions` with `children`, its `status_bucket`). It skips its check when every running session reported in the last 30 minutes (it found nothing in 2 of 2 firings on 2026-12-19, SMB-M87/Kinetra#554). A trial: the retro (step 11) counts how often it found what no report brought, and sets the interval.
3. Long measurement batches run as an Actions workflow with artifacts, not in a worker container that measures for hours.
4. **One orchestrator per epic, and a hand-over as a habit** (set by the user on 2026-12-11, SMB-M87/Kinetra-Lab#699). Hand over at an epic's end, when your context reaches about **340k tokens**, before the automatic compaction at 367k of a 400k window (raised from 230k–300k by the user on 2026-12-18, SMB-M87/Kinetra-Lab#699), or whenever the user asks for it. When a merge or a form is in flight, finish it first. Then:
   1. Write a **handover** comment in the sprint log: the decisions, the state, the running managers and workers that report to you with their session ids, and the rules learned. Archive the sprint's idle sessions through your small subagent (step 6), found with `list_sessions` by `parent_session_id`, from your own id and every id in the handover you received, down through their children: those whose work is done, never a manager, worker or reviewer that waits on an event (63 idle sessions stood open on 2026-12-25, SMB-M87/Kinetra#955).
   2. **Start the next orchestrator yourself** with `create_session` and a short prompt: "Run the `orchestrate` skill for vX.Y.Z. Read the handover <link> first (only that comment). You take over from <your session id>. Send each running manager and worker in it one line with your session id; restart none. Workers: model <model>, effort <effort>." The **model and effort** of the next orchestrator, and those of its workers, come from the user: set them in the `create_session` call and carry the workers' choice in the prompt. When you do not know them, ask them in the limit form before you stop (step 9).
   3. Cancel your own safety-net reminder, ask the limit form once more (step 9) and stop, as at the hand-over in step 9.

   **The lineage limit:** `get_session` without an id returns `lineage: {depth, limit}`, and a session at its limit cannot create sessions. A chain needs room below it: an orchestrator at depth *d* starts workers at *d*+1, and they start reviewers at *d*+2. So before you start a successor, check that it would still have that room (*d*+3 ≤ limit). If not, hand over to a fresh session started higher up instead of deeper: ask the session that started you (`send_message` to `@parent`) to start it, or, without one, ask the user in the hand-over form. A manager near the limit does the same: it reports `blocked: lineage <depth>/<limit>` and lets the orchestrator start the step sessions.

   The new orchestrator reads only the handover, and sends each running manager and worker it lists one line with its own session id; a manager's step sessions keep reporting to their manager. **It restarts none: they go on** (decided with the user on 2026-12-26, SMB-M87/Kinetra#955): a manager hands over only when its own context is full. *Why:* one handover restarted 11 running sessions, and each read its plan and state again; the v0.3.0 retro counts again.
5. **Every post you make** on GitHub ends with the [effort line](https://github.com/SMB-M87/Kinetra/wiki/Work-usage#the-effort-line) of your own session and, under it, its hidden [usage block](https://github.com/SMB-M87/Kinetra/wiki/Work-usage#the-usage-ledger). They end your text: write no `---` and no *Generated by* footer, because the posting tool adds its own.

## 8. Previews and the release

```mermaid
flowchart TD
    M["Work goes on: epics finish"] --> Q["You propose a preview, in a form"]
    Q -->|no go yet| M
    Q -->|"the user says go"| P["Preview v0.(N-1).x: a public release,<br/>the last official version improved"]
    P --> R["The user plays and roasts it,<br/>when the user has time"]
    P -.->|"the sprint does not wait"| M
    R -->|large faults| Q
    R -->|good| F["Feedback becomes issues,<br/>the next goal is re-ranked"]
    F --> M
    F -->|every epic approved| V["vX.Y.0 = the last preview<br/>+ the final feedback"]
```

*Takeaway:* only `vX.Y.0` is official; a preview is published only when the user says go on your proposal, the sprint never waits for a review, and the version is the last preview plus its feedback.

1. **Number the previews on the previous version.** While v0.3.0 is made they are v0.2.1, v0.2.2 and on, v0.2.11 if that is what it takes. A new sprint gets a new minor number.
2. **The user decides when a preview is published** (set by the user on 2026-12-16, SMB-M87/Kinetra-Lab#699). You may **propose** a preview at any time, for instance when an epic is done, in a form; you tag only after the user says go on that proposal. A finished epic is no reason to stop or to wait. **The sprint does not wait for the user's review:** without a go, and while a published preview is unreviewed, carry on with work in other directions; what builds on the preview waits (step 2). *Why:* two previews (v0.2.2, v0.2.3) went out while the user had no time to review them, and the sprint stood still. The release says it is not official and lists what changed since the previous preview. A broken preview is rebuilt under the same number.
   - **Asking for the user's judgement without a preview** (decided with the user on 2026-12-18, SMB-M87/Kinetra-Lab#1013): in the form, ask the user to open [smb-m87.github.io/Kinetra-Lab](https://smb-m87.github.io/Kinetra-Lab/), whose root shows the web build of `main`'s newest merge with its commit on the page, and name **at most three things to test** there, each with where to look, so that the feedback is small and aimed. Give the commit the page must show; the page follows a merge about 20 minutes later, once its CI run completed. Meanwhile the direction it judges pauses (step 2).
3. **Ask the limit** in the same form round: the percentage used of the weekly limit, into the sprint log (step 9).
4. **Run the review loop** in the preview's discussion, which the release workflow opens:

```mermaid
flowchart LR
    T["Tag, after the user's go"] --> D[Release and its discussion]
    D --> A["release-review: a fresh session<br/>tries it and posts its review"]
    D --> U["The user's roast: posted by the user,<br/>or by you in your own English reading, marked so"]
    A --> O[You]
    U --> O
    O --> I[Issues]
    O --> B[Priorities on the board]
    O --> S["Sprint changes: a course change,<br/>so a form to the user"]
```

*Takeaway:* the agent's review and the user's roast meet in one discussion, and you turn both into issues, priorities and, with the user's yes, sprint changes.

5. **Release `vX.Y.0`** once the user has approved every epic: the last preview plus the final feedback, with its videos and social media texts, as a draft release. The user publishes it.
   - **Before the tag, the newcomer test.** A fresh session runs `release-review draft`, which answers Lab's fixed questions about Evo from the release's text, the explain cards and the READMEs alone ([the newcomer test](../release-review/SKILL.md#the-newcomer-test)). Every gap it names is closed by a pull request, or filed as an issue and named in the version's text, before you ask the user for the tag (SMB-M87/Kinetra-Lab#790).
   - **A scrub round, once per version per repository** (decided with the user on 2026-12-22, SMB-M87/Kinetra#669): a worker reads the whole codebase and delivers ranked issues, no code; the first is SMB-M87/Kinetra#670, and the v0.3.0 retro weighs its cost against the issues that were taken up.
6. **Make the videos** from the shot list (step 6), in this order:

```mermaid
flowchart LR
    H["The user's human review,<br/>always before the version's video"] --> T["The version's video, in the draft release"]
    T --> U[The user reviews it]
    U --> Y[The user posts it on YouTube]
    Y --> L[You put the link in]
    L --> S["All shorts and texts for X and YouTube,<br/>in the draft; no .srt files"]
    S --> G[The user posts them over time]
```

*Takeaway:* the version's video waits for the user's own review, the shorts wait for its link, and every post is the user's.

## 9. Usage limits: the most important rule

Work is always delivered and never cut off halfway, not a worker's and not yours. Stop too early rather than exceed a limit. The session shows only a status (`allowed`, `allowed_warning`), never a percentage, so you ask.

```mermaid
flowchart TD
    S{Rate limit status} -->|allowed| A[Up to 3 workstreams, plan ahead]
    S -->|"allowed_warning, or unsure"| Q["Ask the session starter in a form:<br/>% used of the weekly limit"]
    Q -->|"below 97% of the week"| B["Work goes on,<br/>new workers included"]
    Q -->|"97% of the week"| D["Finish what runs, post the hand-over, stop"]
```

*Takeaway:* one line, set by the user on 2026-12-09 (SMB-M87/Kinetra-Lab#699): below 97% of the weekly limit work goes on as usual; at 97% nothing new starts.

- **A workstream** is what the limit counts (decided with the user on 2026-12-18, SMB-M87/Kinetra#432): a manager, or a worker alone, with at most two worker sessions under it. Testers, reviewers and subagents do not count.
- **Ask only the weekly limit** (decided on 2026-12-18, SMB-M87/Kinetra#433): the 5-hour limit is not asked.

- Right after each answer, post the percentages in the sprint log as a `limit` [usage block](https://github.com/SMB-M87/Kinetra/wiki/Work-usage#the-usage-ledger); the wiki page *Usage* fits the ratio "% of the week per $" from these points.
- The percentage question is a form, never prose. Ask it also at every preview proposal (step 8), whatever the status.
- **Before a session stops**, yours or at the hand-over, ask the form once more and post the answer as a `limit` block (set by the user on 2026-12-09).
- **Finish** means: the worker commits, pushes, writes resume notes in its pull request or plan, and reports "stopped at a safe point".
- **Hand-over state:** every branch pushed, every pull request with notes, the sprint log updated with a last limit point, workers archived. You update the sprint log before you stop. At the hand-over to a next orchestrator (step 7.4), running managers and workers stay running, your safety-net reminder is cancelled, and the next orchestrator is started by you.
- **Notify at the hand-over:** when the session stops while the user may be away, send one push notification (step 2): one line under 200 characters with what to act on first.

## 10. Learn and adapt

```mermaid
flowchart TD
    L["After a delivery, a report or the retro:<br/>what cost too much, what went well?"] --> K{Kind of lesson}
    K -->|a lesson for workers| P[Add it to pitfalls.md yourself]
    K -->|recurring work| S["A new or better skill or brief template,<br/>through a pull request you review"]
    K -->|"your own boundaries: step 2, step 9,<br/>the merge rules, what goes to the user"| U["Ask the session starter in a form first,<br/>then a pull request"]
```

*Takeaway:* you improve the workers' lessons and the tools yourself; your own boundaries change only with the user.

- **Lessons become checks** (SMB-M87/Kinetra#433): a lesson a tool can check (`check_docs.py`, `check_record.py`, a test, a CI job) goes into the tool through a worker, and its pitfall or checklist line leaves the prose. Only what no tool can check is written down.
- **A rule arrives with its measurement and a moment to look again:** a new rule names the number it rests on and the retro that checks it; a rule without either is written as a trial. *Why:* the tester rule of 2026-12-17 changed on 2026-12-18, and each reversal costs a round through the skills.
- **The hand-over threshold** is a lesson too: at each hand-over, note in the sprint log your context size and the cost per tool call it gave (a `get_session` before and after a few calls). When cost per call grew too much before 340k, propose a lower threshold for step 7.4; the compaction at 367k caps it from above.

## 11. Retro

At the sprint's end, post a retro in the sprint issue: per worker the cost in dollars, duration, CI rounds and rework; what the release cost, as "a release costs X dollars and Y% of a week" next to the size the user set for it, the figure that sizes the next version; what worked; what cost too much; new pitfalls; and whether one worker per issue paid off. Bring the lessons into step 10.

Then look again: each rule whose retro is this one is kept, changed or dropped by its measurement, and the [pitfalls](pitfalls.md) and the [review checklist](../pr-review/checklist.md) are pruned: a line a tool now checks, or one no delivery of the sprint needed, goes. Both pages only shrink at a retro.
