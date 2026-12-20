#include <kinetra/experiment/statistics.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <vector>

using kinetra::Bootstrap;
using kinetra::BootstrapSettings;
using kinetra::Interval;

namespace {
const std::vector<double> baseline{812, 790, 845, 803, 828, 799, 836, 781, 820, 809, 842, 795};
const std::vector<double> candidate{829, 788, 861, 815, 826, 818, 850, 797, 833, 808, 866, 801};
const std::vector<double> small_floor{0.5, -1.25, 2.0, 0.75, 3.5, -0.5, 1.0, 2.25, 0.0, 1.5};
const std::vector<double> large_floor{14.0,  9.5,  -3.0, 22.0, 7.25, 11.0, 5.5,
                                      18.75, -6.5, 12.0, 9.0,  16.5, 3.0};
const std::vector<double> zero_heavy{0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 0, 5, 0, 0, 1};
const std::vector<double> noise{1.5, -2.0, 0.25, -0.75, 3.0, -1.0, 0.5, -2.5, 1.0, 0.0, -0.5};

constexpr double not_a_number = std::numeric_limits<double>::quiet_NaN();

doctest::Approx exact(double value) {
    return doctest::Approx(value).epsilon(1e-12);
}

struct Expected {
    double estimate;
    Interval interval_95, interval_90;
    double p_value, lowest, highest;
};

void check_bootstrap(const Bootstrap &bootstrap, const Expected &expected) {
    REQUIRE(bootstrap.estimate.has_value());
    CHECK(*bootstrap.estimate == exact(expected.estimate));
    REQUIRE(bootstrap.resampled.size() == 10000);
    CHECK(bootstrap.resampled.front() == exact(expected.lowest));
    CHECK(bootstrap.resampled.back() == exact(expected.highest));
    const auto at_95 = kinetra::percentile_interval(bootstrap, 0.95);
    const auto at_90 = kinetra::percentile_interval(bootstrap, 0.90);
    REQUIRE(at_95.has_value());
    REQUIRE(at_90.has_value());
    CHECK(at_95->low == exact(expected.interval_95.low));
    CHECK(at_95->high == exact(expected.interval_95.high));
    CHECK(at_90->low == exact(expected.interval_90.low));
    CHECK(at_90->high == exact(expected.interval_90.high));
    CHECK(kinetra::bootstrap_p_value(bootstrap) == exact(expected.p_value));
}
}

TEST_CASE("a description gives numpy's mean, sample deviation and median") {
    const auto description = kinetra::describe(baseline);
    CHECK(description.count == 12);
    CHECK(description.mean == exact(813.3333333333334));
    CHECK(description.standard_deviation == exact(21.012261932384895));
    CHECK(description.median == exact(810.5));
    CHECK(description.minimum == 781);
    CHECK(description.maximum == 845);
    CHECK(kinetra::describe(zero_heavy).median == 0.0);
    CHECK(kinetra::describe(std::vector<double>{3, 1, 2}).median == 2.0);
}

TEST_CASE("one value has no spread, and no value or a nonfinite one is rejected") {
    const auto single = kinetra::describe(std::vector<double>{4.5});
    CHECK(single.mean == 4.5);
    CHECK(single.standard_deviation == 0.0);
    CHECK(single.median == 4.5);
    CHECK_THROWS_AS(kinetra::describe(std::vector<double>{}), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::describe(std::vector<double>{1, not_a_number}), std::invalid_argument);
}

TEST_CASE("a quantile interpolates between order statistics as numpy's linear method does") {
    CHECK(kinetra::quantile(baseline, 0.1) == exact(790.5));
    CHECK(kinetra::quantile(baseline, 0.5) == exact(810.5));
    CHECK(kinetra::quantile(baseline, 0.0) == 781);
    CHECK(kinetra::quantile(baseline, 1.0) == 845);
    const std::vector<double> unsorted{4, 1, 3, 2};
    CHECK(kinetra::quantile(unsorted, 0.25) == exact(1.75));
    CHECK(kinetra::quantile(unsorted, 0.9) == exact(3.7));
    CHECK(kinetra::quantile(std::vector<double>{4.5}, 0.0) == 4.5);
    CHECK(kinetra::quantile(std::vector<double>{4.5}, 0.3) == 4.5);
    CHECK(kinetra::quantile(std::vector<double>{4.5}, 1.0) == 4.5);
}

