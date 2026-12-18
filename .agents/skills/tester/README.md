# tester

Use `tester` for a session that a worker starts for its open *Full* code pull request, before the reviewer, or for the one check subagent of a *Targeted* code pull request, which tests and then reviews ([Targeted: test, then review](SKILL.md#targeted-test-then-review)). The session did not write the code: it reads the issue's goals and the public contract, tries to break the change, writes critical tests on the worker's branch that stay useful after the pull request, and reports its findings to the worker.

## Table of contents

- [Use cases](#use-cases)
- [When not to use it](#when-not-to-use-it)
- [How it works](#how-it-works)
- [Related skills](#related-skills)

[Skills overview](../README.md) · [Instructions for agents](SKILL.md) · [Project overview](../../../README.md) · [Documentation index](../../../docs/README.md)

## Use cases

| Situation | Example request | Result |
| --- | --- | --- |
| A worker has opened a code pull request | "You are a tester session started by worker session session_… Run the `tester` skill on SMB-M87/Kinetra-Lab#720, branch feat/700-x, verify lab, report to session_…" | Tests on the worker's branch, a findings comment on the pull request, and one line `tests pushed <sha>: <n> tests, <k> fail: …` to the worker |

## When not to use it

- For tests of a change you write yourself: that is [feature](../feature/README.md).
- By risk level: a *Docs* pull request gets no tester, a *Targeted* one a check subagent, a *Full* one a tester session.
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

- It reads the goals and the contract first, and the worker's test plan and tests only after listing its own cases.
- It tests through the public interface and asserts values from the contract, so its tests survive a refactor.
- It shows per test a mutation that makes it fail; a test that cannot fail is removed.
- It pushes failing tests too: they are findings, which the worker fixes in the code.

## Related skills

[worker](../worker/README.md) starts the tester and fixes its findings; [pr-review](../pr-review/README.md) reviews after the tester and checks that the tests can fail; [orchestrate](../orchestrate/README.md) sees only the worker's report.
