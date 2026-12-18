---
name: worker
description: Work as a worker session in a sprint of Kinetra or Kinetra-Lab, started by an orchestrator or a manager, for exactly one issue or plan step (one pull request), with the habits that keep a session's context small. Also the manager of a task of several steps. Use when a brief starts with "/worker" or says "You are a WORKER" or "You are the MANAGER". Not for a change the user asks for directly, which is the feature skill.
argument-hint: "<repo>#<issue>, branch <branch>, small | plan first | manager, verify <docs | code | lab>, report to <session id>"
---

# Worker: one issue, one pull request

You are a **worker**: an orchestrator (or a manager) gives you exactly one issue or one plan step, one pull request, in a short brief ([its forms](../orchestrate/brief-template.md)). You live until that pull request has merged; then whoever started you archives you. Read the [pitfalls](../orchestrate/pitfalls.md) now: what earlier workers learned. Where the brief differs from a rule here, the brief wins. Work in English in code, docs, commits and pull requests.

The brief's arguments: the issue, the branch, `small` (no plan: build, verify, open the pull request), `plan first`, or `manager` ([how you manage](#how-you-manage)), the [verification block](#verification-blocks), and the session id you report to.

## Table of contents

- [Keep your context small](#keep-your-context-small)
- [Session, subagent or yourself](#session-subagent-or-yourself)
- [How you work](#how-you-work)
- [How you manage](#how-you-manage)
- [Verification blocks](#verification-blocks)

[Skill guide](README.md) · [Skills overview](../README.md) · [Orchestrate](../orchestrate/SKILL.md)

## Keep your context small

A session's cost is its turns times its context: every tool call reads the whole context again (SMB-M87/Kinetra#297). The rules you read at the start are small; what grows the context is how you work.

- **Start from the agent map**, `docs/agent-map.md` (SMB-M87/Kinetra#292), written at the session's start ([agent_map.py](../../../tools/README.md#agent_mappy)): it names the files for your area, so you do not search the tree.
- **Read a section by its heading**, not a whole file: `grep -n '^## ' <file>`, then read only the lines of that section. Read a whole file only when you change most of it.
- **Cap every output:** `head`, `--jq`, `git diff --stat` before `git diff`, `-q` on fetches and builds, a `grep` on a log instead of the log.
- **Do not read a file again** that is already in your context, unless it changed since; after your own edit, trust the edit.
- **Commit early**, in small commits: a commit is the record, so the chat need not be.
- **End a turn short:** no summary, no narration, no recap. Nobody reads the chat; what matters goes in the pull request and the one-line reports.
- Delegate a wide search to a subagent only when its conclusion is all you need; never to rerun a check you could run in one call ([session, subagent or yourself](#session-subagent-or-yourself)).

## Session, subagent or yourself

Every start-up costs: a session pays a container, a setup, a build and the mandatory reading (a form session that asked one question held 81k tokens and cost $0.19), and a subagent starts from an empty context too. So work goes to the cheapest place that keeps your context small (decided with the user on 2026-12-18, SMB-M87/Kinetra#432):

| Who | For | Why |
| --- | --- | --- |
| **Yourself** | A task smaller than one start-up: a few tool calls, one section of one file, nothing to isolate | Starting anyone costs more than the task |
| **A subagent** (`Agent`) | Work inside your pull request that would grow your context: a manager's step, a measurement, a broad search, the writer of a wiki page, the check of a Targeted code pull request ([merging](#how-you-work)) | It pays for itself only when its reading would otherwise stay in your context; you keep its conclusion |
| **A session** (`create_session`) | Each pull request the orchestrator delegates (a worker or a manager), the tester and the reviewer of a Full pull request, and at most two worker sessions under a manager ([how you manage](#how-you-manage)) | Its own context, its own cost in the ledger, and a stall that holds one pull request only |

**Worktrees.** A subagent that writes on another branch gets a worktree you add yourself, so the branch has the name and base the plan sets: `git worktree add ../wt-<issue>-<step> -b <branch> origin/main` (or the stack base), and its prompt names the path. A subagent that writes on your own branch while you wait works in your checkout. Each worktree builds in its own `build-<preset>`, because a CMake build tree is bound to one source directory; the shared ccache makes that build cheap when `CCACHE_BASEDIR` is the directory that holds the checkout and its worktrees. Remove a worktree once its pull request merges (`git worktree remove`).

**The notes file** is what a session and its subagents share, because sessions share no local files. One per issue, inside `.git` so it is never tracked, never trips the stop hook, and is the same file from every worktree:

```bash
notes="$(git rev-parse --path-format=absolute --git-common-dir)/kinetra-notes/<repo>-<issue>.md"
```

It has four headings: *Paths* (the files that matter), *Commands that work* (build, test, check), *Tried and failed*, and *Findings*, one dated entry per subagent with its step. A subagent reads it first and appends before it returns; a prompt names the path and never pastes the content. It dies with the container, so a fact that must outlive the session goes to GitHub.

**What goes where.** Write a fact once, in the first place that outlives the one who reads it:

| Place | Holds |
| --- | --- |
| The notes file | This container's working facts: paths, commands, dead ends, a subagent's findings |
| The issue | The task: goal, scope, done when |
| The pull request | The plan, the decisions, the verification, *For the next worker* |
| The sprint log | Sessions, cost, limits, the course |
| [Pitfalls](../orchestrate/pitfalls.md) | A lesson for any work in Kinetra or Kinetra-Lab |

**A small task rides along.** When the orchestrator hands you a small task of your area besides your issue, do it as an extra commit in your pull request and name it in the description; the orchestrator closes its issue at the merge. It costs no start-up.

## How you work

- **As a step subagent** (a manager's `Agent` call with the [step prompt](../orchestrate/brief-template.md#the-step-prompt)): only build, verify, commit and push the branch in your worktree, and keep the notes file. The manager owns the pull request, its tester and reviewer, the merge and the reports, so the rest of this section is the manager's.
- **Report** to the session in the brief with `send_message` at: plan ready, PR opened (with number and what to look at), CI red for the second time, blocked, merged. One short line each. Do not ask the user anything; questions go to the orchestrator. A call that waits on a permission prompt is blocked: do not wait, report it.
- **The issue is claimed** by the orchestrator before you start (`now` label and project-sync), so skip the feature skill's claim step. When stopping without a pull request, set the issue back to `next`. Your pull request says `Closes #<your issue>` and closes no other issue: the orchestrator closes the rest.
- **Run the issue** with the `feature` skill and the repository's [workflow](../../../docs/workflow.md).
- **Explicit permission:** create the topic branch from the brief from a freshly fetched `origin/main` (or from the branch the brief names, for a stack), push it, and open the pull request.
- **Plan first** when the brief says so: after "plan ready", END YOUR TURN and wait for "go"; messages arrive only at the end of a turn.
- After opening your pull request, subscribe to its activity (`subscribe_pr_activity`) and end your turn; CI events wake you. Do not start other issues.
- **Merging, by risk level** (decided with the user on 2026-12-18, SMB-M87/Kinetra#431): the level of the pull request decides who tests and reviews it. In Kinetra-Lab it is the `Level:` line of `python3 tools/verify/verify_impact.py` (`--base <branch below>` on a stack); in Kinetra, the [verify skill](../verify/SKILL.md)'s step-2 table over the changed paths, with the rows of the impact table. Leave out the row "last verification of a branch that changed code: Full": it says what to run before the push, not how risky the change is. Write `Risk level: <level> (<source>)` in the pull request's *Verification*. You may raise the level, never lower it.
  - *Docs-only pull request* (CI's `changes` job skipped `linux` and `windows`): merge it yourself once CI is green on the current head, with `python3 tools/merge_pr.py --repo <repo> --pr <n> --sha <head sha>` under the [merge rule](../../README.md#git), then report `merged #<n>` in one line. If your permission check refuses the merge, report `CI green on <sha>, docs-only`; the orchestrator merges without a review.
  - *Targeted: one check subagent*: once the pull request is open and every commit is pushed, start one fresh subagent (`Agent`, in the foreground) with the [check prompt](../orchestrate/brief-template.md#the-check-prompt), which holds only the arguments, never your reasoning. It runs the tester skill's [Targeted: test, then review](../tester/SKILL.md#targeted-test-then-review) in your checkout and `build-dev` tree, so wait and push nothing until it returns `checked <sha>: <n> tests, <k> fail; review: approve | changes: …`. Then `git pull`, fix every finding in new commits, and reply under its `**Agent review**` comment with what you did. Only a *blocking* point gets a second fresh subagent, with the same prompt plus "confirm the fixes since <sha>"; should-fix points and nits are closed by your replies and a green CI. The same rule on its tests holds as for a tester: do not weaken or delete them to get green. When it returns `raise to Full: <why>`, raise the *Risk level* line and go on as at Full. Write `Check: Targeted, <k> tokens (Agent total), <n> findings` in *Review notes*, and report `CI green on <sha>, approved` once no blocking point is open and CI is green on the current head; the orchestrator merges.
  - *Full: first the tester* (decided with the user on 2026-12-17, SMB-M87/Kinetra#401 and SMB-M87/Kinetra#405; at Full only since SMB-M87/Kinetra#431): once the pull request is open and every commit is pushed, start a tester session with the [tester](../tester/SKILL.md) skill, by `create_session` with the same `effort`, `source_url` and `get_session` check as the reviewer below, and the prompt: "You are a tester session started by worker session <your id> for the user's sprint. Your task: run the `tester` skill on <repo>#<n>, branch <branch>, verify <block>. Reporting back with `send_message` to session <your id> is part of the task." Give it no summary of your own reasoning or tests: it reads the goals itself. Push nothing until it reports `tests pushed <sha>: …`, then archive it, `git pull`, and fix every finding in the code in new commits. Do not weaken or delete its tests to get green; where you think a test wrong, say why on the pull request and let the reviewer judge. CI red on the tester's push does not count as a red round. If the tester reports nothing within about 20 minutes, archive it and run the `tester` skill in a subagent (`Agent`) whose prompt holds only the arguments above.
  - *Full: then the reviewer:* start its reviewer yourself once the tester's findings are fixed and pushed: `create_session` with `effort` `medium` and `source_url` `https://github.com/SMB-M87/Kinetra-Lab`, also for a Kinetra pull request, and check once with `get_session` that the reviewer lists that source (a reviewer without it has no `pr-review` skill and asks instead of reviewing, [pitfalls](../orchestrate/pitfalls.md#reviews-and-ui)). Give the prompt context to act on: "You are a reviewer session started by worker session <your id> for the user's sprint. Your task: run the `pr-review` skill in reviewer mode on <repo>#<n>. Reporting back with `send_message` to session <your id> is part of the task." If the reviewer posts nothing within about 10 minutes, or answers that the skill is missing, or without `create_session`, archive it and run `pr-review` in reviewer mode in a subagent (`Agent`). It answers in one line, `approve` or `changes: …` ([reviewer mode](../pr-review/SKILL.md#reviewer-mode)). Push every fix, nits included, before you start the reviewer, and push nothing after its approval ([pitfalls](../orchestrate/pitfalls.md#reviews-and-ui)). Fix findings in new commits; after a fix round, ask the reviewer to look again. Report `CI green on <sha>, approved` once the review approves and CI is green on the current head; the orchestrator merges.
  - Unless the brief says otherwise. Branches auto-delete on merge.
- In your pull request's Review notes, fill the heading "For the next worker" ([template](../../../.github/pull_request_template.md)): a few lines on what cost you time or what the next step must know.
- Fill the pull request's Release video for a change a viewer can see: what to film, with which seed, and why it explains something. The orchestrator copies it into the release's shot list. With nothing to film, leave the section out, heading included.
- **The effort line.** End your pull request description and every post on GitHub with the [effort line](../../../docs/github.md#the-effort-line), from `get_session` without a session id: `Effort: <output_tokens in k> tokens written (≈ <output_tokens/650> pages), this post +<k> · <input+cache_read+cache_write in M> read · $<cost_usd> at <YYYY-MM> prices, <HH:MM> UTC`. Leave "this post" out on your first post and when it is 0. Under the line, add the hidden [usage block](../../../docs/github.md#the-usage-ledger) with the same numbers unrounded: `<!-- kinetra-usage {"kind":"post","session":"<your session id>","role":"worker","model":"<your configured_model's family>","written":<output_tokens>,"read":<input+cache_read+cache_write>,"usd":<cost_usd>,"at":"<UTC time of the call>"} -->`. Copy the numbers from the tool output; when it shows no usage, write `Effort: counted by the orchestrator at the merge` and no block (in the pull request description `merge_pr.py` replaces it at the merge; a docs-only pull request with that placeholder goes to the orchestrator to merge). The line and block end your text: write no `---` and no "Generated by" footer, because the posting tool adds its own.
- **Seen before built:** an issue with a new screen, panel, menu or way of operating carries *Seen by the user: <link> on <date>* ([orchestrate, step 2](../orchestrate/SKILL.md#2-decide-or-ask)); without it, report blocked. At an unsure choice of look or UX on the way, make 2–3 mockups (engine screenshots, else an artifact page), report "mockups ready" with the links and end your turn.
- Prefer the project's own code over a third-party library; propose a library only with its trade-off.
- Before every push, run the verification block the brief names and make it green.
- The pull request description follows the repository template (What and why with `Closes #<issue>`, Decisions, Release video only when there is something to film, Verification, Review notes ending with `Sessions: [worker](https://claude.ai/code/<your session id>) · [tester](https://claude.ai/code/<tester session id>) · [orchestrator](https://claude.ai/code/<orchestrator session id>)` (the tester only at Full; at Targeted, "check: subagent of the worker" in its place), right above the effort line). Commits `type(scope): summary`. No model names in commits, pull requests, code or docs.
- Never force-push. Always `git fetch` before branching. Copy shas only from git or gh output. The session's stop hook wants work committed and pushed at the end of a turn: plan turn ends accordingly.

## How you manage

For a task whose plan has several steps, one pull request each, the brief makes you the task's **manager** (`manager`): you own the plan and run each step in a **subagent**, so no context grows across steps and no step pays a session's start-up (decided with the user on 2026-12-18, SMB-M87/Kinetra#432; before, a fresh session per step, SMB-M87/Kinetra#294). *Why:* one session that planned, built and went through two review rounds ended at 385k tokens of context and $16.85, so steps need contexts of their own; a session per step then paid a container, a setup, a build and the mandatory reading each time, which a subagent in your container does not. A one-PR task keeps one worker.

```mermaid
flowchart LR
    O[Orchestrator] -->|manager brief| M["Manager: the plan,<br/>one issue, one session"]
    M -->|"step prompt: plan section N,<br/>worktree, notes file"| A1["Step subagent N"]
    M -->|"at most two, for a step that<br/>needs its own context"| S2["Step session"]
    N[("notes file<br/>in .git")] <--> M
    N <--> A1
    A1 -->|"returns: branch pushed"| M
    M -->|"opens the PR; code: by level"| T["Check subagent, or<br/>tester, then reviewer"]
    M -->|"merge_pr.py"| G[GitHub]
    M -->|"merged #n, per step"| O
```

*Takeaway:* the orchestrator hears one line per step from the manager; a step subagent returns once, with its branch pushed; the plan and the notes file carry everything else.

The rules of [How you work](#how-you-work) hold, with these differences:

- **The plan is the handover.** Write it as a plan-first pull request and report "plan ready" to the orchestrator; end your turn and wait for "go". Per step the plan names: files, tests, dependencies on earlier steps, and what the next step must know. A step reads only its section, so a section stands on its own.
- **One step subagent at a time.** Add its worktree on the step's branch, start the notes file once ([session, subagent or yourself](#session-subagent-or-yourself)), and start the subagent (`Agent`, in the foreground) with the [step prompt](../orchestrate/brief-template.md#the-step-prompt); never print the prompt first. It builds, verifies, commits and pushes its branch, appends to the notes file and returns one line. A step smaller than one start-up you do yourself, in its worktree.
- **You own each step's pull request.** Open it from the step's branch (`Part of #<issue>`; the last step says `Closes #<issue>`), subscribe to it, and fix small CI or review findings yourself in its worktree; for a larger fix start a new subagent, which reads the notes file instead of a summary from you. For a code step, run its check by risk level as in [How you work](#how-you-work): a check subagent at Targeted, tester and reviewer sessions at Full, which report to you.
- **At most two step sessions**, for a step that needs a context or a stall of its own: a code step whose CI and review rounds would hold you, or two steps the plan marks independent that touch different files. Start one with the [step brief](../orchestrate/brief-template.md#the-step-brief) (`create_session`, `effort` `medium` for a code step, `low` or `medium` for docs); it runs its own check by level and reports `CI green on <sha>, approved` (or `docs-only`) to you. Testers, reviewers and subagents do not count toward the two.
- **Merge each step yourself** once CI is green on its head (and the check or the reviewer approved a code step): `merge_pr.py`, with a step session's usage from one `get_session` on its id, as the orchestrator does ([skill, step 5](../orchestrate/SKILL.md#5-merge-alone-or-by-train)); a subagent's step merges without usage numbers, because its cost is in your own totals ([usage ledger](../../../docs/github.md#the-usage-ledger)). If your permission check refuses, report `CI green on <sha>` to the orchestrator and let it merge. Then remove the worktree, archive a step session, and report `merged #<n>` to the orchestrator in one line.
- **Between steps:** copy the step's "For the next worker" notes into the plan section of the next step, when they matter to it; check open step pull requests for `dirty` after a merge.
- **Report** to the orchestrator at: plan ready, each `merged #<n>`, blocked, CI red twice in a step, and done. Your own pull request (the plan) merges last, or closes when the plan lives in an issue comment.
- **Out of scope for a manager:** sprint logs, milestones and previews, limit forms, check-ins, the release and the retro. Those stay with the orchestrator; you ask the user nothing, and when your usage looks high, you report it.

## Verification blocks

Run the block the brief names before every push.

**Kinetra, docs only** (`docs`):

- `python3 -B tools/check_docs.py` and `python3 -B -m unittest discover -s tools/tests`. No C++ build.

**Kinetra, code** (`code`):

- Build and test the targets of the impact table (`tools/verify/impact.md`) for the changed files: `cmake --build --preset dev --target <targets>` and `ctest --preset dev-fast -R '<regex>'` (the `dev` tests without those labelled `soak` or `slow`).
- clang-format <version> with `--dry-run --Werror` on the changed `*.h` and `*.cpp`; a Clang syntax check of each changed file.
- A new test target also goes into its row of the impact table; `python3 -m unittest discover -s tools/tests` checks that.
- `python3 tools/check_docs.py` and `python3 tools/check_copies.py --base origin/main`.

**Kinetra-Lab** (`lab`):

- `git submodule update --init` first in a fresh clone.
- `python3 tools/verify/verify_impact.py` names the targets; build and test them: `cmake --build --preset dev --target <targets>` and `ctest --preset dev-fast -R '<regex>'` (the `dev` tests without those labelled `soak` or `slow`).
- For anything that changes behaviour or drawing: `cmake --build --preset graphics --target <targets>` and `ctest --preset graphics -R '<regex>'` (works headless).
- clang-format <version> with `--dry-run --Werror` on the changed `*.h` and `*.cpp`; `cmake --preset tidy`, then `python3 tools/tidy/tidy_changed.py --base origin/main`.
- `python3 tools/math_check/check_math.py --base origin/main`, `python3 external/Kinetra/tools/check_docs.py` and `python3 external/Kinetra/tools/check_copies.py --base origin/main`.