TEST_CASE("a quantile rejects no values, a nonfinite value and a level outside [0, 1]") {
    const std::vector<double> values{1, 2, 3};
    CHECK_THROWS_AS((void)kinetra::quantile(std::vector<double>{}, 0.5), std::invalid_argument);
    CHECK_THROWS_AS((void)kinetra::quantile(std::vector<double>{1, not_a_number}, 0.5),
                    std::invalid_argument);
    CHECK_THROWS_AS((void)kinetra::quantile(values, -0.01), std::invalid_argument);
    CHECK_THROWS_AS((void)kinetra::quantile(values, 1.01), std::invalid_argument);
    CHECK_THROWS_AS((void)kinetra::quantile(values, not_a_number), std::invalid_argument);
}

TEST_CASE("a quantile is the same for every order of the values") {
    std::vector<double> values{7.5, -2.0, 3.0, 11.0, 0.5};
    std::sort(values.begin(), values.end());
    do {
        CHECK(kinetra::quantile(values, 0.0) == -2.0);
        CHECK(kinetra::quantile(values, 0.3) == exact(1.0));
        CHECK(kinetra::quantile(values, 0.6) == exact(4.8));
        CHECK(kinetra::quantile(values, 1.0) == 11.0);
    } while (std::next_permutation(values.begin(), values.end()));
}

TEST_CASE("a quantile counts repeated values apart and agrees with the description's median") {
    const std::vector<double> repeated{5, -1, -3, -1};
    CHECK(kinetra::quantile(repeated, 1.0 / 3.0) == exact(-1.0));
    CHECK(kinetra::quantile(repeated, 0.5) == exact(-1.0));
    CHECK(kinetra::quantile(repeated, 0.75) == exact(0.5));
    for (const auto *values : {&baseline, &candidate, &large_floor, &zero_heavy, &noise})
        CHECK(kinetra::quantile(*values, 0.5) == exact(kinetra::describe(*values).median));
}

TEST_CASE("a quantile never falls as its level rises and stays between the extremes") {
    const auto description = kinetra::describe(large_floor);
    double previous = kinetra::quantile(large_floor, 0.0);
    CHECK(previous == description.minimum);
    for (int step = 1; step <= 1000; ++step) {
        const double current = kinetra::quantile(large_floor, step / 1000.0);
        CHECK(current >= previous);
        CHECK(current <= description.maximum);
        previous = current;
    }
    CHECK(previous == description.maximum);
}

TEST_CASE("a quantile rejects an infinite value and a level just outside [0, 1] or infinite") {
    constexpr double infinity = std::numeric_limits<double>::infinity();
    const std::vector<double> values{1, 2, 3};
    CHECK_THROWS_AS((void)kinetra::quantile(std::vector<double>{1, infinity}, 0.5), std::invalid_argument);
    CHECK_THROWS_AS((void)kinetra::quantile(std::vector<double>{-infinity, 1}, 0.5), std::invalid_argument);
    CHECK_THROWS_AS((void)kinetra::quantile(values, std::nextafter(0.0, -1.0)), std::invalid_argument);
    CHECK_THROWS_AS((void)kinetra::quantile(values, std::nextafter(1.0, 2.0)), std::invalid_argument);
    CHECK_THROWS_AS((void)kinetra::quantile(values, infinity), std::invalid_argument);
    CHECK_THROWS_AS((void)kinetra::quantile(values, -infinity), std::invalid_argument);
}

TEST_CASE("a paired summary gives the reference difference, effect size and correlation") {
    const auto summary = kinetra::summarize_pairs(baseline, candidate);
    CHECK(summary.pairs == 12);
    CHECK(summary.baseline_mean == exact(813.3333333333334));
    CHECK(summary.candidate_mean == exact(824.3333333333334));
    CHECK(summary.mean_difference == exact(11.0));
    CHECK(summary.difference_deviation == exact(8.738628975053029));
    REQUIRE(summary.effect_size.has_value());
    CHECK(*summary.effect_size == exact(1.2587786975969246));
    REQUIRE(summary.relative_change.has_value());
    CHECK(*summary.relative_change == exact(0.013524590163934426));
    REQUIRE(summary.correlation.has_value());
    CHECK(*summary.correlation == exact(0.9419066144195132));
    CHECK(summary.higher == 9);
    CHECK(summary.equal == 0);
    CHECK(summary.lower == 3);
}

