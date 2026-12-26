# Stacked changes and changes in both repositories

Most changes are one branch and one pull request. Some are not. A change can be too large to review in one go, and is then cut into steps. Related changes can travel to the main branch together. Others need the engine and a game to change at once, in two repositories. Each time the order matters, and this page tells which order and why.

## Table of contents

- [Stacked pull requests](#stacked-pull-requests)
- [Merge trains](#merge-trains)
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

## Merge trains

In a sprint several workers may build parts of one concept, or change the same files. Testing each part in full before it merges, and `main` again after it, keeps everyone waiting. So the parts first come together on a branch of their own, `integration/<concept>`. That is a *merge train*, and each pull request into its branch is a *train step*. A step merges on light checks; the builds and tests run on the branch right after.

```mermaid
flowchart LR
    S["train step"] -->|"light checks"| I["integration/&lt;concept&gt;"]
    I -->|"after every step"| F["full CI:<br/>checks (train)"]
    I -->|"the train's pull request:<br/>reads the last full run"| M[main]
```

*Takeaway:* nobody waits for the full run to merge a step, yet a fault shows at the step that brought it.

- **The worker's local run is the evidence for a step.** CI checks only comments, documentation links and changed workflows, under the gate `checks (train step)`. So the worker verifies locally and writes the commands and results in *Verification*. The review rests on that, and a step without it is not approved.
- **Whoever merges a step reads the full run that follows,** under the gate `checks (train)` on the branch. A red one blocks no merge into the branch; the next step repairs it. A later step does not cancel it.
- **Open the train's pull request after its last step has merged.** Every step that merges while it is open cancels that pull request's own run and starts a new one.
- **A step that moves to `main` must be built first.** GitHub moves it by itself when the integration branch is deleted, and CI does not run at a move. The [merge tool](Tools-merge#what-the-merge-tool-asks) refuses it until you merge `main` into its branch and push.

The train's pull request waits for the branch's run and takes over its result, instead of building the same files again. If that run is red, repair the branch, or run its failed jobs again and then the job `train`. The pull request builds everything itself when the other run would prove too little:

- `main` holds changes that the branch does not have;
- the run started more than an hour ago, was cancelled or cannot be found;
- in Kinetra, a Lab pull request belongs to the train or to its last step, so the run may have built another Lab;
- the train changes the workflow `ci.yml` or, in Kinetra, a script that makes this choice ([train_run.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/train_run.py), `lab_ref.py`).

Only the base decides. A pull request against the branch below it in a stack still gets the full run, unless that branch is an integration branch.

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

CI's job `lab` builds all of Kinetra-Lab with your change to Kinetra in it, and then runs Lab's quick tests. It catches a function you renamed or removed and Lab still uses, and a game that still builds but behaves differently, *before* either reaches Lab.

The *quick tests* are most of Lab's tests, but not all. Everything Lab runs on a pull request would take 17 to 20 minutes here, too long to wait for on every change to the engine. So a quick test may take one second, and Lab's test preset `dev-quick` leaves the slower ones out ([how Lab keeps to that](https://github.com/SMB-M87/Kinetra-Lab/wiki/Work-agent-guide-verification-quick)). What remains should take about two minutes, a little less or more with the machine the job gets. The tests are stopped after 15 minutes, so that one that hangs cannot hold the job; the job is then red even if no test failed. **A difference that only a long test sees is still caught later,** by Lab's pointer pull request.

Which Lab does it build? The open Lab pull request that links yours and changes `external/Kinetra`, and otherwise Lab's `main` ([how it chooses](Tools-lab#which-lab-to-build-against)). It must come from a branch in Kinetra-Lab itself, never from a fork.

## When the Lab check is red

The message names both commits and says which of three things happened:

- **Lab does not build,** or **it builds but fails its quick tests.** What to do is the same for both: find your case below.
- **Its quick tests did not finish.** Perhaps no test failed, so first [find out why they stopped](#when-the-quick-tests-did-not-finish).

**You broke Lab on purpose,** for example by renaming a public function or changing how something moves. Open the fix in Lab as a pull request that links yours and moves `external/Kinetra` to the commit of your branch. Then run the `lab` job again: it now builds the pair. After your merge, the workflow that moves the pointer waits for that Lab pull request.

*Why it must be open and not only planned:* the workflow waits only for what it can see. Without it, the pointer would move onto the break.

If the fix in Lab cannot be ready in time, keep the old function one step longer, marked as deprecated, and remove it after Lab has moved.

**It is not your change.** Look at the last run of CI on `main`. When its `lab` job is red too, Lab's `main` already fails against Kinetra's `main`. Repair Lab first and then run the job again. Do not merge around it.

**The fix is waiting in Lab.** The job on `main` can be green while yours is red on something you did not touch. An earlier change to Kinetra then had its own Lab pull request: `main` was built with that one, and yours with Lab's `main`, which does not have it yet. Look for an open Lab pull request that moves `external/Kinetra` for a change already on Kinetra's `main`, and run the job again after it merges.

**Your Lab pull request is too old.** The job runs the preset `dev-quick` from the Lab it builds. If the branch of your Lab pull request does not have that preset yet, merge Lab's `main` into it.

On `main` the job builds the pair that merged. That is the run you compare with, and it also fills the cache that the next pull requests read.

### When the quick tests did not finish

The time limit most likely stopped them. A test that hangs gets no mark of its own, because the limit of the whole step ends before the limit of one test. So look in this order:

1. **Search the step's log for a test marked Failed, Exception or Timeout.** If there is one, treat it as a failed test, with the cases above.
2. **No such test?** Note which tests started but have no result, and run the job again.
3. **The same test is unfinished again?** It probably hangs. Treat it as a failed test too.
4. **Otherwise compare the step's duration with runs on `main`.** If those are clearly shorter, your change, or the Lab pull request built with it, makes the tests slower. If they are not, Lab's `main` itself runs close to the limit.
