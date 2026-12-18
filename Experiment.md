# Experiment

The headless library `Kinetra::Experiment`: the runner of an experiment over seeded runs, the statistics that judge a candidate against a baseline from its results, and CMA-ES, which searches tuning parameters against such runs. Kinetra-Lab's harness (`kinetra_bench`) and its tuning command use it, so the mathematics of a comparison and of a search exists once, in Kinetra.

## Table of contents

- [Purpose and scope](#purpose-and-scope)
- [Concepts](#concepts)
- [Structure](#structure)
- [How it works](#how-it-works)
- [Invariants and contracts](#invariants-and-contracts)
- [Changing this module](#changing-this-module)
- [Tests](#tests)

[Project overview](Project-overview) · [Documentation index](Home)

## Purpose and scope

An optimization changes results on purpose, so a recording cannot say whether it got better; a paired comparison over many seeds can. This module runs the matrix of such a comparison on every thread and holds its mathematics: descriptions of a sample, paired differences, effect sizes, a bootstrap interval, equivalence and the correction for several candidates. It knows no lab: what a run does, which metrics exist, their direction and their margins, and the verdict built from them, are the caller's ([design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-03-optimization-test-foundation)). Its CMA-ES minimizes whatever score the caller computes from runs, in parameters scaled to the unit cube; the score, the parameters' ranges and the validation on fresh seeds are Lab's ([design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-game-theory-tuning#tuning-by-search)).

## Concepts

| Term | Meaning |
| --- | --- |
| Experiment | A matrix of variants (what is compared), scenarios (what a run is played on) and seeds; every variant runs every scenario with every seed |
| Run | One variant, scenario and seed: the caller's function of them, sharing no mutable state with another run |
| Pair | One seed of one scenario, run by the baseline and by the candidate. Its difference is candidate minus baseline |
| Stratum | The pairs of one scenario. A bootstrap resamples within each, and every stratum weighs the same |
| Bootstrap | The distribution of the statistic over resamples drawn with replacement; the percentile interval reads its quantiles |
| `d_z` | Mean difference over the standard deviation of the differences: an effect against the spread between seeds |
| Equivalence | An interval within a margin around zero, as two one-sided tests |
| Holm | The step-down correction when several candidates are compared with one baseline |
| CMA-ES | Covariance matrix adaptation evolution strategy: samples a generation of candidates from a normal distribution, moves its mean toward the better half and adapts its step size and covariance to the steps that paid off |
| Ask and tell | The caller takes a generation's candidates (`ask`), evaluates them however it likes, and hands back their values (`tell`); the strategy never calls the function itself |

## Structure

| File | Responsibility |
| --- | --- |
| [runner.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/experiment/runner.h) | `Experiment`, `experiment_runs` (matrix order and filters), `run_parallel`, `run_experiment`, `default_jobs` |
| [cma_es.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/experiment/cma_es.h) | `CmaEs`, `CmaEsSettings`, `CmaEsStop`: CMA-ES in [0, 1]^n with ask and tell |
| [statistics.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/experiment/statistics.h) | `describe`, `differences`, `log_ratios`, `summarize_pairs`, `standardized_difference`, `rule_of_three`, `stratified_bootstrap`, `percentile_interval`, `bootstrap_p_value`, `equivalent`, `holm_adjusted`, `holm_levels` |

## How it works

**Runner.** `experiment_runs` lists the runs in matrix order (variant, scenario, seed). `run_experiment` hands them to `run_parallel`, whose threads each take the next run not yet taken and fill that run's slot, so the results keep the matrix order whatever thread finishes first, and equal a run on one thread. When a run throws, no thread takes another, every thread is joined, and the error of the first run in order that threw leaves: a run once taken always runs, so the reported error does not depend on the threads. Moved from Kinetra-Lab's i4sim sweep (`run_sweep`), without its blueprints, event logs and tables, which stay in the lab.

**Statistics.** `stratified_bootstrap` draws from one `std::mt19937` through `uniform_index()` of [random.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/random.h), whose values the standard fixes, and sums in a documented order, so a report is the same to the last digit on every platform. The order of the draws is part of its contract, which is what lets [statistics_reference.py](https://github.com/SMB-M87/Kinetra/blob/main/tests/statistics_reference.py) reproduce it independently. The percentile interval interpolates between order statistics as numpy's default quantile does.

**CMA-ES.** `CmaEs` follows the (μ/μ_w, λ) strategy of Hansen's tutorial with its default constants: λ = 4 + ⌊3 ln n⌋ candidates, the better half recombined with logarithmic weights, cumulative step-size adaptation, rank-one and rank-μ updates of the covariance, and its eigenvectors by cyclic Jacobi rotations every generation. A sample outside the cube is reflected back at its faces, and the update learns from the reflected point, so the mean, every candidate and the best stay inside. Equal values keep their order in the generation. It stops on the first that holds of a degenerate covariance (condition above 10^14), a spread below `step_tolerance`, values that span less than `value_tolerance` over the last 10 + ⌈30n/λ⌉ generations, the generation limit and the evaluation budget. Every draw is `standard_normal()` of [random.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/random.h) from the strategy's own `std::mt19937`, and every logarithm and exponential the portable one of `detail/portable_math.h`, so a seed gives the same candidates to the last bit on every platform whose compiler does not fuse multiply-adds (the default on x86-64; `-ffp-contract=off` elsewhere).

*Why CMA-ES:* tuning a lab means 5 to 10 parameters, no gradients and values that are noisy over a sample of seeds; CMA-ES needs few settings of its own and is invariant to rescaling the score ([D9](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-game-theory-tuning#d9-tuning-method)). *Why the unit cube and reflection:* the caller maps each range, linear or logarithmic, so the strategy sees comparable axes, and a reflected sample is a valid parameter set to run. *Why a value stop:* at a minimum the values stop differing before the spread reaches `step_tolerance`, and the step size then drifts without purpose; it also ends a run in a local minimum, such as Rosenbrock's near x_1 = −1, which one run of CMA-ES finds on a few seeds. Restarts are the caller's.

*Why a percentile bootstrap:* it assumes no normal distribution and holds for skewed metrics and counts that are mostly zero, where a t-interval misleads. *Why stratified:* scenarios differ by an order of magnitude, so pairs never mix across them. *Why a minimum of pairs (10):* a few pairs resampled give an interval far too narrow; below it there is an estimate but no interval.

## Invariants and contracts

- The runner never runs one run twice and returns only after every thread it started has joined, also when a run throws or a thread fails to start.
- The statistics are pure functions of their arguments; thread-safe; no global state.
- `CmaEs` depends only on its settings and the values told: a seed gives the same candidates, mean and best, and a copy continues the same sequence. Its candidates, mean and best lie in [0, 1]^n.
- Every value must be finite; invalid input throws `std::invalid_argument` before anything is computed.
- What is undefined is absent, not zero: `d_z` without spread, a relative change against a zero baseline, a correlation of a side that does not vary, an interval below the minimum of pairs.

## Changing this module

- The runner reads its stop flag before it takes a run, never after: a run taken and then skipped could hide the first error in order. Each guarantee (order, every run once, joins before an error, the first error) has a case in [runner_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/runner_tests.cpp).
- A new statistic gets a reference value from [statistics_reference.py](https://github.com/SMB-M87/Kinetra/blob/main/tests/statistics_reference.py), computed outside Kinetra, and a case that fails when its rule is flipped.
- Changing the order of the bootstrap's draws or sums changes every recorded interval: change the script with it, and say so in the pull request.
- Changing the order of CMA-ES's draws or operations changes every tuning run and the bits pinned in [cma_es_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/cma_es_tests.cpp); a new stop condition takes its place in `CmaEsStop`'s order and gets a case that fails when the order is swapped.

## Tests

[runner_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/runner_tests.cpp) (`kinetra_runner`) checks the matrix order and filters, results equal on 1 to 200 threads, every run once, and errors reported after every thread stopped, the first in order. [statistics_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/statistics_tests.cpp) (`kinetra_statistics`) pins every function against the script's values, the same interval for the same seed, zero spread, one pair, too few pairs, empty input and invalid input. [cma_es_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/cma_es_tests.cpp) (`kinetra_cma_es`) runs the sphere within 200n evaluations, an ellipsoid of condition 10^6 within 1000n and Rosenbrock within 1000n to 10^-6, in every dimension from 2 to 10 on 20 seeds each; on Rosenbrock a seed may instead stop on its values at the local minimum, and at least 16 of 20 reach the target. It checks the cube with a first spread of five sides and minima outside, the same candidates per seed and for a copy, bits pinned for every platform, the default population, equal values in their order, each stop and their order, and invalid settings and values.

```sh
cmake --build --preset dev --target kinetra_runner_tests kinetra_statistics_tests kinetra_cma_es_tests
ctest --preset dev -R '^kinetra_(cma_es|runner|statistics)'
python3 tests/statistics_reference.py   # prints the reference values; needs numpy
```
