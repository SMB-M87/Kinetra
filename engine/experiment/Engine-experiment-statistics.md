# Is the new version better, or just lucky?

You changed something and the score went up. Is the game better now, or were you lucky with these rounds? This page shows how to answer that with numbers: play the same seeds with the old and the new version, look at the differences, and ask how sure you can be. It starts with one comparison from beginning to end, and explains each step after that.

## Table of contents

- [One comparison](#one-comparison)
- [Judging a candidate](#judging-a-candidate)
- [The bootstrap](#the-bootstrap)
- [As good as equal](#as-good-as-equal)
- [Several candidates](#several-candidates)
- [Describing numbers](#describing-numbers)
- [The same answer everywhere](#the-same-answer-everywhere)

[Experiment](Engine-experiment) · [Documentation index](Home)

## One comparison

Take an old version, the *baseline*, and a new one, the *candidate*. Both play twelve rounds with the same twelve seeds. These scores come from the tests of this module:

| Seed | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Baseline | 812 | 790 | 845 | 803 | 828 | 799 | 836 | 781 | 820 | 809 | 842 | 795 |
| Candidate | 829 | 788 | 861 | 815 | 826 | 818 | 850 | 797 | 833 | 808 | 866 | 801 |

The candidate wins nine times and loses three times, and scores 11 points more on average, or 1.35 %. Convincing? The scores themselves vary by about 21 points from seed to seed, so 11 seems little.

But that is the wrong comparison. Seed 8 is hard for both, and seed 3 easy for both. Look at the *difference* per seed, and most of that variation is gone: the differences vary by less than 9 points. That is why both must play the same seeds.

Now the question is how much the average of 11 could have been different with other seeds. The method below gives a range: with 95 % confidence between 6.2 and 15.5. Zero is not in it. So the candidate is better, and not by luck.

## Judging a candidate

The steps, with the function for each:

1. **Take the difference per seed**, candidate minus baseline: `differences`.
2. **Compute a range** in which the true average lies: `stratified_bootstrap`, then `percentile_interval`.
3. **Look where zero is.** If the whole range is on the good side of zero, the candidate is better. On the bad side, it is worse. If zero is inside, you do not know.

```mermaid
flowchart TD
    Range["Range of the<br/>average difference"] --> Zero{"Is zero in it?"}
    Zero -->|"no, all on the good side"| Better["Better"]
    Zero -->|"no, all on the bad side"| Worse["Worse"]
    Zero -->|yes| Small{"Is the range so narrow<br/>that it does not matter?"}
    Small -->|yes| Same["As good as equal"]
    Small -->|no| Unknown["Not known:<br/>play more seeds"]
```

*Takeaway:* "no difference found" and "no difference" are two answers, and only the second needs a narrow range.

The final judgement is yours, because only you know whether high is good, and how much matters. Kinetra-Lab's [experiment harness](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-bench#the-verdict-rule) has such a rule built in.

## The bootstrap

How can twelve numbers tell what other seeds would have given? Pretend that these twelve are the whole world. Draw twelve from them at random, where the same one may come up twice, and take the average. Do that 10,000 times. The averages differ a little each time, and how much they differ tells how uncertain the average is. That is a *bootstrap*. The range is what remains when you cut off the outer 2.5 % on each side.

This works for lopsided scores, and for counts that are mostly zero, such as collisions. The usual formula, a t-interval, expects neat bell-shaped numbers and misleads there.

**Several scenarios.** Scores of a small and a large level can differ by a factor of ten. So the draws happen within each scenario, a *stratum*, and each scenario counts equally, however many seeds it has. Pass one list of differences per scenario.

**Too few seeds.** With four numbers this trick gives a range that is much too narrow. Below ten pairs in a scenario (`minimum_pairs`) you therefore get an average but no range, and so no verdict.

**A different size.** If scenarios differ a lot in size, compare ratios instead of points: `log_ratios`. An average of *r* then means a relative change of *exp(r) − 1*. All values must be above zero.

## As good as equal

Sometimes you hope for *no* difference: you made the code simpler, and it should play equally well. That zero lies in the range proves nothing; with few seeds it nearly always does.

Choose beforehand what difference you would find unimportant, the *margin*. `equivalent(interval, margin)` holds when the whole range lies within it. For this test you use the 90 % range. In the example that is 7.0 to 14.8, so with a margin of 15 the two would count as equal, and with a margin of 10 not.

## Several candidates

Try twenty changes that do nothing, and at 95 % confidence about one will look better by chance. The *Holm* correction guards against that: the more candidates you compare, the stricter each is judged.

`bootstrap_p_value` gives for each candidate the chance of a result like this if there were no difference. `holm_adjusted` corrects a list of those. Take 0.01, 0.04, 0.03, 0.005 and 0.2. They become 0.04, 0.09, 0.09, 0.025 and 0.2. Before the correction four of the five were below 0.05; after it only the first and the fourth are.

If you want ranges that say the same thing, `holm_levels` gives the confidence at which to compute each of them.

## Describing numbers

- `describe` gives the average, the spread and the median of one list.
- `quantile(values, q)` gives the value below which a share *q* lies: 0.5 is the median, 0.1 the tenth percentile. Between two values it interpolates, as numpy does.
- `summarize_pairs` describes one comparison without a range: average difference, relative change, how often the candidate was higher, equal or lower, and how strongly the two sides move together. In the example that last number is 0.94, and that is what playing the same seeds wins you.
- `standardized_difference`, or *d_z*, is the average difference divided by its spread: 1.26 in the example. It tells how large an effect is compared with the noise between seeds.
- `rule_of_three(runs)` is for things that never happened. If 150 rounds show no crash, the chance of a crash per round is below 3 / 150, or 2 %, with 95 % confidence.

What cannot be computed is left out rather than set to zero: a relative change when the baseline is zero, or a *d_z* when all differences are equal. Numbers that are not finite throw, and so do lists of different lengths where pairs are needed.

## The same answer everywhere

Even the bootstrap gives the same result each time. It draws from its own generator with a fixed seed, and adds in a fixed order. So a report is the same to the last digit on every computer. The order of drawing is part of the contract, and [statistics_reference.py](https://github.com/SMB-M87/Kinetra/blob/main/tests/statistics_reference.py) computes the same numbers on its own, in Python. The one exception is `log_ratios`: its logarithm may round differently in the last digit.

The functions are in [statistics.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/experiment/statistics.h). The [design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-03-optimization-test-foundation) tells why these methods were chosen.
