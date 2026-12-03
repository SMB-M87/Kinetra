# Experiment

The headless library `Kinetra::Experiment`: the statistics that judge a candidate against a baseline over seeded runs. Kinetra-Lab's harness (`kinetra_bench`) and a later tuning search use it, so the mathematics of a comparison exists once, in Kinetra.

## Table of contents

- [Purpose and scope](#purpose-and-scope)
- [Concepts](#concepts)
- [Structure](#structure)
- [How it works](#how-it-works)
- [Invariants and contracts](#invariants-and-contracts)
- [Changing this module](#changing-this-module)
- [Tests](#tests)

[Project overview](../../README.md) · [Documentation index](../../docs/README.md)

## Purpose and scope

An optimization changes results on purpose, so a recording cannot say whether it got better; a paired comparison over many seeds can. This module holds that comparison's mathematics: descriptions of a sample, paired differences, effect sizes, a bootstrap interval, equivalence and the correction for several candidates. It knows no lab: which metrics exist, their direction and their margins, and the verdict built from them, are the caller's ([design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-03-optimization-test-foundation)).

## Concepts

| Term | Meaning |
| --- | --- |
| Pair | One seed of one scenario, run by the baseline and by the candidate. Its difference is candidate minus baseline |
| Stratum | The pairs of one scenario. A bootstrap resamples within each, and every stratum weighs the same |
| Bootstrap | The distribution of the statistic over resamples drawn with replacement; the percentile interval reads its quantiles |
| `d_z` | Mean difference over the standard deviation of the differences: an effect against the spread between seeds |
| Equivalence | An interval within a margin around zero, as two one-sided tests |
| Holm | The step-down correction when several candidates are compared with one baseline |

## Structure

| File | Responsibility |
| --- | --- |
| [statistics.h](../../include/kinetra/experiment/statistics.h) | `describe`, `differences`, `log_ratios`, `summarize_pairs`, `standardized_difference`, `rule_of_three`, `stratified_bootstrap`, `percentile_interval`, `bootstrap_p_value`, `equivalent`, `holm_adjusted`, `holm_levels` |

## How it works

`stratified_bootstrap` draws from one `std::mt19937` through `uniform_index()` of [random.h](../../include/kinetra/simulation/random.h), whose values the standard fixes, and sums in a documented order, so a report is the same to the last digit on every platform. The order of the draws is part of its contract, which is what lets [statistics_reference.py](../../tests/statistics_reference.py) reproduce it independently. The percentile interval interpolates between order statistics as numpy's default quantile does.

*Why a percentile bootstrap:* it assumes no normal distribution and holds for skewed metrics and counts that are mostly zero, where a t-interval misleads. *Why stratified:* scenarios differ by an order of magnitude, so pairs never mix across them. *Why a minimum of pairs (10):* a few pairs resampled give an interval far too narrow; below it there is an estimate but no interval.

## Invariants and contracts

- Pure functions of their arguments; thread-safe; no global state.
- Every value must be finite; invalid input throws `std::invalid_argument` before anything is computed.
- What is undefined is absent, not zero: `d_z` without spread, a relative change against a zero baseline, a correlation of a side that does not vary, an interval below the minimum of pairs.

## Changing this module

- A new statistic gets a reference value from [statistics_reference.py](../../tests/statistics_reference.py), computed outside Kinetra, and a case that fails when its rule is flipped.
- Changing the order of the bootstrap's draws or sums changes every recorded interval: change the script with it, and say so in the pull request.

## Tests

[statistics_tests.cpp](../../tests/statistics_tests.cpp) (`kinetra_statistics`) pins every function against the script's values, the same interval for the same seed, zero spread, one pair, too few pairs, empty input and invalid input.

```sh
cmake --build --preset dev --target kinetra_statistics_tests
ctest --preset dev -R '^kinetra_statistics'
python3 tests/statistics_reference.py   # prints the reference values; needs numpy
```
