// Contract tests for CMA-ES (include/kinetra/experiment/cma_es.h): convergence on the standard
// test functions within stated budgets, the bounds of the unit cube, the same candidates per
// seed, the stop conditions in their order, the ranking of equal values and invalid input.
#include <kinetra/experiment/cma_es.h>

#include <doctest/doctest.h>

#include <cmath>
#include <cstddef>
#include <functional>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

using kinetra::CmaEs;
using kinetra::CmaEsSettings;
using kinetra::CmaEsStop;

namespace {

using Function = std::function<double(std::span<const double>)>;

constexpr double infinity = std::numeric_limits<double>::infinity();

/// The target of the convergence cases: a value within 1e-6 of the minimum, which is 0.
constexpr double target = 1e-6;
/// Seeds per dimension in the convergence cases.
constexpr unsigned seeds = 20;

/// The minimum of the sphere and the ellipsoid: off the start at the cube's center and
/// different per parameter, from 0.2 to 0.8.
double optimum(std::size_t i, std::size_t n) {
    return 0.2 + 0.6 * static_cast<double>(i) / static_cast<double>(n - 1);
}

double sphere(std::span<const double> x) {
    double sum = 0;
    for (std::size_t i = 0; i < x.size(); ++i)
        sum += (x[i] - optimum(i, x.size())) * (x[i] - optimum(i, x.size()));
    return sum;
}

/// The ellipsoid with axes scaled from 1 to 1000, a condition number of 10^6.
double ellipsoid(std::span<const double> x) {
    const double n = static_cast<double>(x.size());
    double sum = 0;
    for (std::size_t i = 0; i < x.size(); ++i)
        sum += std::pow(1e6, static_cast<double>(i) / (n - 1)) * (x[i] - optimum(i, x.size())) *
               (x[i] - optimum(i, x.size()));
    return sum;
}

/// Rosenbrock's function on [-2, 2]^n, mapped from the cube: its minimum 0 lies at x = 1, a
/// cube value of 0.75, at the end of a curved valley.
double rosenbrock(std::span<const double> unit) {
    double sum = 0;
    for (std::size_t i = 0; i + 1 < unit.size(); ++i) {
        const double a = 4 * unit[i] - 2, b = 4 * unit[i + 1] - 2;
        sum += 100 * (b - a * a) * (b - a * a) + (1 - a) * (1 - a);
    }
    return sum;
}

/// Runs `strategy` on `function` until it stops or its best value reaches `stop_below`.
void minimize(CmaEs &strategy, const Function &function, double stop_below = -infinity) {
    while (!strategy.stopped() && !(strategy.best_value().value_or(infinity) < stop_below)) {
        std::vector<double> values;
        for (const std::vector<double> &candidate : strategy.ask())
            values.push_back(function(candidate));
        strategy.tell(values);
    }
}

CmaEsSettings settings(std::size_t dimension, unsigned seed, std::size_t budget = 0) {
    CmaEsSettings settings;
    settings.dimension = dimension;
    settings.seed = seed;
    settings.max_evaluations = budget;
    return settings;
}

/// Every seed in every dimension from 2 to 10 reaches the target within `budget_per_dimension`
/// times n evaluations.
void check_reaches_target(const Function &function, std::size_t budget_per_dimension) {
    for (std::size_t n = 2; n <= 10; ++n)
        for (unsigned seed = 1; seed <= seeds; ++seed) {
            CmaEs strategy(settings(n, seed, budget_per_dimension * n));
            minimize(strategy, function, target);
            INFO("dimension " << n << ", seed " << seed << ", " << strategy.evaluations() << " evaluations");
            REQUIRE(strategy.best_value());
            CHECK(strategy.best_value().value_or(infinity) < target);
        }
}

/// The values of the first generation of `settings`, in order.
std::vector<std::vector<double>> first_generation(const CmaEsSettings &settings) {
    return CmaEs(settings).ask();
}

} // namespace

TEST_CASE("the sphere reaches 1e-6 within 200 n evaluations in 2 to 10 dimensions") {
    check_reaches_target(sphere, 200);
}

TEST_CASE("an ellipsoid of condition 1e6 reaches 1e-6 within 1000 n evaluations in 2 to 10 dimensions") {
    check_reaches_target(ellipsoid, 1000);
}

