# Merging a pull request, and a red main

A merge is the one step that cannot be taken back quietly: after it, everybody builds on the result. So agents do not press GitHub's button but run a tool that first asks a few questions. A second tool watches the main branch afterwards, and when it breaks, the first one stops letting changes through.

## Table of contents

- [What the merge tool asks](#what-the-merge-tool-asks)
- [Which run of a check counts](#which-run-of-a-check-counts)
- [Filling in what the work cost](#filling-in-what-the-work-cost)
- [Waiting for main's own checks](#waiting-for-mains-own-checks)
- [Running it](#running-it)
- [Watching main](#watching-main)

[Tools](Tools) · [Documentation index](Home)

## What the merge tool asks

[merge_pr.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/merge_pr.py) merges one pull request, in one call with one line of output. Before it does, all of this must hold:

- the pull request is open;
- its newest commit is still the one you name, so nothing was pushed after the check;
- GitHub reports no conflict;
- every check on that commit has finished as success, neutral or skipped, and there is at least one;
- the [gate](Work-gate#why-one-required-check) that belongs to its base has run on that commit;
- `main` is not red, unless this is one of the [three kinds that may pass](Work-gate#when-main-is-red).

Then it merges with a merge commit, tied to the commit you named. It does not look at review threads. Those, and the rest of the [merge rule](Work-agent-guide#git), remain with whoever merges.

**Which gate it needs.** Into `main` that is `checks`. A [train step](Work-workflow-lab#merge-trains), a pull request into `integration/*`, may have `checks (train step)` instead, which says that only the light checks ran. No rule on GitHub guards an integration branch, so here the tool is the only guard. When a step moves to another base, its commit still has no build, and the tool refuses: `CI ran only the light checks of a train step on this head, not the builds`. Merge the new base into the branch and push. Once `checks` is there, the old gate no longer counts. Neither does the full run on the train's own branch, with the gate `checks (train)`: `checks` has read its result or replaced it with a build of its own.

It looks up the state of `main` by an open issue titled `CI red on main` that `github-actions[bot]` wrote. A refusal names it: `main is red, #<n> is open; merge its repair first`. The repair is the pull request whose description closes that issue.

## Which run of a check counts

A check can have run several times on the same commit. Only the newest run of each name counts, as GitHub does for its required checks. So an old run that was cancelled by a newer one does not hold up the merge. A run that you start again and that fails again is the newest, and refuses.

## Filling in what the work cost

A worker session cannot see its own cost, so its pull request holds a placeholder: `Effort: counted by the orchestrator at the merge`. Give the tool the worker's numbers and it replaces the placeholder with the [effort line](Work-usage-tracing#the-effort-line) and its hidden block.

That edit has a consequence. Editing the description starts the check of the description, `record`, once more. So the tool waits for that new run, up to `--wait` seconds (120 by default), and decides on its result. This is also how a red `record` can still clear. Without the edit, because you gave no session or the line was already filled in, a red `record` refuses the merge. If the tool ran out of time, call it again: it sees that the numbers are there and does not edit twice.

The check of the wiki pages, `docs-check`, does not run again after an edit. If it is red, the tool refuses before it writes anything.

## Waiting for main's own checks

After a merge, `main` runs its own checks, and that takes a while. Merge the next pull request in that time and a failure has two suspects instead of one. The issue that reports a red `main` does not help yet, because it opens only when the run has ended. So the tool can wait, before a merge or after one.

**Before a merge,** add `--after-main`. Once the pull request itself passes, the tool waits until every check on the newest commit of `main` has ended. Then it asks its questions about the pull request again, and merges. If somebody else merges during the wait, it waits for that commit too. A red check on `main` ends the wait: nothing is merged, and the refusal names the check with its link. So merge the repair of a red `main` without this option. It works only for a pull request into `main`.

**After a merge,** `--report-main <sha>` merges nothing. It waits for the checks of that one commit and prints how many ended in which way, each red check with its link, and the open issue about a red `main` if there is one. That issue can still open just after the report, because the watch runs last.

Seconds after a merge, a commit has no checks yet, or only a few small ones that are already done. That is not a finished run. So the tool keeps waiting until the gate, `checks`, has run as well. A check is red by [its newest run](#which-run-of-a-check-counts), as on a pull request.

Both wait at most `--main-wait` seconds, 7200 by default, and then name what did not finish. Run them in the background.

## Running it

```sh
python3 tools/merge_pr.py --repo SMB-M87/Kinetra --pr <n> --sha <head sha> \
    --session <worker session id> --written <output tokens> --read <input + cache tokens> \
    --usd <cost> --at <time of the call> --model opus [--role worker]
python3 tools/merge_pr.py --repo SMB-M87/Kinetra-Lab --pr <n> --sha <head sha> --dry-run   # only asks
python3 tools/merge_pr.py --repo SMB-M87/Kinetra --pr <n> --sha <head sha> --after-main   # waits for main first
python3 tools/merge_pr.py --repo SMB-M87/Kinetra --report-main <merge sha>   # merges nothing
```

`--step-model` names the model of a subagent that built the change, when it differs from the session's own. The tool needs `gh` with write access. It prints `merged <repo>#<n> at <sha>` and exits 0, or `not merged <repo>#<n>: <reason>` and exits 1; wrong arguments give 2. A report exits 0 when every check ended well, and 1 when one is red or the wait ran out.

## Watching main

Two pull requests can each be green and still break something together. That shows only on `main`, after the merge. [red_main_watch.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/red_main_watch.py) reads every finished CI run of `main` and turns the first red one into an issue, `CI red on main`, labelled `now`. The issue names the jobs and steps that failed, and the pull requests that merged since the last green run. The next green run closes it.

- **What it ignores:** a run that was cancelled, a run that built nothing because only documentation changed, and an older run that finishes after a newer one. A second red run adds nothing to the issue.
- **Not every red is a fault in the code.** When a step failed that only prepares the machine, such as an installation, a checkout or a cache, the issue says so: run the failed jobs again.
- **When only the `lab` job is red,** the break is in Kinetra-Lab. The issue asks for a fix there, and then a rerun.

The workflow `after-ci` runs it ([the automation](Work-automation#after-ci-the-red-main-watch)). By hand:

```sh
python3 tools/red_main_watch.py --repo SMB-M87/Kinetra --run <run id> --sha <head sha>
```

It recognises a preparing step by the start of its name. When you rename a step in `ci.yml`, change `INFRA_STEPS` with it; a test fails if you forget. What a red `main` means for everyone else is on [the gate](Work-gate#when-main-is-red).
