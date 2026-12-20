#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace kinetra {

struct Description {
    std::size_t count{};
    double mean{};
    double standard_deviation{};
    double minimum{};
    double median{};
    double maximum{};
};

Description describe(std::span<const double> values);

double quantile(std::span<const double> values, double q);

std::vector<double> differences(std::span<const double> baseline, std::span<const double> candidate);

std::vector<double> log_ratios(std::span<const double> baseline, std::span<const double> candidate);

std::optional<double> standardized_difference(std::span<const double> differences);

struct PairedSummary {
    std::size_t pairs{};
    double baseline_mean{}, candidate_mean{};
    double mean_difference{};
    double difference_deviation{};
    std::optional<double> effect_size;
    std::optional<double> relative_change;
    std::size_t higher{}, equal{}, lower{};
    std::optional<double> correlation;
};

PairedSummary summarize_pairs(std::span<const double> baseline, std::span<const double> candidate);

double rule_of_three(std::size_t runs);

struct Interval {
    double low{}, high{};
};

struct BootstrapSettings {
    std::size_t resamples{10000};
    std::uint32_t seed{5489};
    std::size_t minimum_pairs{10};
};

struct Bootstrap {
    std::size_t pairs{};
    std::optional<double> estimate;
    std::vector<double> resampled;
};

Bootstrap stratified_bootstrap(std::span<const std::vector<double>> strata,
                               const BootstrapSettings &settings);

Bootstrap stratified_bootstrap(std::span<const double> differences, const BootstrapSettings &settings);

std::optional<Interval> percentile_interval(const Bootstrap &bootstrap, double confidence = 0.95);

std::optional<double> bootstrap_p_value(const Bootstrap &bootstrap);

bool equivalent(const Interval &interval, double margin);

std::vector<double> holm_adjusted(std::span<const double> p_values);

std::vector<double> holm_levels(std::span<const double> p_values, double alpha);

}
