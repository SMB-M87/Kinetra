// Headless tests for Slowdown (include/kinetra/view/slowdown.h): the rate factor of a run that
// slows to a stop, and when it is frozen and done (SMB-M87/Kinetra-Lab#476, T7).
#include <kinetra/view/slowdown.h>

#include <doctest/doctest.h>

#include <limits>
#include <stdexcept>

using kinetra::Slowdown;

TEST_CASE("a slow-down runs at full rate at the start, falls, and stands still from its length") {
    const Slowdown slow(1.0, 0.3);
    CHECK(slow.rate_factor(0.0) == 1.0);
    CHECK(slow.rate_factor(-1.0) == 1.0);
    CHECK(slow.rate_factor(0.5) == doctest::Approx(0.25));
    double previous = 1.0;
    for (int i = 1; i <= 100; ++i) {
        const double factor = slow.rate_factor(i / 100.0);
        CHECK(factor <= previous);
        previous = factor;
    }
    CHECK(slow.rate_factor(1.0) == 0.0);
    CHECK(slow.rate_factor(5.0) == 0.0);
    CHECK_FALSE(slow.frozen(0.99));
    CHECK(slow.frozen(1.0));
}

TEST_CASE("a slow-down is done after its length plus its hold") {
    const Slowdown slow(1.0, 0.3);
    CHECK_FALSE(slow.done(0.0));
    CHECK_FALSE(slow.done(1.0));
    CHECK_FALSE(slow.done(1.29));
    CHECK(slow.done(1.3));
    CHECK(slow.done(10.0));
}

TEST_CASE("about a third of the length passes in the run") {
    const Slowdown slow(1.0, 0.0);
    CHECK(slow.run_seconds(0.0) == 0.0);
    CHECK(slow.run_seconds(1.0) == doctest::Approx(1.0 / 3));
    CHECK(slow.run_seconds(3.0) == doctest::Approx(1.0 / 3));
    // The integral of the factor, summed in small real steps.
    double sum = 0;
    const int steps = 10000;
    for (int i = 0; i < steps; ++i)
        sum += slow.rate_factor((i + 0.5) / steps) / steps;
    CHECK(sum == doctest::Approx(1.0 / 3).epsilon(1e-6));
    CHECK(slow.run_seconds(0.5) == doctest::Approx(1.0 / 3 * (1 - 0.125)));
}

TEST_CASE("a slow-down of length zero freezes at once, as calm mode wants") {
    const Slowdown calm(0.0, 0.3);
    CHECK(calm.rate_factor(0.0) == 0.0);
    CHECK(calm.frozen(0.0));
    CHECK(calm.run_seconds(0.0) == 0.0);
    CHECK(calm.run_seconds(1.0) == 0.0);
    CHECK_FALSE(calm.done(0.2));
    CHECK(calm.done(0.3));
    CHECK(Slowdown(0.0, 0.0).done(0.0));
}

TEST_CASE("a slow-down keeps its own clock from start()") {
    Slowdown slow(1.0, 0.3);
    CHECK_FALSE(slow.started());
    slow.advance(5.0); // Before start(): nothing.
    CHECK(slow.elapsed() == 0.0);
    CHECK(slow.rate_factor() == 1.0);
    CHECK_FALSE(slow.frozen());
    CHECK_FALSE(slow.done());

    slow.start();
    CHECK(slow.started());
    CHECK(slow.rate_factor() == 1.0);
    slow.advance(0.5);
    slow.advance(-1.0);
    slow.advance(std::numeric_limits<double>::quiet_NaN());
    CHECK(slow.elapsed() == doctest::Approx(0.5));
    CHECK(slow.rate_factor() == doctest::Approx(0.25));
    slow.advance(0.5);
    CHECK(slow.frozen());
    CHECK_FALSE(slow.done());
    slow.advance(0.3);
    CHECK(slow.done());

    slow.start(); // Again: back to the start.
    CHECK(slow.elapsed() == 0.0);
    CHECK_FALSE(slow.frozen());
}

TEST_CASE("a slow-down refuses a negative or non-finite length or hold") {
    CHECK_THROWS_AS(Slowdown(-1.0, 0.0), std::invalid_argument);
    CHECK_THROWS_AS(Slowdown(1.0, -0.1), std::invalid_argument);
    CHECK_THROWS_AS(Slowdown(std::numeric_limits<double>::infinity(), 0.0), std::invalid_argument);
    CHECK_THROWS_AS(Slowdown(1.0, std::numeric_limits<double>::quiet_NaN()), std::invalid_argument);
}
