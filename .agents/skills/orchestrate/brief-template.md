# Worker brief template

The orchestrator fills this brief for each worker and sends it as the worker's first message, followed by the current [pitfalls](pitfalls.md). Replace every `<placeholder>`; keep one verification block, the one for the worker's repository, and delete the others. The [skill](SKILL.md) says when each part applies.

## Table of contents

- [How the brief is used](#how-the-brief-is-used)
- [The brief](#the-brief)
- [Verification blocks](#verification-blocks)

[Instructions for agents](SKILL.md) · [Skill guide](README.md) · [Skills overview](../README.md)

## How the brief is used

```mermaid
flowchart LR
    T[This template] -->|"fill the placeholders,<br/>pick one verification block"| B[The brief]
    P[pitfalls.md] --> B
    B -->|first message| W[Worker session]
    W -->|For the next worker notes| P
```

*Takeaway:* the brief carries the task and the rules; the pitfalls carry what earlier workers learned, and each worker adds to them.

## The brief

```markdown
You are a WORKER for <repo>'s <sprint or version> sprint. An orchestrator session (id <orchestrator session id>) gives you exactly one issue or one step (one pull request) and reviews it. You live until that pull request has merged; then the orchestrator archives you. Work in English in code, docs, commits and pull requests.

## Your task: <repo>#<issue>

<One paragraph: what to build, the issue link, and which comment or plan holds the details. Name what is out of scope.>

## How you work

- Report to the orchestrator with `send_message` (session id <orchestrator session id>) at: plan ready, PR opened (with number and what to look at), CI red for the second time, blocked, merged. Keep each message short. Do not ask the user anything; questions go to the orchestrator.
- Run the issue with the `feature` skill and the repository's workflow (<path to docs/workflow.md in this repository>), including claiming the issue (`now` label plus the project-sync dispatch: `gh api -X POST repos/SMB-M87/Kinetra/actions/workflows/project-sync.yml/dispatches -f ref=main -f 'inputs[mode]=sync'`) before the first commit. If the label or the dispatch is refused, tell the orchestrator, who does it. When stopping without a pull request, set the issue back to `next`.
- Explicit permission: create the topic branch `<branch>` from a freshly fetched `origin/main` (or from <branch below>, for a stack), push it, open the pull request, and merge to `main` under the merge rule (<path to .agents/README.md#git>) once CI is green on the current head AND the orchestrator has replied "merge". A merge PUT is often refused by your session's permission check: then report "CI green on <sha>, please merge". Branches auto-delete on merge.
- <Plan first: after "plan ready", END YOUR TURN and wait for the orchestrator's "go"; messages arrive only at the end of a turn. | Small task: no plan; build, verify, open the pull request.>
- After opening your pull request, subscribe to its activity (`subscribe_pr_activity`) and end your turn; CI events wake you. Do not start other issues.
- In your pull request's Review notes, add "For the next worker": a few lines on what cost you time or what the next step must know.
- Before every push, run the verification below and make it green.
- The pull request description follows the repository template (What and why with `Closes #<issue>`, Decisions, Release video or "none", Verification, Review notes ending with Sessions). Commits `type(scope): summary`. No model names in commits, pull requests, code or docs.
- Never force-push. Always `git fetch` before branching. Copy shas only from git or gh output. The session's stop hook wants work committed and pushed at the end of a turn: plan turn ends accordingly.

## Verification

<one block from the verification blocks>

## Rules of this sprint

<Only what differs from the repository's rules: a decisions file, a format version, a measurement that waits for a batch.>
```

## Verification blocks

**Kinetra, docs only:**

```markdown
- `python3 tools/check_docs.py` and `python3 -m unittest discover -s tools/tests`. No C++ build.
```

**Kinetra, code:**

```markdown
- Build and test the targets of the impact table (`tools/verify/impact.md`) for the changed files: `cmake --build --preset dev --target <targets>` and `ctest --preset dev -R '<regex>' -LE 'soak|slow'`.
- clang-format <version> with `--dry-run --Werror` on the changed `*.h` and `*.cpp`; a Clang syntax check of each changed file.
- A new test target also goes into its row of the impact table; `python3 -m unittest discover -s tools/tests` checks that.
- `python3 tools/check_docs.py` and `python3 tools/check_copies.py --base origin/main`.
```

**Kinetra-Lab:**

```markdown
- `git submodule update --init` first in a fresh clone.
- `python3 tools/verify/verify_impact.py` names the targets; build and test them: `cmake --build --preset dev --target <targets>` and `ctest --preset dev -R '<regex>' -LE 'soak|slow'`.
- For anything that changes behaviour or drawing: `cmake --build --preset graphics --target <targets>` and `ctest --preset graphics -R '<regex>'` (works headless).
- clang-format <version> with `--dry-run --Werror` on the changed `*.h` and `*.cpp`; `cmake --preset tidy`, then `python3 tools/tidy/tidy_changed.py --base origin/main`.
- `python3 tools/math_check/check_math.py --base origin/main`, `python3 external/Kinetra/tools/check_docs.py` and `python3 external/Kinetra/tools/check_copies.py --base origin/main`.
```
