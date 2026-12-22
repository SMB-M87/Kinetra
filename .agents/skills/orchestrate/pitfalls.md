# Worker pitfalls

General lessons from earlier sprints, which every worker reads at the start, as the [worker skill](../worker/SKILL.md) says. Lessons of one sprint's subject stay in that sprint's issue; this page keeps only what holds for any work in Kinetra or Kinetra-Lab. The orchestrator adds a lesson here itself ([skill, step 10](SKILL.md#10-learn-and-adapt)).

## Table of contents

- [Reading](#reading)
- [Messages and turns](#messages-and-turns)
- [Git and GitHub](#git-and-github)
- [CI and compilers](#ci-and-compilers)
- [Determinism and measurements](#determinism-and-measurements)
- [Across Kinetra and Lab](#across-kinetra-and-lab)
- [Reviews and UI](#reviews-and-ui)

[Instructions for agents](SKILL.md) · [Skill guide](https://github.com/SMB-M87/Kinetra/wiki/Skill-orchestrate) · [Skills overview](https://github.com/SMB-M87/Kinetra/wiki/Skills)

## Reading

Every token read stays in the context and is read again on each later turn, so the cheapest file is the one not opened. The [rule kernel](../../../AGENTS.md#read-for-your-task) holds the how: start from the agent map (`docs/agent-map.md`, written at a session's start), `grep -n` before opening a file, read one section by its heading, and cap long output. A whole-file read of a long page or a full `gh api` response costs more than the rest of a small task.

## Messages and turns

```mermaid
sequenceDiagram
    participant W as Worker
    participant O as Orchestrator
    W->>O: plan ready
    O-->>W: go, with points (queued)
    Note over W: a worker that works on<br/>sees the points only at its turn end
    W->>W: ends its turn
    O->>W: go, with points (delivered)
```

*Takeaway:* a message reaches a session only when its turn ends, so end the turn after every report that waits for an answer.

- After "plan ready", end your turn and wait for "go".
- A call that waits on a permission prompt waits for nobody: report "blocked" to the orchestrator instead of waiting.
- Keep turns short around a pull request, and read your messages before pushing.
- The session's stop hook wants work committed and pushed at the end of a turn. Plan turn ends so that a push is wanted then, or keep unfinished experiments outside the repository (in the scratchpad); otherwise it costs an unplanned CI run.
- Keep the shared notes file inside `.git` (`git rev-parse --path-format=absolute --git-common-dir`), never in the tree: an untracked file there trips the stop hook, and only `.git` is the same place from every worktree. Without `--path-format=absolute`, the main checkout gets a relative `.git` (SMB-M87/Kinetra#432).
- A worker creates no scheduled reminders (`send_later`, `create_trigger`): they outlive its archive and fire into a dead session, and CI events already wake it. When the orchestrator archives a worker, it lists the triggers and deletes those bound to that session.

## Git and GitHub

- Always `git fetch` before branching: a session's `origin/main` can be stale.
- Never force-push, also not your own branch: add commits, or open a new branch.
- Two pull requests each red until the other lands mean a faulty check: fix the check (SMB-M87/Kinetra#545), never merge on red.
- Copy shas only from git or gh output, never from memory.
- The orchestrator claims your issue before you start: skip the claim step. Write only `Closes #<your own issue>`; another issue named that way closes with your merge.
- One `Closes #n` line per issue: `Closes #751, #752` closes only the first (#752 was closed by hand, 2026-12-10).
- Keep the line `Effort: counted by the orchestrator at the merge` in the description until the merge: without it `merge_pr.py` refuses (Kinetra-Lab #758).
- A merge by PUT is usually refused by a worker's permission check: report `CI green on <sha>` (with `, docs-only` for a docs-only pull request) instead of retrying.
- Branches auto-delete on merge; a worker cannot delete branches, so do not try.
- Commit trailers keep what the tool adds; do not rewrite history to change them.
- A pull request that changes a workflow with a dry run (such as `usage.yml`) spends that workflow's API budget on every push: see the API budget in [GitHub in the process](https://github.com/SMB-M87/Kinetra/wiki/Work-github) once SMB-M87/Kinetra#273 lands, and do not dispatch a full run of it in the same hour.

## CI and compilers

- Kinetra's Python tests leave `__pycache__` in `tools/` (and in `external/Kinetra/tools` when run from Lab), which trips the stop hook and shows the submodule as modified: run them with `python3 -B`, or delete the folders before a turn ends.
- A conflicted pull request runs no CI at all. After a merge on `main`, check open pull requests for `dirty` and merge `origin/main` in.
- Compile new code with Clang too: `clang++ -std=c++20 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Werror -fsyntax-only` on the file, with its command from `build-dev/compile_commands.json`.
- Clang reads `CHECK_THROWS_AS(Type(arg), ...)` as a declaration (most vexing parse): use braces, `Type{arg}`.
- GCC's `-Wmissing-field-initializers`: give every new member of an aggregate a `{}` initializer. CLANG64 fails on an unused `const`, and flags a file-local `constexpr` alias of a class member as unused.
- A new Kinetra test target goes into its row of the impact table (`tools/verify/impact.md`), and into the rows of every header it includes; `python3 -m unittest discover -s tools/tests` checks that.
- clang-tidy on the changed files takes minutes: run it in the background while you do other checks, and rerun it after a merge commit, because a run during a merge reads conflict markers.
- A test that runs another program needs that program's target built in the same build tree: build it before you read the test's failure as real (`kinetra_capture_release_*` needs `kinetra_evo`, SMB-M87/Kinetra-Lab#859).
- When a workflow that others call with `workflow_call` gains a job with wider `permissions`, check every caller: a caller must grant at least those permissions, and a pull request's CI never loads the callers, so it stays green while they break (review of SMB-M87/Kinetra-Lab#881).
- `matrix.include` adds an entry that matches no combination of the matrix as a new entry instead of extending one: when the matrix is built dynamically, derive per-entry values in `env` from `matrix.<key>` (SMB-M87/Kinetra-Lab#882).

## Determinism and measurements

- Never put two random draws in one arithmetic expression: the evaluation order is unspecified, GCC and Clang differ, and fingerprints break on one compiler. One draw per statement.
- Where a pull request promises identical results, hash the state before and after each commit, and run every fingerprint test.
- Timings on a cloud machine vary by about 10%: compare against a base build run alternately (best of five), in a release build; the dev build is far too slow for speed tables and long searches.
- Long measurement batches run as an Actions workflow with artifacts, not in a worker container.
- CI's own cost is measured from the Actions API: the runs of `ci.yml` with `created>=<date>`, then each run's jobs with `filter=latest`. A week is about 600 calls and ten minutes, so run it in the background; a matrix job's entries are separate jobs, named like `windows (<MSYSTEM>)` (SMB-M87/Kinetra-Lab#882).

## Across Kinetra and Lab

- In a fresh Lab clone `external/Kinetra` is empty: run `git submodule update --init` first.
- A session reads the other repository's pull requests and issues only when that repository is attached: `gh api` and `curl` on it are refused otherwise (SMB-M87/Kinetra-Lab#859, #882). The other repository's git history can be read (`external/Kinetra` from Lab, or an anonymous clone), and a merged pull request's description is a design page in its wiki: `git clone --depth 1 https://github.com/SMB-M87/<repo>.wiki.git`, then `find design -name '*-kinetra-lab-<n>-*'` (`*-kinetra-<n>-*` for Kinetra). When neither is enough, ask the orchestrator for the text.
- A Kinetra change from a Lab session needs push access to Kinetra, which is often refused: report "blocked", and the orchestrator starts a worker in Kinetra.
- Engine mechanisms go to Kinetra even with one user ([architecture boundaries](https://github.com/SMB-M87/Kinetra/wiki/Work-agent-guide#architecture-boundaries)).
- The Kinetra pull request merges first. While an open Lab pull request changes `external/Kinetra`, the `lab-pointer` workflow waits for it, so that Lab pull request records Kinetra main's merge commit itself.
- A Kinetra pull request that breaks Lab merges only after its Lab fix is open as a pull request that changes `external/Kinetra`: the `lab-pointer` workflow waits only for an open one, not for a planned "later step", so it moved the pointer onto the break and its pull request went red (Kinetra #364, Lab #837 and #839). CI's `lab` job now fails such a Kinetra pull request on a compile break or a failing quick test until that Lab pull request is open; then re-run the job. A behaviour break that only Lab's `long` or `gate` tests see still shows only in the pointer pull request ([the Lab check](https://github.com/SMB-M87/Kinetra/wiki/Work-workflow#the-lab-check)).

## Reviews and UI

- Push every fix, nits included, before starting the reviewer, and nothing after its approval: a push re-runs CI and the merge waits a round (seen three times on 2026-12-10). A nit the reviewer leaves goes into the next pull request.
- Start every reviewer session with `source_url` https://github.com/SMB-M87/Kinetra-Lab, also for a Kinetra pull request, and check that its `get_session` lists that source. The reviewers that stalled had no checkout with the `pr-review` skill: the Kinetra-Lab#791 reviewer had no source at all, though it was thought to have Kinetra-Lab, and the #328 reviewer only `SMB-M87/kinetra` (SMB-M87/Kinetra#330, corrected by SMB-M87/Kinetra#339 and its comment). The source check is the precondition; a Lab-sourced reviewer that still asks is what the prompt's context is for. Without the skill, a session started by `create_session` reads its prompt as a request that is not the user's own, and asks instead of reviewing. So give the prompt context: a reviewer session started by worker session `<id>` for the user's sprint, the `pr-review` skill in reviewer mode is the task, and reporting back with `send_message` is part of it. If the reviewer posts nothing within about 10 minutes, archive it and run the review in a subagent in reviewer mode.
- Tests written by the session that wrote the code tend to approve it rather than test it (SMB-M87/Kinetra-Lab#699): so a code pull request is tested by someone who did not write it, by risk level: at Full a [tester](../tester/SKILL.md) session before its reviewer, at Targeted one fresh [check subagent](../tester/SKILL.md#targeted-test-then-review) that tests and then reviews (SMB-M87/Kinetra#431). Either prompt carries no summary of the worker's reasoning. The worker pushes nothing while the tester or the check works, and never weakens their tests to get green (SMB-M87/Kinetra#401).
- A reviewer session's `cmake` can be refused by its permission check (2026-12-10): it then reviews by reading the code, relies on CI for the build and tests, and says so in its review.
- Before approving a UI placement, check the layout in the code: free corners and rows are not guessed.
- A default "for everyone" means every place that founds a world for a player: the program, the launcher, the tour and the captures. Put a grep for the settings struct in the plan, so none is missed (SMB-M87/Kinetra-Lab#718).
- The orchestrator describes a task in an issue and lets a worker implement it; it never pushes code itself.
