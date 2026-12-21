# Agent guide

Every session of an agent starts by reading one short file with the binding rules. A short file cannot also explain them. This page does: each rule with its reason, so that you can decide what it means in a case nobody thought of. It is a page to look something up in, by its heading, and not one to read from top to bottom.

The short file is the [rule kernel](https://github.com/SMB-M87/Kinetra/blob/main/AGENTS.md); it also has the list of words and which page to read for a task. Kinetra-Lab's [agent guide](https://github.com/SMB-M87/Kinetra-Lab/wiki/Work-agent-guide) adds only what differs there. An explicit instruction of the user goes before all of this.

## Table of contents

- [Identity and scope](#identity-and-scope)
- [Development cycle](#development-cycle)
- [Verification by impact](#verification-by-impact)
- [Git](#git)
- [Engineering rules](#engineering-rules)
- [Architecture boundaries](#architecture-boundaries)
- [Repository documentation](#repository-documentation)
- [Skills](#skills)

[Way of working](Work) · [Project overview](Project-overview) · [Documentation index](Home)

## Identity and scope

Kinetra is a 2D engine in C++20: a simulation library that needs no window, and an optional runtime with SDL2 and OpenGL 3.3 (or OpenGL ES 3.0) and a launcher. It holds what is reusable, with its tests and tools. The games (Demo, Dotio, Evo, i4sim), the launcher program and their tests are in Kinetra-Lab, which has Kinetra as the submodule `external/Kinetra`.

Both build from source on Linux and Windows. CI's reference is Ubuntu 24.04 LTS, and MSYS2 on Windows with GCC (UCRT64) and Clang (CLANG64).

## Development cycle

Every change follows [one change](Work-workflow), and the `feature` skill walks you through it. The session that builds a change also plans its tests, verifies it, reviews it and fixes what it finds, before it pushes.

- **The pull request is the record.** Its [description](Work-workflow-description) becomes the change's page in the wiki. There are no design files in the repository.
- **A plan only for a design choice:** a new mechanism or public API, a boundary between modules or repositories, a data format, or a choice between real alternatives. It goes at the top of the description, in a draft pull request, before the code. A bug fix, a small refactor or a tuning change needs none.
- **Settle load-bearing decisions with the user before you build** (`grilling` when there are several) and record them under *Decisions*. A decision that sets a rule for later changes also goes into the architecture, the conventions or a contract page.
- **Refactoring and new behavior go in separate commits.**
- **Issues are the backlog** (`roadmap` skill). Each has a state label (`now`, `next`, `later`, `idea`), an area label and the milestone of its version ([planning](Work-github-planning)). Work across both repositories has one issue and one plan, where most of the change is, and the label `with-kinetra` or `with-lab`. A pull request closes its issue. Follow-ups and the user's ideas become issues, never files.
- **Label an issue `now` at once when you pick it up,** and start the sync, so that others see it is taken. An issue already `now` belongs to another session ([claiming](Work-github-planning#claiming-an-issue)).
- **An issue that waits on the user** has the user as assignee. Nothing that builds on it starts until the user has answered; other work goes on.
- **The board shows, the issue decides.** Change the issue, and read the board in the last run of `project-sync` ([the board](Work-github-board)).
- **Every part of GitHub that helps is used** for [the one thing it holds](Work-github#what-each-part-holds). A change that alters how a part is used changes that page and the skills with it, and measures what a session can reach before a rule depends on it.

## Verification by impact

Choose the lowest level that covers the change. The commands are in [testing](Tools-testing#verification-levels), Kinetra's targets in its [impact table](Tools-verify-impact), Lab's in [Verification in Lab](https://github.com/SMB-M87/Kinetra-Lab/wiki/Work-agent-guide#verification-in-lab).

| Level | When | What to run |
| --- | --- | --- |
| Docs | Only Markdown, comments, skills or agent rules | `python3 tools/check_docs.py`; no build |
| Targeted | Code inside one module; no public header, CMake or dependency change | Incremental build of the affected targets and their CTest entries |
| Full | A public `include/kinetra/` header, CMake, a dependency, several modules, runtime or launcher behavior, or the last commit of a branch with code | The targeted builds and tests of every changed area, then the pull request's CI gate on Ubuntu and Windows. Verified when the gate passes |

- **Keep it fast.** Run only the suites the change touches and leave the rest to CI. No full-suite runs or series of experiments per pull request. Measure only where a decision needs the answer, and report it in a line or a short table.
- **Report the exact commands, results and blockers.** Never call a check passed that did not run. A failed configure or build means the verification is not complete.
- **Prove each goal with a check as wide as its wording,** or narrow the wording. A goal about a set (every header, every platform, in a window) needs a check over the whole set.

## Git

- **Branch:** `<type>/<topic>` with the types of commits (`feat`, `fix`, `refactor`, `test`, `docs`, `build`, `chore`, `perf`), unless the session names one. Never commit or push to `main`.
- **Commit** in small logical steps: `type(scope): imperative summary` in English, with an optional body on why. Stage explicit paths, never `git add -A`, and leave unrelated work alone.
- **One issue, one pull request.** Push the branch when it is complete and open the pull request against `main`, or against the branch below it in a [stack](Work-workflow-lab#stacked-pull-requests). Split only where a reviewer could not take it in, a part must merge on its own, or two workers would wait on each other. *Why:* every pull request pays for a session, the mandatory reading, rounds of CI and a check.
- **Never** force-push, rebase published history, tag or change remotes. When SSH is unavailable, push once over HTTPS with the GitHub CLI's credentials: `git -c credential.helper= -c credential.helper='!gh auth git-credential' push https://github.com/<owner>/<repo>.git <branch>`.
- **Review.** The author reviews its own change ([how](Work-workflow#review)) and handles feedback with `pr-feedback`. An independent `pr-review` runs when the user asks, or in reviewer mode when a sprint's worker starts it for a code pull request. A fix carries everything that names what it changes: the description, and the other repository's pull request in a change across both.
- **Trace.** Keep the trailers the agent's tool adds to a commit. *Review notes* end with *Sessions*. Everything an agent posts ends with the [effort line](Work-usage-tracing#the-effort-line) and its tool's marker ([rules](Work-usage-tracing)).
- **Discussions** are for design and feedback. Read those of both repositories when a version is shaped, when a task names one and when `roadmap` collects ideas, and bring what you read into the issues. A session posts only the review of a release and the reply that links an issue, through [a workflow](Tools-github#posting-in-a-discussion). Other answers are the user's until the user decides otherwise.

**The merge rule.** The author merges once all of this holds:

- its final review is done, and so is a review the user asked for;
- the required checks are green on the current head;
- GitHub reports no conflict;
- every review thread is resolved;
- every prerequisite pull request has merged;
- `main` is not red. While the issue `CI red on main` is open, only its repair, a docs-only and a pointer-only pull request merge, and the [merge tool](Tools-merge) refuses the rest ([when main is red](Work-gate#when-main-is-red)).

Merge with a merge commit, never a squash: bottom-up for a stack, Kinetra before Lab. The user checks merged work afterwards.

**Across Kinetra and Lab.** An engine change that Lab uses is pushed in Kinetra first. Lab's pointer then names a commit on that pushed branch, in a pull request that links Kinetra's. A change that breaks Lab's build merges only with its Lab fix open in such a pull request. After the merge a workflow moves the pointer to `main`; do that by hand only when it failed, and never on an open Lab pull request ([the steps](Work-workflow-lab#changes-across-kinetra-and-lab)).

*Why these rules:* the author still has the context to fix what is found, CI checks the change as it was pushed, and merge commits keep the commit that Lab points at reachable.

## Engineering rules

Details and examples are in the [conventions](Work-conventions).

- Headers are `.h`, implementations `.cpp`, in the [directory layout](Work-conventions-layout#directory-layout). Leave third-party and generated files unchanged (`src/glad.c`, `include/glad/`, `include/KHR/`).
- Follow `.clang-format` on the files you change. A repository-wide reformat is its own commit, listed in `.git-blame-ignore-revs`.
- Code compiles warning-free under `KINETRA_WARNINGS`: fix the cause, do not suppress it.
- Prefer RAII, const-correctness, explicit ownership, value types and standard C++20. No global mutable state.
- Simulation results are deterministic for a given seed: inject seeded generators, never `std::rand` or `std::random_device`.
- Name units and tuning constants (`constexpr`). More than two related boolean flags become an `enum class` state.
- Keep functions focused. Sections that need a heading, more than about 60 lines or boolean flag parameters call for extraction. Add patterns and abstraction only where they remove real duplication or complexity.
- Validate untrusted input at boundaries with actionable errors, and never swallow exceptions.
- Preserve public contracts, units, timing and application behavior unless the pull request's plan changes them. Add a dependency or backend only for a need the plan records.
- **Own code first.** A library may be proposed with its trade-off, but what can reasonably be built is built: the UI kit is Kinetra's own, not Dear ImGui. *Why:* the project is the place to learn and own these mechanisms.

## Architecture boundaries

- **Mechanisms belong in Kinetra, game rules in applications.** A mechanism without a game rule that is an engine topic (simulation, view, runtime, launcher) lives in Kinetra even with one user, and its tuning values and labels become parameters ([engine or application](Work-conventions-layout#engine-or-application)). Command-line numbers, program paths, JSON readers, image writers and test helpers stay in Lab.
- **A mechanism that comes from one application is made general first.** Tolerances that depend on its unit become arguments, and its tests run moved to another place and at another scale. The move may rename or split public API, with Lab and the consumer test following in the same stack.
- **Math, physics, collision, spatial queries, navigation and steering stay headless:** no SDL or OpenGL.
- **The engine never depends on Lab.** Outside projects use `include/kinetra/` and the `Kinetra::` targets. No GLAD, OpenGL or SDL types in public interfaces.
- **Application policy** is world generation, AI decisions, combat, difficulty, spawning, bindings and fixed rates. The launcher's menu, hosting a session and overlays belong to `Kinetra::Launcher` and the runtime; applications supply content and actions.
- **A target is a useful linking boundary,** not one per directory. A change of a boundary is recorded in *Decisions* and in the [architecture](Engine-architecture), and updates the consumer test.

## Repository documentation

- **Code.** Own source holds no comments, in any language. A contract goes on the module's page under *Invariants and contracts*, a reason under *How it works*, and where a name or a small type can carry a unit or a rule, prefer that. `check_comments.py` enforces it ([where a comment's content goes](Work-documentation#code-comments)).
- **Modules.** Each module has one page with real content, after the [template](Work-documentation-templates#a-page-about-a-module), that describes the current state.
- **One place per concept.** Explain it there and link to it. When a change alters a rule, procedure, term or name, find and change every copy in the same commit: `python3 tools/check_copies.py --term '<old wording>' --term '<key word>'` (in Lab `external/Kinetra/tools/check_copies.py`), then `git grep --recurse-submodules -n -i '<word>'` for each label, key, flag or name that moves. Read every hit.
- **Media.** Captures are refreshed only when the user asks. Then refresh the ones that a media guide names for the change, and no others: [Kinetra's GIFs](Engine-media#which-gifs-a-change-makes-stale) and [Lab's captures](https://github.com/SMB-M87/Kinetra-Lab/wiki/Media#which-captures-a-change-makes-stale), rendered in Lab.
- **Wiki.** The repository is the source of all documentation, and a workflow publishes it. Never edit a page in the wiki: the next run overwrites it ([changing a page](Work-documentation-wiki)). A new page needs a `# ` title and a free name.
- **Pages** follow the [shape of a page](Work-documentation-writing#the-shape-of-a-page). Diagrams show implemented code and state their takeaway. Replace outdated text instead of appending to it, and end with **Open points** when gaps exist.
- **Language.** Documentation is in English; talk to the user in Dutch.
- **Write and answer to teach,** visual first, the why before the how ([writing to teach](Work-documentation-writing)).

## Skills

The steps of each skill are in `.agents/skills/` on `main` (`.claude/skills` links there), shared by both repositories; the [overview](Skills) says when to use which. They stay agent-neutral: no model names, and an agent's command only as an example next to the action. A change to a skill updates its page and the overview too.
