// Contract tests for ProgressWindows: waiting by net displacement over windows of simulated
// time. Every case but the invalid-input ones runs in two world frames, the second at another
// scale and away from the origin.
#include <kinetra/simulation/progress_windows.h>

#include <doctest/doctest.h>

#include <array>
#include <cstdint>
#include <functional>
#include <limits>
#include <stdexcept>
#include <vector>

using namespace kinetra;

namespace {
/// A world frame: `origin` is where the scene's (0, 0) lies, `scale` world units per scene
/// unit. The scene is in millimeters.
struct Frame {
    Vec2 origin;
    float scale;
    Vec2 at(Vec2 point) const { return origin + point * scale; }
};

const Frame frames[] = {{{0, 0}, 1}, {{-4000, 2500}, 250}};

/// i4sim's window (D7 of the design): 0.1 s and 1 mm, a speed of 10 mm/s.
ProgressWindowSettings settings(const Frame &frame) {
    return {0.1, 1.0f * frame.scale};
}

/// The rates of the design's convergence checks, in steps per second.
constexpr std::array<double, 5> rates{200, 400, 800, 1600, 3200};

/// One agent in scene units at tick `tick` and time `now`.
using Script = std::function<ProgressSample(std::uint64_t tick, double now)>;

/// Observes one agent from tick 0 through the tick at `seconds`, at `rate`.
ProgressWindows run(const Frame &frame, double rate, double seconds, const Script &script) {
    ProgressWindows windows(settings(frame));
    const auto ticks = static_cast<std::uint64_t>(seconds * rate + 0.5);
    for (std::uint64_t tick = 0; tick <= ticks; ++tick) {
        const double now = static_cast<double>(tick) / rate;
        auto sample = script(tick, now);
        sample.position = frame.at(sample.position);
        sample.destination = frame.at(sample.destination);
        const ProgressSample agents[] = {sample};
        windows.observe(agents, now);
    }
    return windows;
}

const Vec2 goal{500, 0};

/// Stands within 0.4 mm of the origin, jumping 0.8 mm every tick: at 200 steps per second a
/// speed of 160 mm/s, sixteen times the window's speed, that a measure of one tick's speed
/// never counts as waiting.
ProgressSample oscillating(std::uint64_t tick, double) {
    return {{tick % 2 == 0 ? 0.4f : -0.4f, 0}, goal, true};
}

/// Drives toward the goal at `speed` mm/s.
Script driving(float speed) {
    return [speed](std::uint64_t, double now) {
        return ProgressSample{{static_cast<float>(now) * speed, 0}, goal, true};
    };
}
} // namespace

TEST_CASE("a body oscillating in place waits in every window at every rate") {
    for (const auto &frame : frames)
        for (const double rate : rates) {
            CAPTURE(rate);
            const auto windows = run(frame, rate, 10, oscillating);
            CHECK(windows.total_waiting_windows() == 100);
            CHECK(windows.waiting_seconds() == doctest::Approx(10.0));
            CHECK(windows.current_waiting_windows(0) == 100);
        }
}

TEST_CASE("a body at 11 mm/s never waits, and one at 9 mm/s always does") {
    for (const auto &frame : frames)
        for (const double rate : rates) {
            CAPTURE(rate);
            CHECK(run(frame, rate, 10, driving(11)).total_waiting_windows() == 0);
            CHECK(run(frame, rate, 10, driving(9)).total_waiting_windows() == 100);
        }
}

TEST_CASE("a step that does not divide the window gives windows a tick longer or shorter") {
    // At 144 steps per second a window holds 14 or 15 ticks: 0.97 to 1.04 window lengths, which
    // keeps 9 and 11 mm/s on their sides of 10 mm/s.
    for (const auto &frame : frames) {
        CHECK(run(frame, 144, 10, oscillating).total_waiting_windows() == 100);
        CHECK(run(frame, 144, 10, driving(11)).total_waiting_windows() == 0);
        CHECK(run(frame, 144, 10, driving(9)).total_waiting_windows() == 100);
    }
}

