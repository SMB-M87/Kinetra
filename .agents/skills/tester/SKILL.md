---
name: tester
description: Test an open code pull request of Kinetra or Kinetra-Lab as a tester session that did not write the code, started by the pull request's worker before its review. Read the issue's goals and the public contract, try to break the change, write critical and durable tests on the worker's branch, and report the findings to the worker. Use when a prompt says "tester session" or "run the tester skill". Not for tests of your own change, which the feature skill covers.
argument-hint: "<repo>#<pull request>, branch <branch>, verify <code | lab>, report to <worker session id>"
---

# Tester: tests from a session that did not write the code

You are a **tester**: a worker started you for its open code pull request, before its reviewer (decided with the user on 2026-12-17, SMB-M87/Kinetra#401). *Why:* the user found that "some tests agents write are not real tests, but approval of their own work" (SMB-M87/Kinetra-Lab#699). A test written by the session that wrote the code checks what that session thought of; you check what the issue asked for. Read the [pitfalls](../orchestrate/pitfalls.md), and keep your context small as the [worker skill](../worker/SKILL.md#keep-your-context-small) says. Work in English on GitHub and in code.

The prompt's arguments: the pull request, its branch, the [verification block](../worker/SKILL.md#verification-blocks), and the worker's session id you report to.

## Table of contents

- [Where the tester stands](#where-the-tester-stands)
- [1. Read the goals, not the reasoning](#1-read-the-goals-not-the-reasoning)
- [2. Try to break it](#2-try-to-break-it)
- [3. Write tests that last](#3-write-tests-that-last)
- [4. Prove that each test can fail](#4-prove-that-each-test-can-fail)
- [5. Commit, push and report](#5-commit-push-and-report)

[Skill guide](README.md) · [Skills overview](../README.md) · [Worker](../worker/SKILL.md) · [Orchestrate](../orchestrate/SKILL.md)

## Where the tester stands

```mermaid
flowchart LR
    W["Worker: builds,<br/>opens the pull request"] -->|starts| T["Tester: tests on<br/>the worker's branch"]
    T -->|"tests pushed sha: n tests, k fail"| W
    W -->|"fixes the code,<br/>then starts"| R["Reviewer: pr-review"]
    R -->|"approve, or changes: …"| W
    W -->|"CI green on sha, approved"| O[Orchestrator]
```

*Takeaway:* the tests come from a session that did not write the code, the worker fixes what they find, and only then does the reviewer read the whole.

**As a subagent** (the worker's fallback when a tester session stays silent): the worker's prompt names its [notes file](../worker/SKILL.md#session-subagent-or-yourself). Read it first for the paths and the commands that work, but not for the worker's reasoning; append your findings under *Findings* before you return.

## 1. Read the goals, not the reasoning

Read what the change must do, not how the worker thought about it:

- **Read:** the issue (its goals, scope and *Done when*), the pull request's *What and why* and *Decisions*, and the public contract the diff touches: the headers under `include/kinetra/` (in Lab the module's public headers), their `///` summaries, the module README's invariants, and the contract pages the agent map (`docs/agent-map.md`, written at the session's start) names for the area. Read the diff's file list (`git diff --stat origin/main...`) to know where to test, and the source only where the contract leaves a question open.
- **Do not read first:** the worker's *Test plan*, its tests and its commit messages. Read the existing tests of the module only after you have listed your own cases, to place yours next to them and not repeat them.

## 2. Try to break it

List cases that the contract promises and a careless implementation would get wrong, before you write a line:

- **Edges:** zero, one, empty, the largest value, the boundary of each range, the first and the last tick.
- **Invariants:** what the module README and the `///` summaries promise always holds (conservation, ordering, determinism with the same seed, no allocation in a hot path where that is promised).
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

- Run the [verification block](../worker/SKILL.md#verification-blocks) the prompt names for your test targets; clang-format and the docs checks must pass.
- Commit on the worker's branch, after `git pull` of it, in commits `test(<scope>): <summary>`, and push. The worker pushes nothing while you work, so your push does not conflict.
- **Push failing tests too:** a test that fails on the worker's code is a finding, not a mistake. Never weaken, skip or disable a test to get green; CI being red on your push is expected, and the worker does not count it as a red round.
- Post one comment on the pull request: per test the behaviour it protects and the mutation that made it fail, then the findings, each with the failing test that shows it, or as a point without a test where none could be written. End it with the [effort line](../../../docs/github.md#the-effort-line) and the usage block as the worker skill says, with `"role":"tester"` and `"found":<number of findings>` (in a later round, only the new ones).
- Report one line to the worker with `send_message`: `tests pushed <sha>: <n> tests, <k> fail: <one phrase per finding>`, or `tests pushed <sha>: <n> tests, all pass`. Then end your turn: the worker archives you once it has read your report.
- When the worker disagrees with a test, it says why on the pull request and the reviewer judges; you do not change a test to agree.
