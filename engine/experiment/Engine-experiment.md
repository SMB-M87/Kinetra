# Experiment: measuring whether a game got better

A recording can tell that a game has changed, but not whether it became better. For that you have to play many rounds with the old and the new version and compare the scores. This part of the engine does the three things you need for it: play many rounds at once, judge the difference fairly, and search for better settings by itself.

## Table of contents

- [Purpose and scope](#purpose-and-scope)
- [Concepts](#concepts)
- [How it works](#how-it-works)
- [The runner](#the-runner)
- [The statistics](#the-statistics)
- [CMA-ES](#cma-es)
- [Invariants and contracts](#invariants-and-contracts)
- [Changing this module](#changing-this-module)
- [Tests](#tests)

[Project overview](Project-overview) · [Documentation index](Home)

Subpages: [Is the candidate better?](Engine-experiment-statistics) · [Searching for good settings](Engine-experiment-search)

## Purpose and scope

Say you change how movers dodge each other in a factory. In one round the new version scores 829 and the old one 812. That proves nothing: with other random numbers it might be the other way around. So you play both versions with the same series of random seeds, and look at the difference per seed.

This library, `Kinetra::Experiment`, holds the arithmetic for that. It knows no game. What a round is, what you measure, whether high or low is good, and how much matters: you decide.

Four things use it:

- Kinetra-Lab's [experiment harness](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-bench), which compares two versions of a game;
- the tuning command of that harness, which searches for good settings;
- Dotio, which trains its computer player with it;
- the [episode runner](Engine-control-episodes), which plays many rounds of a computer player at once.

## Concepts

- An **experiment** is a table: *variants* (what you compare), *scenarios* (on what level or floor), and *seeds*. Every variant plays every scenario with every seed.
- A **run** is one cell of that table: one round.
- The **baseline** is the variant you compare with, usually the present version. The **candidate** is the new one.
- A **pair** is the baseline and the candidate on the same scenario with the same seed.

With 2 variants, 3 scenarios and 20 seeds you have 120 runs and 60 pairs.

## How it works

```mermaid
flowchart LR
    Table["Variants, scenarios<br/>and seeds"] --> Runs["Play every run,<br/>on all cores"]
    Runs --> Results["Results, in the<br/>order of the table"]
    Results --> Pairs["Difference<br/>per pair"]
    Pairs --> Range["Range in which the<br/>true difference lies"]
    Range --> Verdict["Your verdict"]
```

*Takeaway:* the engine turns runs into a range; whether that is good enough is for you to say.

To search for settings, you go around in this circle many times: the search proposes values, you play runs with them, and tell how it went.

## The runner

You give `run_experiment` the table and a function that plays one run. That function gets the numbers of the variant and the scenario, and the seed. The results come back in the order of the table: by variant, then scenario, then seed. With an `ExperimentFilter` you run only a part of it.

**All cores, same result.** The runs are divided over as many threads as you ask for; `default_jobs()` gives the number that the computer has. The result is the same as with one thread. There is one condition, and you have to take care of it: **a run may use only its own seed for chance, and may share nothing changeable with other runs.**

**When a run fails**, no new ones are started. The ones that are busy finish, and then you get the exception. If several failed, it is the one of the earliest run in the table, so an error does not depend on which thread was faster. The results of the other runs are lost.

`run_parallel(count, jobs, task)` is the part below it, for other work than an experiment. It calls `task` for each number from 0 to `count`. The [episode runner](Engine-control-episodes) uses it.

In a browser there are no threads, and everything runs one after the other. The results are the same.

Double names, double seeds, an empty list, or a filter for something that does not exist are refused before anything runs. So is a number of threads of zero.

## The statistics

Twelve seeds, nine times better, 11 points more on average: is that enough? [Is the candidate better?](Engine-experiment-statistics) answers this with one example from beginning to end. It also explains how to show that two versions are equally good, and what changes when you compare many candidates.

## CMA-ES

CMA-ES is a method that looks for the best values of a handful of settings, by trying and learning from what did well. [Searching for good settings](Engine-experiment-search) explains how it works and how you use it.

## Invariants and contracts

- **The same input gives the same result**, on one thread or many, today or tomorrow. This holds for the runner, the statistics and the search.
- **No run is played twice**, and the runner returns only when all its threads have ended, also after an error.
- **What cannot be known is left out**, and not set to zero. With too few seeds you get no range.
- **Wrong input is refused before anything is computed.** All numbers must be finite.

## Changing this module

- **The runner** checks whether it must stop *before* it takes a run, never after. A run that was taken and then skipped could hide the first error.
- **A new statistic** needs a reference value that was computed outside Kinetra, in [statistics_reference.py](https://github.com/SMB-M87/Kinetra/blob/main/tests/statistics_reference.py), and a test that fails when you turn its rule around.
- **The order of random draws and of additions** is part of the results. Change it in the bootstrap and every range changes; change it in CMA-ES and every search changes. Say so in the pull request, and change the reference along with it.
- **A new reason to stop** for CMA-ES gets a place in the fixed order, and a test that fails when that order changes.

## Tests

| Suite | What it guards |
| --- | --- |
| `kinetra_runner` | Order, filters, the same results on 1 to 200 threads, each run once, and which error is reported |
| `kinetra_statistics` | Every function against the values from Python, and the cases with too little data |
| `kinetra_cma_es` | Whether it finds the minimum of three known functions, in 2 to 10 dimensions with 20 seeds each; and each reason to stop |

One of those functions has a second, shallower hollow. There at least 16 of the 20 seeds must find the real minimum. The exact candidates are pinned as well, for compilers that do not merge multiplication and addition.

```sh
cmake --build --preset dev --target kinetra_runner_tests kinetra_statistics_tests kinetra_cma_es_tests
ctest --preset dev -R '^kinetra_(cma_es|runner|statistics)'
python3 tests/statistics_reference.py   # prints the reference values; needs numpy
```

The code: [runner.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/experiment/runner.h), [statistics.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/experiment/statistics.h) and [cma_es.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/experiment/cma_es.h).
