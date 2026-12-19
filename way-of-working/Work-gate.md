# The gate

What must be green before a pull request merges into `main`, why there is one required check and not a dozen, how a docs-only change gets through in a minute, and what happens when `main` itself turns red. [Testing and verification](Tools-testing#continuous-integration) holds each job and step of CI; this page explains how they make one gate.

## Table of contents

- [The gate at a glance](#the-gate-at-a-glance)
- [Why one required check](#why-one-required-check)
- [The docs-only path](#the-docs-only-path)
- [What a push to main adds](#what-a-push-to-main-adds)
- [When main is red](#when-main-is-red)
- [The gate of the wiki branch](#the-gate-of-the-wiki-branch)

[Documentation index](Home) · [Way of working](Work) · [One change](Work-workflow) · [The automation](Work-automation) · [Testing and verification](Tools-testing)

## The gate at a glance

```mermaid
flowchart LR
    PR["pull request:<br/>opened or pushed"] --> Ch{"changes: only Markdown,<br/>docs/ or .agents/?"}
    Ch -->|yes| D["changes runs the<br/>docs check itself"]
    Ch -->|"no, or in doubt"| B["linux, windows x2,<br/>web, lab"]
    D --> K["checks: the one<br/>required status"]
    B --> K
    K -->|green on the head| M["merge_pr.py:<br/>all checks, no conflict,<br/>main not red"]
    M --> Main["merge commit<br/>on main"]
    Main -->|"CI runs again"| R{"main green?"}
    R -->|red| Stop["only the repair,<br/>docs-only or pointer-only<br/>merge"]
    Stop -->|"repair merges"| Main
```

*Takeaway:* a pull request passes through one required status, `checks`, whichever path it took; the merge itself also asks whether `main` is red, and a red `main` lets only its repair and changes that cannot make it redder through.

## Why one required check

GitHub's ruleset on `main` of Kinetra requires exactly one status: `checks`, from the workflow `CI` (`.github/workflows/ci.yml`). The same ruleset forbids deleting `main` and rewriting its history, asks for a pull request and allows only merge commits. One required name instead of one per job has two reasons:

- **The jobs change, the rule does not.** When a job is added (the `web` job, #218; the `lab` job, SMB-M87/Kinetra#369), only `checks` learns about it; the ruleset, which only the user can edit, stays as it is.
- **A skipped job is not a passed one.** GitHub counts a skipped required job as passed. So `checks` runs on `always()`, reads the result of every job it needs, and passes only when either `linux`, both `windows` entries, `web` and `lab` all succeeded, or the docs-only path was taken and the build jobs were all skipped. A cancelled run, or a build job that skipped for another reason, fails it.

The required status is the floor, not the whole gate. `merge_pr.py`, the one way agents merge ([orchestrate, step 5](Skill-orchestrate-steps#5-merge-alone-or-by-train)), asks more: the newest run of every check on the head finished as success, neutral or skipped, so the `record` check of the description ([the automation](Work-automation#record-the-description-and-the-commits)) and CodeQL count too; the head is still the sha the worker reported; GitHub sees no conflict; and `main` is not red. The rest of the [merge rule](Work-agent-guide#git), such as resolved threads and merged prerequisites, stays with whoever merges.

## The docs-only path

Many pull requests change only pages, and a full CI run costs a Windows runner, a WebAssembly build and a build of Lab. So the first job, `changes`, asks one question: can this pull request change the build or the tests?

```mermaid
flowchart TD
    F["files changed since<br/>the merge base"] --> T{"the filter keeps a build for<br/>CMakeLists.txt, a header,<br/>a source, a tool, ci.yml?"}
    T -->|no: the filter is broken| Full[full run]
    T -->|yes| Q{"every file Markdown,<br/>under docs/ or .agents/,<br/>and not the impact table?"}
    Q -->|"no, or doubt"| Full
    Q -->|yes| Skip["skip_build: the docs<br/>check runs in changes"]
```

*Takeaway:* the path fails closed: any doubt, a broken filter or a missing merge base runs every build, so a source change can never slip through as "docs".

A docs-only pull request still runs `check_comments.py` and `check_docs.py` (with the `wiki` branch fetched), so a broken link stops it. It is also the one kind of change that may merge while `main` is red, and the one a worker merges itself in a sprint ([who tests a pull request](Work-roles#who-tests-a-pull-request)): with no build in it, it cannot break one.

## What a push to main adds

Each merge commit runs `CI` again on `main`, with the same jobs as a pull request. In Kinetra nothing runs on `main` only; the run differs in three ways:

- **It checks the merge itself.** Two pull requests that were each green can still break together; the run on the merge commit is the first that sees them both.
- **Its `lab` job builds the pair that merged:** Kinetra `main` with the Lab pull request that was paired with the Kinetra one, or Lab `main` ([lab_ref.py](Tools#lab_refpy)). That build is the baseline a red `lab` job on a pull request is compared with ([the Lab check](Work-workflow#the-lab-check)).
- **It fills the caches.** Only a run on `main` saves the compiler caches that every pull request restores, and every run on `main` has its own concurrency group, so no merge's run is cancelled by the next.

Kinetra-Lab's `main` runs more than its pull requests: the sanitizers, the fuzzer, coverage and the soak and slow tests run there only, because they take too long for every pull request ([verify skill](https://github.com/SMB-M87/Kinetra/blob/main/.agents/skills/verify/SKILL.md)). A failure that only those jobs show is the most common way a `main` turns red without any pull request having been red.

## When main is red

A red `main` is everyone's problem: the next pull request is tested against a base that already fails, so its own red tells nothing, and each further merge adds a change to the range the repair has to search. On 2026-12-17 and 18, Lab's `main` was red on `windows (UCRT64)` for 18 runs in a row while 17 pull requests merged, and the repair came eight hours after the watch had opened its issue (SMB-M87/Kinetra#429). Since then a red `main` stops the next merge.

```mermaid
stateDiagram-v2
    [*] --> Green
    Green --> Red: a run of CI on main fails
    Red --> Watched: the watch opens "CI red on main", label now
    Watched --> Watched: later red runs add nothing
    Watched --> Green: the next green run closes the issue
```

*Takeaway:* `main` is blocked while the watch's issue is open, not while a run is red; the issue opens at the first red run and closes itself at the next green one.

- **The watch.** Each repository has one, in its `after-ci.yml`: in Kinetra the `red-main-watch` job runs [red_main_watch.py](Tools#red_main_watchpy) (since SMB-M87/Kinetra#566), in Lab the `windows-watch` job runs `windows_watch.py`. It reads every finished run of `CI` that a push to `main` started (except the `checks` job, and in Lab `bench`). At a red run with no issue open it opens one, `CI red on main`, labelled `now`, that names the failed jobs and steps and the range of commits since the last green run, with the pull requests merged in it. A failed setup step (install, checkout, cache, MSYS2 or mirror) is named as infrastructure: the repair is a rerun of the failed jobs, not a code change. In Kinetra, a run where only `lab` is red says so: the break is in Lab, so the repair is a Lab fix and then a rerun of the failed jobs. A cancelled run, a run that skipped every build because it was docs-only, and an older run once a newer one decided change nothing.
- **The block.** While that issue is open, `merge_pr.py` refuses every pull request of that repository but three: the repair, whose description closes the issue (`Closes #<n>`); a docs-only one, whose `changes` job skipped every `linux` and `windows` job; and a pointer-only one, which changes only `external/Kinetra`. Neither of the last two can make `main` redder. The refusal names the issue: `main is red, #970 is open; merge its repair first`.
- **Who repairs.** The issue carries `now`, and its text asks for the repair in the next pull request, one that says `Closes` the issue. That pull request is an ordinary one: its own run must be green, and its merge lets the others through. Until then, every other code pull request waits with its checks green.
- **The same in both repositories.** Both watches open the same title as the same author, `github-actions[bot]`, so `merge_pr.py` refuses in either repository without knowing which watch spoke. A red Kinetra `main` also shows in Lab's pointer pull request, whose CI fails so that it does not merge.

## The gate of the wiki branch

The explaining pages live on the `wiki` branch ([where a page lives](Work-documentation#where-a-page-lives-and-how-it-changes)), which holds no `ci.yml`. A pull request against it runs only the branch's own *Docs check*: `check_docs.py --wiki` on its pages, then `check_docs.py --pages` on `main`'s links into them, so a renamed heading that `main` links fails here. A push to `wiki` whose *Docs check* passed starts the [wiki-history workflow](Work-automation#wiki-history-the-wiki), which publishes the pages.

GitHub enforces that gate. Since 2026-12-19 a ruleset named `wiki` holds `refs/heads/wiki` in both repositories (SMB-M87/Kinetra#522): it forbids deleting the branch and force-pushing it, asks for a pull request with no approval, requires the status check `docs-check`, and has no bypass. So nothing reaches `wiki` but a pull request whose *Docs check* passed. The [writer](Skill-writer) reads the base's rules before it merges and turns on auto-merge, which merges once the check is green.
