// Contract tests for step_heading_body: the top speed where thrust meets drag, a coast that
// slows and never reverses, the turn rate as a bound, a keel that slips less, the turn radius
// of speed over rate, a turn on the spot within a bounded time, recorded bits and invalid input.
#include <kinetra/simulation/heading_body.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
#include <numbers>
#include <stdexcept>

using namespace kinetra;

namespace {
constexpr float infinity = std::numeric_limits<float>::infinity();

/// `body` after `steps` steps of `dt` under one command.
HeadingBody run(HeadingBody body, HeadingCommand command, const HeadingLimits &limits, float dt, int steps) {
    for (int i = 0; i < steps; ++i)
        body = step_heading_body(body, command, limits, dt);
    return body;
}

/// The path of a body in its steady turn: its speed, and the diameter across X of the circle
/// it drives.
struct TurnCircle {
    float speed, diameter;
};

/// The TurnCircle a body drives while it circles under `command` for `steps` steps after `settle`
/// steps that bring it to its steady turn.
TurnCircle circle(HeadingLimits limits, HeadingCommand command, float dt, int settle, int steps) {
    HeadingBody body = run({}, command, limits, dt, settle);
    const float speed = length(body.velocity);
    Vec2 position{}, carry{};
    float lowest = 0, highest = 0;
    for (int i = 0; i < steps; ++i) {
        body = step_heading_body(body, command, limits, dt);
        advance(position, body.velocity * dt, carry);
        lowest = std::min(lowest, position.x);
        highest = std::max(highest, position.x);
    }
    return {speed, highest - lowest};
}

/// The sideways speed of a body in its steady turn: the part of its velocity across its heading.
float slip(HeadingLimits limits, HeadingCommand command, float dt, int steps) {
    const HeadingBody body = run({}, command, limits, dt, steps);
    return std::abs(dot(body.velocity, perpendicular(body.heading)));
}

std::uint32_t bits(float value) {
    return std::bit_cast<std::uint32_t>(value);
}
} // namespace

TEST_CASE("Full thrust ends at the thrust over the forward drag") {
    // A body at the top speed stays there exactly: 1 + 0.5 * 0.25 = 1.125 and (4 + 2 * 0.25) /
    // 1.125 = 4, all exact in floats.
    const HeadingLimits limits{.forward_drag = 0.5f, .side_drag = 3, .turn_time = 0, .turn_rate = 1};
    const HeadingBody top{.velocity = {4, 0}, .heading = {1, 0}, .angular_velocity = 0};
    CHECK(run(top, {.thrust = 2}, limits, 0.25f, 100).velocity == Vec2{4, 0});
    // From rest and from above, it ends within 1 + 1 / (k dt) float steps of it, without
    // overshoot: a step stops changing the speed once its change, k dt times the gap, is under
    // half a float step, and the step itself rounds.
    const auto within = [](float speed, float expected, float drag_per_step) {
        const float band = std::nextafter(expected, infinity) - expected;
        return std::abs(speed - expected) <= band * (1 + 1 / drag_per_step);
    };
    CHECK(within(run({}, {.thrust = 2}, limits, 0.25f, 400).velocity.x, 4, 0.125f));
    for (const float dt : {1.f / 60, 1.f, 1000.f}) {
        CAPTURE(dt);
        const HeadingLimits other{.forward_drag = 0.37f, .side_drag = 1, .turn_time = 0, .turn_rate = 1};
        const float expected = 1.3f / 0.37f;
        const int steps = static_cast<int>(60 / dt) + 100;
        HeadingBody body{};
        for (int i = 0; i < steps; ++i) {
            body = step_heading_body(body, {.thrust = 1.3f}, other, dt);
            CHECK(body.velocity.x <= expected * (1 + 1e-6f));
        }
        CHECK(within(body.velocity.x, expected, 0.37f * dt));
        const HeadingBody fast = run({.velocity = {20, 0}}, {.thrust = 1.3f}, other, dt, steps);
        CHECK(within(fast.velocity.x, expected, 0.37f * dt));
        CHECK(fast.velocity.x >= expected * (1 - 1e-6f));
    }
}

TEST_CASE("Without thrust the speed decays and never reverses") {
    const HeadingLimits limits{.forward_drag = 0.8f, .side_drag = 4, .turn_time = 0.5f, .turn_rate = 2};
    for (const float dt : {1.f / 60, 0.5f, 10.f}) {
        for (const float turn : {0.f, 1.5f, -infinity}) {
            CAPTURE(dt);
            CAPTURE(turn);
            HeadingBody body{.velocity = {3, -1}, .heading = {1, 0}, .angular_velocity = 0};
            const int steps = std::max(30, static_cast<int>(10 / dt));
            for (int i = 0; i < steps; ++i) {
                const HeadingBody next = step_heading_body(body, {.thrust = 0, .turn = turn}, limits, dt);
                CHECK(length(next.velocity) <= length(body.velocity));
                CHECK(dot(next.velocity, body.velocity) >= 0);
                body = next;
            }
            CHECK(length(body.velocity) < 0.01f);
        }
    }
}