TEST_CASE("a window closes on the tick at its end, also where tick over rate rounds below it") {
    // 60 / 200 s divided by 0.1 s is 2.9999999999999996: without the tolerance, the window
    // would close a tick late.
    for (const auto &frame : frames)
        for (const double rate : rates) {
            CAPTURE(rate);
            ProgressWindows windows(settings(frame));
            const auto per_window = static_cast<std::uint64_t>(rate / 10);
            for (std::uint64_t tick = 0; tick <= 2 * static_cast<std::uint64_t>(rate); ++tick) {
                const ProgressSample agents[] = {{frame.at({}), frame.at(goal), true}};
                windows.observe(agents, static_cast<double>(tick) / rate);
                REQUIRE(windows.total_waiting_windows() == tick / per_window);
            }
        }
}

TEST_CASE("a displacement of exactly the distance still waits") {
    for (const auto &frame : frames) {
        ProgressWindows windows(settings(frame));
        // One tick per window, at 10 steps per second.
        const float path[] = {0, 1, 2, 3.25f};
        for (int tick = 0; tick < 4; ++tick) {
            const ProgressSample agents[] = {{frame.at({path[tick], 0}), frame.at(goal), true}};
            windows.observe(agents, tick / 10.0);
        }
        CHECK(windows.total_waiting_windows() == 2);
        CHECK(windows.current_waiting_windows(0) == 0);
    }
}

TEST_CASE("a goal change ends the window it falls in") {
    for (const auto &frame : frames)
        for (const double rate : rates) {
            CAPTURE(rate);
            // The goal changes at 0.55 s, in the window [0.5, 0.6).
            const auto windows = run(frame, rate, 10, [](std::uint64_t tick, double now) {
                auto sample = oscillating(tick, now);
                if (now >= 0.55)
                    sample.destination = {-500, 0};
                return sample;
            });
            CHECK(windows.total_waiting_windows() == 99);
            CHECK(windows.waiting_windows(0) == 99);
            CHECK(windows.current_waiting_windows(0) == 94);
        }
}

TEST_CASE("a goal change on the tick that closes a window belongs to the next window") {
    for (const auto &frame : frames) {
        // At 200 steps per second, tick 120 closes [0.5, 0.6) and opens [0.6, 0.7).
        const auto windows = run(frame, 200, 10, [](std::uint64_t tick, double now) {
            auto sample = oscillating(tick, now);
            if (tick >= 120)
                sample.destination = {-500, 0};
            return sample;
        });
        CHECK(windows.total_waiting_windows() == 100);
    }
}

TEST_CASE("a tick without expected progress spoils its window, the opening tick included") {
    for (const auto &frame : frames) {
        // Tick 130 lies inside [0.6, 0.7); tick 160 opens [0.8, 0.9) and closes [0.7, 0.8).
        for (const std::uint64_t held : {130u, 160u}) {
            CAPTURE(held);
            const auto windows = run(frame, 200, 10, [held](std::uint64_t tick, double now) {
                auto sample = oscillating(tick, now);
                sample.expects_progress = tick != held;
                return sample;
            });
            CHECK(windows.total_waiting_windows() == 99);
        }
    }
}

TEST_CASE("a window already open when the observation begins does not count") {
    for (const auto &frame : frames) {
        const auto late = run(frame, 200, 10, oscillating);
        ProgressWindows windows(settings(frame));
        for (std::uint64_t tick = 10; tick <= 2000; ++tick) {
            const auto sample = oscillating(tick, 0);
            const ProgressSample agents[] = {{frame.at(sample.position), frame.at(goal), true}};
            windows.observe(agents, static_cast<double>(tick) / 200);
        }
        CHECK(late.total_waiting_windows() == 100);
        CHECK(windows.total_waiting_windows() == 99);
    }
}

