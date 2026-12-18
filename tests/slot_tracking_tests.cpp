#include <kinetra/simulation/slot_tracking.h>

#include <doctest/doctest.h>

#include <cmath>
#include <cstring>
#include <limits>
#include <stdexcept>

using namespace kinetra;

namespace {
struct CircleSlot {
    Vec2 center;
    float radius;
    float rate;
    Vec2 position(float t) const { return center + unit_vector(rate * t) * radius; }
    Vec2 velocity(float t) const { return perpendicular(unit_vector(rate * t)) * (radius * rate); }
};
}

TEST_CASE("Velocity is the slot's plus the gain times the offset") {
    const Vec2 v = track_slot({1, 2}, {3, 1}, {0.5f, 0.25f}, {.gain = 2, .max_speed = 100});
    CHECK(v == Vec2{4.5f, -1.75f});
    CHECK(track_slot({3, 1}, {3, 1}, {0.5f, 0.25f}, {.gain = 2, .max_speed = 100}) == Vec2{0.5f, 0.25f});
}

TEST_CASE("Velocity is capped at the top speed") {
    const Vec2 v = track_slot({0, 0}, {30, 40}, {}, {.gain = 1, .max_speed = 5});
    CHECK(v.x == doctest::Approx(3));
    CHECK(v.y == doctest::Approx(4));
    CHECK(track_slot({0, 0}, {30, 40}, {1, 1}, {.gain = 0, .max_speed = 0}) == Vec2{});
}

TEST_CASE("An agent converges onto a slot moving along a circle") {
    const CircleSlot slot{{0, 0}, 4, 0.5f};
    const SlotTracking settings{.gain = 3, .max_speed = 3};
    const float dt = 1.0f / 60;
    Vec2 agent{10, -6};
    float worst_late = 0;
    for (int i = 0; i < 60 * 30; ++i) {
        const float t = float(i) * dt;
        const Vec2 v = track_slot(agent, slot.position(t), slot.velocity(t), settings);
        CHECK(length(v) <= settings.max_speed * (1 + 1e-6f));
        agent += v * dt;
        if (i > 60 * 20)
            worst_late = std::max(worst_late, distance(agent, slot.position(t + dt)));
    }
    CHECK(worst_late < 0.01f);
}

TEST_CASE("The offset from a slot of steady velocity closes at the gain's rate") {
    const SlotTracking settings{.gain = 2, .max_speed = 100};
    const Vec2 slot_velocity{1, 0.5f};
    const float dt = 1.0f / 1000;
    Vec2 agent{0, 0};
    Vec2 slot{1, 1};
    for (int i = 0; i < 1000; ++i) {
        agent += track_slot(agent, slot, slot_velocity, settings) * dt;
        slot += slot_velocity * dt;
    }
    CHECK(distance(agent, slot) == doctest::Approx(std::sqrt(2.0) * std::exp(-2.0)).epsilon(0.01));
}

TEST_CASE("An agent stops on a slot that stops") {
    const SlotTracking settings{.gain = 4, .max_speed = 2};
    const float dt = 1.0f / 60;
    Vec2 agent{-5, 3};
    const Vec2 slot{2, -1};
    for (int i = 0; i < 60 * 10; ++i)
        agent += track_slot(agent, slot, {}, settings) * dt;
    CHECK(distance(agent, slot) < 1e-4f);
    CHECK(length(track_slot(agent, slot, {}, settings)) < 1e-3f);
}

TEST_CASE("Tracking is deterministic") {
    const Vec2 a = track_slot({0.1f, 0.7f}, {3.3f, -1.9f}, {0.4f, 0.2f}, {.gain = 1.7f, .max_speed = 2.3f});
    const Vec2 b = track_slot({0.1f, 0.7f}, {3.3f, -1.9f}, {0.4f, 0.2f}, {.gain = 1.7f, .max_speed = 2.3f});
    CHECK(std::memcmp(&a, &b, sizeof a) == 0);
}

TEST_CASE("Invalid input throws") {
    const float nan = std::numeric_limits<float>::quiet_NaN();
    CHECK_THROWS_AS(track_slot({nan, 0}, {}, {}), std::invalid_argument);
    CHECK_THROWS_AS(track_slot({}, {0, nan}, {}), std::invalid_argument);
    CHECK_THROWS_AS(track_slot({}, {}, {nan, 0}), std::invalid_argument);
    CHECK_THROWS_AS(track_slot({}, {}, {}, {.gain = -1, .max_speed = 1}), std::invalid_argument);
    CHECK_THROWS_AS(track_slot({}, {}, {}, {.gain = 1, .max_speed = -1}), std::invalid_argument);
    CHECK_THROWS_AS(track_slot({}, {}, {}, {.gain = nan, .max_speed = 1}), std::invalid_argument);
}