TEST_CASE("Rosenbrock reaches 1e-6 within 1000 n evaluations, or stops at its local minimum") {
    // One run of CMA-ES follows Rosenbrock's valley to the global minimum on most seeds, and on
    // a few settles in the local minimum near x_1 = -1, whose value is between 3.7 and 4 for
    // n >= 4; a restart with another seed is the remedy, which is the caller's. So every seed
    // either reaches the target within the budget or stops there on its values, and most reach.
    for (std::size_t n = 2; n <= 10; ++n) {
        unsigned reached = 0;
        for (unsigned seed = 1; seed <= seeds; ++seed) {
            CmaEs strategy(settings(n, seed, 1000 * n));
            minimize(strategy, rosenbrock, target);
            INFO("dimension " << n << ", seed " << seed << ", " << strategy.evaluations() << " evaluations");
            REQUIRE(strategy.best_value());
            if (strategy.best_value().value_or(infinity) < target) {
                ++reached;
                continue;
            }
            CHECK(strategy.stopped() == CmaEsStop::values);
            CHECK(n >= 4);
            CHECK(strategy.best_value().value_or(infinity) > 3.7);
            CHECK(strategy.best_value().value_or(infinity) < 4);
            CHECK(strategy.best()[0] < 0.5); // x_1 < 0
        }
        INFO("dimension " << n);
        CHECK(reached >= seeds * 4 / 5);
    }
}

TEST_CASE("candidates, mean and best stay in the cube when the spread and the minimum lie far outside") {
    // A first step of 5 cube sides puts nearly every raw sample outside, and the minimum of
    // each function lies outside the cube, past the face at 0 or at 1, where the strategy
    // presses against the face.
    for (const double beyond : {-0.5, 1.5}) {
        CmaEsSettings far = settings(4, 11);
        far.initial_step = 5;
        far.max_generations = 300;
        CmaEs strategy(far);
        const auto inside = [](std::span<const double> point) {
            for (const double value : point)
                if (!(value >= 0 && value <= 1))
                    return false;
            return true;
        };
        while (!strategy.stopped()) {
            std::vector<double> values;
            for (const std::vector<double> &candidate : strategy.ask()) {
                REQUIRE(inside(candidate));
                double sum = 0;
                for (const double value : candidate)
                    sum += (value - beyond) * (value - beyond);
                values.push_back(sum);
            }
            strategy.tell(values);
            REQUIRE(inside(strategy.mean()));
            REQUIRE(inside(strategy.best()));
        }
        const double face = beyond < 0 ? 0 : 1;
        for (const double value : strategy.best())
            CHECK(value == doctest::Approx(face).epsilon(1e-6));
    }
}

TEST_CASE("one seed gives the same candidates and result twice, another seed others") {
    CmaEs first(settings(5, 42)), second(settings(5, 42)), other(settings(5, 43));
    bool differs = false;
    for (int generation = 0; generation < 60; ++generation) {
        REQUIRE(first.ask() == second.ask());
        differs = differs || first.ask() != other.ask();
        std::vector<double> values, other_values;
        for (const std::vector<double> &candidate : first.ask())
            values.push_back(ellipsoid(candidate));
        for (const std::vector<double> &candidate : other.ask())
            other_values.push_back(ellipsoid(candidate));
        first.tell(values);
        second.tell(values);
        other.tell(other_values);
    }
    CHECK(differs);
    CHECK(first.best_value() == second.best_value());
    const bool same_mean = std::vector<double>(first.mean().begin(), first.mean().end()) ==
                           std::vector<double>(second.mean().begin(), second.mean().end());
    CHECK(same_mean);
    CHECK(first.step_size() == second.step_size());
}

TEST_CASE("a copy continues the same sequence") {
    CmaEs original(settings(3, 9));
    minimize(original, sphere, 1e-2);
    CmaEs copy = original;
    for (int generation = 0; generation < 10; ++generation) {
        REQUIRE(original.ask() == copy.ask());
        std::vector<double> values;
        for (const std::vector<double> &candidate : original.ask())
            values.push_back(sphere(candidate));
        original.tell(values);
        copy.tell(values);
    }
}