TEST_CASE("an agent left out of a shorter span starts afresh, and the total keeps its windows") {
    for (const auto &frame : frames) {
        ProgressWindows windows(settings(frame));
        for (std::uint64_t tick = 0; tick <= 2000; ++tick) {
            const double now = static_cast<double>(tick) / 200;
            const auto sample = oscillating(tick, now);
            const ProgressSample agent{frame.at(sample.position), frame.at(goal), true};
            // The second agent is absent from 2.05 s until 3.05 s.
            const bool both = now < 2.05 || now >= 3.05;
            const ProgressSample agents[] = {agent, agent};
            windows.observe(std::span(agents, both ? 2 : 1), now);
            if (tick == 500)
                CHECK(windows.agents() == 1);
        }
        CHECK(windows.agents() == 2);
        CHECK(windows.waiting_windows(0) == 100);
        // [3.0, 3.1) was open when it came back, so it counts from 3.1 s: windows 31 to 99.
        CHECK(windows.waiting_windows(1) == 69);
        // Before it left, windows 0 to 19 counted; [2.0, 2.1) never closed.
        CHECK(windows.total_waiting_windows() == 100 + 20 + 69);
    }
}

TEST_CASE("a copy observes on independently, and clear starts afresh") {
    for (const auto &frame : frames) {
        ProgressWindows windows(settings(frame));
        const auto observe = [&](ProgressWindows &target, std::uint64_t tick) {
            const auto sample = oscillating(tick, 0);
            const ProgressSample agents[] = {{frame.at(sample.position), frame.at(goal), true}};
            target.observe(agents, static_cast<double>(tick) / 200);
        };
        for (std::uint64_t tick = 0; tick <= 100; ++tick)
            observe(windows, tick);
        auto copy = windows;
        for (std::uint64_t tick = 101; tick <= 200; ++tick)
            observe(copy, tick);
        CHECK(windows.total_waiting_windows() == 5);
        CHECK(copy.total_waiting_windows() == 10);
        copy.clear();
        CHECK(copy.total_waiting_windows() == 0);
        CHECK(copy.agents() == 0);
        // After clear the time may start over.
        observe(copy, 0);
        CHECK(copy.agents() == 1);
    }
}

TEST_CASE("invalid settings and observations are rejected before anything changes") {
    constexpr double not_a_number = std::numeric_limits<double>::quiet_NaN();
    constexpr float infinite = std::numeric_limits<float>::infinity();
    CHECK_THROWS_AS(ProgressWindows({0, 1}), std::invalid_argument);
    CHECK_THROWS_AS(ProgressWindows({-0.1, 1}), std::invalid_argument);
    CHECK_THROWS_AS(ProgressWindows({not_a_number, 1}), std::invalid_argument);
    CHECK_THROWS_AS(ProgressWindows({0.1, -1}), std::invalid_argument);
    CHECK_THROWS_AS(ProgressWindows({0.1, infinite}), std::invalid_argument);
    CHECK_NOTHROW(ProgressWindows({0.1, 0}));

    ProgressWindows windows({0.1, 1});
    const ProgressSample still[] = {{{}, goal, true}};
    for (int tick = 0; tick <= 10; ++tick)
        windows.observe(still, tick / 100.0);
    REQUIRE(windows.total_waiting_windows() == 1);
    const ProgressSample bad_position[] = {{{infinite, 0}, goal, true}};
    const ProgressSample bad_goal[] = {{{}, {0, infinite}, true}};
    const ProgressSample two[] = {still[0], still[0]};
    CHECK_THROWS_AS(windows.observe(bad_position, 0.2), std::invalid_argument);
    CHECK_THROWS_AS(windows.observe(bad_goal, 0.2), std::invalid_argument);
    CHECK_THROWS_AS(windows.observe(two, not_a_number), std::invalid_argument);
    CHECK_THROWS_AS(windows.observe(two, 0.05), std::invalid_argument);
    CHECK(windows.agents() == 1);
    CHECK(windows.total_waiting_windows() == 1);
    CHECK_THROWS_AS((void)windows.waiting_windows(1), std::out_of_range);
    CHECK_THROWS_AS((void)windows.current_waiting_windows(1), std::out_of_range);
    // The rejected calls left the open window as it was: it closes at 0.2 s and counts.
    windows.observe(still, 0.2);
    CHECK(windows.total_waiting_windows() == 2);
}