TEST_CASE("The angular velocity stays within the turn rate and follows the asked turn") {
    const HeadingLimits limits{.forward_drag = 1, .side_drag = 2, .turn_time = 0.3f, .turn_rate = 1.5f};
    HeadingBody body{.velocity = {2, 0}, .heading = {1, 0}, .angular_velocity = 0};
    const float turns[] = {infinity, -infinity, 0.7f, -3, 100, 0};
    for (const float dt : {1.f / 60, 1.f, 50.f})
        for (const float turn : turns)
            for (int i = 0; i < 60; ++i) {
                const HeadingBody next = step_heading_body(body, {.thrust = 1, .turn = turn}, limits, dt);
                CHECK(std::abs(next.angular_velocity) <= limits.turn_rate);
                // A weighted mean of the present spin and the clamped ask: never past the ask.
                const float asked = std::clamp(turn, -limits.turn_rate, limits.turn_rate);
                CHECK(std::min(body.angular_velocity, asked) <= next.angular_velocity);
                CHECK(next.angular_velocity <= std::max(body.angular_velocity, asked));
                body = next;
            }
    // A body spinning faster than limits that shrank is brought within them in one step.
    const HeadingBody spinning{.velocity = {}, .heading = {0, 1}, .angular_velocity = 9};
    CHECK(step_heading_body(spinning, {.turn = 9}, limits, 0.01f).angular_velocity == 1.5f);
    // A zero turn time follows the ask at once; time constant T reaches 1 - 1/e of it near T.
    CHECK(step_heading_body({}, {.turn = 0.7f}, {.turn_time = 0, .turn_rate = 2}, 0.1f).angular_velocity ==
          0.7f);
    const HeadingBody lagging = run({}, {.turn = 1}, {.turn_time = 1, .turn_rate = 2}, 0.001f, 1000);
    CHECK(lagging.angular_velocity == doctest::Approx(1 - std::exp(-1.0)).epsilon(1e-3));
}

TEST_CASE("A body with stronger sideways drag slips less in a turn") {
    const HeadingCommand command{.thrust = 2, .turn = 0.8f};
    const auto limits = [](float side_drag) {
        return HeadingLimits{
            .forward_drag = 0.5f, .side_drag = side_drag, .turn_time = 0.2f, .turn_rate = 0.8f};
    };
    const float loose = slip(limits(0.5f), command, 1.f / 60, 3000);
    const float keeled = slip(limits(2), command, 1.f / 60, 3000);
    const float carving = slip(limits(20), command, 1.f / 60, 3000);
    CHECK(loose > 0);
    CHECK(keeled < loose);
    CHECK(carving < keeled);
    // In the steady turn the side drag holds what the turn moves across: s k_s = f w.
    CHECK(carving == doctest::Approx(4 * 0.8f / 20).epsilon(0.02));
}

TEST_CASE("At the same speed and turn rate the turn radius is the speed over the rate") {
    // A keel keeps the slip small, so the body drives where it points: radius = f / w.
    const float dt = 1.f / 120;
    for (const float rate : {0.5f, 1.5f}) {
        for (const float thrust : {1.f, 3.f}) {
            CAPTURE(rate);
            CAPTURE(thrust);
            const HeadingLimits limits{
                .forward_drag = 0.5f, .side_drag = 200, .turn_time = 0.1f, .turn_rate = rate};
            const HeadingCommand command{.thrust = thrust, .turn = infinity};
            const int lap = static_cast<int>(2 * std::numbers::pi_v<float> / rate / dt) + 10;
            const TurnCircle path = circle(limits, command, dt, 4000, lap);
            CHECK(path.diameter / 2 == doctest::Approx(path.speed / rate).epsilon(0.002));
            // The little slip there is costs speed: the turn moves it from forward to across.
            CHECK(path.speed < thrust / limits.forward_drag);
            CHECK(path.speed == doctest::Approx(thrust / limits.forward_drag).epsilon(0.05));
        }
    }
    // A faster body at the same rate curves wider, in proportion.
    const HeadingLimits limits{.forward_drag = 0.5f, .side_drag = 200, .turn_time = 0.1f, .turn_rate = 1};
    const TurnCircle slow = circle(limits, {.thrust = 1, .turn = 1}, dt, 4000, 800);
    const TurnCircle fast = circle(limits, {.thrust = 2, .turn = 1}, dt, 4000, 800);
    CHECK(fast.diameter / slow.diameter == doctest::Approx(fast.speed / slow.speed).epsilon(0.002));
    CHECK(fast.diameter > 1.9f * slow.diameter);
}

