# The gate that guards the main branch

Two changes can each look fine and still break the project. So nothing reaches the main branch without passing a gate: a set of builds and tests that must succeed first. This page explains how that gate works, why it asks for a single result while a dozen programs run behind it, how a change to a page gets through quickly, and what happens when the main branch breaks anyway.

## Table of contents

- [The gate at a glance](#the-gate-at-a-glance)
- [Why one required check](#why-one-required-check)
- [What a merge asks on top](#what-a-merge-asks-on-top)
- [The docs-only path](#the-docs-only-path)
- [What a push to main adds](#what-a-push-to-main-adds)
- [When main is red](#when-main-is-red)
- [The gate of the wiki branch](#the-gate-of-the-wiki-branch)

[Documentation index](Home) · [Way of working](Work) · [One change](Work-workflow) · [The automation](Work-automation) · [Testing and verification](Tools-testing)

## The gate at a glance

```mermaid
flowchart LR
    PR["pull request into main:<br/>opened or pushed"] --> Ch{"changes: only Markdown,<br/>docs/ or .agents/?"}
    Ch -->|yes| D["changes runs the<br/>docs check itself"]
    Ch -->|"no, or in doubt"| B["linux, windows x2,<br/>web, lab"]
    Step["train step: pull request<br/>into integration/*"] --> L["light checks only"]
    L -->|merge| T["full run on the branch:<br/>checks (train)"]
    T -->|"its result, through the<br/>train's pull request"| K
    D --> K["checks: the one<br/>required status"]
    B --> K
    K -->|green on the head| M["merge_pr.py:<br/>all checks, no conflict,<br/>main not red"]
    M --> Main["merge commit<br/>on main"]
    Main -->|"CI runs again"| R{"main green?"}
    R -->|red| Stop["only the repair,<br/>docs-only or pointer-only<br/>merge"]
    Stop -->|"repair merges"| Main
```

*Takeaway:* every pull request into `main` ends at one required result, `checks`, whichever path it took. The merge itself also asks whether `main` is red. A [train step](Work-workflow-lab#merge-trains) is built after its merge, on the train's branch.

What each of these jobs builds and tests is on [what CI checks](Tools-testing-ci).

## Why one required check

GitHub can refuse a merge until a named check has passed. The rules on Kinetra's `main` name exactly one: `checks`, the last job of the workflow `CI`. The same rules forbid deleting `main` and rewriting its history, ask for a pull request, and allow only merge commits. Why not name every job?

- **The jobs change, the rule does not.** Only the user can edit the rules on GitHub. When a job is added, only `checks` has to learn about it, and that is an ordinary change to a file.
- **A skipped job is not a passed one.** GitHub counts a required job that was skipped as passed. That would let a change through that nobody built. So `checks` always runs and reads the result of every other job itself.

For a pull request into `main` it passes in three cases only:

- `linux`, both `windows` jobs, `web` and `lab` all succeeded;
- the pull request took the [docs-only path](#the-docs-only-path), and all of them were skipped for that reason;
- it is a merge train whose branch already had [a full run of the same files](Work-workflow-lab#merge-trains), and that run succeeded.

A cancelled run fails, and so does a job that was skipped for another reason.

A train step skips the builds too, whatever it changes. Its gate passes on the light checks alone, and therefore has another name: `checks (train step)`. So a head that nobody built never carries the required `checks`. The full run on the train's branch is called `checks (train)`, because it tests the branch without the newest changes of `main`.

## What a merge asks on top

The required check is the floor. Agents merge with one tool, `merge_pr.py`, which asks more:

- the newest run of **every** check on the last commit succeeded, was neutral or was skipped. So the [check of the description](Work-automation#record-the-description-and-the-commits) and CodeQL count too;
- the gate has run: `checks` for `main`, either gate for a train step;
- the last commit is still the one that the worker reported;
- GitHub sees no conflict;
- `main` is not red.

Always merge with this tool. A repository admin can bypass GitHub's rule in a pull request, so for a session with that role only the tool's refusal stops a merge.

What a tool cannot see, such as an answered review or another pull request that has to go first, remains with whoever merges ([the merge rule](Work-agent-guide#git)). More about the tool is on [merging](Tools-merge).

## The docs-only path

Many pull requests change only text. A full run costs a Windows machine, a WebAssembly build and a build of all of Lab, for a corrected sentence. So the first job, `changes`, asks one question: can this change the build or the tests?

```mermaid
flowchart TD
    F["files changed since<br/>the merge base"] --> T{"the filter keeps a build for<br/>CMakeLists.txt, a header,<br/>a source, a tool, ci.yml?"}
    T -->|no: the filter is broken| Full[full run]
    T -->|yes| Q{"every file Markdown,<br/>under docs/ or .agents/,<br/>and not the impact table?"}
    Q -->|"no, or doubt"| Full
    Q -->|yes| Skip["skip_build: the docs<br/>check runs in changes"]
```

*Takeaway:* any doubt leads to the full run. A broken filter or an unknown starting point builds everything, so a change to the code can never slip through as text.

The job tries its own filter first, on files that must always be built. If the filter would let one of those through, it is broken, and everything is built.

A docs-only pull request is still checked: `check_comments.py` and `check_docs.py` run, so a broken link stops it. Because it holds nothing to build, it cannot break a build either. That is why it may merge while `main` is red, and why a worker [merges it itself](Work-roles#who-tests-a-pull-request).

## What a push to main adds

After a merge, `CI` runs again on `main`, with the same jobs. That looks like double work, but it does three things a pull request cannot:

- **It checks the merge.** Two pull requests that were green apart can break together. This is the first run that sees both.
- **It builds the pair that merged:** Kinetra's `main` with the Lab pull request that belonged to it, or with Lab's `main` ([how it chooses](Tools-lab#which-lab-to-build-against)). When a `lab` job is red on your pull request, this is the run you [compare it with](Work-workflow-lab#when-the-lab-check-is-red).
- **It fills the caches.** Only a run on `main` saves the compiler's results that every pull request starts from. No such run is cancelled by the next merge.

Lab's `main` runs more than its pull requests do: the sanitizers, the fuzzer, coverage, and the long and slow tests. They take too long for every pull request ([verify skill](https://github.com/SMB-M87/Kinetra/blob/main/.agents/skills/verify/SKILL.md)). So Lab's `main` can turn red without any pull request having been red.

## When main is red

Suppose `main` fails, and you open a pull request. It is tested on top of that failure, so its own red says nothing about your change. And every further merge makes the search for the cause longer. So a red `main` stops the next merge.

```mermaid
stateDiagram-v2
    [*] --> Green
    Green --> Red: a run of CI on main fails
    Red --> Watched: the watch opens "CI red on main", label now
    Watched --> Watched: later red runs add nothing
    Watched --> Green: the next green run closes the issue
```

*Takeaway:* what blocks is the open issue. It opens at the first red run and closes by itself at the next green one.

**The watch.** A small job in each repository reads every finished run of `CI` on `main`. At a red one it opens the issue `CI red on main`, with the label `now`. The issue names the jobs and steps that failed, the commits since the last green run and the pull requests in them. It also says where to look:

- When a step that sets up the machine failed, such as an install or a download, it calls that infrastructure. Then the repair is to run the failed jobs again, and not a change to the code.
- In Kinetra, when only `lab` is red, the break is in Lab. Repair it there, then run the failed jobs again.

A run that was cancelled, that built nothing because it was docs-only, or that is older than one already judged changes nothing. How the watch decides is on [watching main](Tools-merge#watching-main).

**The block.** While the issue is open, `merge_pr.py` refuses every pull request in that repository, and names the issue. Three kinds may pass:

- **the repair,** whose description says `Closes #<n>` with the number of that issue;
- **a docs-only one,** in which every `linux` and `windows` job was skipped, but not a train step, whose skipped builds say nothing about what it changes;
- **a pointer-only one,** which changes only `external/Kinetra` in Lab.

The last two cannot make `main` any redder.

**Who repairs.** The issue asks for the repair in the next pull request. That is an ordinary one, and its own run must be green. Other pull requests with code wait until it has merged and `main` is green again.

Both repositories work the same way. In Kinetra the watch is the job `red-main-watch`, in Lab `windows-watch`, both in `after-ci.yml`. A red `main` in Kinetra also shows in Lab: its pointer pull request fails, and so does not merge.

## The gate of the wiki branch

The pages you are reading are on [a branch of their own](Work-documentation-wiki), with a gate of their own. A pull request there runs only the *Docs check*. It checks the pages, and then the links from `main` to them. So when you rename a heading that `main` links to, it fails here and not later.

GitHub enforces this in both repositories. The branch cannot be deleted or force-pushed, a change needs a pull request, and `docs-check` must be green. No approval is needed, and nobody can bypass it. The [writer](Skill-writer) turns on auto-merge, so its pull request merges as soon as the check passes. Then the [wiki is published](Work-automation#wiki-history-the-wiki).
