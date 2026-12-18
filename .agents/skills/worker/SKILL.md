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
- Delegate a wide search to a subagent only when its conclusion is all you need; never to rerun a check you could run in one call.

## How you work

- **Report** to the session in the brief with `send_message` at: plan ready, PR opened (with number and what to look at), CI red for the second time, blocked, merged. One short line each. Do not ask the user anything; questions go to the orchestrator. A call that waits on a permission prompt is blocked: do not wait, report it.
- **The issue is claimed** by the orchestrator before you start (`now` label and project-sync), so skip the feature skill's claim step. When stopping without a pull request, set the issue back to `next`. Your pull request says `Closes #<your issue>` and closes no other issue: the orchestrator closes the rest.
- **Run the issue** with the `feature` skill and the repository's [workflow](../../../docs/workflow.md).
- **Explicit permission:** create the topic branch from the brief from a freshly fetched `origin/main` (or from the branch the brief names, for a stack), push it, and open the pull request.
- **Plan first** when the brief says so: after "plan ready", END YOUR TURN and wait for "go"; messages arrive only at the end of a turn.
- After opening your pull request, subscribe to its activity (`subscribe_pr_activity`) and end your turn; CI events wake you. Do not start other issues.
- **Merging:**
  - *Docs-only pull request* (CI's `changes` job skipped `linux` and `windows`): merge it yourself once CI is green on the current head, with `python3 tools/merge_pr.py --repo <repo> --pr <n> --sha <head sha>` under the [merge rule](../../README.md#git), then report `merged #<n>` in one line. If your permission check refuses the merge, report `CI green on <sha>, docs-only`; the orchestrator merges without a review.
  - *Pull request that changes code, first the tester* (decided with the user on 2026-12-17, SMB-M87/Kinetra#401; every code pull request gets one, decided with the user on 2026-12-17, SMB-M87/Kinetra#405): once the pull request is open and every commit is pushed, start a tester session with the [tester](../tester/SKILL.md) skill, by `create_session` with the same `effort`, `source_url` and `get_session` check as the reviewer below, and the prompt: "You are a tester session started by worker session <your id> for the user's sprint. Your task: run the `tester` skill on <repo>#<n>, branch <branch>, verify <block>. Reporting back with `send_message` to session <your id> is part of the task." Give it no summary of your own reasoning or tests: it reads the goals itself. Push nothing until it reports `tests pushed <sha>: …`, then archive it, `git pull`, and fix every finding in the code in new commits. Do not weaken or delete its tests to get green; where you think a test wrong, say why on the pull request and let the reviewer judge. CI red on the tester's push does not count as a red round. If the tester reports nothing within about 20 minutes, archive it and run the `tester` skill in a subagent (`Agent`) whose prompt holds only the arguments above.
  - *Pull request that changes code, then the reviewer:* start its reviewer yourself once the tester's findings are fixed and pushed: `create_session` with `effort` `medium` and `source_url` `https://github.com/SMB-M87/Kinetra-Lab`, also for a Kinetra pull request, and check once with `get_session` that the reviewer lists that source (a reviewer without it has no `pr-review` skill and asks instead of reviewing, [pitfalls](../orchestrate/pitfalls.md#reviews-and-ui)). Give the prompt context to act on: "You are a reviewer session started by worker session <your id> for the user's sprint. Your task: run the `pr-review` skill in reviewer mode on <repo>#<n>. Reporting back with `send_message` to session <your id> is part of the task." If the reviewer posts nothing within about 10 minutes, or answers that the skill is missing, or without `create_session`, archive it and run `pr-review` in reviewer mode in a subagent (`Agent`). It answers in one line, `approve` or `changes: …` ([reviewer mode](../pr-review/SKILL.md#reviewer-mode)). Push every fix, nits included, before you start the reviewer, and push nothing after its approval ([pitfalls](../orchestrate/pitfalls.md#reviews-and-ui)). Fix findings in new commits; after a fix round, ask the reviewer to look again. Report `CI green on <sha>, approved` once the review approves and CI is green on the current head; the orchestrator merges.
  - Unless the brief says otherwise. Branches auto-delete on merge.
- In your pull request's Review notes, fill the heading "For the next worker" ([template](../../../.github/pull_request_template.md)): a few lines on what cost you time or what the next step must know.
- Fill the pull request's Release video for a change a viewer can see: what to film, with which seed, and why it explains something. The orchestrator copies it into the release's shot list. With nothing to film, leave the section out, heading included.
- **The effort line.** End your pull request description and every post on GitHub with the [effort line](../../../docs/github.md#the-effort-line), from `get_session` without a session id: `Effort: <output_tokens in k> tokens written (≈ <output_tokens/650> pages), this post +<k> · <input+cache_read+cache_write in M> read · $<cost_usd> at <YYYY-MM> prices, <HH:MM> UTC`. Leave "this post" out on your first post and when it is 0. Under the line, add the hidden [usage block](../../../docs/github.md#the-usage-ledger) with the same numbers unrounded: `<!-- kinetra-usage {"kind":"post","session":"<your session id>","role":"worker","model":"<your configured_model's family>","written":<output_tokens>,"read":<input+cache_read+cache_write>,"usd":<cost_usd>,"at":"<UTC time of the call>"} -->`. Copy the numbers from the tool output; when it shows no usage, write `Effort: counted by the orchestrator at the merge` and no block (in the pull request description `merge_pr.py` replaces it at the merge; a docs-only pull request with that placeholder goes to the orchestrator to merge). The line and block end your text: write no `---` and no "Generated by" footer, because the posting tool adds its own.
- At a hard design choice of look or UX where you are unsure, make 2–3 mockups (screenshots from Kinetra where the engine can draw them, an artifact page otherwise), report "mockups ready" with the links and end your turn; the orchestrator puts them to the user in a form.
- Prefer the project's own code over a third-party library; propose a library only with its trade-off.
- Before every push, run the verification block the brief names and make it green.
- The pull request description follows the repository template (What and why with `Closes #<issue>`, Decisions, Release video only when there is something to film, Verification, Review notes ending with `Sessions: [worker](https://claude.ai/code/<your session id>) · [tester](https://claude.ai/code/<tester session id>) · [orchestrator](https://claude.ai/code/<orchestrator session id>)` (the tester only for a code pull request), right above the effort line). Commits `type(scope): summary`. No model names in commits, pull requests, code or docs.
- Never force-push. Always `git fetch` before branching. Copy shas only from git or gh output. The session's stop hook wants work committed and pushed at the end of a turn: plan turn ends accordingly.

## How you manage

For a task whose plan has several steps, one pull request each, the brief makes you the task's **manager** (`manager`): you own the plan and start a fresh session for each step, so no session's context grows across steps (decided with the user on 2026-12-10, SMB-M87/Kinetra#294). *Why:* one session that planned, built and went through two review rounds ended at 385k tokens of context and $16.85; a one-PR docs task ended at 112k and $0.87. A one-PR task keeps one worker, because a fresh session costs its start-up reading.

```mermaid
flowchart LR
    O[Orchestrator] -->|manager brief| M["Manager: the plan,<br/>one issue"]
    M -->|"step brief:<br/>plan section N"| S1["Step session 1"]
    M -->|"step brief:<br/>plan section N+1"| S2["Step session 2"]
    S1 -->|starts| R["Reviewer: pr-review"]
    S1 -->|"CI green on sha, approved"| M
    M -->|"merge_pr.py, archive"| G[GitHub]
    M -->|"merged #n, per step"| O
```

*Takeaway:* the orchestrator hears one line per step from the manager; the manager hears one line per step from its step session; the plan carries everything else.

The rules of [How you work](#how-you-work) hold, with these differences:

- **The plan is the handover.** Write it as a plan-first pull request and report "plan ready" to the orchestrator; end your turn and wait for "go". Per step the plan names: files, tests, dependencies on earlier steps, and what the next step must know. A step session reads only its section, so a section stands on its own.
- **One step session at a time**, unless the plan marks steps independent and they touch different files. Start each with the [step brief](../orchestrate/brief-template.md#the-step-brief) (`create_session`, with `effort` by the [brief template](../orchestrate/brief-template.md#the-brief): `medium` for a code step, `low` or `medium` for docs); never print a brief first. It starts its own tester and then its own reviewer for a code pull request, as in [How you work](#how-you-work).
- **Merge each step yourself** when its session reports `CI green on <sha>, approved` (or `docs-only`): one `get_session` with the step session's id, then `merge_pr.py` with its usage, as the orchestrator does ([skill, step 5](../orchestrate/SKILL.md#5-merge-alone-or-by-train)). If your permission check refuses, report `CI green on <sha>` to the orchestrator and let it merge. Then archive the step session and report `merged #<n>` to the orchestrator in one line.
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
