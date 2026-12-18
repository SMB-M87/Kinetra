# Comments of tests/statistics_reference.py

Raw material, not published: the comments removed from `tests/statistics_reference.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````python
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
````

Before: `import math`

## Line 21

````python
"""The 32-bit Mersenne Twister of std::mt19937, seeded as std::mt19937(seed) is."""
````

Before: `def __init__(self, seed):`

## Line 57

````python
# numpy's legacy seeding of an integer is std::mt19937's; compare raw bits.
````

Before: `raw = np.random.MT19937()`

## Line 66

````python
"""kinetra::uniform_index(): the top 24 bits as a float in [0, 1), times count, in float32."""
````

Before: `unit = np.float32(engine() >> 8) / np.float32(16777216.0)`

## Line 107

````python
# numpy's own quantile must agree to rounding: the interpolation is the same definition.
````

Before: `reference = np.quantile(np.array(sorted_values), [tail, 1.0 - tail], method="linear")`

## Line 146

````python
# The data sets of the C++ suite, written out there in the same order.
````

Before: `BASELINE = [812.0, 790.0, 845.0, 803.0, 828.0, 799.0, 836.0, 781.0, 820.0, 809.0, 842.0, 795.0]`