TEST_CASE("a seed gives the same candidates and mean on every platform") {
    // The strategy uses only the basic operations, std::sqrt and the portable logarithm and
    // exponential, so these bits hold on every toolchain that does not fuse multiply-adds
    // (portable_math.h); a build with -march=haswell and contraction on gives others.
    const auto candidates = first_generation(settings(2, 5489));
    REQUIRE(candidates.size() == 6);
    CHECK(candidates[0][0] == 0x1.26e2b03f4e899p-1);
    CHECK(candidates[0][1] == 0x1.0cfe37f76c4dp-1);
    CHECK(candidates[5][0] == 0x1.696657fa220c6p-1);
    CHECK(candidates[5][1] == 0x1.27b813a5b4d34p-1);

    // After 30 generations on a sphere with its minimum at (0.2, 0.5, 0.8): the mean and the
    // step size carry every update, the covariance's decomposition and the step-size rule.
    CmaEs strategy(settings(3, 5489));
    for (int generation = 0; generation < 30; ++generation) {
        std::vector<double> values;
        for (const std::vector<double> &candidate : strategy.ask()) {
            double sum = 0;
            for (std::size_t i = 0; i < 3; ++i) {
                const double offset = candidate[i] - (0.2 + 0.3 * static_cast<double>(i));
                sum += offset * offset;
            }
            values.push_back(sum);
        }
        strategy.tell(values);
    }
    CHECK(strategy.mean()[0] == 0x1.990f96049b223p-3);
    CHECK(strategy.mean()[1] == 0x1.004e3eaa544cap-1);
    CHECK(strategy.mean()[2] == 0x1.993993cccf2e1p-1);
    CHECK(strategy.step_size() == 0x1.4b10b10b01a57p-7);
}

TEST_CASE("the default population grows with the logarithm of the dimension") {
    CHECK(CmaEs(settings(1, 1)).settings().population == 4);
    CHECK(CmaEs(settings(2, 1)).settings().population == 6);
    CHECK(CmaEs(settings(10, 1)).settings().population == 10);
    CHECK(CmaEs(settings(100, 1)).settings().population == 17);
    CmaEsSettings chosen = settings(3, 1);
    chosen.population = 9;
    CHECK(CmaEs(chosen).ask().size() == 9);
    CHECK(CmaEs(settings(3, 1)).settings().initial_mean == std::vector<double>(3, 0.5));
}

TEST_CASE("equal values keep their order in the generation") {
    // With every value equal, the better half is the first half of the generation, so the new
    // mean is the first half's weighted mean, with the tutorial's weights ln((lambda + 1) / 2)
    // - ln i, normalized.
    CmaEs strategy(settings(2, 3));
    const auto candidates = strategy.ask();
    const std::size_t population = candidates.size(), parents = population / 2;
    std::vector<double> weights(parents);
    double sum = 0;
    for (std::size_t i = 0; i < parents; ++i) {
        weights[i] =
            std::log((static_cast<double>(population) + 1) / 2) - std::log(static_cast<double>(i + 1));
        sum += weights[i];
    }
    strategy.tell(std::vector<double>(population, 1.0));
    for (std::size_t j = 0; j < 2; ++j) {
        double expected = 0;
        for (std::size_t i = 0; i < parents; ++i)
            expected += weights[i] / sum * candidates[i][j];
        CHECK(strategy.mean()[j] == doctest::Approx(expected).epsilon(1e-12));
    }
    const bool first_is_best =
        std::vector<double>(strategy.best().begin(), strategy.best().end()) == candidates[0];
    CHECK_MESSAGE(first_is_best, "the best of equal values is the earliest");
}

TEST_CASE("the strategy stops at its generation and evaluation limits, generations first") {
    CmaEsSettings limited = settings(3, 5);
    limited.max_generations = 7;
    CmaEs by_generations(limited);
    minimize(by_generations, sphere);
    CHECK(by_generations.stopped() == CmaEsStop::generations);
    CHECK(by_generations.generation() == 7);

    CmaEsSettings budget = settings(3, 5, 50); // population 7: 7 generations of 7 fit, an 8th not
    CmaEs by_evaluations(budget);
    minimize(by_evaluations, sphere);
    CHECK(by_evaluations.stopped() == CmaEsStop::evaluations);
    CHECK(by_evaluations.evaluations() == 49);

    CmaEsSettings both = settings(3, 5, 49);
    both.max_generations = 7;
    CmaEs by_both(both);
    minimize(by_both, sphere);
    CHECK(by_both.stopped() == CmaEsStop::generations);
}

