#include <kinetra/experiment/statistics.h>

#include <kinetra/simulation/random.h>

#include <algorithm>
#include <cmath>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>

namespace kinetra {
namespace {
void require_finite(std::span<const double> values, const char *what) {
    for (const double value : values)
        if (!std::isfinite(value))
            throw std::invalid_argument(std::string(what) + " must be finite");
}

void require_paired(std::span<const double> baseline, std::span<const double> candidate) {
    if (baseline.size() != candidate.size())
        throw std::invalid_argument(
            "A paired comparison needs as many candidate values as baseline values, " +
            std::to_string(candidate.size()) + " against " + std::to_string(baseline.size()));
    require_finite(baseline, "Baseline values");
    require_finite(candidate, "Candidate values");
}

void require_probabilities(std::span<const double> p_values) {
    for (const double p : p_values)
        if (!(p >= 0.0 && p <= 1.0))
            throw std::invalid_argument("A p-value must lie in [0, 1]");
}

/// Sum in input order, so that another implementation that adds in the same order gets the
/// same bits: the bootstrap's contract depends on it.
double sum(std::span<const double> values) {
    double total = 0.0;
    for (const double value : values)
        total += value;
    return total;
}

double mean(std::span<const double> values) {
    return sum(values) / static_cast<double>(values.size());
}

/// Sample standard deviation around `centre`, two-pass; zero for fewer than two values.
double deviation(std::span<const double> values, double centre) {
    if (values.size() < 2)
        return 0.0;
    double squares = 0.0;
    for (const double value : values)
        squares += (value - centre) * (value - centre);
    return std::sqrt(squares / static_cast<double>(values.size() - 1));
}

/// Linear interpolation between the two order statistics around position `(n - 1) * q` of
/// an ascending, nonempty `sorted`: numpy's default quantile.
double quantile(std::span<const double> sorted, double q) {
    const double position = static_cast<double>(sorted.size() - 1) * q;
    const auto below = static_cast<std::size_t>(position);
    if (below + 1 >= sorted.size())
        return sorted.back();
    const double fraction = position - static_cast<double>(below);
    return sorted[below] + fraction * (sorted[below + 1] - sorted[below]);
}

/// Indices of `p_values` in ascending order of their value, ties in input order.
std::vector<std::size_t> ascending_order(std::span<const double> p_values) {
    std::vector<std::size_t> order(p_values.size());
    std::iota(order.begin(), order.end(), std::size_t{0});
    std::stable_sort(order.begin(), order.end(),
                     [&](std::size_t a, std::size_t b) { return p_values[a] < p_values[b]; });
    return order;
}

/// The statistic of one resample: the mean of the strata's resampled means. The order of
/// the draws is the contract of stratified_bootstrap().
double resample(std::span<const std::vector<double>> strata, std::mt19937 &random) {
    double total = 0.0;
    for (const auto &stratum : strata) {
        const int size = static_cast<int>(stratum.size());
        double stratum_sum = 0.0;
        for (int draw = 0; draw < size; ++draw)
            stratum_sum += stratum[static_cast<std::size_t>(uniform_index(random, size))];
        total += stratum_sum / static_cast<double>(size);
    }
    return total / static_cast<double>(strata.size());
}
} // namespace

Description describe(std::span<const double> values) {
    if (values.empty())
        throw std::invalid_argument("A description needs at least one value");
    require_finite(values, "Described values");
    std::vector<double> sorted(values.begin(), values.end());
    std::sort(sorted.begin(), sorted.end());
    const std::size_t middle = sorted.size() / 2;
    const double median =
        sorted.size() % 2 == 1 ? sorted[middle] : (sorted[middle - 1] + sorted[middle]) / 2.0;
    const double centre = mean(values);
    return {values.size(), centre, deviation(values, centre), sorted.front(), median, sorted.back()};
}

std::vector<double> differences(std::span<const double> baseline, std::span<const double> candidate) {
    require_paired(baseline, candidate);
    std::vector<double> result(baseline.size());
    for (std::size_t i = 0; i < baseline.size(); ++i)
        result[i] = candidate[i] - baseline[i];
    return result;
}

std::vector<double> log_ratios(std::span<const double> baseline, std::span<const double> candidate) {
    require_paired(baseline, candidate);
    std::vector<double> result(baseline.size());
    for (std::size_t i = 0; i < baseline.size(); ++i) {
        if (baseline[i] <= 0.0 || candidate[i] <= 0.0)
            throw std::invalid_argument("A log ratio needs positive values");
        result[i] = std::log(candidate[i] / baseline[i]);
    }
    return result;
}

std::optional<double> standardized_difference(std::span<const double> differences) {
    require_finite(differences, "Differences");
    if (differences.size() < 2)
        return std::nullopt;
    const double centre = mean(differences);
    const double spread = deviation(differences, centre);
    if (spread == 0.0)
        return std::nullopt;
    return centre / spread;
}

PairedSummary summarize_pairs(std::span<const double> baseline, std::span<const double> candidate) {
    if (baseline.empty())
        throw std::invalid_argument("A paired summary needs at least one pair");
    const auto paired = differences(baseline, candidate);
    PairedSummary summary;
    summary.pairs = paired.size();
    summary.baseline_mean = mean(baseline);
    summary.candidate_mean = mean(candidate);
    summary.mean_difference = mean(paired);
    summary.difference_deviation = deviation(paired, summary.mean_difference);
    summary.effect_size = standardized_difference(paired);
    if (summary.baseline_mean != 0.0)
        summary.relative_change = summary.mean_difference / summary.baseline_mean;
    for (std::size_t i = 0; i < paired.size(); ++i) {
        if (candidate[i] > baseline[i])
            ++summary.higher;
        else if (candidate[i] < baseline[i])
            ++summary.lower;
        else
            ++summary.equal;
    }
    double products = 0.0, baseline_squares = 0.0, candidate_squares = 0.0;
    for (std::size_t i = 0; i < paired.size(); ++i) {
        const double b = baseline[i] - summary.baseline_mean;
        const double c = candidate[i] - summary.candidate_mean;
        products += b * c;
        baseline_squares += b * b;
        candidate_squares += c * c;
    }
    if (paired.size() >= 2 && baseline_squares > 0.0 && candidate_squares > 0.0)
        // Clamped because rounding can carry a perfect correlation just past 1.
        summary.correlation =
            std::clamp(products / std::sqrt(baseline_squares * candidate_squares), -1.0, 1.0);
    return summary;
}

double rule_of_three(std::size_t runs) {
    if (runs == 0)
        throw std::invalid_argument("The rule of three needs at least one run");
    return 3.0 / static_cast<double>(runs);
}

Bootstrap stratified_bootstrap(std::span<const std::vector<double>> strata,
                               const BootstrapSettings &settings) {
    if (settings.resamples < 1)
        throw std::invalid_argument("A bootstrap needs at least one resample");
    if (settings.minimum_pairs < 1)
        throw std::invalid_argument("A bootstrap's minimum number of pairs must be at least 1");
    for (const auto &stratum : strata) {
        require_finite(stratum, "Differences");
        // uniform_index() reaches every index only up to 2^24.
        if (stratum.size() > (std::size_t{1} << 24))
            throw std::invalid_argument("A bootstrap stratum holds at most 2^24 pairs");
    }
    Bootstrap result;
    for (const auto &stratum : strata)
        result.pairs += stratum.size();
    const auto has_fewer = [&](std::size_t least) {
        return std::any_of(strata.begin(), strata.end(), [&](const auto &s) { return s.size() < least; });
    };
    if (strata.empty() || has_fewer(1))
        return result;
    double total = 0.0;
    for (const auto &stratum : strata)
        total += mean(stratum);
    result.estimate = total / static_cast<double>(strata.size());
    if (has_fewer(settings.minimum_pairs))
        return result;
    std::mt19937 random(settings.seed);
    result.resampled.resize(settings.resamples);
    for (auto &statistic : result.resampled)
        statistic = resample(strata, random);
    std::sort(result.resampled.begin(), result.resampled.end());
    return result;
}

Bootstrap stratified_bootstrap(std::span<const double> differences, const BootstrapSettings &settings) {
    const std::vector<std::vector<double>> strata{
        std::vector<double>(differences.begin(), differences.end())};
    return stratified_bootstrap(strata, settings);
}

std::optional<Interval> percentile_interval(const Bootstrap &bootstrap, double confidence) {
    if (!(confidence > 0.0 && confidence < 1.0))
        throw std::invalid_argument("A confidence must lie in (0, 1)");
    if (bootstrap.resampled.empty())
        return std::nullopt;
    const double tail = (1.0 - confidence) / 2.0;
    return Interval{quantile(bootstrap.resampled, tail), quantile(bootstrap.resampled, 1.0 - tail)};
}

std::optional<double> bootstrap_p_value(const Bootstrap &bootstrap) {
    if (bootstrap.resampled.empty())
        return std::nullopt;
    const auto &values = bootstrap.resampled;
    const auto at_or_below = std::upper_bound(values.begin(), values.end(), 0.0) - values.begin();
    const auto at_or_above = values.end() - std::lower_bound(values.begin(), values.end(), 0.0);
    const double smaller = static_cast<double>(std::min(at_or_below, at_or_above));
    return std::min(1.0, 2.0 * smaller / static_cast<double>(values.size()));
}

bool equivalent(const Interval &interval, double margin) {
    if (!std::isfinite(margin) || margin < 0.0)
        throw std::invalid_argument("An equivalence margin must be finite and not negative");
    if (!std::isfinite(interval.low) || !std::isfinite(interval.high) || interval.low > interval.high)
        throw std::invalid_argument("An interval must be finite with its low at most its high");
    return interval.low >= -margin && interval.high <= margin;
}

std::vector<double> holm_adjusted(std::span<const double> p_values) {
    require_probabilities(p_values);
    const auto order = ascending_order(p_values);
    const std::size_t count = p_values.size();
    std::vector<double> adjusted(count);
    double largest = 0.0;
    for (std::size_t rank = 0; rank < count; ++rank) {
        const std::size_t index = order[rank];
        const double scaled = std::min(1.0, static_cast<double>(count - rank) * p_values[index]);
        largest = std::max(largest, scaled);
        adjusted[index] = largest;
    }
    return adjusted;
}

std::vector<double> holm_levels(std::span<const double> p_values, double alpha) {
    require_probabilities(p_values);
    if (!(alpha > 0.0 && alpha < 1.0))
        throw std::invalid_argument("A significance level must lie in (0, 1)");
    const auto order = ascending_order(p_values);
    const std::size_t count = p_values.size();
    std::vector<double> levels(count);
    std::optional<double> stopped;
    for (std::size_t rank = 0; rank < count; ++rank) {
        const std::size_t index = order[rank];
        if (stopped) {
            levels[index] = *stopped;
            continue;
        }
        levels[index] = alpha / static_cast<double>(count - rank);
        if (p_values[index] > levels[index])
            stopped = levels[index];
    }
    return levels;
}

} // namespace kinetra