TEST_CASE("a paired summary leaves out what zero spread or a zero baseline makes undefined") {
    const std::vector<double> zeros(5, 0.0);
    const std::vector<double> ones(5, 1.0);
    const auto summary = kinetra::summarize_pairs(zeros, ones);
    CHECK(summary.mean_difference == 1.0);
    CHECK(summary.difference_deviation == 0.0);
    CHECK_FALSE(summary.effect_size.has_value());
    CHECK_FALSE(summary.relative_change.has_value());
    CHECK_FALSE(summary.correlation.has_value());
    CHECK(summary.higher == 5);

    const auto same = kinetra::summarize_pairs(baseline, baseline);
    CHECK(same.equal == 12);
    CHECK(same.mean_difference == 0.0);
    CHECK_FALSE(same.effect_size.has_value());
    REQUIRE(same.correlation.has_value());
    CHECK(*same.correlation == exact(1.0));

    const auto one = kinetra::summarize_pairs(std::vector<double>{2}, std::vector<double>{3});
    CHECK(one.pairs == 1);
    CHECK_FALSE(one.effect_size.has_value());
    CHECK_FALSE(one.correlation.has_value());
}

TEST_CASE("pairs must match in number and be finite") {
    const std::vector<double> shorter(candidate.begin(), candidate.end() - 1);
    CHECK_THROWS_AS(kinetra::summarize_pairs(baseline, shorter), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::summarize_pairs(std::vector<double>{}, std::vector<double>{}),
                    std::invalid_argument);
    CHECK_THROWS_AS(kinetra::differences(baseline, shorter), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::differences(std::vector<double>{1}, std::vector<double>{not_a_number}),
                    std::invalid_argument);
}

TEST_CASE("differences and log ratios are candidate against baseline, pair by pair") {
    const auto paired = kinetra::differences(baseline, candidate);
    REQUIRE(paired.size() == 12);
    CHECK(paired[0] == 17.0);
    CHECK(paired[1] == -2.0);
    const auto ratios = kinetra::log_ratios(baseline, candidate);
    REQUIRE(ratios.size() == 12);
    CHECK(ratios[0] == exact(0.020719814973617027));
    CHECK(ratios[1] < 0.0);
    CHECK_THROWS_AS(kinetra::log_ratios(std::vector<double>{1}, std::vector<double>{0}),
                    std::invalid_argument);
    CHECK_THROWS_AS(kinetra::log_ratios(std::vector<double>{-1}, std::vector<double>{1}),
                    std::invalid_argument);
}

TEST_CASE("d_z needs two differences that vary") {
    CHECK(kinetra::standardized_difference(kinetra::differences(baseline, candidate)).value() ==
          exact(1.2587786975969246));
    CHECK_FALSE(kinetra::standardized_difference(std::vector<double>{}).has_value());
    CHECK_FALSE(kinetra::standardized_difference(std::vector<double>{3}).has_value());
    CHECK_FALSE(kinetra::standardized_difference(std::vector<double>{3, 3, 3}).has_value());
    CHECK_THROWS_AS(kinetra::standardized_difference(std::vector<double>{1, not_a_number}),
                    std::invalid_argument);
}

TEST_CASE("the rule of three bounds a count of zero by three over the runs") {
    CHECK(kinetra::rule_of_three(150) == exact(0.02));
    CHECK(kinetra::rule_of_three(3) == 1.0);
    CHECK_THROWS_AS(kinetra::rule_of_three(0), std::invalid_argument);
}

TEST_CASE("the bootstrap of one stratum gives the reference interval and p-value") {
    const auto paired = kinetra::differences(baseline, candidate);
    check_bootstrap(kinetra::stratified_bootstrap(paired, {}), {11.0,
                                                                {6.166666666666667, 15.5},
                                                                {7.0, 14.833333333333334},
                                                                0.0,
                                                                2.9166666666666665,
                                                                18.666666666666668});
    BootstrapSettings other;
    other.seed = 2026;
    check_bootstrap(
        kinetra::stratified_bootstrap(paired, other),
        {11.0, {6.083333333333333, 15.5}, {6.916666666666667, 14.916666666666666}, 0.0, 1.5, 19.25});
}

TEST_CASE("the same seed gives the same distribution to the bit") {
    const auto paired = kinetra::differences(baseline, candidate);
    const auto first = kinetra::stratified_bootstrap(paired, {});
    const auto second = kinetra::stratified_bootstrap(paired, {});
    CHECK(first.resampled == second.resampled);
    const auto first_interval = kinetra::percentile_interval(first).value();
    const auto second_interval = kinetra::percentile_interval(second).value();
    CHECK(first_interval.low == second_interval.low);
    CHECK(first_interval.high == second_interval.high);
    BootstrapSettings other;
    other.seed = 2026;
    CHECK(kinetra::stratified_bootstrap(paired, other).resampled != first.resampled);
}

