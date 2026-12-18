# Comments of tools/ci/tests/test_windows_watch.py

Raw material, not published: the comments removed from `tools/ci/tests/test_windows_watch.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Unit tests of windows_watch.py, with GitHub replaced by a stub that answers from recorded
job lists and remembers the writes."""
````

Before: `from __future__ import annotations`

## Line 26

````python
"""A job of the jobs API; `steps` as (name, conclusion), as ci.yml's windows job names them."""
````

Before: `if steps is None:`

## Line 40

````python
# Both setup attempts stalled: the retry is the step that failed the job.
````

Before: `STALL = [job("windows (UCRT64)", "failure",`

## Line 44

````python
# The first setup stalled, the retry passed and the build broke: the build is the cause.
````

Before: `BREAK_AFTER_RETRY = [job("windows (UCRT64)", "failure",`

## Line 54

````python
"""Answers `gh api` paths from recorded data and records every write."""
````

Before: `def __init__(self, jobs: dict[int, list[dict]], issues: list[dict] | None = None,`

## Line 221

````python
# Run 60 turned green on a rerun, but run 61 of a newer commit of main is red.
````

Before: `stub = Stub({60: GREEN, 61: RED}, issues=[{"number": 9, "title": w.TITLE}],`

## Line 226

````python
# Run 62 turned red on a rerun while run 63 of main's head is green.
````

Before: `stub = Stub({62: RED, 63: GREEN}, earlier=[(63, GREEN_SHA), (62, RED_SHA)])`

## Line 247

````python
# Every pull request runs both entries (#1000), so no label is needed to reproduce.
````

Before: `body = w.issue_body(REPO, 1, RED_SHA, [("windows (UCRT64)", "s")], GREEN_SHA, [])`

## Line 259

````python
# Job and step names as ci.yml gives them in the jobs API (recorded from runs of main on
````

Before: `LINUX_BUILD_STEP = ("Full build and test (applications, engine and Lab warnings as errors, graphics "`

## Line 260

````python
# 2026-12-18), for the tester's cases below.
````

Before: `LINUX_BUILD_STEP = ("Full build and test (applications, engine and Lab warnings as errors, graphics "`

## Line 269

````python
"""Every job of a run of main, all passed, but those in `failed` (job name -> its steps)."""
````

Before: `names = ["changes", "linux (build)", "linux (clang-tidy)", "linux (sanitizers)", "linux (fuzz)",`

## Line 278

````python
"""Cases from the tester session of SMB-M87/Kinetra-Lab#1021, from the contract in
    tools/ci/README.md and SMB-M87/Kinetra#429."""
````

Before: `def test_a_failed_changes_job_turns_main_red(self) -> None:`

## Line 282

````python
# The changes job runs the docs links, the mathematics check and the explain cards: a
````

Before: `jobs = main_run(changes=[("Documentation links (no build needed)", "failure")])`

## Line 283

````python
# docs-only push that breaks them is a red main too.
````

Before: `jobs = main_run(changes=[("Documentation links (no build needed)", "failure")])`

## Line 291

````python
# Run 50301853758 of main: coverage failed, and checks with it; checks is never named.
````

Before: `red = main_run(**{"linux (coverage)": [(COVERAGE_STEP, "failure"),`

## Line 317

````python
# Before #915 a newer run of main cancelled the sanitizers of an older one.
````

Before: `jobs = main_run(**{"windows (UCRT64)": [(BUILD, "failure")]})`

## Line 325

````python
# The cache is saved and the tidy findings uploaded with !cancelled(), also after a
````

Before: `jobs = main_run(**{"linux (build)": [(LINUX_BUILD_STEP, "failure"), (SAVE_CACHE, "failure")]})`

## Line 326

````python
# break; when such a step fails too, the break is still the job's cause and needs a worker.
````

Before: `jobs = main_run(**{"linux (build)": [(LINUX_BUILD_STEP, "failure"), (SAVE_CACHE, "failure")]})`

## Line 335

````python
# merge_pr.py refuses other merges while an issue with one of WATCH_TITLES is open: a
````

Before: `import ast`

## Line 336

````python
# title only one side knows would let merges through a red main.
````

Before: `import ast`
