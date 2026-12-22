# Stacked changes and changes in both repositories

Most changes are one branch and one pull request. Two kinds are not. Some are too large to review in one go and are cut into steps. Others need the engine and a game to change together, in two repositories. In both cases the order matters, and this page tells which order and why.

## Table of contents

- [Stacked pull requests](#stacked-pull-requests)
- [Changes across Kinetra and Lab](#changes-across-kinetra-and-lab)
- [The Lab check](#the-lab-check)
- [When the Lab check is red](#when-the-lab-check-is-red)

[One change](Work-workflow) · [Documentation index](Home)

## Stacked pull requests

One issue is one pull request. Split it only for one of three reasons:

- a reviewer could not take it in otherwise;
- a part has to merge by itself, such as the tests that make a refactor safe, or a change to Kinetra that Lab will use;
- two workers would otherwise wait for each other.

The parts then form a *stack*. Each step compiles, passes its tests and makes sense alone, and its branch starts from the one below.

```mermaid
flowchart LR
    M[main] --> S1["step 1<br/>base: main"]
    S1 --> S2["step 2<br/>base: step 1"]
    S2 --> S3["step 3<br/>base: step 2"]
    S1 -. "feedback on step 1:<br/>merge up" .-> S2
    S2 -. "merge up" .-> S3
```

*Takeaway:* every pull request shows only its own step. Changes go up by merging, and the stack merges from the bottom.

- **Open each pull request against the branch below it.** What does not depend on the stack gets a branch from `main`.
- **Feedback on a step** is fixed on the branch of that step. Then merge that branch into the one above, and so on up: `git switch <above> && git merge --no-edit <below>`. Never rebase or force-push a step that is on GitHub.
- **Merge from the bottom,** with merge commits. If GitHub does not point the next one at `main` by itself, do it: `gh pr edit <n> --base main`.

## Changes across Kinetra and Lab

A mechanism changes in Kinetra, the rule of a game in Lab ([engine or application](Work-conventions-layout#engine-or-application)). When a change needs both, it is **one issue**, in the repository with most of the work, and two pull requests, each on a branch of its own. The plan is in the larger one and the other links it.

Lab records which commit of Kinetra it uses, the *pointer*. Another machine can only fetch a commit that Kinetra has. That is why Kinetra always goes first:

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

*Takeaway:* Kinetra goes first at each step, and after the merge a workflow moves the pointer to Kinetra's `main`.

- **Commit the pointer** in Lab with `git add external/Kinetra`, at a commit that is on a pushed branch of Kinetra. While that branch still changes in review, Lab follows it with new pointer commits.
- **Always a merge commit, never a squash.** A squash throws away the commit that Lab's pointer names.
- **Leave the last pointer move to the [workflow](Tools-lab#moving-the-pointer).** Open one by hand only when it failed, and never add it to an open Lab pull request.
- `main` of both repositories requires the check `CI / checks`. A red one is fixed on the branch and never bypassed.

Which moves of the pointer need no build in Lab is in [Lab's rules](https://github.com/SMB-M87/Kinetra-Lab/wiki/Work-agent-guide#verification-in-lab).

## The Lab check

CI's job `lab` builds all of Kinetra-Lab, tests included, with your change to Kinetra in it. It catches a function you renamed or removed and Lab still uses, *before* that reaches Lab.

It only builds. Lab's fast tests take 17 to 20 minutes on that machine, and the build 24 seconds when the cache is warm. So **a game that still builds but behaves differently is caught only later,** by the tests in Lab's pointer pull request.

Which Lab does it build? The open Lab pull request that links yours and changes `external/Kinetra`, and otherwise Lab's `main` ([how it chooses](Tools-lab#which-lab-to-build-against)). It must come from a branch in Kinetra-Lab itself, never from a fork.

## When the Lab check is red

**You broke Lab on purpose,** for example by renaming a public function. Open the fix in Lab as a pull request that links yours and moves `external/Kinetra` to the commit of your branch. Then run the `lab` job again: it now builds the pair. After your merge, the workflow that moves the pointer waits for that Lab pull request.

*Why it must be open and not only planned:* the workflow waits only for what it can see. Without it, the pointer would move onto the break.

If the fix in Lab cannot be ready in time, keep the old function one step longer, marked as deprecated, and remove it after Lab has moved.

**It is not your change.** Look at the last run of CI on `main`. When its `lab` job is red too, Lab's `main` already fails against Kinetra's `main`. The message names both commits. Repair Lab first and then run the job again. Do not merge around it.

On `main` the job builds the pair that merged. That is the run you compare with, and it also fills the cache that the next pull requests read.