TEST_CASE("strata resample apart and weigh the same whatever their size") {
    const std::vector<std::vector<double>> strata{small_floor, large_floor};
    const auto bootstrap = kinetra::stratified_bootstrap(strata, {});
    check_bootstrap(bootstrap, {5.0644230769230765,
                                {2.8297836538461545, 7.194278846153845},
                                {3.2152884615384614, 6.864471153846153},
                                0.0,
                                0.9490384615384615,
                                8.85576923076923});
    CHECK(bootstrap.pairs == 23);
    std::vector<double> pooled(small_floor);
    pooled.insert(pooled.end(), large_floor.begin(), large_floor.end());
    CHECK(kinetra::describe(pooled).mean != exact(*bootstrap.estimate));
}

TEST_CASE("a count that is mostly zero and noise around zero give the reference intervals") {
    check_bootstrap(
        kinetra::stratified_bootstrap(zero_heavy, {}),
        {0.6, {0.06666666666666667, 1.3333333333333333}, {0.13333333333333333, 1.2}, 0.0176, 0.0, 2.4});
    const auto around_zero = kinetra::stratified_bootstrap(noise, {});
    check_bootstrap(around_zero, {-0.045454545454545456,
                                  {-0.8863636363636364, 0.8409090909090909},
                                  {-0.7727272727272727, 0.7045454545454546},
                                  0.9298,
                                  -1.5454545454545454,
                                  1.8863636363636365});
    const auto interval = kinetra::percentile_interval(around_zero).value();
    CHECK(interval.low < 0.0);
    CHECK(interval.high > 0.0);
}

TEST_CASE("zero spread gives an interval of zero width, and A against A is equivalent at zero") {
    const std::vector<double> constant(12, 2.5);
    const auto shifted = kinetra::percentile_interval(kinetra::stratified_bootstrap(constant, {})).value();
    CHECK(shifted.low == 2.5);
    CHECK(shifted.high == 2.5);

    const auto same = kinetra::stratified_bootstrap(kinetra::differences(baseline, baseline), {});
    const auto interval = kinetra::percentile_interval(same).value();
    CHECK(interval.low == 0.0);
    CHECK(interval.high == 0.0);
    CHECK(kinetra::bootstrap_p_value(same) == 1.0);
    CHECK(kinetra::equivalent(interval, 0.0));
}

TEST_CASE("too few pairs give an estimate but no interval") {
    const std::vector<double> nine(noise.begin(), noise.begin() + 9);
    const auto few = kinetra::stratified_bootstrap(nine, {});
    CHECK(few.pairs == 9);
    CHECK(few.estimate.has_value());
    CHECK(few.resampled.empty());
    CHECK_FALSE(kinetra::percentile_interval(few).has_value());
    CHECK_FALSE(kinetra::bootstrap_p_value(few).has_value());
    const std::vector<std::vector<double>> strata{large_floor, nine};
    CHECK(kinetra::stratified_bootstrap(strata, {}).resampled.empty());

    const auto one = kinetra::stratified_bootstrap(std::vector<double>{1.75}, {});
    CHECK(one.estimate == 1.75);
    CHECK_FALSE(kinetra::percentile_interval(one).has_value());
    BootstrapSettings any;
    any.minimum_pairs = 1;
    const auto resampled =
        kinetra::percentile_interval(kinetra::stratified_bootstrap(std::vector<double>{1.75}, any));
    REQUIRE(resampled.has_value());
    CHECK(resampled->low == 1.75);
    CHECK(resampled->high == 1.75);
}

TEST_CASE("empty input gives no estimate and no interval") {
    const auto nothing = kinetra::stratified_bootstrap(std::vector<std::vector<double>>{}, {});
    CHECK(nothing.pairs == 0);
    CHECK_FALSE(nothing.estimate.has_value());
    CHECK_FALSE(kinetra::percentile_interval(nothing).has_value());
    const auto empty = kinetra::stratified_bootstrap(std::vector<double>{}, {});
    CHECK_FALSE(empty.estimate.has_value());
    const std::vector<std::vector<double>> one_empty{large_floor, {}};
    const auto partial = kinetra::stratified_bootstrap(one_empty, {});
    CHECK(partial.pairs == 13);
    CHECK_FALSE(partial.estimate.has_value());
    CHECK(partial.resampled.empty());
}