TEST_CASE("the strategy stops when its spread or its values fall below their tolerances") {
    CmaEsSettings spread = settings(3, 5);
    spread.step_tolerance = 1e-4;
    spread.value_tolerance = 0;
    spread.max_generations = 5000; // fails instead of running on if the stop is lost
    CmaEs by_spread(spread);
    minimize(by_spread, sphere);
    CHECK(by_spread.stopped() == CmaEsStop::step_size);
    CHECK(by_spread.best_value().value_or(infinity) < 1e-6);

    CmaEsSettings values = settings(3, 5);
    values.step_tolerance = 0;
    values.value_tolerance = 1e-8;
    values.max_generations = 5000;
    CmaEs by_values(values);
    minimize(by_values, sphere);
    CHECK(by_values.stopped() == CmaEsStop::values);
    CHECK(by_values.best_value().value_or(infinity) < 1e-8);
    CHECK(by_values.step_size() > 1e-6);
}

TEST_CASE("a function of one parameter ends in a degenerate covariance, not in a non-finite state") {
    // Only the first parameter matters, so its axis shrinks while the other drifts: the
    // covariance's condition grows until the strategy stops on it.
    CmaEsSettings endless = settings(2, 8);
    endless.step_tolerance = 0;
    endless.value_tolerance = 0;
    endless.max_generations = 20000;
    CmaEs strategy(endless);
    minimize(strategy, [](std::span<const double> x) { return (x[0] - 0.3) * (x[0] - 0.3); });
    CHECK(strategy.stopped() == CmaEsStop::degenerate);
    CHECK(std::isfinite(strategy.step_size()));
}

TEST_CASE("constant values keep every state finite and in the cube") {
    CmaEsSettings flat = settings(4, 2);
    flat.max_generations = 2000;
    CmaEs strategy(flat);
    minimize(strategy, [](std::span<const double>) { return 1.0; });
    CHECK(strategy.stopped().has_value());
    CHECK(std::isfinite(strategy.step_size()));
    for (const double value : strategy.mean())
        CHECK((value >= 0 && value <= 1));
}

TEST_CASE("settings out of range are refused") {
    const auto refused = [](const CmaEsSettings &bad) { CHECK_THROWS_AS(CmaEs{bad}, std::invalid_argument); };
    CmaEsSettings bad = settings(0, 1);
    refused(bad);
    bad = settings(2, 1);
    bad.initial_mean = {0.5};
    refused(bad);
    bad.initial_mean = {0.5, 1.5};
    refused(bad);
    bad.initial_mean = {0.5, std::numeric_limits<double>::quiet_NaN()};
    refused(bad);
    bad = settings(2, 1);
    bad.initial_step = 0;
    refused(bad);
    bad.initial_step = std::numeric_limits<double>::infinity();
    refused(bad);
    bad.initial_step = 1e101;
    refused(bad);
    bad = settings(2, 1);
    bad.population = 1;
    refused(bad);
    bad = settings(2, 1, 5); // below one generation of 6
    refused(bad);
    bad = settings(2, 1);
    bad.step_tolerance = -1;
    refused(bad);
    bad = settings(2, 1);
    bad.value_tolerance = std::numeric_limits<double>::quiet_NaN();
    refused(bad);
}

TEST_CASE("wrong values are refused before anything changes, and a stopped strategy refuses more") {
    CmaEs strategy(settings(2, 4));
    const auto candidates = strategy.ask();
    CHECK_THROWS_AS(strategy.tell(std::vector<double>(5, 0.0)), std::invalid_argument);
    std::vector<double> values(6, 1.0);
    values[3] = std::numeric_limits<double>::quiet_NaN();
    CHECK_THROWS_AS(strategy.tell(values), std::invalid_argument);
    values[3] = std::numeric_limits<double>::infinity();
    CHECK_THROWS_AS(strategy.tell(values), std::invalid_argument);
    CHECK(strategy.ask() == candidates);
    CHECK(strategy.generation() == 0);
    CHECK(!strategy.best_value());

    CmaEsSettings once = settings(2, 4);
    once.max_generations = 1;
    CmaEs stopped(once);
    stopped.tell(std::vector<double>(6, 1.0));
    REQUIRE(stopped.stopped() == CmaEsStop::generations);
    CHECK_THROWS_AS((void)stopped.ask(), std::logic_error);
    CHECK_THROWS_AS(stopped.tell(std::vector<double>(6, 1.0)), std::logic_error);
}
