# Comments of include/kinetra/experiment/statistics.h

Raw material, not published: the comments removed from `include/kinetra/experiment/statistics.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 9

````cpp
/// Paired statistics for comparing a candidate with a baseline over seeded runs.
````

Before: `namespace kinetra {`

## Line 10

````cpp
///
````

Before: `namespace kinetra {`

## Line 11

````cpp
/// A run is deterministic, so the spread these functions deal with is the spread over seeds
````

Before: `namespace kinetra {`

## Line 12

````cpp
/// and scenarios, not measurement noise. A pair is one seed of one scenario run by both the
````

Before: `namespace kinetra {`

## Line 13

````cpp
/// baseline and the candidate; its difference is candidate minus baseline. Every function is
````

Before: `namespace kinetra {`

## Line 14

````cpp
/// a pure function of its arguments: the bootstrap draws from its own generator, seeded from
````

Before: `namespace kinetra {`

## Line 15

````cpp
/// its settings, so the same input and settings give the same result to the last bit on every
````

Before: `namespace kinetra {`

## Line 16

````cpp
/// platform. The one exception is log_ratios(), whose std::log may round differently between
````

Before: `namespace kinetra {`

## Line 17

````cpp
/// C libraries in the last bit. Every value must be finite; a function throws
````

Before: `namespace kinetra {`

## Line 18

````cpp
/// std::invalid_argument for a nonfinite value, for spans of different lengths where it pairs
````

Before: `namespace kinetra {`

## Line 19

````cpp
/// them, and for settings outside their documented ranges, before it computes anything. All
````

Before: `namespace kinetra {`

## Line 20

````cpp
/// functions are thread-safe: they share no state.
````

Before: `namespace kinetra {`

## Line 23

````cpp
/// Location and spread of a sample.
````

Before: `struct Description {`

## Line 26

````cpp
/// Arithmetic mean, summed in input order.
````

Before: `double mean{};`

## Line 28

````cpp
/// Sample standard deviation, with `count - 1` in the denominator; zero for one value.
````

Before: `double standard_deviation{};`

## Line 31

````cpp
/// The middle value, or the mean of the two middle values for an even count.
````

Before: `double median{};`

## Line 36

````cpp
/// The description of `values`. Throws std::invalid_argument for an empty span or a
````

Before: `Description describe(std::span<const double> values);`

## Line 37

````cpp
/// nonfinite value.
````

Before: `Description describe(std::span<const double> values);`

## Line 40

````cpp
/// `candidate[i] - baseline[i]` for every pair, in order. Throws std::invalid_argument for
````

Before: `std::vector<double> differences(std::span<const double> baseline, std::span<const double> candidate);`

## Line 41

````cpp
/// spans of different lengths or a nonfinite value.
````

Before: `std::vector<double> differences(std::span<const double> baseline, std::span<const double> candidate);`

## Line 44

````cpp
/// `log(candidate[i] / baseline[i])` for every pair, in order: the difference to pool over
````

Before: `std::vector<double> log_ratios(std::span<const double> baseline, std::span<const double> candidate);`

## Line 45

````cpp
/// scenarios whose rates differ by orders of magnitude, such as products per hour. A mean
````

Before: `std::vector<double> log_ratios(std::span<const double> baseline, std::span<const double> candidate);`

## Line 46

````cpp
/// log ratio `r` is a relative change of `exp(r) - 1`. Throws std::invalid_argument for spans
````

Before: `std::vector<double> log_ratios(std::span<const double> baseline, std::span<const double> candidate);`

## Line 47

````cpp
/// of different lengths, a nonfinite value or a value that is not positive.
````

Before: `std::vector<double> log_ratios(std::span<const double> baseline, std::span<const double> candidate);`

## Line 50

````cpp
/// The standardized paired difference d_z: the mean of `differences` divided by their sample
````

Before: `std::optional<double> standardized_difference(std::span<const double> differences);`

## Line 51

````cpp
/// standard deviation, which says how large a difference is against the spread between
````

Before: `std::optional<double> standardized_difference(std::span<const double> differences);`

## Line 52

````cpp
/// seeds. Nothing for fewer than two differences or a standard deviation of zero, where the
````

Before: `std::optional<double> standardized_difference(std::span<const double> differences);`

## Line 53

````cpp
/// ratio is undefined. Throws std::invalid_argument for a nonfinite value.
````

Before: `std::optional<double> standardized_difference(std::span<const double> differences);`

## Line 56

````cpp
/// What a paired comparison of one metric on one scenario shows, before any interval.
````

Before: `struct PairedSummary {`

## Line 60

````cpp
/// Mean of the differences, candidate minus baseline.
````

Before: `double mean_difference{};`

## Line 62

````cpp
/// Sample standard deviation of the differences; zero for one pair.
````

Before: `double difference_deviation{};`

## Line 64

````cpp
/// standardized_difference() of the differences.
````

Before: `std::optional<double> effect_size;`

## Line 66

````cpp
/// `mean_difference / baseline_mean`, as a fraction (0.02 is 2 %). Nothing when the
````

Before: `std::optional<double> relative_change;`

## Line 67

````cpp
/// baseline mean is zero.
````

Before: `std::optional<double> relative_change;`

## Line 69

````cpp
/// Pairs in which the candidate's value is above, equal to and below the baseline's.
````

Before: `std::size_t higher{}, equal{}, lower{};`

## Line 70

````cpp
/// Which of them is a win depends on the metric's direction, which the caller knows.
````

Before: `std::size_t higher{}, equal{}, lower{};`

## Line 72

````cpp
/// Pearson correlation between the baseline's and the candidate's values over the pairs:
````

Before: `std::optional<double> correlation;`

## Line 73

````cpp
/// what the pairing removes. Nothing for fewer than two pairs, or when either side does
````

Before: `std::optional<double> correlation;`

## Line 74

````cpp
/// not vary.
````

Before: `std::optional<double> correlation;`

## Line 78

````cpp
/// The paired summary of `baseline` and `candidate`, which hold one value per pair in the same
````

Before: `PairedSummary summarize_pairs(std::span<const double> baseline, std::span<const double> candidate);`

## Line 79

````cpp
/// order. Throws std::invalid_argument for empty spans, spans of different lengths or a
````

Before: `PairedSummary summarize_pairs(std::span<const double> baseline, std::span<const double> candidate);`

## Line 80

````cpp
/// nonfinite value.
````

Before: `PairedSummary summarize_pairs(std::span<const double> baseline, std::span<const double> candidate);`

## Line 83

````cpp
/// The rule of three: when none of `runs` independent runs shows an event, the probability
````

Before: `double rule_of_three(std::size_t runs);`

## Line 84

````cpp
/// that a run shows one is below `3 / runs` at 95 % confidence (150 runs: 2 %). Throws
````

Before: `double rule_of_three(std::size_t runs);`

## Line 85

````cpp
/// std::invalid_argument for zero runs.
````

Before: `double rule_of_three(std::size_t runs);`

## Line 88

````cpp
/// A closed interval [low, high].
````

Before: `struct Interval {`

## Line 93

````cpp
/// How a bootstrap resamples. The defaults are those of the comparison of two builds.
````

Before: `struct BootstrapSettings {`

## Line 95

````cpp
/// Resampled statistics; at least 1.
````

Before: `std::size_t resamples{10000};`

## Line 97

````cpp
/// Seed of the std::mt19937 the resampling draws from.
````

Before: `std::uint32_t seed{5489};`

## Line 99

````cpp
/// Fewest pairs a stratum needs for the bootstrap to resample; below it there is no
````

Before: `std::size_t minimum_pairs{10};`

## Line 100

````cpp
/// distribution, since a few pairs resampled give an interval that is far too narrow.
````

Before: `std::size_t minimum_pairs{10};`

## Line 101

````cpp
/// At least 1.
````

Before: `std::size_t minimum_pairs{10};`

## Line 105

````cpp
/// The bootstrap distribution of a stratified mean difference.
````

Before: `struct Bootstrap {`

## Line 107

````cpp
/// Pairs over every stratum.
````

Before: `std::size_t pairs{};`

## Line 109

````cpp
/// The observed statistic: the mean over strata of each stratum's mean difference, so
````

Before: `std::optional<double> estimate;`

## Line 110

````cpp
/// that every stratum weighs the same whatever its number of pairs. With one stratum it
````

Before: `std::optional<double> estimate;`

## Line 111

````cpp
/// is the mean difference. Nothing when there is no stratum or a stratum has no pair.
````

Before: `std::optional<double> estimate;`

## Line 113

````cpp
/// The resampled statistics in ascending order, `resamples` of them; empty when there is
````

Before: `std::vector<double> resampled;`

## Line 114

````cpp
/// no stratum or a stratum has fewer than `minimum_pairs` pairs.
````

Before: `std::vector<double> resampled;`

## Line 118

````cpp
/// A paired bootstrap of the mean difference, stratified: each entry of `strata` holds the
````

Before: `Bootstrap stratified_bootstrap(std::span<const std::vector<double>> strata,`

## Line 119

````cpp
/// differences of one scenario, one per seed, and a resample draws as many differences with
````

Before: `Bootstrap stratified_bootstrap(std::span<const std::vector<double>> strata,`

## Line 120

````cpp
/// replacement within each stratum as it has. Pairs never mix across strata, so a scenario's
````

Before: `Bootstrap stratified_bootstrap(std::span<const std::vector<double>> strata,`

## Line 121

````cpp
/// share of the statistic stays fixed.
````

Before: `Bootstrap stratified_bootstrap(std::span<const std::vector<double>> strata,`

## Line 122

````cpp
///
````

Before: `Bootstrap stratified_bootstrap(std::span<const std::vector<double>> strata,`

## Line 123

````cpp
/// The draws are part of the contract, so that another implementation can reproduce a
````

Before: `Bootstrap stratified_bootstrap(std::span<const std::vector<double>> strata,`

## Line 124

````cpp
/// result: one std::mt19937 seeded with `settings.seed`; for each resample, for each stratum
````

Before: `Bootstrap stratified_bootstrap(std::span<const std::vector<double>> strata,`

## Line 125

````cpp
/// in order, as many uniform_index() draws over the stratum's size as it has pairs, each
````

Before: `Bootstrap stratified_bootstrap(std::span<const std::vector<double>> strata,`

## Line 126

````cpp
/// adding that difference to the stratum's sum in draw order; a stratum's mean is its sum
````

Before: `Bootstrap stratified_bootstrap(std::span<const std::vector<double>> strata,`

## Line 127

````cpp
/// divided by its size, and the statistic the sum of the stratum means in order divided by
````

Before: `Bootstrap stratified_bootstrap(std::span<const std::vector<double>> strata,`

## Line 128

````cpp
/// the number of strata. Throws std::invalid_argument for invalid settings or a nonfinite
````

Before: `Bootstrap stratified_bootstrap(std::span<const std::vector<double>> strata,`

## Line 129

````cpp
/// difference.
````

Before: `Bootstrap stratified_bootstrap(std::span<const std::vector<double>> strata,`

## Line 133

````cpp
/// stratified_bootstrap() of a single stratum.
````

Before: `Bootstrap stratified_bootstrap(std::span<const double> differences, const BootstrapSettings &settings);`

## Line 136

````cpp
/// The percentile interval of `bootstrap` at `confidence`: the `(1 - confidence) / 2` and
````

Before: `std::optional<Interval> percentile_interval(const Bootstrap &bootstrap, double confidence = 0.95);`

## Line 137

````cpp
/// `1 - (1 - confidence) / 2` quantiles of the resampled statistics, each interpolated
````

Before: `std::optional<Interval> percentile_interval(const Bootstrap &bootstrap, double confidence = 0.95);`

## Line 138

````cpp
/// linearly between the two nearest of them (at position `(resamples - 1) * q`, counted from
````

Before: `std::optional<Interval> percentile_interval(const Bootstrap &bootstrap, double confidence = 0.95);`

## Line 139

````cpp
/// zero). Nothing when the bootstrap has no distribution. Zero spread gives an interval of
````

Before: `std::optional<Interval> percentile_interval(const Bootstrap &bootstrap, double confidence = 0.95);`

## Line 140

````cpp
/// zero width. Throws std::invalid_argument unless `confidence` lies in (0, 1).
````

Before: `std::optional<Interval> percentile_interval(const Bootstrap &bootstrap, double confidence = 0.95);`

## Line 143

````cpp
/// The two-sided bootstrap p-value of "the mean difference is zero": twice the smaller share
````

Before: `std::optional<double> bootstrap_p_value(const Bootstrap &bootstrap);`

## Line 144

````cpp
/// of resampled statistics at or below zero and at or above zero, at most 1. It is the
````

Before: `std::optional<double> bootstrap_p_value(const Bootstrap &bootstrap);`

## Line 145

````cpp
/// smallest `1 - confidence` at which percentile_interval() leaves zero out, up to the
````

Before: `std::optional<double> bootstrap_p_value(const Bootstrap &bootstrap);`

## Line 146

````cpp
/// interpolation. Nothing when the bootstrap has no distribution.
````

Before: `std::optional<double> bootstrap_p_value(const Bootstrap &bootstrap);`

## Line 149

````cpp
/// Whether `interval` lies within `[-margin, margin]`, bounds included: equivalence by two
````

Before: `bool equivalent(const Interval &interval, double margin);`

## Line 150

````cpp
/// one-sided tests. Two tests at level alpha each take the interval at `1 - 2 * alpha`
````

Before: `bool equivalent(const Interval &interval, double margin);`

## Line 151

````cpp
/// confidence (a 90 % interval for alpha 0.05). With a margin of zero only an interval of
````

Before: `bool equivalent(const Interval &interval, double margin);`

## Line 152

````cpp
/// zero width at zero is equivalent. Throws std::invalid_argument for a negative or
````

Before: `bool equivalent(const Interval &interval, double margin);`

## Line 153

````cpp
/// nonfinite margin, or an interval that is nonfinite or whose low lies above its high.
````

Before: `bool equivalent(const Interval &interval, double margin);`

## Line 156

````cpp
/// Holm-adjusted p-values, in the order of `p_values`: the step-down correction for several
````

Before: `std::vector<double> holm_adjusted(std::span<const double> p_values);`

## Line 157

````cpp
/// candidates against one baseline. Sorted ascending (ties in input order), the k-th smallest
````

Before: `std::vector<double> holm_adjusted(std::span<const double> p_values);`

## Line 158

````cpp
/// of m (k from 1) becomes `min(1, (m - k + 1) * p)`, raised to the largest adjusted value
````

Before: `std::vector<double> holm_adjusted(std::span<const double> p_values);`

## Line 159

````cpp
/// before it so the order is kept. Reject a hypothesis when its adjusted value is at most
````

Before: `std::vector<double> holm_adjusted(std::span<const double> p_values);`

## Line 160

````cpp
/// the family's alpha. An empty span gives an empty result. Throws std::invalid_argument for a
````

Before: `std::vector<double> holm_adjusted(std::span<const double> p_values);`

## Line 161

````cpp
/// p-value outside [0, 1].
````

Before: `std::vector<double> holm_adjusted(std::span<const double> p_values);`

## Line 164

````cpp
/// The significance level at which each hypothesis is judged under Holm's step-down, in the
````

Before: `std::vector<double> holm_levels(std::span<const double> p_values, double alpha);`

## Line 165

````cpp
/// order of `p_values`, for intervals that agree with its decisions: an interval at
````

Before: `std::vector<double> holm_levels(std::span<const double> p_values, double alpha);`

## Line 166

````cpp
/// `1 - level` confidence. Sorted ascending (ties in input order), the k-th smallest of m gets
````

Before: `std::vector<double> holm_levels(std::span<const double> p_values, double alpha);`

## Line 167

````cpp
/// `alpha / (m - k + 1)` while it and every smaller one are rejected (p at most its level);
````

Before: `std::vector<double> holm_levels(std::span<const double> p_values, double alpha);`

## Line 168

````cpp
/// from the first that is not rejected on, every later one gets that first one's level, so
````

Before: `std::vector<double> holm_levels(std::span<const double> p_values, double alpha);`

## Line 169

````cpp
/// none of them is rejected. Throws std::invalid_argument for a p-value outside [0, 1] or an
````

Before: `std::vector<double> holm_levels(std::span<const double> p_values, double alpha);`

## Line 170

````cpp
/// `alpha` outside (0, 1).
````

Before: `std::vector<double> holm_levels(std::span<const double> p_values, double alpha);`

## Line 173

````cpp
// namespace kinetra
````
