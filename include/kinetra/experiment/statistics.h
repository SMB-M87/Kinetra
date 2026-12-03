#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

/// Paired statistics for comparing a candidate with a baseline over seeded runs.
///
/// A run is deterministic, so the spread these functions deal with is the spread over seeds
/// and scenarios, not measurement noise. A pair is one seed of one scenario run by both the
/// baseline and the candidate; its difference is candidate minus baseline. Every function is
/// a pure function of its arguments: the bootstrap draws from its own generator, seeded from
/// its settings, so the same input and settings give the same result to the last bit on every
/// platform. The one exception is log_ratios(), whose std::log may round differently between
/// C libraries in the last bit. Every value must be finite; a function throws
/// std::invalid_argument for a nonfinite value, for spans of different lengths where it pairs
/// them, and for settings outside their documented ranges, before it computes anything. All
/// functions are thread-safe: they share no state.
namespace kinetra {

/// Location and spread of a sample.
struct Description {
    std::size_t count{};
    /// Arithmetic mean, summed in input order.
    double mean{};
    /// Sample standard deviation, with `count - 1` in the denominator; zero for one value.
    double standard_deviation{};
    double minimum{};
    /// The middle value, or the mean of the two middle values for an even count.
    double median{};
    double maximum{};
};

/// The description of `values`. Throws std::invalid_argument for an empty span or a
/// nonfinite value.
Description describe(std::span<const double> values);

/// `candidate[i] - baseline[i]` for every pair, in order. Throws std::invalid_argument for
/// spans of different lengths or a nonfinite value.
std::vector<double> differences(std::span<const double> baseline, std::span<const double> candidate);

/// `log(candidate[i] / baseline[i])` for every pair, in order: the difference to pool over
/// scenarios whose rates differ by orders of magnitude, such as products per hour. A mean
/// log ratio `r` is a relative change of `exp(r) - 1`. Throws std::invalid_argument for spans
/// of different lengths, a nonfinite value or a value that is not positive.
std::vector<double> log_ratios(std::span<const double> baseline, std::span<const double> candidate);

/// The standardized paired difference d_z: the mean of `differences` divided by their sample
/// standard deviation, which says how large a difference is against the spread between
/// seeds. Nothing for fewer than two differences or a standard deviation of zero, where the
/// ratio is undefined. Throws std::invalid_argument for a nonfinite value.
std::optional<double> standardized_difference(std::span<const double> differences);

/// What a paired comparison of one metric on one scenario shows, before any interval.
struct PairedSummary {
    std::size_t pairs{};
    double baseline_mean{}, candidate_mean{};
    /// Mean of the differences, candidate minus baseline.
    double mean_difference{};
    /// Sample standard deviation of the differences; zero for one pair.
    double difference_deviation{};
    /// standardized_difference() of the differences.
    std::optional<double> effect_size;
    /// `mean_difference / baseline_mean`, as a fraction (0.02 is 2 %). Nothing when the
    /// baseline mean is zero.
    std::optional<double> relative_change;
    /// Pairs in which the candidate's value is above, equal to and below the baseline's.
    /// Which of them is a win depends on the metric's direction, which the caller knows.
    std::size_t higher{}, equal{}, lower{};
    /// Pearson correlation between the baseline's and the candidate's values over the pairs:
    /// what the pairing removes. Nothing for fewer than two pairs, or when either side does
    /// not vary.
    std::optional<double> correlation;
};

/// The paired summary of `baseline` and `candidate`, which hold one value per pair in the same
/// order. Throws std::invalid_argument for empty spans, spans of different lengths or a
/// nonfinite value.
PairedSummary summarize_pairs(std::span<const double> baseline, std::span<const double> candidate);

/// The rule of three: when none of `runs` independent runs shows an event, the probability
/// that a run shows one is below `3 / runs` at 95 % confidence (150 runs: 2 %). Throws
/// std::invalid_argument for zero runs.
double rule_of_three(std::size_t runs);

/// A closed interval [low, high].
struct Interval {
    double low{}, high{};
};

/// How a bootstrap resamples. The defaults are those of the comparison of two builds.
struct BootstrapSettings {
    /// Resampled statistics; at least 1.
    std::size_t resamples{10000};
    /// Seed of the std::mt19937 the resampling draws from.
    std::uint32_t seed{5489};
    /// Fewest pairs a stratum needs for the bootstrap to resample; below it there is no
    /// distribution, since a few pairs resampled give an interval that is far too narrow.
    /// At least 1.
    std::size_t minimum_pairs{10};
};

/// The bootstrap distribution of a stratified mean difference.
struct Bootstrap {
    /// Pairs over every stratum.
    std::size_t pairs{};
    /// The observed statistic: the mean over strata of each stratum's mean difference, so
    /// that every stratum weighs the same whatever its number of pairs. With one stratum it
    /// is the mean difference. Nothing when there is no stratum or a stratum has no pair.
    std::optional<double> estimate;
    /// The resampled statistics in ascending order, `resamples` of them; empty when there is
    /// no stratum or a stratum has fewer than `minimum_pairs` pairs.
    std::vector<double> resampled;
};

/// A paired bootstrap of the mean difference, stratified: each entry of `strata` holds the
/// differences of one scenario, one per seed, and a resample draws as many differences with
/// replacement within each stratum as it has. Pairs never mix across strata, so a scenario's
/// share of the statistic stays fixed.
///
/// The draws are part of the contract, so that another implementation can reproduce a
/// result: one std::mt19937 seeded with `settings.seed`; for each resample, for each stratum
/// in order, as many uniform_index() draws over the stratum's size as it has pairs, each
/// adding that difference to the stratum's sum in draw order; a stratum's mean is its sum
/// divided by its size, and the statistic the sum of the stratum means in order divided by
/// the number of strata. Throws std::invalid_argument for invalid settings or a nonfinite
/// difference.
Bootstrap stratified_bootstrap(std::span<const std::vector<double>> strata,
                               const BootstrapSettings &settings);

/// stratified_bootstrap() of a single stratum.
Bootstrap stratified_bootstrap(std::span<const double> differences, const BootstrapSettings &settings);

/// The percentile interval of `bootstrap` at `confidence`: the `(1 - confidence) / 2` and
/// `1 - (1 - confidence) / 2` quantiles of the resampled statistics, each interpolated
/// linearly between the two nearest of them (at position `(resamples - 1) * q`, counted from
/// zero). Nothing when the bootstrap has no distribution. Zero spread gives an interval of
/// zero width. Throws std::invalid_argument unless `confidence` lies in (0, 1).
std::optional<Interval> percentile_interval(const Bootstrap &bootstrap, double confidence = 0.95);

/// The two-sided bootstrap p-value of "the mean difference is zero": twice the smaller share
/// of resampled statistics at or below zero and at or above zero, at most 1. It is the
/// smallest `1 - confidence` at which percentile_interval() leaves zero out, up to the
/// interpolation. Nothing when the bootstrap has no distribution.
std::optional<double> bootstrap_p_value(const Bootstrap &bootstrap);

/// Whether `interval` lies within `[-margin, margin]`, bounds included: equivalence by two
/// one-sided tests. Two tests at level alpha each take the interval at `1 - 2 * alpha`
/// confidence (a 90 % interval for alpha 0.05). With a margin of zero only an interval of
/// zero width at zero is equivalent. Throws std::invalid_argument for a negative or
/// nonfinite margin, or an interval that is nonfinite or whose low lies above its high.
bool equivalent(const Interval &interval, double margin);

/// Holm-adjusted p-values, in the order of `p_values`: the step-down correction for several
/// candidates against one baseline. Sorted ascending (ties in input order), the k-th smallest
/// of m (k from 1) becomes `min(1, (m - k + 1) * p)`, raised to the largest adjusted value
/// before it so the order is kept. Reject a hypothesis when its adjusted value is at most
/// the family's alpha. An empty span gives an empty result. Throws std::invalid_argument for a
/// p-value outside [0, 1].
std::vector<double> holm_adjusted(std::span<const double> p_values);

/// The significance level at which each hypothesis is judged under Holm's step-down, in the
/// order of `p_values`, for intervals that agree with its decisions: an interval at
/// `1 - level` confidence. Sorted ascending (ties in input order), the k-th smallest of m gets
/// `alpha / (m - k + 1)` while it and every smaller one are rejected (p at most its level);
/// from the first that is not rejected on, every later one gets that first one's level, so
/// none of them is rejected. Throws std::invalid_argument for a p-value outside [0, 1] or an
/// `alpha` outside (0, 1).
std::vector<double> holm_levels(std::span<const double> p_values, double alpha);

} // namespace kinetra
