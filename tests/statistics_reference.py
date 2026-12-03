#!/usr/bin/env python3
"""Reference values for tests/statistics_tests.cpp, computed outside Kinetra.

Run `python3 tests/statistics_reference.py`; it prints the constants that the C++ suite
pins. It needs Python 3 and numpy.

The descriptive statistics come from numpy (mean, standard deviation, median, Pearson's
correlation). The bootstrap reimplements the contract of `kinetra::stratified_bootstrap()`
from its documentation: its own MT19937 (the C++ standard's engine, checked here against the
standard's 10,000th value and against numpy's generator), Kinetra's `uniform_index()` in
float32 arithmetic, and the percentile interval as numpy's default linear quantile. Holm's
adjustment follows the textbook step-down formula. None of it calls Kinetra.
"""

import math

import numpy as np


class MT19937:
    """The 32-bit Mersenne Twister of std::mt19937, seeded as std::mt19937(seed) is."""

    def __init__(self, seed):
        self.state = [0] * 624
        self.state[0] = seed & 0xFFFFFFFF
        for i in range(1, 624):
            previous = self.state[i - 1]
            self.state[i] = (1812433253 * (previous ^ (previous >> 30)) + i) & 0xFFFFFFFF
        self.index = 624

    def _twist(self):
        for i in range(624):
            y = (self.state[i] & 0x80000000) | (self.state[(i + 1) % 624] & 0x7FFFFFFF)
            value = self.state[(i + 397) % 624] ^ (y >> 1)
            if y & 1:
                value ^= 0x9908B0DF
            self.state[i] = value
        self.index = 0

    def __call__(self):
        if self.index >= 624:
            self._twist()
        y = self.state[self.index]
        self.index += 1
        y ^= y >> 11
        y ^= (y << 7) & 0x9D2C5680
        y ^= (y << 15) & 0xEFC60000
        y ^= y >> 18
        return y & 0xFFFFFFFF


def check_generator():
    engine = MT19937(5489)
    for _ in range(9999):
        engine()
    assert engine() == 4123659995, "the 10,000th value of std::mt19937 must be 4123659995"
    # numpy's legacy seeding of an integer is std::mt19937's; compare raw bits.
    raw = np.random.MT19937()
    raw._legacy_seeding(2026)
    ours = MT19937(2026)
    for _ in range(1000):
        assert ours() == int(raw.random_raw()) & 0xFFFFFFFF


def uniform_index(engine, count):
    """kinetra::uniform_index(): the top 24 bits as a float in [0, 1), times count, in float32."""
    unit = np.float32(engine() >> 8) / np.float32(16777216.0)
    drawn = int(np.float32(unit) * np.float32(count))
    return drawn if drawn < count else count - 1


def sequential_sum(values):
    total = 0.0
    for value in values:
        total += value
    return total


def stratified_bootstrap(strata, resamples, seed):
    engine = MT19937(seed)
    statistics = []
    for _ in range(resamples):
        total = 0.0
        for stratum in strata:
            stratum_sum = 0.0
            for _ in range(len(stratum)):
                stratum_sum += stratum[uniform_index(engine, len(stratum))]
            total += stratum_sum / len(stratum)
        statistics.append(total / len(strata))
    statistics.sort()
    estimate = sequential_sum([sequential_sum(s) / len(s) for s in strata]) / len(strata)
    return estimate, statistics


def quantile(sorted_values, q):
    position = (len(sorted_values) - 1) * q
    below = int(position)
    if below + 1 >= len(sorted_values):
        return sorted_values[-1]
    fraction = position - below
    return sorted_values[below] + fraction * (sorted_values[below + 1] - sorted_values[below])


def interval(sorted_values, confidence):
    tail = (1.0 - confidence) / 2.0
    low, high = quantile(sorted_values, tail), quantile(sorted_values, 1.0 - tail)
    # numpy's own quantile must agree to rounding: the interpolation is the same definition.
    reference = np.quantile(np.array(sorted_values), [tail, 1.0 - tail], method="linear")
    assert abs(reference[0] - low) <= 1e-12 * max(1.0, abs(low))
    assert abs(reference[1] - high) <= 1e-12 * max(1.0, abs(high))
    return low, high


def p_value(sorted_values):
    below = sum(1 for value in sorted_values if value <= 0.0)
    above = sum(1 for value in sorted_values if value >= 0.0)
    return min(1.0, 2.0 * min(below, above) / len(sorted_values))