TEST_CASE("invalid bootstrap settings, differences and confidences are rejected") {
    BootstrapSettings none;
    none.resamples = 0;
    CHECK_THROWS_AS(kinetra::stratified_bootstrap(noise, none), std::invalid_argument);
    BootstrapSettings no_minimum;
    no_minimum.minimum_pairs = 0;
    CHECK_THROWS_AS(kinetra::stratified_bootstrap(noise, no_minimum), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::stratified_bootstrap(std::vector<double>{1, not_a_number}, {}),
                    std::invalid_argument);
    const auto bootstrap = kinetra::stratified_bootstrap(noise, {});
    CHECK_THROWS_AS((void)kinetra::percentile_interval(bootstrap, 0.0), std::invalid_argument);
    CHECK_THROWS_AS((void)kinetra::percentile_interval(bootstrap, 1.0), std::invalid_argument);
    CHECK_THROWS_AS((void)kinetra::percentile_interval(bootstrap, not_a_number), std::invalid_argument);
}

TEST_CASE("an interval is equivalent only when it lies within the margin, bounds included") {
    CHECK(kinetra::equivalent({-0.5, 0.75}, 1.0));
    CHECK(kinetra::equivalent({-1.0, 1.0}, 1.0));
    CHECK_FALSE(kinetra::equivalent({-1.25, 0.5}, 1.0));
    CHECK_FALSE(kinetra::equivalent({-0.5, 1.25}, 1.0));
    CHECK_FALSE(kinetra::equivalent({0.25, 0.25}, 0.0));
    CHECK_THROWS_AS((void)kinetra::equivalent({0, 0}, -1.0), std::invalid_argument);
    CHECK_THROWS_AS((void)kinetra::equivalent({0, 0}, not_a_number), std::invalid_argument);
    CHECK_THROWS_AS((void)kinetra::equivalent({1, -1}, 2.0), std::invalid_argument);
    CHECK_THROWS_AS((void)kinetra::equivalent({not_a_number, 0}, 2.0), std::invalid_argument);
}

TEST_CASE("Holm adjusts p-values step-down and keeps their order") {
    const std::vector<double> p{0.01, 0.04, 0.03, 0.005, 0.2};
    const auto adjusted = kinetra::holm_adjusted(p);
    const std::vector<double> expected{0.04, 0.09, 0.09, 0.025, 0.2};
    REQUIRE(adjusted.size() == expected.size());
    for (std::size_t i = 0; i < expected.size(); ++i)
        CHECK(adjusted[i] == exact(expected[i]));
    const auto tied = kinetra::holm_adjusted(std::vector<double>{0.02, 0.01, 0.02, 0.5});
    const std::vector<double> tied_expected{0.06, 0.04, 0.06, 0.5};
    for (std::size_t i = 0; i < tied_expected.size(); ++i)
        CHECK(tied[i] == exact(tied_expected[i]));
    CHECK(kinetra::holm_adjusted(std::vector<double>{0.4, 0.6}) == std::vector<double>{0.8, 0.8});
    CHECK(kinetra::holm_adjusted(std::vector<double>{}).empty());
    CHECK_THROWS_AS(kinetra::holm_adjusted(std::vector<double>{0.5, 1.5}), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::holm_adjusted(std::vector<double>{not_a_number}), std::invalid_argument);
}

TEST_CASE("Holm's levels stop at the first hypothesis kept and agree with the adjusted p-values") {
    const std::vector<double> p{0.01, 0.04, 0.03, 0.005, 0.2};
    const auto levels = kinetra::holm_levels(p, 0.05);
    const std::vector<double> expected{0.0125, 0.016666666666666666, 0.016666666666666666, 0.01,
                                       0.016666666666666666};
    REQUIRE(levels.size() == expected.size());
    for (std::size_t i = 0; i < expected.size(); ++i)
        CHECK(levels[i] == exact(expected[i]));
    const auto tied = kinetra::holm_levels(std::vector<double>{0.02, 0.01, 0.02, 0.5}, 0.05);
    const std::vector<double> tied_expected{0.016666666666666666, 0.0125, 0.016666666666666666,
                                            0.016666666666666666};
    for (std::size_t i = 0; i < tied_expected.size(); ++i)
        CHECK(tied[i] == exact(tied_expected[i]));
    const auto adjusted = kinetra::holm_adjusted(p);
    for (std::size_t i = 0; i < p.size(); ++i)
        CHECK((p[i] <= levels[i]) == (adjusted[i] <= 0.05));
    CHECK(kinetra::holm_levels(std::vector<double>{}, 0.05).empty());
    CHECK_THROWS_AS(kinetra::holm_levels(p, 0.0), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::holm_levels(p, 1.0), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::holm_levels(std::vector<double>{-0.1}, 0.05), std::invalid_argument);
}
