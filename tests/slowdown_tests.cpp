// Headless tests for Slowdown (include/kinetra/view/slowdown.h): the rate factor of a run that
// slows to a stop, and when it is frozen and done (SMB-M87/Kinetra-Lab#476, T7).
#include <kinetra/view/slowdown.h>

#include <doctest/doctest.h>

#include <cmath>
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

// Tester's cases (SMB-M87/Kinetra#418): the slow-down driven frame by frame through its own
// clock, as an application does, and the edges of a zero length and hold.

TEST_CASE("a slow-down stepped frame by frame lets a third of its length pass, then freezes") {
    // As step 2b drives it: advance by each frame's real seconds, run the clock at the factor
    // while not frozen. At 60 frames a second the run covers L / 3 within one frame's worth.
    for (const double length : {0.5, 1.0, 2.0}) {
        Slowdown slow(length, 0.3);
        slow.start();
        const double dt = 1.0 / 60;
        double run = 0, real = 0;
        int frames = 0;
        while (!slow.frozen() && frames < 10000) {
            run += slow.rate_factor() * dt;
            slow.advance(dt);
            real += dt;
            ++frames;
        }
        CHECK(std::abs(run - length / 3) <= dt);
        CHECK(real >= length - 1e-9);
        CHECK(real <= length + dt + 1e-9);
        CHECK(slow.rate_factor() == 0.0);
        CHECK_FALSE(slow.done());
        while (!slow.done() && frames < 20000) {
            slow.advance(dt);
            ++frames;
        }
        CHECK(slow.elapsed() >= length + 0.3 - 1e-9);
        CHECK(slow.elapsed() <= length + 0.3 + dt + 1e-9);
        CHECK(slow.frozen());
    }
}

TEST_CASE("a slow-down's factor falls smoothly to zero, with no jump at its length") {
    const Slowdown slow(1.0, 0.3);
    CHECK(slow.rate_factor(0.999) < 1e-5);
    CHECK(slow.rate_factor(0.001) > 0.99);
    CHECK(slow.rate_factor(0.25) == doctest::Approx(0.5625));
    CHECK(slow.rate_factor(0.75) == doctest::Approx(0.0625));
    // run_seconds() is the integral of the factor: its slope is the factor.
    const double h = 1e-6;
    for (const double t : {0.1, 0.4, 0.8})
        CHECK((slow.run_seconds(t + h) - slow.run_seconds(t - h)) / (2 * h) ==
              doctest::Approx(slow.rate_factor(t)).epsilon(1e-4));
}

TEST_CASE("a calm slow-down without a hold is frozen and done at its start, not before") {
    Slowdown calm(0.0, 0.0);
    CHECK_FALSE(calm.frozen());
    CHECK_FALSE(calm.done());
    CHECK(calm.rate_factor() == 1.0);
    calm.start();
    CHECK(calm.frozen());
    CHECK(calm.done());
    CHECK(calm.rate_factor() == 0.0);
    calm.advance(std::numeric_limits<double>::infinity());
    CHECK(calm.elapsed() == 0.0);
}
