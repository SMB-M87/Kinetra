# The tester skill

Whoever writes code tends to test what they thought of. So a fresh helper tests it, one that did not write it. It reads what the change promises, tries to break it, adds tests that stay useful afterwards, and reports what it found. A change with a high risk gets a tester before its reviewer; for a smaller one a single helper [tests and then reviews](Skill-tester-steps#targeted-test-then-review).

## Table of contents

- [Use cases](#use-cases)
- [When not to use it](#when-not-to-use-it)
- [How it works](#how-it-works)
- [Related skills](#related-skills)

[Skills overview](Skills) · [Instructions for agents](Skill-tester-steps) · [Project overview](Project-overview) · [Documentation index](Home)

## Use cases

| Situation | Example request | Result |
| --- | --- | --- |
| A worker has opened a code pull request | "Run the `tester` skill as a tester subagent for SMB-M87/Kinetra-Lab#\<n>, in the worktree \<path> on branch feat/\<n>-x, verify lab." ([the whole prompt](Skill-orchestrate-brief-template#the-tester-prompt)) | Tests on the worker's branch, a findings comment on the pull request, and one line `tests pushed <sha>: <n> tests, <k> fail: …` to the worker |

## When not to use it

- For tests of a change you write yourself: that is [feature](Skill-feature).
- By risk level: a *Docs* pull request gets no tester, a *Targeted* one a check subagent, a *Full* one a tester subagent, followed by a reviewer session.
- To rewrite existing tests: that is its own issue.

## How it works

```mermaid
flowchart LR
    G["Issue goals,<br/>public contract"] --> T[tester]
    T -->|"cases: edges, invariants,<br/>wrong input, regressions"| X[Tests]
    X -->|"each fails once<br/>on a mutation"| B["Worker's branch"]
    T -->|findings comment| PR[Pull request]
    T -->|one line| W[Worker]
```

*Takeaway:* the tester tests what the issue asked for, not what the worker thought of, and proves that each test can fail.

- It works in the worker's checkout and build tree, so nothing is built twice; the worker pushes nothing meanwhile, and the tester leaves the tree as it found it.
- It reads the goals and the contract first, and the worker's test plan and tests only after listing its own cases.
- It tests through the public interface and asserts values from the contract, so its tests survive a refactor.
- It shows per test a mutation that makes it fail; a test that cannot fail is removed.
- It pushes failing tests too: they are findings, which the worker fixes in the code.

## Related skills

[worker](Skill-worker) starts the tester and fixes its findings; [pr-review](Skill-pr-review) reviews after the tester and checks that the tests can fail; [orchestrate](Skill-orchestrate) sees only the worker's report.
