---
name: tester
description: Test an open code pull request of Kinetra or Kinetra-Lab as a fresh subagent of its worker that did not write the code: the tester before the review (Full), or the check subagent that tests and then reviews (Targeted). Read the issue's goals and the public contract, try to break the change, write critical and durable tests on the worker's branch, and report the findings to the worker. Use when a prompt says "tester subagent", "check subagent" or "run the tester skill". Not for tests of your own change, which the feature skill covers.
argument-hint: "<repo>#<pull request>, branch <branch>, worktree <path>, verify <code | lab>, notes <path>"
---

# Tester: tests from someone who did not write the code

You are a **tester**: a worker started you as a fresh subagent for its open code pull request, before its reviewer (SMB-M87/Kinetra#401; a subagent since SMB-M87/Kinetra#955, decided with the user on 2026-12-26). Who tests depends on the pull request's risk level (decided with the user on 2026-12-18, SMB-M87/Kinetra#431): a *Full* pull request gets a tester subagent and then a reviewer session; a *Targeted* one gets one fresh subagent of the worker that tests and then reviews ([Targeted: test, then review](#targeted-test-then-review)); a *Docs* one gets neither. *Why:* the user found that "some tests agents write are not real tests, but approval of their own work" (SMB-M87/Kinetra-Lab#699). A test written by the session that wrote the code checks what that session thought of; you check what the issue asked for. Read the [pitfalls](../orchestrate/pitfalls.md), and keep your context small as the [worker skill](../worker/SKILL.md#keep-your-context-small) says. Work in English on GitHub and in code.

The prompt's arguments: the pull request, its branch, the worktree, the [verification block](../worker/SKILL.md#verification-blocks), and the [notes file](../worker/SKILL.md#session-subagent-or-yourself)'s path.

## Table of contents

- [Where the tester stands](#where-the-tester-stands)
- [1. Read the goals, not the reasoning](#1-read-the-goals-not-the-reasoning)
- [2. Try to break it](#2-try-to-break-it)
- [3. Write tests that last](#3-write-tests-that-last)
- [4. Prove that each test can fail](#4-prove-that-each-test-can-fail)
- [5. Commit, push and report](#5-commit-push-and-report)
- [Targeted: test, then review](#targeted-test-then-review)

[Skill guide](https://github.com/SMB-M87/Kinetra/wiki/Skill-tester) · [Skills overview](https://github.com/SMB-M87/Kinetra/wiki/Skills) · [Worker](../worker/SKILL.md) · [Orchestrate](../orchestrate/SKILL.md)

## Where the tester stands

```mermaid
flowchart LR
    W["Worker: builds,<br/>opens the pull request"] -->|starts| T["Tester: tests on<br/>the worker's branch"]
    T -->|"tests pushed sha: n tests, k fail"| W
    W -->|"fixes the code,<br/>then starts"| R["Reviewer: pr-review"]
    R -->|"approve, or changes: …"| W
    W -->|"CI green on sha, approved"| O[Orchestrator]
```

*Takeaway:* at Full, the tests come from a fresh subagent that did not write the code, the worker fixes what they find, and only then does the reviewer read the whole. At Targeted, one fresh subagent does both in one pass.

**Stay under the [context budget](../orchestrate/brief-template.md#the-check-prompt)** in every form: read the diff and the contract through subagents, which return only what a test needs.

**You work in the worker's checkout and its build tree**, so there is no second build (*why:* on 2026-12-25 each tester session paid a cold build, SMB-M87/Kinetra#955; the v0.3.0 retro compares). The worker waits and pushes nothing in the meantime. Read the notes file first, only *Paths* and *Commands that work*, not the worker's reasoning; append your findings under *Findings* before you return. Leave the tree as you found it: every mutation of step 4 restored.

## 1. Read the goals, not the reasoning

Read what the change must do, not how the worker thought about it:

- **Read:** the issue (its goals, scope and *Done when*), the pull request's *What and why* and *Decisions*, and the public contract the diff touches: the headers under `include/kinetra/` (in Lab the module's public headers), the module README's invariants and contracts, and the contract pages the agent map (`docs/agent-map.md`, written at the session's start) names for the area. Read the diff's file list (`git diff --stat origin/main...`) to know where to test, and the source only where the contract leaves a question open.
- **Do not read first:** the worker's *Test plan*, its tests and its commit messages. Read the existing tests of the module only after you have listed your own cases, to place yours next to them and not repeat them.

## 2. Try to break it

List cases that the contract promises and a careless implementation would get wrong, before you write a line:

- **Edges:** zero, one, empty, the largest value, the boundary of each range, the first and the last tick.
- **Invariants:** what the module README promises always holds (conservation, ordering, determinism with the same seed, no allocation in a hot path where that is promised).
- **Wrong input:** what the contract says happens on input it refuses; a value just outside a range.
- **Regressions:** behaviour the issue did not mean to change and that the diff touches.
- **Interaction:** the change used together with the features next to it, the way a caller would.

Keep the cases that test behaviour a caller can see. A case that only restates how the code works today is not a test.

## 3. Write tests that last

- Write them in the module's own test target and style, next to its tests; a new test target goes into its row of the impact table (`tools/verify/impact.md`, in Lab what `verify_impact.py` reads).
- Test through the public interface, not private state: a test must survive a refactor that keeps the behaviour.
- Name each test after the behaviour it protects, and assert the exact expected value from the contract, not a value copied from a run of the new code.
- Change no code outside tests. Where a test needs a hook the code lacks, say so in your findings: the worker adds it.

## 4. Prove that each test can fail

A test that cannot fail approves the code instead of testing it. For each test, show once that it fails when the behaviour it protects is broken: break that behaviour by hand in the code (a flipped comparison, a skipped step, a wrong constant), run the test, see it fail, and restore the code. Write the mutation and its result per test in your findings comment. A test you cannot make fail, remove or rewrite.

## 5. Commit, push and report

- Run the [verification block](../worker/SKILL.md#verification-blocks) the prompt names for your test targets; clang-format and the docs checks must pass. On a train step (base `integration/*`) CI builds nothing: the local runs, the worker's in *Verification* and yours in your comment, are the only build evidence, so give the commands and results.
- Commit on the worker's branch, after `git pull` of it, in commits `test(<scope>): <summary>`, and push. The worker pushes nothing while you work, so your push does not conflict.
- **Push failing tests too:** a test that fails on the worker's code is a finding, not a mistake. Never weaken, skip or disable a test to get green; CI being red on your push is expected, and the worker does not count it as a red round.
- Post one comment on the pull request: per test the behaviour it protects and the mutation that made it fail, then the findings, each with the failing test that shows it, or as a point without a test where none could be written. No effort line: your cost is in the worker's totals, and your findings count in the block of its reply.
- Return one line: `tests pushed <sha>: <n> tests, <k> fail: <one phrase per finding>`, or `tests pushed <sha>: <n> tests, all pass`.
- When the worker disagrees with a test, it says why on the pull request and the reviewer judges; you do not change a test to agree.

## Targeted: test, then review

A *Targeted* code pull request gets one check instead of a tester and a reviewer: a fresh subagent (`Agent`, in the foreground) that the worker starts with the [check prompt](../orchestrate/brief-template.md#the-check-prompt) once the pull request is open and every commit is pushed (decided with the user on 2026-12-18, SMB-M87/Kinetra#431). *Why:* testers and reviewers were 48% of the cost of four deliveries, and a fresh subagent has an empty context, which is the same independence as a fresh session without a container, a setup or a build of its own.

- **What you get:** the pull request, its branch, the worktree (the worker's checkout), the verification block and the [notes file](../worker/SKILL.md#session-subagent-or-yourself)'s path. From the notes file read *Paths* and *Commands that work*, not the worker's reasoning.
- **Where you work:** in the worker's checkout and its `build-dev` tree, so there is no second build. The worker waits and pushes nothing in the meantime.
- **First test:** steps 1 to 5 above, except step 5's report: commit your tests (`test(<scope>): …`) after `git pull` and push them.
- **Then review** the whole diff, your tests included, on the same head, as [`pr-review`'s reviewer mode](../pr-review/SKILL.md#reviewer-mode) says, at the code-review depth of its [levels table](../pr-review/SKILL.md#levels); classify each finding as its step 6 says. Ask also the checklist's question of [what an engine could own](../pr-review/checklist.md#kinetra-and-lab): a finding becomes a Kinetra issue and does not block, unless the change itself is the duplicate.
- **Raise the level** when you see a risk the paths do not show (simulation behavior, timing, threads, a contract that changes without a header changing): return `raise to Full: <why>`, and the worker starts the tester subagent and then the reviewer session.
- **Post one comment** on the pull request, opening with `**Agent review**`: per test the behavior it protects and the mutation that made it fail, then the review findings with their severity. No inline threads and no separate review. Append the same findings, dated, under *Findings* in the notes file. No effort line: your cost is in the worker's totals, and your findings count in the block of its reply.
- **Return one line:** `checked <sha>: <n> tests, <k> fail; review: approve | changes: <the blocking and should-fix points, one phrase each>`.
- **A second check** confirms the fixes of a blocking point only: its prompt adds "confirm the fixes since <sha>", and you read the commits since that sha.