def holm_adjusted(p_values):
    order = sorted(range(len(p_values)), key=lambda i: (p_values[i], i))
    m = len(p_values)
    adjusted = [0.0] * m
    largest = 0.0
    for rank, index in enumerate(order):
        largest = max(largest, min(1.0, (m - rank) * p_values[index]))
        adjusted[index] = largest
    return adjusted


def holm_levels(p_values, alpha):
    order = sorted(range(len(p_values)), key=lambda i: (p_values[i], i))
    m = len(p_values)
    levels = [0.0] * m
    stopped = None
    for rank, index in enumerate(order):
        if stopped is not None:
            levels[index] = stopped
            continue
        levels[index] = alpha / (m - rank)
        if p_values[index] > levels[index]:
            stopped = levels[index]
    return levels


# The data sets of the C++ suite, written out there in the same order.
BASELINE = [812.0, 790.0, 845.0, 803.0, 828.0, 799.0, 836.0, 781.0, 820.0, 809.0, 842.0, 795.0]
CANDIDATE = [829.0, 788.0, 861.0, 815.0, 826.0, 818.0, 850.0, 797.0, 833.0, 808.0, 866.0, 801.0]
SMALL_FLOOR = [0.5, -1.25, 2.0, 0.75, 3.5, -0.5, 1.0, 2.25, 0.0, 1.5]
LARGE_FLOOR = [14.0, 9.5, -3.0, 22.0, 7.25, 11.0, 5.5, 18.75, -6.5, 12.0, 9.0, 16.5, 3.0]
ZERO_HEAVY = [0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 2.0, 0.0, 0.0, 0.0, 0.0, 5.0, 0.0, 0.0, 1.0]
NOISE = [1.5, -2.0, 0.25, -0.75, 3.0, -1.0, 0.5, -2.5, 1.0, 0.0, -0.5]
P_VALUES = [0.01, 0.04, 0.03, 0.005, 0.2]
TIED_P_VALUES = [0.02, 0.01, 0.02, 0.5]


def show(name, value):
    print(f"{name} = {value!r}")


def main():
    check_generator()

    baseline, candidate = np.array(BASELINE), np.array(CANDIDATE)
    paired = candidate - baseline
    print("# describe(BASELINE)")
    show("mean", float(np.mean(baseline)))
    show("standard_deviation", float(np.std(baseline, ddof=1)))
    show("median", float(np.median(baseline)))
    print("# describe(ZERO_HEAVY)")
    show("median", float(np.median(np.array(ZERO_HEAVY))))
    print("# summarize_pairs(BASELINE, CANDIDATE)")
    show("candidate_mean", float(np.mean(candidate)))
    show("mean_difference", float(np.mean(paired)))
    show("difference_deviation", float(np.std(paired, ddof=1)))
    show("effect_size", float(np.mean(paired) / np.std(paired, ddof=1)))
    show("relative_change", float(np.mean(paired) / np.mean(baseline)))
    show("correlation", float(np.corrcoef(baseline, candidate)[0, 1]))
    show("higher/equal/lower", (int(np.sum(paired > 0)), int(np.sum(paired == 0)), int(np.sum(paired < 0))))
    print("# log_ratios(BASELINE, CANDIDATE)[0]")
    show("log_ratio_0", math.log(CANDIDATE[0] / BASELINE[0]))

    for name, strata, seed in [
        ("paired, one stratum, seed 5489", [list(paired)], 5489),
        ("paired, one stratum, seed 2026", [list(paired)], 2026),
        ("two floors, seed 5489", [SMALL_FLOOR, LARGE_FLOOR], 5489),
        ("zero heavy, seed 5489", [ZERO_HEAVY], 5489),
        ("noise, seed 5489", [NOISE], 5489),
    ]:
        estimate, statistics = stratified_bootstrap([[float(v) for v in s] for s in strata], 10000, seed)
        print(f"# stratified_bootstrap: {name}")
        show("estimate", estimate)
        show("interval_95", interval(statistics, 0.95))
        show("interval_90", interval(statistics, 0.90))
        show("p_value", p_value(statistics))
        show("lowest/highest", (statistics[0], statistics[-1]))

    print("# holm")
    show("adjusted", holm_adjusted(P_VALUES))
    show("levels_05", holm_levels(P_VALUES, 0.05))
    show("tied_adjusted", holm_adjusted(TIED_P_VALUES))
    show("tied_levels_05", holm_levels(TIED_P_VALUES, 0.05))


if __name__ == "__main__":
    main()
