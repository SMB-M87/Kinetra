# One change

How one change moves from an issue to a merge in Kinetra and Kinetra-Lab, for a person or an agent alike. The `feature` skill runs these steps, and in a sprint the [worker](Skill-worker) skill adds who checks and who merges ([roles](Work-roles)); the rules behind them are in the [agent guide](Work-agent-guide).

## Table of contents

- [From issue to merge](#from-issue-to-merge)
- [The life of an issue](#the-life-of-an-issue)
- [The cycle](#the-cycle)
- [The pull request description](#the-pull-request-description)
- [Review](#review)
- [Branches and commits](#branches-and-commits)
- [Stacked pull requests](#stacked-pull-requests)
- [Changes across Kinetra and Lab](#changes-across-kinetra-and-lab)

[Documentation index](Home) · [Way of working](Work) · [Roles](Work-roles) · [Agent rules](Work-agent-guide) · [Where what lives](Work-github)

## From issue to merge

```mermaid
flowchart TD
    I["Issue, labelled next"] -->|"claim: label now"| U["Understand: issue, code, checklist"]
    U --> D{"A design choice?"}
    D -->|yes| P["Plan in a draft pull request,<br/>decisions settled with the user"]
    D -->|no| T["Test plan, or a failing test"]
    P --> T
    T --> B[Implement in small commits]
    B --> V[Verify by impact]
    V -->|"fails, or own review finds"| B
    V --> O["Pull request: description complete"]
    O --> K{"CI green on the head,<br/>check by risk level passed?"}
    K -->|"no: fix in new commits"| B
    K -->|yes| M["Merge commit on main:<br/>wiki-history, lab-pointer, writer"]
```

*Takeaway:* one issue becomes one pull request, and the pull request is the record: its description is what the wiki keeps after the merge.

**Why this shape.** Sessions share no memory, so a change is cut to the size one session can carry and one reviewer can take in, and everything that must outlive the session is written where the next reader looks. A decision is made in a conversation, with the user or in a review, but it is kept only when it is written down: in the issue as *Decided with the user on \<date\>*, or in the pull request's *Decisions*. A chat is never the only place a decision lives.

## The life of an issue

```mermaid
stateDiagram-v2
    state "idea" as Idea
    state "later" as Later
    state "next" as Next
    state "now" as Now
    state "now, pull request open" as Open
    state "closed" as Closed
    [*] --> Idea: a wish of the user
    Idea --> Later: the user agrees, not yet shaped
    Idea --> Next: the user agrees, shaped
    Later --> Next: shaped and unblocked
    Next --> Now: claimed before the first commit
    Now --> Next: stopped without a pull request
    Now --> Open: pull request opened
    Open --> Closed: the merge, by Closes
    Closed --> [*]
```

*Takeaway:* the label says who may take an issue: `next` is free, `now` is in someone's hands until the merge that closes it.

The labels are the [roadmap](Skill-roadmap) skill's; the board's columns follow them through the `project-sync` workflow ([claiming an issue](Work-github#claiming-an-issue)). A version is the issue's milestone, and only the user adds an issue to a sprint's version ([planning by version](Work-github#planning-by-version)).

## The cycle

1. **Understand.** Work starts from an issue, a discussion or a request from the user, and the pull request links where it came from ([linking](Work-github#linking-across-the-two-repositories)). Read the issue, the code, tests and docs around the change, and the [review checklist](Skill-pr-review-checklist); search the issues of both repositories for the topic. Facts you can look up are your job; decisions are the user's.
   **Claim the issue at once:** label it `now`, take `next` or `later` off and start `project-sync`, so every other session sees it is taken. An issue already `now` is someone else's. In a sprint the orchestrator claims it before the worker starts.
2. **Plan, for a design choice:** a new mechanism or public API, a boundary between modules or repositories, a data format, or a choice between real alternatives. Write the plan at the top of the pull request description ([template](#the-pull-request-description)) and open the pull request as a draft early. Settle load-bearing decisions with the user first (`grilling` when there are several). A bug fix, a small refactor or a tuning change needs no plan.
3. **Test plan.** List the scenarios each goal affects and the check that proves each one ([rules for tests](Tools-testing#rules-for-tests)). A bug fix starts with a test that fails; a refactor starts with tests that pin the current behavior.
4. **Implement** in small steps that compile and keep the tests passing, refactoring and behavior change in separate commits. Write no comments: names carry the code, and the module page takes the contract and the *why* ([guide](Work-documentation#code-comments)). An unrelated bug becomes an issue.
5. **Verify** at the [level](Tools-testing#verification-levels) the diff needs (`verify` skill); each goal needs a check as wide as its wording.
6. **Review** your own final diff ([below](#review)) and fix what you find.
7. **Document** by naming in *What and why* what a reader must learn. The author does not edit the explaining pages: after the merge a [writer](Skill-writer) brings them up to date on the `wiki` branch of each repository (SMB-M87/Kinetra#439, SMB-M87/Kinetra-Lab#1078). The pull request says `Closes #<n>`; follow-ups become issues.
8. **Push and merge.** Push the branch, complete the description and open the pull request against `main`, or against the branch below in a stack. Fix failing checks on the branch. Who merges depends on who works: on the user's request the author merges under the [merge rule](Work-agent-guide#git) and reports in Dutch; in a sprint a worker merges a docs-only pull request itself and the orchestrator merges the rest once their check by [risk level](Work-roles#who-tests-a-pull-request) approved.

Three things follow a merge: `wiki-history` copies the description to the wiki as the change's design page, `lab-pointer` moves Lab's submodule to Kinetra's new `main` after a Kinetra merge ([below](#changes-across-kinetra-and-lab)), and whoever merged starts the writer.


## The pull request description

Write it to a scratch file, never into the repository; a pull request opened in the browser starts from `.github/pull_request_template.md`, a copy of the template below that changes with it. After the merge, the `wiki-history` workflow copies it to the wiki as the change's design page ([tool](Tools#wiki_designpy)), so it must make sense on its own.

```markdown
<!-- Only for a change with a design choice: -->
## Problem
What is wrong or missing, with evidence (`path:line`, measurements). The goals, which the test
plan proves, and the non-goals.

## Decisions
| Decision | Choice | Why |
The decisions settled with the user, then how it works, with a diagram when structure or
interaction changes. For a stack: the steps with their pull requests.

## Test plan
| Goal or scenario | Check | Level |

<!-- Every pull request: -->
## What and why
What changed and why, in a few lines; `Closes #<n>`.

<!-- Only for a change a viewer can see; leave the section out otherwise: -->
## Release video
- **Title card** A few words.
- **Plain narration** One spoken line in plain language: what a viewer sees.
- **Programmer narration** One spoken line that names the mechanism or the choice.

## Verification
Commands and results, failure evidence for new critical tests, checks still pending.

## Review notes
The author's findings and how they were resolved; remaining limits, merge order.
### For the next worker
A worker's pull request only: what cost time, or what the next step must know.
Sessions: a link to each agent session that wrote, reviewed or answered feedback on it.
```

Before opening or updating a pull request, run `python3 tools/check_record.py --body <file> --range origin/main..HEAD` on the description: the `Record` check runs the same on GitHub, also after each edit of the description ([tool](Tools#check_recordpy)).

A step of a stack starts with its place in the stack and "merge after #<n>"; the plan sits on the first step. *Release video* is for a change that a viewer of Kinetra-Lab can see: a version's text and video are written from these blocks of its pull requests ([making a version](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-release#making-a-version)). A pull request with nothing to film leaves the whole section out, heading included, rather than writing "none": documentation, tests, tools and refactoring never have one. Decided with the user on 2026-12-09 (SMB-M87/Kinetra#280).

## Review

In the implementing session, try to disprove each goal before pushing. Read the whole diff against the pull request base (`git diff <base>...HEAD`, plus uncommitted changes) and check:

- **Correctness and boundaries.** Edge cases, invalid input, ownership, determinism; engine versus application, headless versus runtime, public versus private headers.
- **Tests.** Each affected scenario has a check, and each check would fail if the implementation dropped the rule.
- **Readability.** Names, function size, flag arguments, magic numbers, duplication.
- **Docs.** Module README, its contracts and diagrams match the code; own source holds no comments. Captures are refreshed only when the user asks ([rule](Work-agent-guide#repository-documentation)).
- **Copies.** For each rule, term or name the branch changes, `python3 tools/check_copies.py --term '<old wording>'` (in Lab `external/Kinetra/tools/check_copies.py`) and `git grep --recurse-submodules -n -i '<word>'`; read every hit and change every copy.
- **Known mistakes.** None of the [review checklist](Skill-pr-review-checklist).

Record the findings in *Review notes*. The user can ask for an independent review (`pr-review`); feedback on GitHub is handled with `pr-feedback` in new commits on the same branch, never by force-push. Reviewer and author discuss a point for at most two rounds; then the author's last answer stands and the reviewer lists the point for the user. Checks a review proposes go to the [review checklist](Skill-pr-review-checklist#adding-a-check).

**Review access.** A review session needs write access to post its review. In a Claude Code cloud session, both repositories' identical `.claude/settings.json` allow, without a prompt, the tools that attach a repository and read, post and resolve a review; a review across both repositories starts in one and attaches the other (step 0 of `pr-review`). Only when the attach fails does the author ask the user, once, for access. Codex loads [`.codex/config.toml`](https://github.com/SMB-M87/Kinetra/blob/main/.codex/config.toml), which preapproves the same GitHub actions; use the `COMMENT` action for agent reviews.

## Branches and commits

- **A branch** is `<type>/<topic>`, from an up-to-date `main` or from the branch below in a stack, such as `refactor/i4sim-mover-state`; in a sprint the brief names it.
- **A commit subject** is `type(scope): imperative summary`, in English, about 72 characters at most, such as `refactor(i4sim): replace mover flags with MoverState`. The body is optional: why, and the observable effect. The types are `feat`, `fix`, `refactor`, `test`, `docs`, `build`, `chore` and `perf`.
- **Commit early and small**, with explicit paths, and keep the session trailers: a commit is the record, so the chat need not be.

## Stacked pull requests

An issue is one pull request ([Git rules](Work-agent-guide#git)). A stack is the exception: split only where a reviewer could not take it in otherwise, where a part must merge on its own (a safety net before a refactor, a Kinetra change before its Lab use), or where two workers would otherwise wait on each other. Then each step compiles, passes its tests and makes sense alone, and its pull request is based on the one below.

```mermaid
flowchart LR
    M[main] --> S1["step 1<br/>base: main"]
    S1 --> S2["step 2<br/>base: step 1"]
    S2 --> S3["step 3<br/>base: step 2"]
    S1 -. "feedback on step 1:<br/>merge up" .-> S2
    S2 -. "merge up" .-> S3
```

*Takeaway:* every pull request shows only its own step; changes flow up by merging, and the stack merges bottom-up.

- Create each branch from the one below and open its pull request against it, bottom-up. Independent changes get their own branches from `main`.
- Feedback on a step is committed on that step's branch, then merged into each branch above (`git switch <above> && git merge --no-edit <below>`); never rebase or force-push a pushed step.
- The author merges bottom-up with merge commits. When GitHub does not move the next base to `main` itself, `gh pr edit <n> --base main`.

## Changes across Kinetra and Lab

```mermaid
sequenceDiagram
    participant A as Author
    participant K as Kinetra pull request
    participant L as Lab pull request
    participant P as lab-pointer workflow
    A->>K: push first, open
    A->>L: pointer at the Kinetra branch commit, open, links Kinetra's
    K->>L: the lab job builds this Lab pull request
    A->>K: merge first, with a merge commit
    A->>L: then merge, with a merge commit
    P->>P: on the push to main, or within the hour
    P->>L: opens the pointer-only pull request to Kinetra's merge commit, auto-merge on
```

*Takeaway:* Kinetra goes first at each step, so the commit Lab's pointer names is always one Kinetra has; after the merge the workflow, not a person, moves the pointer to Kinetra's `main`.

- Mechanisms change in Kinetra, application policy in Lab. The work is **one issue**, in the repository with most of it, with a section for the other's part ([linking](Work-github#linking-across-the-two-repositories)). Each repository gets its own branch and pull request; the plan lives in the pull request with most of the change, and the other links it.
- Push Kinetra first, so Lab's pointer can be fetched. While the Kinetra branch moves in review, Lab follows it with pointer commits.
- Merge with a merge commit, never a squash, so Lab's pointer stays reachable. After both merge, Kinetra's `lab-pointer` workflow opens the pointer-only pull request to Kinetra's merge commit within the hour and turns on auto-merge ([tool](Tools#lab_pointersh)); open one by hand only when the workflow failed, and never push that move onto an open Lab pull request. Which pointer moves skip Lab's build is in [Lab's rule](https://github.com/SMB-M87/Kinetra-Lab/wiki/Work-agent-guide#verification-in-lab).
- Branch protection on `main` requires the `CI / checks` status: a red check is fixed on the branch, never bypassed.

### The Lab check

CI's `lab` job builds Kinetra-Lab, every target and test included, with `external/Kinetra` replaced by the Kinetra pull request's merge commit (Lab's `dev` preset); `CI / checks` requires it. It runs no tests: Lab's fast tests take 17 to 20 minutes on the runner, the build 24 seconds with a warm cache (measured 2026-12-11). So it catches a compile break, such as a renamed or removed API; **a behaviour break is still caught only by Lab's pointer pull request**, which runs Lab's tests. It builds the open Lab pull request that links the Kinetra one (`SMB-M87/Kinetra#<n>`, `Kinetra#<n>` or its URL) and changes `external/Kinetra`, or else Lab `main` ([tool](Tools#lab_refpy)). That Lab pull request must come from a branch of Kinetra-Lab itself: a fork's is never built, because the run on `main` saves the compiler cache that every pull request restores. *Why:* the `lab-pointer` workflow waits only for a Lab pull request that is already open, so a Kinetra change that broke Lab with its fix still planned moved the pointer onto the break, and the pointer pull request went red four times on 2026-12-11 (SMB-M87/Kinetra#369).

- **A change that breaks Lab on purpose**, such as a renamed or removed public API: open the Lab fix as a pull request that links the Kinetra one and moves `external/Kinetra` to the Kinetra branch commit, then re-run the `lab` job. It builds that pair, and after the Kinetra merge the pointer workflow waits for the Lab pull request. If the Lab fix cannot be ready, keep the old API one step longer, deprecated, and remove it in a later step after Lab moved.
- **Red, but not this change:** when the `lab` job of the latest CI run on `main` is red as well, Lab `main` already fails against Kinetra `main`. The failure message names the Lab commit and the Kinetra commit it built. Fix Lab first, then re-run the job; do not merge around it.
- On a push to `main` the job builds the pair of the merged pull request, which is the baseline above, and saves the compiler cache that pull requests read.
