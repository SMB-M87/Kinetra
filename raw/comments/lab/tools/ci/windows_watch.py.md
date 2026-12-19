# Comments of tools/ci/windows_watch.py

Raw material, not published: the comments removed from `tools/ci/windows_watch.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 24

````python
# Titles the watch used before; an open issue with one of them is still the watch's issue.
````

Before: `OLD_TITLES = ("Windows red on main",)`

## Line 26

````python
# Jobs that never turn main red: the benchmark, and the gate that only repeats the others.
````

Before: `IGNORED = ("bench", "checks")`

## Line 28

````python
# Steps that only set up the machine: a failure there is infrastructure, repaired by a rerun.
````

Before: `INFRA_STEPS = ("Set up job", "Install ", "MSYS2", "Restore ", "Save ", "Run actions/checkout",`

## Line 33

````python
# How many earlier runs of main are searched for the last green run.
````

Before: `LOOKBACK = 30`

## Line 35

````python
# How many merged pull requests of the range the issue names.
````

Before: `MAX_LISTED = 30`

## Line 37

````python
# The bot that GITHUB_TOKEN writes as, URL-encoded for the query.
````

Before: `BOT = "github-actions%5Bbot%5D"`

## Line 49

````python
"""The jobs that can turn main red: every job of the run but IGNORED."""
````

Before: `return [j for j in jobs if str(j.get("name", "")) not in IGNORED]`

## Line 59

````python
""""red" when a watched job failed; "green" when every watched job passed or was skipped and
    the build ran (a linux or windows entry passed); "none" otherwise: a docs-only run skips the
    build, and a run cancelled by hand says nothing."""
````

Before: `watched = watched_jobs(jobs)`

## Line 72

````python
"""Each failed job with the last step that failed in it, preferring one that is not
    infrastructure: the one that failed the job. An
    earlier failed step is one with continue-on-error, such as the first setup of MSYS2 that a
    stalled mirror failed and its retry repaired, and must not be named as the cause."""
````

Before: `out = []`

## Line 81

````python
# A setup step that failed after the break (a cache save or an upload under !cancelled())
````

Before: `cause = [step for step in steps if not is_infra(step)] or steps`

## Line 82

````python
# is not the cause: name the last failed step that is not one, when there is one.
````

Before: `cause = [step for step in steps if not is_infra(step)] or steps`

## Line 85

````python
# The job ran past its timeout-minutes: the step that was running ends cancelled. A
````

Before: `running = [s.get("name", "") for s in j.get("steps") or [] if s.get("conclusion") == "cancelled"]`

## Line 86

````python
# hung test or a soak run that outgrew the job is a break, not infrastructure.
````

Before: `running = [s.get("name", "") for s in j.get("steps") or [] if s.get("conclusion") == "cancelled"]`

## Line 94

````python
"""A failure in a step that sets up the machine, or in no step at all (a lost runner)."""
````

Before: `if step.endswith("(timed out)"):`

## Line 101

````python
""""open" for a red run without an open issue, "close" for a green run with one; None
    otherwise, so a later red run never opens a second issue."""
````

Before: `if state == "red" and open_issue is None:`

## Line 111

````python
"""The pull requests merged in a range, as "#<n>", from their merge commits' subjects."""
````

Before: `out = []`

## Line 182

````python
"""The newest completed CI runs of pushes to main, newest first: room for LOOKBACK runs
    before this one and for the runs that completed after it."""
````

Before: `runs = api(f"repos/{repo}/actions/workflows/{WORKFLOW}/runs"`

## Line 190

````python
"""Whether a newer run of main has a state of its own. Then this run, a rerun of an older
    one, decides nothing: main's head is what the issue is about."""
````

Before: `return any(main_state(jobs_of(api, repo, r["id"])) != "none" for r in runs if r["id"] > run)`

## Line 196

````python
"""The head commit of the newest earlier green run of main, among the LOOKBACK runs before
    this one."""
````

Before: `for r in [r for r in runs if r["id"] < run][:LOOKBACK]:`
