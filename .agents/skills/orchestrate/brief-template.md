# Worker brief template

The orchestrator sends each worker a **short brief** by reference: repository, issue, branch, small task or plan first, and only what differs from this page. The worker reads this page and the [pitfalls](pitfalls.md) in the repository itself, and follows [How you work](#how-you-work) as its rule set. *Why:* on 2026-12-09 every brief was printed and pasted again in the orchestrator's context, about 8k tokens per worker that each later tool call read again (SMB-M87/Kinetra#287). Keep one verification block, the one for the worker's repository. The [skill](SKILL.md) says when each part applies. A task of several steps gets a manager instead of one worker: [managing a multi-step task](#managing-a-multi-step-task).

## Table of contents

- [How the brief is used](#how-the-brief-is-used)
- [The brief](#the-brief)
- [Managing a multi-step task](#managing-a-multi-step-task)
- [Verification blocks](#verification-blocks)

[Instructions for agents](SKILL.md) · [Skill guide](README.md) · [Skills overview](../README.md)

## How the brief is used

```mermaid
flowchart LR
    O[Orchestrator] -->|"short brief: issue, branch,<br/>what differs"| W[Worker session]
    T[This template] -->|"read in the repository"| W
    P[pitfalls.md] -->|"read in the repository"| W
    W -->|For the next worker notes| P
```

*Takeaway:* the short brief carries the task and what differs; the template carries the rules and the pitfalls what earlier workers learned, and the worker reads both itself, so neither passes through the orchestrator's context.

## The brief

The orchestrator writes the short brief straight into `create_session`'s prompt; it never prints it first. Replace every `<placeholder>` and leave out a line that does not apply.

```markdown
You are a WORKER for <repo>'s <version> sprint, for orchestrator session <orchestrator session id> (report to it with send_message; a new orchestrator may take over and tell you its id).

Read first, and follow: `.agents/skills/orchestrate/brief-template.md` (the brief part "How you work" is your rule set; verification block "<block name>") and `.agents/skills/orchestrate/pitfalls.md`.

Your task: <repo>#<issue>. <What holds the details: the issue, a comment, a plan.> Branch `<branch>`. <Small task: no plan. | Plan first.> The issue is already claimed, so skip the claim step. Only `Closes #<issue>`.

<Only what differs from the template: a stack base, a decisions file, who merges, what is out of scope.>
```

**Example**, the brief that started SMB-M87/Kinetra#287:

```markdown
You are a WORKER for SMB-M87/Kinetra's v0.3.0 sprint, for orchestrator session session_01X7aQDEUfXsN9LhGmkBKrku (report to it with send_message; a new orchestrator may take over and tell you its id).

Read first, and follow: `.agents/skills/orchestrate/brief-template.md` (the brief part "How you work" is your rule set; verification block "Kinetra, docs only" plus a unittest for the new script) and `.agents/skills/orchestrate/pitfalls.md`.

Your task: SMB-M87/Kinetra#287. Read the whole issue; every measure in its table was decided with the user on 2026-12-10. Branch `docs/287-lean-orchestrator`. Small task: no plan. The issue is already claimed (label `now`, project-sync dispatched), so skip the claim step. Only `Closes #287`.

Differs from the template: this PR rewrites the template's own brief into the short form the issue describes. If any call waits on a permission prompt, don't wait: tell the orchestrator. Report "CI green on <sha>" when done; the orchestrator merges this one.
```

### How you work

You are a worker: an orchestrator session gives you exactly one issue or one step (one pull request) and has it reviewed. You live until that pull request has merged; then the orchestrator archives you. Work in English in code, docs, commits and pull requests. Where the brief differs from a rule below, the brief wins.

- **Report** to the orchestrator with `send_message` (the session id from the brief) at: plan ready, PR opened (with number and what to look at), CI red for the second time, blocked, merged. One short line each. Keep your chat terse: nobody reads it, so no summaries, no narration, no recap at a turn's end; what matters goes in the pull request and the reports. Do not ask the user anything; questions go to the orchestrator. A call that waits on a permission prompt is blocked: do not wait, report it.
- **The issue is claimed** by the orchestrator before you start (`now` label and project-sync), so skip the feature skill's claim step. When stopping without a pull request, set the issue back to `next`. Your pull request says `Closes #<your issue>` and closes no other issue: the orchestrator closes the rest.
- **Run the issue** with the `feature` skill and the repository's [workflow](../../../docs/workflow.md).
- **Explicit permission:** create the topic branch from the brief from a freshly fetched `origin/main` (or from the branch below, for a stack), push it, and open the pull request.
- **Plan first** when the brief says so: after "plan ready", END YOUR TURN and wait for the orchestrator's "go"; messages arrive only at the end of a turn. A small task has no plan: build, verify, open the pull request.
- After opening your pull request, subscribe to its activity (`subscribe_pr_activity`) and end your turn; CI events wake you. Do not start other issues.
- **Merging:**
  - *Docs-only pull request* (CI's `changes` job skipped `linux` and `windows`): merge it yourself once CI is green on the current head, with `python3 tools/merge_pr.py --repo <repo> --pr <n> --sha <head sha>` under the [merge rule](../../README.md#git), then report `merged #<n>` in one line. If your permission check refuses the merge, report `CI green on <sha>, docs-only`; the orchestrator merges without a review.
  - *Pull request that changes code:* start its reviewer yourself once the pull request is open: `create_session` with the prompt "Run the `pr-review` skill on <repo>#<n>: build and test, post your review on the pull request, then send session <your id> one line, `approve` or `changes: …`". Without `create_session`, run `pr-review` in a subagent (`Agent`). Fix findings in new commits; after a fix round, ask the reviewer to look again. Report `CI green on <sha>, approved` once the review approves and CI is green on the current head; the orchestrator merges.
  - Unless the brief says otherwise. Branches auto-delete on merge.
- In your pull request's Review notes, add "For the next worker": a few lines on what cost you time or what the next step must know.
- Fill the pull request's Release video for a change a viewer can see: what to film, with which seed, and why it explains something. The orchestrator copies it into the release's shot list. With nothing to film, leave the section out, heading included.
- **The effort line.** End your pull request description and every post on GitHub with the [effort line](../../../docs/github.md#the-effort-line), from `get_session` without a session id: `Effort: <output_tokens in k> tokens written (≈ <output_tokens/650> pages), this post +<k> · <input+cache_read+cache_write in M> read · $<cost_usd> at <YYYY-MM> prices, <HH:MM> UTC`. Leave "this post" out on your first post and when it is 0. Under the line, add the hidden [usage block](../../../docs/github.md#the-usage-ledger) with the same numbers unrounded: `<!-- kinetra-usage {"kind":"post","session":"<your session id>","role":"worker","written":<output_tokens>,"read":<input+cache_read+cache_write>,"usd":<cost_usd>,"at":"<UTC time of the call>"} -->`. Copy the numbers from the tool output; when it shows no usage, write `Effort: counted by the orchestrator at the merge` and no block (in the pull request description `merge_pr.py` replaces it at the merge; a docs-only pull request with that placeholder goes to the orchestrator to merge). The line and block end your text: write no `---` and no "Generated by" footer, because the posting tool adds its own.
- At a hard design choice of look or UX where you are unsure, make 2–3 mockups (screenshots from Kinetra where the engine can draw them, an artifact page otherwise), report "mockups ready" with the links and end your turn; the orchestrator puts them to the user in a form.
- Prefer the project's own code over a third-party library; propose a library only with its trade-off.
- Before every push, run the verification block the brief names and make it green.
- The pull request description follows the repository template (What and why with `Closes #<issue>`, Decisions, Release video only when there is something to film, Verification, Review notes ending with `Sessions: [worker](https://claude.ai/code/<your session id>) · [orchestrator](https://claude.ai/code/<orchestrator session id>)`, right above the effort line). Commits `type(scope): summary`. No model names in commits, pull requests, code or docs.
- Never force-push. Always `git fetch` before branching. Copy shas only from git or gh output. The session's stop hook wants work committed and pushed at the end of a turn: plan turn ends accordingly.

### Verification

Run the block the brief names, from [verification blocks](#verification-blocks).

### Rules of this sprint

Only what differs from the repository's rules stands in the brief: a decisions file, a format version, a measurement that waits for a batch.

## Managing a multi-step task

For a task whose plan has several steps, one pull request each, the worker becomes the task's **manager**: it owns the plan and starts a fresh session for each step, so no session's context grows across steps (decided with the user on 2026-12-10, SMB-M87/Kinetra#294). *Why:* one session that planned, built and went through two review rounds ended at 385k tokens of context and $16.85; a one-PR docs task ended at 112k and $0.87. A one-PR task keeps one worker, because a fresh session costs its start-up reading.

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

**Manager brief.** The orchestrator's [short brief](#the-brief), with this line under "Differs from the template":

```markdown
You are the MANAGER of this task: follow "How you manage" in `brief-template.md`. Plan first; after "go", start one step session per plan step.
```

**Step brief.** What the manager writes straight into `create_session`'s prompt for each step:

```markdown
You are a WORKER for <repo>#<issue>, step <N>, for manager session <manager session id> (report to it with send_message).

Read first, and follow: `.agents/skills/orchestrate/brief-template.md` (the brief part "How you work"; verification block "<block name>") and `.agents/skills/orchestrate/pitfalls.md`.

Your task: step <N> of the plan in <plan pull request link>, section "<step heading>"; read only that section and the Decisions. Branch `<branch>`. No plan: build it. The issue is claimed. Your pull request says `Part of #<issue>`; the last step says `Closes #<issue>`.

Differs from the template: report to the manager, not the orchestrator; the manager merges.
```

### How you manage

The rules of [How you work](#how-you-work) hold, with these differences:

- **The plan is the handover.** Write it as a plan-first pull request and report "plan ready" to the orchestrator; end your turn and wait for "go". Per step the plan names: files, tests, dependencies on earlier steps, and what the next step must know. A step session reads only its section, so a section stands on its own.
- **One step session at a time**, unless the plan marks steps independent and they touch different files. Start each with the step brief (`create_session`); never print a brief first. It starts its own reviewer for a code pull request, as in [How you work](#how-you-work).
- **Merge each step yourself** when its session reports `CI green on <sha>, approved` (or `docs-only`): one `get_session` with the step session's id, then `merge_pr.py` with its usage, as the orchestrator does ([skill, step 5](SKILL.md#5-merge-alone-or-by-train)). If your permission check refuses, report `CI green on <sha>` to the orchestrator and let it merge. Then archive the step session and report `merged #<n>` to the orchestrator in one line.
- **Between steps:** copy the step's "For the next worker" notes into the plan section of the next step, when they matter to it; check open step pull requests for `dirty` after a merge.
- **Report** to the orchestrator at: plan ready, each `merged #<n>`, blocked, CI red twice in a step, and done. Your own pull request (the plan) merges last, or closes when the plan lives in an issue comment.
- **Out of scope for a manager:** sprint logs, milestones and previews, limit forms, check-ins, the release and the retro. Those stay with the orchestrator; you ask the user nothing, and when your usage looks high, you report it.

## Verification blocks

**Kinetra, docs only:**

```markdown
- `python3 tools/check_docs.py` and `python3 -m unittest discover -s tools/tests`. No C++ build.
```

**Kinetra, code:**

```markdown
- Build and test the targets of the impact table (`tools/verify/impact.md`) for the changed files: `cmake --build --preset dev --target <targets>` and `ctest --preset dev-fast -R '<regex>'` (the `dev` tests without those labelled `soak` or `slow`).
- clang-format <version> with `--dry-run --Werror` on the changed `*.h` and `*.cpp`; a Clang syntax check of each changed file.
- A new test target also goes into its row of the impact table; `python3 -m unittest discover -s tools/tests` checks that.
- `python3 tools/check_docs.py` and `python3 tools/check_copies.py --base origin/main`.
```

**Kinetra-Lab:**

```markdown
- `git submodule update --init` first in a fresh clone.
- `python3 tools/verify/verify_impact.py` names the targets; build and test them: `cmake --build --preset dev --target <targets>` and `ctest --preset dev-fast -R '<regex>'` (the `dev` tests without those labelled `soak` or `slow`).
- For anything that changes behaviour or drawing: `cmake --build --preset graphics --target <targets>` and `ctest --preset graphics -R '<regex>'` (works headless).
- clang-format <version> with `--dry-run --Werror` on the changed `*.h` and `*.cpp`; `cmake --preset tidy`, then `python3 tools/tidy/tidy_changed.py --base origin/main`.
- `python3 tools/math_check/check_math.py --base origin/main`, `python3 external/Kinetra/tools/check_docs.py` and `python3 external/Kinetra/tools/check_copies.py --base origin/main`.
```
