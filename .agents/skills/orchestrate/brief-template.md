# Worker brief template

The forms of the short brief that starts a worker session: the orchestrator's brief, the manager's, a manager's step brief, the step prompt a manager gives a step subagent, and the prompts a worker gives the subagent that checks a Targeted pull request and the one that tests a Full one. The brief carries only the task and what differs; the worker's rule set is the [worker skill](../worker/SKILL.md), which the brief invokes and the worker reads in the repository itself, with the [pitfalls](pitfalls.md). *Why:* on 2026-12-09 every brief was printed and pasted again in the orchestrator's context, about 8k tokens per worker that each later tool call read again (SMB-M87/Kinetra#287); since SMB-M87/Kinetra#297 the rules live in a skill, so a brief is one line. The [orchestrate skill](SKILL.md) says when each form applies.

## Table of contents

- [How the brief is used](#how-the-brief-is-used)
- [The brief](#the-brief)
- [The manager brief](#the-manager-brief)
- [The step prompt](#the-step-prompt)
- [The step brief](#the-step-brief)
- [The check prompt](#the-check-prompt)
- [The tester prompt](#the-tester-prompt)
- [The writer prompt](#the-writer-prompt)

[Instructions for agents](SKILL.md) · [Skill guide](https://github.com/SMB-M87/Kinetra/wiki/Skill-orchestrate) · [Skills overview](https://github.com/SMB-M87/Kinetra/wiki/Skills)

## How the brief is used

```mermaid
flowchart LR
    O[Orchestrator] -->|"one-line brief: issue, branch,<br/>what differs"| W[Worker session]
    S[worker skill] -->|"invoked by the brief"| W
    P[pitfalls.md] -->|"read in the repository"| W
    W -->|For the next worker notes| P
```

*Takeaway:* the brief carries the task and what differs; the worker skill carries the rules and the pitfalls what earlier workers learned, and the worker reads both itself, so neither passes through the orchestrator's context.

## The brief

The issue carries the task, in the headings of the *Worker task* form ([worker-brief.yml](../../../.github/ISSUE_TEMPLATE/worker-brief.yml)); the worker writes its *For the next worker* notes in the [pull request template](../../../.github/pull_request_template.md)'s heading for them. The orchestrator writes the brief straight into `create_session`'s prompt; it never prints it first. Replace every `<placeholder>`; add a second line only for what differs from the [worker skill](../worker/SKILL.md).

```markdown
/worker <repo>#<issue>, branch <branch>, <small | plan first>, verify <docs | code | lab>, report to <orchestrator session id>

<Only what differs from the worker skill: a stack base, a decisions file, who merges, what is out of scope.>
```

**Example**, the brief that started SMB-M87/Kinetra#297, rewritten in this form:

```markdown
/worker SMB-M87/Kinetra#297, branch docs/297-worker-skill, small, verify docs, report to session_01X7aQDEZaiLd3oscaKVkshn

Differs: SMB-M87/Kinetra#293 (the agent map, open) touches pitfalls.md and https://github.com/SMB-M87/Kinetra/wiki/Work-agent-guide: name the map by its planned path docs/agent-map.md, and merge origin/main in once #293 merges.
```

An agent without skill commands gets the same line as "Run the `worker` skill (`.agents/skills/worker/SKILL.md`) with: <arguments>".

**In `create_session`, open the prompt with "Run the `worker` skill with: <arguments>"**, never with "/": a prompt that opens with "/" is read as a command and is not sent as a brief.

**Set `effort` on every `create_session`** (decided with the user on 2026-12-10, SMB-M87/Kinetra-Lab#699): `low` or `medium` for docs and small fixes, `medium` for a code step from a plan, `high` for a plan, a design choice or a hard bug. A tester subagent runs at the effort of the session or step that wrote the code, a reviewer at the effort of the [pr-review skill's table](../pr-review/SKILL.md#levels) (SMB-M87/Kinetra-Lab#699, 2026-12-20; SMB-M87/Kinetra#526's first review ran at `medium` and was repeated; Lab #1082's reviewer at `xhigh` cost $9.29 in two rounds). A reviewer that says its effort is too low is restarted higher instead of reviewing. The v0.3.0 retro counts reviews repeated for effort.

## The manager brief

For a task whose plan has several steps, one pull request each, where [the Git rules](https://github.com/SMB-M87/Kinetra/wiki/Work-agent-guide#git) allow a split ([how a manager works](../worker/SKILL.md#how-you-manage)), the orchestrator's brief with `manager` in place of `small` or `plan first`:

```markdown
/worker <repo>#<issue>, branch <branch>, manager, verify <docs | code | lab>, report to <orchestrator session id>
```

## The step prompt

What a manager writes straight into the `Agent` call for a step it runs as a subagent ([how you manage](../worker/SKILL.md#how-you-manage)), after adding the step's worktree:

```markdown
Run the `worker` skill as a step subagent for <repo>#<issue> step <N>, in the worktree <path> on branch <branch>, verify <docs | code | lab>. Your model: <family>; put `"step_model":"<family>"` in each usage block you write and pass `--step-model <family>` to `merge_pr.py`, which writes it into the block whenever given.

Your task: step <N> of the plan in <plan pull request link>, section "<step heading>"; read only that section and the Decisions. Read the notes file <path> first, and append what you learned under its headings before you return. Build, verify, commit (`Part of #<issue>`; the last step `Closes #<issue>`) and push the branch. Open the pull request from the template and wait on its CI (`check-runs` about every 2 minutes, capped). By its risk level: docs-only, merge with `merge_pr.py` on green CI (without usage numbers: your cost is in the manager's totals); Targeted, run one check subagent with the check prompt, fix its findings, then merge on green; Full, leave it open. Start the writer after a merge. Start no session. Return one line: `merged #<n>, writer: <line>`, `full: #<n> head <sha>`, or `blocked: <why>`.
```

*Why a subagent:* it shares the manager's container, so it pays no container, setup or build of its own, and its reading leaves with it (SMB-M87/Kinetra#432).

## The step brief

What a manager writes straight into `create_session`'s prompt for one of the at most two steps it runs as a session:

```markdown
/worker <repo>#<issue> step <N>, branch <branch>, small, verify <docs | code | lab>, report to <manager session id>

Your task: step <N> of the plan in <plan pull request link>, section "<step heading>"; read only that section and the Decisions. Your pull request says `Part of #<issue>`; the last step says `Closes #<issue>`. The manager merges.
```

## The check prompt

What a worker (or a manager, for a step) writes straight into the `Agent` call that checks its *Targeted* code pull request ([merging by risk level](../worker/SKILL.md#how-you-work)), once the pull request is open and every commit is pushed:

```markdown
Run the `tester` skill's section "Targeted: test, then review" as a check subagent for <repo>#<n>, in the worktree <path> on branch <branch>, verify <code | lab>.

Read the notes file <path> first, only *Paths* and *Commands that work*, and append your findings under *Findings* before you return. Read the diff and the contract through subagents and stay under 150k context. Test, push your tests, then review the whole diff, also for what an engine could own or another lab has (the checklist's *Kinetra and Lab*); post one `**Agent review**` comment on the pull request. Return one line: `checked <sha>: <n> tests, <k> fail; review: approve | changes: …`, or `raise to Full: <why>`.
```

For the second check after a blocking point, add: "Confirm the fixes since <sha>." The prompt holds only these arguments, never the worker's reasoning or a summary of its tests: that is the independence SMB-M87/Kinetra#401 asks for, at the cost of one subagent (SMB-M87/Kinetra#431).

**The context budget** of a check subagent, a tester and a reviewer: 150k, reached by reading the diff and the contract through subagents (SMB-M87/Kinetra#554: Lab #1082's tester reached 222k and its reviewer 262k, $15 together, while the small Full checks of the same day cost $0.56 to $1.55 each). The v0.3.0 retro compares cost and context per check by size.

## The tester prompt

What a worker (or a manager, for a step) writes straight into the `Agent` call, in the foreground, that tests its *Full* code pull request ([merging by risk level](../worker/SKILL.md#how-you-work)), once the pull request is open and every commit is pushed:

```markdown
Run the `tester` skill as a tester subagent for <repo>#<n>, in the worktree <path> on branch <branch>, verify <code | lab>.

Read the notes file <path> first, only *Paths* and *Commands that work*, and append your findings under *Findings* before you return. Read the diff and the contract through subagents and stay under 150k context. Work in this worktree and its build tree, push your tests, and post your findings as one comment on the pull request. Return one line: `tests pushed <sha>: <n> tests, <k> fail: <one phrase per finding>`, or `tests pushed <sha>: <n> tests, all pass`.
```

The prompt holds only these arguments, as the check prompt does. *Why a subagent:* it reuses the worker's build; as a session it paid a cold build of its own (decided with the user on 2026-12-26, SMB-M87/Kinetra#955).

## The writer prompt

What a worker (or a manager, for a step) writes straight into the `Agent` call when the merge event of its pull request wakes it ([the writer](../worker/SKILL.md#how-you-work)), with `effort` `low`, or `medium` when the change adds a concept. A change across both repositories gets one writer, started by whoever merged last, with both pull requests in the first line:

```markdown
Run the `writer` skill for <repo>#<n> [and <other repo>#<k>], notes <path>.

Read the notes file first, only *Paths* and *Findings*, and append what you learned under *Findings* before you return. Change pages only, never code. Return one line: `<repo>#<m>: <pages>`, `nothing to explain: <why>`, or `blocked: <why>`.
```

*Why a subagent at the merge:* the documentation guide is read once per pull request, in a context that leaves with it, and the pages describe the code as merged (SMB-M87/Kinetra#439).
