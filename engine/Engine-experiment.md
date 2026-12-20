# Experiment

The headless library `Kinetra::Experiment`: the runner of an experiment over seeded runs, the statistics that judge a candidate against a baseline from its results, and CMA-ES, which searches tuning parameters against such runs. Kinetra-Lab's harness (`kinetra_bench`) and its tuning command use it, so the mathematics of a comparison and of a search exists once, in Kinetra. Control's [episode runner](Engine-control#episodes) plays its episodes on `run_parallel`.

## Table of contents

- [Purpose and scope](#purpose-and-scope)
- [Concepts](#concepts)
- [Structure](#structure)
- [How it works](#how-it-works)
- [The runner](#the-runner)
- [The statistics](#the-statistics)
- [CMA-ES](#cma-es)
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
| [statistics.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/experiment/statistics.h) | `describe`, `quantile`, `differences`, `log_ratios`, `summarize_pairs`, `standardized_difference`, `rule_of_three`, `stratified_bootstrap`, `percentile_interval`, `bootstrap_p_value`, `equivalent`, `holm_adjusted`, `holm_levels` |

## How it works

```mermaid
flowchart LR
    E["Experiment<br/>variants, scenarios, seeds"] --> R["experiment_runs<br/>matrix order, filter"]
    R --> P["run_experiment<br/>on run_parallel"]
    P --> M["results<br/>in matrix order"]
    M --> D["differences or log_ratios<br/>per scenario"]
    D --> B["stratified_bootstrap"]
    B --> I["percentile_interval,<br/>bootstrap_p_value"]
    I --> V["caller's verdict: equivalent,<br/>Holm over candidates"]
```

*Takeaway:* the runner gives one result per run in matrix order; the caller pairs the baseline's and the candidate's results by scenario and seed, and the statistics turn the differences into an interval the caller judges.

```mermaid
sequenceDiagram
    participant C as Caller (Lab's tuning)
    participant S as CmaEs
    participant X as run_experiment
    C->>S: ask()
    S-->>C: candidates in [0, 1]^n
    C->>X: runs of each candidate, scaled to its ranges
    X-->>C: results
    C->>S: tell(scores), lower is better
    S-->>C: stopped(), or the next generation
```

*Takeaway:* the strategy never runs anything itself; the caller maps a candidate to parameters, scores it over its runs and tells the score back, until `stopped()` names a reason.

Moved from Kinetra-Lab's i4sim sweep (`run_sweep`), without its blueprints, event logs and tables, which stay in the lab, as do reading an experiment file, writing results and replay commands.

## The runner

`Experiment` holds the names of its variants and scenarios, each nonempty and unique within its list, and its seeds, unique. Every variant runs every scenario with every seed, which pairs the variants by scenario and seed. `ExperimentFilter` selects every run when a list is empty, and otherwise the runs whose variant, scenario and seed are all in its lists. The run function gets an `ExperimentRun`, the indices of its variant and scenario and its seed; a run's randomness must come from that seed alone, which is the caller's duty and what makes its result independent of the threads. `experiment_runs` lists the selected runs in matrix order: by variant, then scenario, then seed, each in the order the experiment lists them. `default_jobs()` is the hardware's thread count, at least 1.

`run_parallel(count, jobs, task)` is the general pool under the runner: it calls `task(i)` for every `i` in [0, count) on up to `jobs` threads, the calling thread one of them; each thread takes the next index not yet taken, so the indices start in order. `task` runs concurrently with itself and must synchronize any state the calls share. `run_experiment` calls the run function through it; each run fills its own slot, so no two threads write one element, and the results keep the order of the runs whatever thread finishes first, equal to a run on one thread. The result type needs only to be movable.

When a call throws, no thread takes a new index, every thread is joined, and the exception of the lowest index that threw leaves. The stop flag is read before an index is taken, never after: an index once taken always runs to its end, so every index below a failing one has run when the error is chosen, and the error does not depend on the threads when the tasks throw deterministically. `run_experiment` then loses the other runs' results.

**Throws and edge cases**

- `experiment_runs` throws `std::invalid_argument` for an empty list, an empty name, a duplicate name or seed, and a filter value the experiment does not have.
- `run_parallel` throws `std::invalid_argument` for zero `jobs`, before any call.
- When a thread cannot start, the threads already running stop at their next index and are joined, then the error of the failed start is rethrown: a joinable thread that is destroyed would end the program.
- A WebAssembly build without threads (the `web` preset) runs every call on the calling thread, whatever `jobs` says; the results are the same, since they never depend on the thread count.

## The statistics

A run is deterministic, so the spread these functions deal with is the spread over seeds and scenarios, not measurement noise. Every function is pure: the bootstrap draws from its own generator, seeded from its settings, so the same input gives the same result to the last bit on every platform. The one exception is `log_ratios`, whose `std::log` may round differently between C libraries in the last bit.

**Describing a sample and its pairs.** `describe` gives the mean, summed in input order, the sample standard deviation with `count - 1` in the denominator (two passes; zero for one value), and the median, the mean of the two middle values for an even count. `quantile(values, q)` gives the `q` quantile of the values in any order, interpolated linearly between the two nearest sorted values at position `(count − 1) · q`, counted from zero, as numpy's default quantile does: `q = 0.1` is the 10th percentile, `q = 0.5` the median. It is the interpolation `percentile_interval` uses, in one implementation. Sums run in input order everywhere, so that another implementation adding in the same order gets the same bits: the bootstrap's contract depends on it. `differences` gives candidate minus baseline per pair, in order. `log_ratios` gives `log(candidate / baseline)` per pair: the difference to pool over scenarios whose rates differ by orders of magnitude, such as products per hour; a mean log ratio `r` is a relative change of `exp(r) - 1`. `standardized_difference` is `d_z`; it is absent for fewer than two differences or a standard deviation of zero. `rule_of_three(runs)` is `3 / runs`: when none of that many independent runs shows an event, the chance a run shows one is below it at 95 % confidence (150 runs: 2 %).

`summarize_pairs(baseline, candidate)` gives a `PairedSummary` of one metric on one scenario, before any interval: the mean and sample standard deviation of the differences (zero for one pair), `effect_size` (`d_z`), `relative_change` (`mean_difference / baseline_mean` as a fraction, 0.02 is 2 %; absent when the baseline mean is zero), the counts of pairs in which the candidate is `higher`, `equal` and `lower` (which of them is a win is the metric's direction, which the caller knows), and `correlation`, Pearson's between the two sides: what the pairing removes. It is absent for fewer than two pairs or a side that does not vary, and clamped to [−1, 1], because rounding can carry a perfect correlation just past 1.

**The bootstrap.** `BootstrapSettings` holds `resamples` (10,000, at least 1), `seed` (5489) and `minimum_pairs` (10, at least 1); the defaults are those of the comparison of two builds. `stratified_bootstrap(strata, settings)` takes the differences of one scenario per stratum, one per seed; the overload with one span is a single stratum. Its `estimate` is the mean over strata of each stratum's mean difference, so every stratum weighs the same whatever its number of pairs, and with one stratum it is the mean difference. `resampled` holds the resampled statistics in ascending order; `pairs` counts the pairs over every stratum.

The draws are part of the contract, so that another implementation can reproduce a result: one `std::mt19937` seeded with `settings.seed`; for each resample, for each stratum in order, as many `uniform_index()` draws over the stratum's size as it has pairs, each adding that difference to the stratum's sum in draw order. A stratum's mean is its sum divided by its size, and the statistic is the sum of the stratum means in order, divided by the number of strata.

`uniform_index()` comes from [random.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/random.h), over the generator's values, which the standard fixes; with the sums in a fixed order, a report is the same to the last digit on every platform, and [statistics_reference.py](https://github.com/SMB-M87/Kinetra/blob/main/tests/statistics_reference.py) reproduces it independently.

*Why a percentile bootstrap:* it assumes no normal distribution and holds for skewed metrics and counts that are mostly zero, where a t-interval misleads. *Why stratified:* scenarios differ by an order of magnitude, so pairs never mix across them, and a scenario's share of the statistic stays fixed. *Why a minimum of pairs (10):* a few pairs resampled give an interval far too narrow; below it there is an estimate but no interval.

`percentile_interval(bootstrap, confidence)` reads the `(1 − confidence) / 2` and `1 − (1 − confidence) / 2` quantiles of the resampled statistics, each interpolated linearly between the two nearest at position `(resamples − 1) · q`, counted from zero, as numpy's default quantile does. Zero spread gives an interval of zero width. `bootstrap_p_value` is the two-sided p-value of "the mean difference is zero": twice the smaller share of resampled statistics at or below zero and at or above zero, at most 1. It is the smallest `1 − confidence` at which the percentile interval leaves zero out, up to the interpolation.

**Equivalence and several candidates.** `equivalent(interval, margin)` holds when the interval lies within [−margin, margin], bounds included: two one-sided tests, each at level α, which take the interval at `1 − 2α` confidence (a 90 % interval for α = 0.05). With a margin of zero only an interval of zero width at zero is equivalent.

`holm_adjusted(p_values)` sorts ascending, ties in input order; the k-th smallest of m (k from 1) becomes `min(1, (m − k + 1) · p)`, raised to the largest adjusted value before it so the order is kept, and the results come back in input order. Reject a hypothesis when its adjusted value is at most the family's α.

`holm_levels(p_values, alpha)` gives, for intervals that agree with Holm's decisions, the level at which each hypothesis is judged (an interval at `1 − level` confidence): the k-th smallest gets `α / (m − k + 1)` while it and every smaller one are rejected; from the first that is not, every later one gets that first one's level, so none of them is rejected.

**Judging a candidate.** The verdict is the caller's, since only it knows each metric's direction and margin; the functions are built to combine this way. Per metric, the caller pairs the baseline's and the candidate's results by scenario and seed, takes their `differences` (or `log_ratios`) per scenario as strata, and bootstraps them. The candidate is better on the metric when the `percentile_interval` lies wholly on the metric's good side of zero, and worse when it lies wholly on the other. With several candidates against one baseline, each is judged at its `holm_levels` level (interval at `1 − level`) instead of a fixed α, so the family's error stays at α; `holm_adjusted` gives the same decisions as p-values from `bootstrap_p_value`. A candidate is equivalent on the metric when the interval at `1 − 2α` lies within the margin (`equivalent`). Below the minimum of pairs there is no interval and so no verdict, only the estimate and the `PairedSummary`.

**Throws and edge cases**

- Every function throws `std::invalid_argument` before computing anything for a nonfinite value, for spans of different lengths where it pairs them, and for settings outside their ranges.
- `describe`, `quantile` and `summarize_pairs` throw for empty input; `quantile` also for a `q` outside [0, 1], NaN included; `log_ratios` for a value that is not positive; `rule_of_three` for zero runs.
- `stratified_bootstrap` throws for zero `resamples`, a `minimum_pairs` of zero, and a stratum of more than 2^24 pairs, because `uniform_index()` reaches every index only up to 2^24.
- The `estimate` is absent when there is no stratum or a stratum has no pair; `resampled` is empty, and the interval and p-value absent, when there is no stratum or a stratum has fewer than `minimum_pairs` pairs.
- `percentile_interval` throws unless `confidence` lies in (0, 1); `holm_levels` unless `alpha` does.
- `equivalent` throws for a negative or nonfinite margin, and for an interval that is nonfinite or whose low lies above its high.
- `holm_adjusted` and `holm_levels` throw for a p-value outside [0, 1]; an empty span gives an empty result.

## CMA-ES

`CmaEs` minimizes over a few to some tens of parameters, from the values of candidates alone. It follows the (μ/μ_w, λ) strategy of Hansen's tutorial (*The CMA Evolution Strategy: A Tutorial*, 2016) with the constants of its table 1, positive weights only: λ candidates per generation, the better half μ = ⌊λ / 2⌋ recombined with logarithmic weights, cumulative step-size adaptation, rank-one and rank-μ updates of the covariance, and its eigenvectors by cyclic Jacobi rotations every generation. A candidate is `x = m + σ B (D z)` with `z` standard normal, then folded into the cube.

*Why CMA-ES:* tuning a lab means 5 to 10 parameters, no gradients and values that are noisy over a sample of seeds; CMA-ES needs few settings of its own and is invariant to rescaling the score ([D9](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-game-theory-tuning#d9-tuning-method)). *Why the unit cube and reflection:* the caller maps each range, linear or logarithmic, so the strategy sees comparable axes, and a reflected sample is a valid parameter set to run. *Why a value stop:* at a minimum the values stop differing before the spread reaches `step_tolerance`, and the step size then drifts without purpose; it also ends a run in a local minimum, such as Rosenbrock's near x_1 = −1, which one run of CMA-ES finds on a few seeds. Restarts are the caller's.

**Settings** (`CmaEsSettings`):

- `dimension` n: at least 1.
- `initial_mean`: one value per parameter in [0, 1]; empty for the cube's center.
- `initial_step` σ, in cube sides: positive and at most 10^100; 0.3 by default, which makes the first generation's spread about a third of each range, so from the center the first generations sample all of it, as a start whose optimum may lie anywhere needs.
- `population` λ: 0 for the tutorial's default 4 + ⌊3 ln n⌋, otherwise at least 2.
- `seed` of the strategy's own generator: 5489.
- `max_generations`: 0 for no limit.
- `max_evaluations`, counting every candidate told: 0 for no limit, otherwise at least the population; the strategy stops before a generation that would pass it.
- `step_tolerance`, in cube sides, and `value_tolerance`, in the values' unit: finite and not negative, 0 never to stop on it; both 10^−12 by default, well below the precision a lab's parameters need.

**The loop.** The caller calls `ask()` for the generation's candidates, evaluates each, and calls `tell()` with their values in the same order, lower is better, until `stopped()` gives a reason. A generation's candidates are drawn when it starts, at construction and in `tell()`, candidate by candidate and parameter by parameter, so `ask()` returns the same candidates until `tell()`. A failed candidate, such as one that breaks a constraint, gets a value worse than every acceptable one, a large finite number, so it ranks last.

**What it reports.** `settings()` gives the settings with `population` and `initial_mean` resolved; `mean()` is the next generation's mean, the strategy's estimate of the minimum, which needs no evaluation of its own; `step_size()` is σ in cube sides; `generation()` and `evaluations()` count what was told; `best()` and `best_value()` are the lowest value told so far, the earliest on ties, and are empty before the first `tell()`. A copy is independent and continues the same sequence. It is not thread-safe: evaluate the candidates on any threads, but call `ask()` and `tell()` from one.

**Stopping.** After `tell()` the conditions of `CmaEsStop` are checked in this order, and the first that holds is the reason:

1. `degenerate`: the covariance's condition number is above 10^14, the step size or the covariance is no longer finite and positive, or the spread along the widest axis passed 10^100 cube sides. Further generations would add only rounding or overflow.
2. `step_size`: σ times the covariance's largest standard deviation, the next generation's widest spread along a parameter, fell below `step_tolerance`.
3. `values`: the tutorial's TolFun. The best value of each of the last 10 + ⌈30n/λ⌉ generations and every value of the latest span less than `value_tolerance`: the candidates differ by less than the values can tell, as at a minimum reached to the values' rounding.
4. `generations`: `max_generations` were told.
5. `evaluations`: another generation would pass `max_evaluations`.

**Determinism.** Every draw is `standard_normal()` of [random.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/random.h) from the strategy's own `std::mt19937`; every logarithm and exponential is the portable one of `detail/portable_math.h`; the rest is basic operations and `std::sqrt`, and equal values keep their order in the generation, so the ranking needs no tie rule. A seed gives the same candidates to the last bit on every platform whose compiler does not fuse multiply-adds (the default on x86-64; `-ffp-contract=off` elsewhere). The fold into the cube uses `std::fmod`, which is exact.

**Reflection.** A value outside [0, 1] folds back at the faces as light between two mirrors: 1.2 becomes 0.8, −0.3 becomes 0.3 and 2.5 becomes 0.5; a value inside is unchanged. The reflected point is both what the caller evaluates and what the update learns from: the covariance update uses the better half's steps from the old mean to the reflected points, so it learns where the samples were. The new mean is a weighted mean of points in the cube, which stays inside up to rounding; a clamp removes that rounding. So the mean, every candidate and the best stay inside.

**Why the constants and the order of the update.**

A generation's update runs in the tutorial's order: the mean, the step path, the covariance path, the covariance, then the step size.

- *Condition 10^14:* above it the covariance's smallest axis is lost in the rounding of its largest; the tutorial's limit for a covariance worth adapting.
- *Spread 10^100:* a spread of a few sides already reflects into nearly uniform samples, so a larger one adds nothing; far below overflow, it keeps the product of spread, eigenvectors and draw finite.
- *Jacobi over QR:* few lines and accurate on small, positive definite matrices (Golub and Van Loan, *Matrix Computations*, 8.5); a pass in a fixed order of pairs keeps it deterministic. Each rotation takes `t = tan θ` as the smaller root of `t² + 2τt − 1 = 0`, so the angle stays below 45 degrees, and `t = 1 / (2τ)` where τ² would overflow. A sweep ends when the off-diagonal squares sum below 10^−30 of the diagonal's, a relative size of 10^−15, below the rounding of the diagonal itself; at most 64 sweeps, since cyclic Jacobi converges in under ten for these sizes and the cap only bounds a covariance that has gone wrong.
- *Step-size adaptation:* the step path accumulates the mean's steps whitened by `C^(−1/2) = B D^(−1) B^T`, so its length compares with that of random steps, `E‖N(0, I)‖`, whatever the covariance; longer than random grows σ, shorter shrinks it.
- *h_σ:* the covariance path stalls while the step path is long (h_σ false: the path is longer than the tutorial's threshold, after its start-up correction), because a step size still growing would stretch the covariance along the path too fast; while it stalls, the covariance keeps the variance the path did not add.
- *TolFun's history length:* a slow descent along a valley, whose best improves only every few generations, still counts as progress.

**Throws and edge cases**

- The constructor throws `std::invalid_argument` for a dimension of 0, an initial mean of the wrong length or with a value outside [0, 1], an initial step that is not positive, not finite or above 10^100, a population of 1, an evaluation budget below the population, and a negative or nonfinite tolerance.
- `tell()` throws `std::invalid_argument` for a count of values other than the population or a nonfinite value; `ask()` and `tell()` throw `std::logic_error` once stopped. Each throws before changing anything.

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

[runner_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/runner_tests.cpp) (`kinetra_runner`) checks the matrix order and filters, results equal on 1 to 200 threads, every run once, and errors reported after every thread stopped, the first in order.

[statistics_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/statistics_tests.cpp) (`kinetra_statistics`) pins every function against the script's values, the same interval for the same seed, zero spread, one pair, too few pairs, empty input and invalid input.

[cma_es_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/cma_es_tests.cpp) (`kinetra_cma_es`) runs the sphere within 200n evaluations, an ellipsoid of condition 10^6 within 1000n and Rosenbrock within 1000n to 10^-6, in every dimension from 2 to 10 on 20 seeds each; on Rosenbrock a seed may instead stop on its values at the local minimum, and at least 16 of 20 reach the target. It checks the cube with a first spread of five sides and minima outside, the same candidates per seed and for a copy, bits pinned for every platform, the default population, equal values in their order, each stop and their order, and invalid settings and values.

The reference values of `statistics_reference.py` carry 17 significant digits and follow the same order of operations, so the C++ results may differ from them only in the last bit between standard libraries. The pinned CMA-ES bits hold on every toolchain that does not fuse multiply-adds; a build with `-march=haswell` and floating-point contraction on gives other bits.

```sh
cmake --build --preset dev --target kinetra_runner_tests kinetra_statistics_tests kinetra_cma_es_tests
ctest --preset dev -R '^kinetra_(cma_es|runner|statistics)'
python3 tests/statistics_reference.py   # prints the reference values; needs numpy
```
