---
name: verify
description: Choose and run the right verification level (Docs, Targeted or Full) for the current changes in Kinetra or Kinetra-Lab, and report commands and results. Use after changing files and before committing or handing over, or when the user says /verify, "controleer", "draai de tests".
argument-hint: "[docs|targeted|full] (optional override)"
---

# Verify by impact

Implements the [verification levels](https://github.com/SMB-M87/Kinetra/wiki/Tools-testing#verification-levels). Never run a full build when only documentation changed, and never skip compiling changed code.

## 1. Collect the change set

Run this in every repository with changes (Lab and/or `external/Kinetra`). Set the base to the target branch of the pull request, which is the previous branch for a stacked step.

```sh
git diff --name-only <base>...HEAD    # committed changes for this pull request
git status --short                    # uncommitted and untracked
```

For a changed `external/Kinetra` pointer, inspect `git -C external/Kinetra diff --no-renames --name-only <old> <new>` and use Lab's verification rules to decide between Docs and Full. Use Full when the comparison is inconclusive. [Verification in Lab](https://github.com/SMB-M87/Kinetra-Lab/wiki/Agent-guide#verification-in-lab)

## 2. Classify each file; the highest level wins

| Files | Level |
| --- | --- |
| `*.md`, `.agents/**`, `docs/**` | Docs |
| `tools/verify/impact.md`, Kinetra's impact table | Targeted, without a build: `python3 -B -m unittest discover -s tools/tests -p test_impact_table.py`, which CI's Linux job also runs |
| `.cpp` or private `.h` within one module, or comment-only edits in code | Targeted (comment-only edits: Docs) |
| `include/kinetra/**`, any `CMakeLists.txt`, `build.sh`, `.clang-format`, `tools/*.py`, dependency files | Full |
| Files in more than one module, Lab pointer updates rated Full above, runtime/launcher sources (`src/runtime/**`, `launcher/**`, presentation `session.cpp`) | Full |
| Last verification of a branch that changed code | Full |

An explicit argument (`docs`, `targeted`, `full`) overrides the result, but never downward when code changed: say so if asked.

Comment-only means the diff of a code file contains only comment lines (`git diff -U0 <file>`). When in doubt, it is not comment-only.

## 3. Run

**Copies, at every level.** Run `python3 tools/check_copies.py` (in Lab `python3 external/Kinetra/tools/check_copies.py`), with a `--term` for the old wording, each key word and the name of each part of every rule, procedure or term the change rewords ([rule](https://github.com/SMB-M87/Kinetra/wiki/Work-agent-guide#repository-documentation)). It lists the CI jobs, CMake options, presets, flags and inline names the diff removes that a page still names, and every place an old wording is left. Judge each hit: change a stale copy in the same change, and say in the report why a hit stays. Then run `git grep --recurse-submodules -n -i '<word>'` (in Lab it also covers `external/Kinetra`) for each key word the change moves, renames or makes stale on its own, and judge those hits the same way: the script reads only Markdown and YAML and finds a phrase only in the word order given. It reads only, so it costs seconds.

**Docs.** Run `python3 tools/check_docs.py` (in Kinetra) or `python3 external/Kinetra/tools/check_docs.py` (in Lab). Fix broken links, then stop. No build.

**Targeted.** Reuse the `dev` preset build directory (`build-dev`); if it does not exist, configure it once with `cmake --preset dev`.

```sh
cmake --build --preset dev --target <targets>
ctest --preset dev -R '<regex>'
```

Pick targets and tests for the affected scenarios, including any whose relevant dependencies changed, from the tables: Kinetra's [tools/verify/impact.md](../../../tools/verify/impact.md) (in Lab `external/Kinetra/tools/verify/impact.md`) and Lab's `tools/verify/impact.md`. In Lab, run `python3 tools/verify/verify_impact.py` (`--base <branch below>` on a stack): it classifies the changed paths with Lab's table and, on a moved pointer, Kinetra's, and prints the level and the commands; with `--run` it runs them and prints the report table. In Kinetra, read the rows of the changed paths in its table.

**Full.**

Full is the affected suites locally plus the pull request's gate; no full-suite runs, no series of experiments.

- Locally, the Targeted checks of every changed area, so the push compiles and its tests pass. For runtime, launcher or presentation changes, the graphics cases of that area are optional quick feedback: `ctest --preset graphics -L graphics -R '<regex>'` after building its targets in the `graphics` preset (offscreen SDL, software Mesa). Run a full preset locally only to reproduce a CI failure.
- The gate is the pull request's required checks. In Kinetra: format, docs, `headless` and `ci` on Ubuntu 24.04 LTS, the builds and tests on Windows with GCC and with Clang, and the external consumer check. In Lab: the build and the fast tests (`headless` and `ci` without the tests labelled `soak` or `slow`), clang-tidy on the changed C++ files, and the Windows builds with GCC (UCRT64) and with Clang (CLANG64) (since SMB-M87/Kinetra-Lab#1014); the sanitizers, coverage, fuzz and the slow tests run only on `main`, and a failure there is fixed in the next pull request.
- A train step (base `integration/*`) gets only CI's light checks: the local run is its build evidence, so write its commands and results in *Verification*. The full CI runs on the branch after the step's merge (gate `checks (train)`), and the train's pull request into `main` reads that run or runs it itself.
- After pushing, read the pull request's checks (`gh pr checks <number>`). The change is verified when the gate passes; until then report "pushed, CI pending".
- Measure only where a decision needs the answer. Screenshots and captures only when the user asks ([media rule](https://github.com/SMB-M87/Kinetra/wiki/Work-agent-guide#repository-documentation)).
- A change that depends on desktop feel, a real GPU driver or performance also needs the user's playtest, which software rendering cannot replace. Report it as open for the user, who plays it after the merge.

## 4. Report

Give a short table with one row per check, the copies check included: command, result (`passed` / `failed` / `not run`), and a note (reason, graphics backend, failing test names). On failure, show the relevant output lines, not the whole log. Never call the change verified when a required check failed or did not run.
