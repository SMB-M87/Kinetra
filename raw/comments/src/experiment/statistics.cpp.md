# Comments of src/experiment/statistics.cpp

Raw material, not published: the comments removed from `src/experiment/statistics.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 35

````cpp
/// Sum in input order, so that another implementation that adds in the same order gets the
````

Before: `double sum(std::span<const double> values) {`

## Line 36

````cpp
/// same bits: the bootstrap's contract depends on it.
````

Before: `double sum(std::span<const double> values) {`

## Line 48

````cpp
/// Sample standard deviation around `centre`, two-pass; zero for fewer than two values.
````

Before: `double deviation(std::span<const double> values, double centre) {`

## Line 58

````cpp
/// Linear interpolation between the two order statistics around position `(n - 1) * q` of
````

Before: `double quantile(std::span<const double> sorted, double q) {`

## Line 59

````cpp
/// an ascending, nonempty `sorted`: numpy's default quantile.
````

Before: `double quantile(std::span<const double> sorted, double q) {`

## Line 69

````cpp
/// Indices of `p_values` in ascending order of their value, ties in input order.
````

Before: `std::vector<std::size_t> ascending_order(std::span<const double> p_values) {`

## Line 78

````cpp
/// The statistic of one resample: the mean of the strata's resampled means. The order of
````

Before: `double resample(std::span<const std::vector<double>> strata, std::mt19937 &random) {`

## Line 79

````cpp
/// the draws is the contract of stratified_bootstrap().
````

Before: `double resample(std::span<const std::vector<double>> strata, std::mt19937 &random) {`

## Line 91

````cpp
// namespace
````

Before: `Description describe(std::span<const double> values) {`

## Line 166

````cpp
// Clamped because rounding can carry a perfect correlation just past 1.
````

Before: `summary.correlation =`

## Line 186

````cpp
// uniform_index() reaches every index only up to 2^24.
````

Before: `if (stratum.size() > (std::size_t{1} << 24))`

## Line 281

````cpp
// namespace kinetra
````
