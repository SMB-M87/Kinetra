# Agent guide

The rules for agents and developers in Kinetra and Kinetra-Lab. This directory holds everything that is for agents: these rules and the [skills](skills/README.md); the root `AGENTS.md` only points here, because agents look for it there. Kinetra-Lab's [agent guide](https://github.com/SMB-M87/Kinetra-Lab/blob/main/.agents/README.md) adds only what differs there. Explicit user instructions take precedence over both. Each rule holds its reason where the reason is not obvious; use it to decide edge cases.

## Table of contents

- [Where to read what](#where-to-read-what)
- [Identity and scope](#identity-and-scope)
- [Development cycle](#development-cycle)
- [Verification by impact](#verification-by-impact)
- [Git](#git)
- [Engineering rules](#engineering-rules)
- [Architecture boundaries](#architecture-boundaries)
- [Repository documentation](#repository-documentation)
- [Skills](#skills)

[Project overview](../README.md) · [Documentation index](../docs/README.md)

Directory guides: [skills](skills/README.md).

## Where to read what

Read only what the task needs, and only the sections a row names. Most of a session's cost is context read again on every turn, so open fewer and smaller pieces:

- **Start from the agent map**, `docs/agent-map.md`, which the session's start hook writes (else run `python3 tools/agent_map.py`; [tool](../tools/README.md#agent_mappy)): one generated line per document, module, header, tool and skill, so you open the right file first.
- **Search before opening:** `grep -n '<name>' <path>` (or `git grep -n`) to find the line, then read around it (`sed -n '<from>,<to>p'`).
- **Read a section by its heading**, not a whole file: `awk '/^## Heading/{p=1;print;next} /^## /{p=0} p' <file>`.
- **Cap long output:** `head`, `tail`, `--jq` on `gh api`, `--stat` or `--name-only` on `git diff` and `git log`.

| Task | Read |
| --- | --- |
| Understand how agents and the user work together, from an idea to a release | [How agents work here](../docs/agents.md) |
| Start, plan or hand over a change | The `feature` skill, and the [workflow](../docs/workflow.md) section of the step you are at |
| Build or review a change | The [review checklist](skills/pr-review/checklist.md): mistakes reviews found before |
| Write C++ or CMake | [Conventions](../docs/conventions.md) |
| Add tests | [Test kinds](../docs/testing.md#test-kinds) and [rules for tests](../docs/testing.md#rules-for-tests) |
| Find out what a run did, troubleshoot without print statements | [Troubleshooting as an agent](../docs/workbench.md) |
| Pick a verification level | [Verification levels](../docs/testing.md#verification-levels) (`verify` skill) |
| Write `///` comments, a README or a diagram | The [documentation guide](../docs/documentation.md) section for it |
| Work on one module, or find where a capability lives | Its README, through the [documentation index](../docs/README.md) |
| Dependencies, ownership, why a boundary exists | [Architecture](../docs/architecture.md), [conventions](../docs/conventions.md#engine-or-application); the why in the pull request's design document in the wiki |
| Planned work, or record an idea | The issues of both repositories, searched on key words (`gh api -X GET search/issues -f q='repo:SMB-M87/Kinetra repo:SMB-M87/Kinetra-Lab is:issue <words>'`), planned by version on [the board](../docs/github.md#the-board); the `roadmap` skill |
| Link work across both repositories or to a discussion, or trace an agent's work | [GitHub in the process](../docs/github.md) |
| Use a part of GitHub (milestones, sub-issues, Discussions, the board, a workflow), or find out what a session can reach | [What each part holds](../docs/github.md#what-each-part-holds) and [what a cloud session reaches](../docs/github.md#what-a-cloud-session-reaches) |
| Why an earlier change was made | Its pull request, or its page under *Design documents* in the wiki, when a link, an issue or the user points at it |

## Identity and scope

- Kinetra is a C++20 2D engine: a headless simulation library plus an optional SDL2/OpenGL 3.3 runtime (OpenGL ES 3.0 optional) and launcher.
- Kinetra holds reusable core, its tests and development infrastructure. Demo, Dotio, i4sim, the bundled launcher executable and application tests live in Kinetra-Lab, which tracks Kinetra as the submodule `external/Kinetra`.
- Both build from source on Linux and Windows. CI's reference is Ubuntu 24.04 LTS, plus MSYS2 on Windows with GCC (UCRT64) and Clang (CLANG64).

## Development cycle

Every change follows the [workflow](../docs/workflow.md); the `feature` skill walks through it. The implementing session plans the tests, implements, verifies, reviews its own final diff and fixes what it finds before pushing.

- **The pull request is the record.** Its description ([template](../docs/workflow.md#the-pull-request-description)) holds what and why, the verification and the review notes. After the merge, the `wiki-history` workflow copies it to the wiki as the change's design page; there are no design files in the repository.
- **A plan only for a design choice**: a new mechanism or public API, a boundary between modules or repositories, a data format, or a choice between real alternatives. Its problem, decisions and test plan go at the top of the description before the code, in a draft pull request; a change across Kinetra and Lab has one plan, in the pull request with most of the change. A bug fix, a small refactor or a tuning change needs none.
- Settle open, load-bearing decisions with the user before implementing (`grilling` skill when there are several). Record them in the *Decisions* of the pull request's plan; a decision that sets a rule for later changes also goes into the architecture, the conventions or a contract page.
- Keep refactoring and behavior changes in separate commits.
- **Issues are the backlog** (`roadmap` skill): labels `now`, `next`, `later` and `idea`, an area label and `with-kinetra` or `with-lab` for work in both, the milestone of the version that shows it, a parent issue when it is a step of a large item, and the user as assignee when it waits on the user ([planning by version](../docs/github.md#planning-by-version)). The Projects board shows all of it as the plan; an agent changes the issue and reads the board in the last run of `project-sync` ([the board](../docs/github.md#the-board)). **An issue a session picks up is labeled `now` at once**, and the sync started, so that other sessions see it is taken; an issue already `now` belongs to another session ([claiming an issue](../docs/github.md#claiming-an-issue)). Work across both repositories has one issue, where most of it is. A pull request closes its issue; follow-ups and the user's ideas become issues, never files. Discussions hold the conversations on design and the feedback on a version, and a Projects board only shows what the issues hold ([GitHub in the process](../docs/github.md#what-each-part-holds)).
- **Every part of GitHub that helps to develop, plan, design or record is put to use**, each for what that table says. A change that alters how a part is used changes [GitHub in the process](../docs/github.md) and the skills with it, and measures what a session can reach before a rule depends on it.

## Verification by impact

Choose the lowest level that covers the change; commands are in [testing](../docs/testing.md#verification-levels), Kinetra's targets in its [impact table](../tools/verify/impact.md), Lab's in [Verification in Lab](https://github.com/SMB-M87/Kinetra-Lab/blob/main/.agents/README.md#verification-in-lab).

| Level | When | What to run |
| --- | --- | --- |
| Docs | Only Markdown, comments, skills or agent rules | `python3 tools/check_docs.py`; no build |
| Targeted | Code inside one module; no public header, CMake or dependency change | Incremental build of the affected targets and their CTest entries |
| Full | A public `include/kinetra/` header, CMake, a dependency, several modules, runtime or launcher behavior, or the last commit of a branch with code | The targeted builds and tests of every changed area, then the pull request's CI gate on Ubuntu and Windows. Verified when the gate passes |

- **Keep it fast.** Verify locally only the suites the change touches (the impact table's targets and regex), and leave the rest to CI's gate; no full-suite runs or series of experiments per pull request. Run an experiment or a measurement only where a decision needs its answer, and report it in a line or a short table.
- Report the exact commands, results and blockers. Never call a check passed that did not run; a failed configure or build means verification is incomplete.
- Prove each goal with a check as wide as its wording, or narrow the wording. A goal that names a set (every header, every platform, in a window) needs a check over the whole set.

## Git

- A branch is named `<type>/<topic>` with the conventional-commit types (`feat`, `fix`, `refactor`, `test`, `docs`, `build`, `chore`, `perf`), unless the session names one. Never commit or push to `main`.
- Commit in small logical steps: `type(scope): imperative summary` in English, with an optional body on why. Stage explicit paths, never `git add -A`, and leave unrelated work alone.
- Push the branch when it is complete and open a pull request against `main`, or against the branch below it in a [stack](../docs/workflow.md#stacked-pull-requests). Prefer stacks: a goal that splits into steps that can each be reviewed gets one pull request per step, merged bottom-up.
- Never force-push, rebase published history, tag or change remotes. If SSH is unavailable, push once over HTTPS with the GitHub CLI's credentials: `git -c credential.helper= -c credential.helper='!gh auth git-credential' push https://github.com/<owner>/<repo>.git <branch>`.
- The author reviews its own change ([workflow](../docs/workflow.md#review)) and handles review feedback with `pr-feedback`; an independent `pr-review` runs on the user's request, or in reviewer mode when a sprint's worker starts it for a code pull request.
- A review fix carries everything that names what it changes: the live pull request description and, for a change across both repositories, the other repository's pull request.
- **Trace.** An agent commit keeps the trailers its tool adds (the agent as `Co-Authored-By:`, and its session link, such as `Claude-Session:`); the pull request's *Review notes* end with *Sessions*, a link to each agent session that worked on it; everything an agent posts on GitHub ends with its tool's marker, with the [effort line](../docs/github.md#the-effort-line) above it: tokens written and read and dollars, copied from the session's own numbers ([rules](../docs/github.md#tracing-the-work-of-agents)).
- **Discussions.** They are part of the cycle, for design and for feedback. Agents read the discussions of both repositories when a version is shaped, when a task names one and when `roadmap` collects ideas, and bring what they read into the issues. A cloud session writes there by starting the `discussion` workflow ([tool](../tools/README.md#discussionpy)): a release's review (`release-review` skill) and the reply that links an issue ([linking](../docs/github.md#linking-across-the-two-repositories)). Other answers stay the user's until the user decides otherwise (SMB-M87/Kinetra#237).
- **Merge rule.** The author merges once its final review is done, the required checks are green on the current head, GitHub reports no conflict, every review thread is resolved and every prerequisite pull request has merged, plus a review the user asked for. **No merge on a red `main`:** while the watch's issue of a red `main` is open in the repository (`CI red on main`), only its repair (the pull request that closes it), a docs-only pull request and a pointer-only one merge; [merge_pr.py](../tools/README.md#merge_prpy) refuses the rest (SMB-M87/Kinetra#429). Merge with a merge commit, never a squash: bottom-up for stacks, Kinetra before Lab. The user checks merged work afterwards.
- **Across Kinetra and Lab.** An engine change used by Lab is committed and pushed in Kinetra first, then the pointer is committed in Lab (`git add external/Kinetra`) at a commit on a pushed Kinetra branch. The Lab pull request links the Kinetra one, which merges first; while that branch moves in review, Lab follows it with pointer commits ([workflow](../docs/workflow.md#changes-across-kinetra-and-lab)). A Kinetra change that breaks Lab's build merges only with its Lab fix open in such a pull request: CI's required `lab` job builds Lab against the Kinetra change and fails otherwise ([the Lab check](../docs/workflow.md#the-lab-check)).
- **Pointer-only pull requests.** After the Kinetra merge, a separate Lab pull request moves the pointer to the merge commit on Kinetra `main`: Kinetra's `lab-pointer` workflow opens it and turns on auto-merge ([tool](../tools/README.md#lab_pointersh)). Open one by hand only when the workflow failed, and never push that move onto an open Lab pull request.

*Why:* the author still has the context to fix and test findings; CI checks the complete pushed change; merge commits keep Lab's pointer reachable.

## Engineering rules

Details and examples are in the [conventions](../docs/conventions.md).

- Headers are `.h`, implementations `.cpp`, under the [directory layout](../docs/conventions.md#directory-layout). Leave third-party and generated files unchanged (`src/glad.c`, `include/glad/`, `include/KHR/`).
- Follow `.clang-format` on the files you change; a repository-wide reformat is its own commit, listed in `.git-blame-ignore-revs`.
- Code compiles warning-free under `KINETRA_WARNINGS`: fix the cause, do not suppress it.
- Prefer RAII, const-correctness, explicit ownership, value types and standard C++20; no global mutable state.
- Simulation results are deterministic for a given seed: inject seeded generators, never `std::rand` or `std::random_device`.
- Name units and tuning constants (`constexpr`). More than two related boolean flags become an `enum class` state.
- Keep functions focused: commented sections, more than about 60 lines or boolean flag parameters call for extraction. Add patterns and abstraction only where they remove real duplication or complexity.
- Validate untrusted input at boundaries with actionable errors; never swallow exceptions.
- Preserve public contracts, units, timing and application behavior unless the pull request's plan changes them. Add a dependency or backend only for a need the plan records.
- **Own code first.** Prefer writing the project's own code over taking a third-party library. A library may be proposed with its trade-off, but what can reasonably be built is built: the UI kit is built in Kinetra, not taken from Dear ImGui. *Why:* the project is the place to learn and own these mechanisms (decided with the user on 2026-12-09).

## Architecture boundaries

- Mechanisms belong in Kinetra, game rules in applications. A mechanism without a game rule that is an engine topic (simulation, view, runtime, launcher) lives in Kinetra even with one user; its tuning values and labels become parameters ([engine or application](../docs/conventions.md#engine-or-application)). Command-line numbers, program paths, JSON readers, image writers and test helpers stay in Lab.
- A mechanism moved in from one application is made general first: unit-bound tolerances become arguments, and its tests run under translation and at another scale. The move may rename or split public API, with Lab and the consumer test following in the same stack.
- Math, physics, collision, spatial queries, navigation and steering stay headless: no SDL or OpenGL.
- Engine modules never depend on Lab. External consumers use `include/kinetra/` and the `Kinetra::` targets; no GLAD, OpenGL or SDL types in public interfaces.
- World generation, AI decisions, combat, difficulty, spawning, bindings and fixed rates are application policy. The launcher menu, session hosting and overlays belong to `Kinetra::Launcher` and the runtime; applications supply content and actions.
- A target is a useful linking boundary, not one per directory. A boundary change is recorded in the pull request's *Decisions* and in the [architecture](../docs/architecture.md), and updates the consumer test.

## Repository documentation

- **Code.** Every public type, function and non-trivial member in a header gets a `///` summary of its contract: purpose, units and coordinate space, ownership and lifetime, preconditions, invariants, invalid input and, where relevant, thread-safety. In `.cpp` files, explain *why* at each algorithm, invariant, workaround and tuning constant. Update comments in the commit that changes the behavior ([guide](../docs/documentation.md#code-comments)).
- **Modules.** Each module (engine subsystem, application, launcher, test suite) has one README with real content, after the [module template](../docs/documentation.md#module-readme-template), describing the current state. A subdirectory gets a README only when it has something of its own to say.
- **One place per concept.** Explain it there and link to it. When a change alters a rule, procedure, term or name, find and change every copy in the same commit: `python3 tools/check_copies.py --term '<old wording>' --term '<key word>'` (in Lab `external/Kinetra/tools/check_copies.py`) for Markdown and YAML, then `git grep --recurse-submodules -n -i '<word>'` for each label, key, flag or name that moves, which also finds code and comments. Read every hit.
- **Media.** Captures are refreshed only when the user asks; a change does not refresh them on its own. Then refresh the captures that a media guide names for the change, and no others: [Kinetra's GIFs](../docs/media/README.md#which-gifs-a-change-makes-stale) and [Lab's captures](https://github.com/SMB-M87/Kinetra-Lab/blob/main/docs/media/README.md#which-captures-a-change-makes-stale), rendered in Lab.
- **Wiki.** The repository is the source of all documentation; after each merge to `main` the `wiki-history` workflow publishes every maintained page to the repository's wiki, which is where people read it ([tool](../tools/README.md#wiki_publishpy)). Never edit a published page in the wiki: the next run overwrites it. A new page needs a `# ` title and a path whose page name is free; `check_docs.py` checks both.
- Diagrams show implemented code and state their takeaway. Pages follow the [page layout](../docs/documentation.md#page-layout), end with **Open points** when gaps exist, and replace outdated text instead of appending to it.
- Documentation and comments are in English; talk to the user in Dutch.
- **Write and answer to teach**, visual first: a diagram where it explains faster than a table or prose, the why before the how, Mermaid on GitHub and text diagrams in chat ([writing to teach](../docs/documentation.md#writing-to-teach)).

## Skills

Repository skills live in [.agents/skills/](skills/README.md), next to this guide (`.claude/skills` links there), shared by both repositories; the overview says when to use each. They stay agent-neutral: no model names, and an agent's command only as an example next to the action. A change to a skill updates its `README.md` and the overview in the same commit.