TEST_CASE("At rest a body reverses its heading within a bounded time") {
    // The spin approaches the rate as 1 - exp(-t / T), so the turned angle passes
    // rate (t - T): half a turn by pi / rate + T, with a margin for the step's atan.
    for (const float turn_time : {0.f, 0.25f, 1.f}) {
        for (const float rate : {1.f, 4.f}) {
            CAPTURE(turn_time);
            CAPTURE(rate);
            const HeadingLimits limits{
                .forward_drag = 1, .side_drag = 3, .turn_time = turn_time, .turn_rate = rate};
            const float dt = 1.f / 60;
            const float bound = std::numbers::pi_v<float> / rate + turn_time;
            HeadingBody body{};
            float time = 0, turned = 0;
            while (turned < std::numbers::pi_v<float> && time < 2 * bound + 1) {
                const HeadingBody next = step_heading_body(body, {.turn = infinity}, limits, dt);
                turned += signed_angle(body.heading, next.heading);
                body = next;
                time += dt;
            }
            CHECK(turned >= std::numbers::pi_v<float>);
            CHECK(time <= bound * 1.02f + dt);
            CHECK(body.velocity == Vec2{});
            CHECK(length(body.heading) == doctest::Approx(1).epsilon(1e-6));
        }
    }
}

TEST_CASE("The same inputs give the same bits") {
    // Recorded on GCC and Clang (Linux, MSYS2) and held on CI's three compilers: only + - * /
    // and sqrt enter a step, which IEEE rounds the same everywhere.
    const HeadingLimits limits{
        .forward_drag = 0.35f, .side_drag = 1.7f, .turn_time = 0.4f, .turn_rate = 2.5f};
    HeadingBody body{.velocity = {0.3f, -0.2f}, .heading = {0.6f, 0.8f}, .angular_velocity = 0.1f};
    for (int i = 0; i < 240; ++i) {
        const HeadingCommand command{.thrust = i % 50 < 30 ? 1.25f : -0.5f,
                                     .turn = i % 80 < 40 ? 1.9f : (i % 80 < 60 ? -infinity : 0.3f)};
        body = step_heading_body(body, command, limits, 1.f / 30);
    }
    CHECK(bits(body.velocity.x) == 0xbe5865c4u);
    CHECK(bits(body.velocity.y) == 0xbf444fa2u);
    CHECK(bits(body.heading.x) == 0xbefb6488u);
    CHECK(bits(body.heading.y) == 0xbf5f0445u);
    CHECK(bits(body.angular_velocity) == 0xbdb66c51u);
}

TEST_CASE("Invalid input is refused") {
    const HeadingLimits limits{};
    const HeadingBody body{};
    const float nan = std::numeric_limits<float>::quiet_NaN();
    CHECK(step_heading_body(body, {.thrust = 1}, limits, 0).velocity == Vec2{});
    CHECK_THROWS_AS(step_heading_body(body, {}, limits, -1), std::invalid_argument);
    CHECK_THROWS_AS(step_heading_body(body, {}, limits, infinity), std::invalid_argument);
    CHECK_THROWS_AS(step_heading_body(body, {}, limits, nan), std::invalid_argument);
    CHECK_THROWS_AS(step_heading_body({.heading = {}}, {}, limits, 1), std::invalid_argument);
    CHECK_THROWS_AS(step_heading_body({.heading = {nan, 0}}, {}, limits, 1), std::invalid_argument);
    CHECK_THROWS_AS(step_heading_body({.velocity = {infinity, 0}}, {}, limits, 1), std::invalid_argument);
    CHECK_THROWS_AS(step_heading_body({.angular_velocity = nan}, {}, limits, 1), std::invalid_argument);
    CHECK_THROWS_AS(step_heading_body(body, {.thrust = infinity}, limits, 1), std::invalid_argument);
    CHECK_THROWS_AS(step_heading_body(body, {.turn = nan}, limits, 1), std::invalid_argument);
    CHECK_THROWS_AS(step_heading_body(body, {}, {.forward_drag = -1}, 1), std::invalid_argument);
    CHECK_THROWS_AS(step_heading_body(body, {}, {.side_drag = nan}, 1), std::invalid_argument);
    CHECK_THROWS_AS(step_heading_body(body, {}, {.turn_time = -0.5f}, 1), std::invalid_argument);
    CHECK_THROWS_AS(step_heading_body(body, {}, {.turn_rate = infinity}, 1), std::invalid_argument);
}
