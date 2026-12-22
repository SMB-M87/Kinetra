#pragma once

#include <kinetra/simulation/random.h>
#include <kinetra/simulation/rolling_body.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <numbers>
#include <optional>
#include <random>
#include <vector>

namespace rolling_rides {

using namespace kinetra;

constexpr float pi = std::numbers::pi_v<float>;
constexpr float step = 1.f / 120;
constexpr float wheel_radius = 0.027f;

inline Quaternion yawed(float angle) {
    return rotation_about({0, 0, 1}, angle);
}

inline RollingBody rider_at(const RollingSettings &settings, Vec3 place, Quaternion rotation,
                            float weight_height, Vec3 velocity = {}) {
    RollingState state = rolling_state_at({place, rotation}, {0, 0, weight_height});
    state.velocity = velocity;
    return RollingBody{settings, state};
}

inline std::vector<Solid> park() {
    const std::array pairs{Block::CornerPair{4, 5}, Block::CornerPair{6, 7}};
    std::vector<Solid> solids;
    solids.emplace_back(Basin{{.flat_half_extents = {3, 1.8f},
                               .radius = 1.8f,
                               .slab_half_extents = {7, 5},
                               .slab_depth = 2.5f}},
                        Pose{{0, 0, 1.8f}, {}});
    solids.emplace_back(Curve{{.radius = 1.5f, .height = 1.2f, .width = 4, .arc = arc_to_height(1.5f, 1.2f)}},
                        Pose{{5.2f, 0, 1.8f}, {}});
    solids.emplace_back(Block{std::array{Vec3{0, 0, 0}, Vec3{1.6f, 0, 0}, Vec3{1.6f, 1, 0}, Vec3{0, 1, 0},
                                         Vec3{1.6f, 0, 0.5f}, Vec3{1.6f, 1, 0.5f}}},
                        Pose{{-6.9f, 2, 1.8f}, {}});
    solids.emplace_back(Block{box_block({1.5f, 0.3f, 0.2f}).corners(), pairs}, Pose{{0, -4.2f, 2}, {}});
    solids.push_back(tube_between({-2, 4, 2.1f}, {2, 4, 2.2f}, 0.03f));
    std::vector<float> heights;
    for (int row = 0; row < 5; ++row)
        for (int column = 0; column < 7; ++column)
            heights.push_back(0.1f + 0.08f * kinetra::sin(static_cast<float>(column) * 1.4f) *
                                         kinetra::cos(static_cast<float>(row) * 1.1f));
    solids.emplace_back(Field{{.x = even_lines(7, 0.4f), .y = even_lines(5, 0.4f), .bottom = -0.1f}, heights},
                        Pose{{-6.8f, -4.6f, 1.8f}, {}});
    return solids;
}

inline SolidScene scene_of(const std::vector<Solid> &solids) {
    SolidScene scene;
    for (const auto &solid : solids)
        scene.insert(solid);
    return scene;
}

inline Vec3 random_vector(std::mt19937 &random, Vec3 low, Vec3 high) {
    const float x = uniform_between(random, low.x, high.x);
    const float y = uniform_between(random, low.y, high.y);
    const float z = uniform_between(random, low.z, high.z);
    return {x, y, z};
}

inline RollingBody random_rider(std::mt19937 &random, float settle_help = 0) {
    RollingSettings settings;
    settings.settle_help = settle_help;
    settings.balance_help = uniform_between(random, 0, 400);
    settings.landing_help = uniform_between(random, 0, 200);
    settings.steer = uniform_between(random, 0.1f, 0.8f);
    const float kind = uniform_between(random, 0, 1);
    if (kind < 0.25f) {
        const float along = uniform_between(random, -1.8f, 0);
        const float aside = uniform_between(random, -0.08f, 0.08f);
        const float turned = uniform_between(random, -0.4f, 0.4f);
        const float speed = uniform_between(random, 1, 7);
        return rider_at(settings, {along, 4 + aside, 2.26f}, yawed(turned), 0.8f, {speed, 0, 0});
    }
    const float tumble = kind < 0.6f ? 0.2f : 1.5f;
    const float fast = kind < 0.6f ? 4.f : 12.f;
    const Vec3 place = random_vector(random, {-5.5f, -4, 3.3f}, {5.5f, 4, 4.5f});
    const Vec3 axis = random_vector(random, {-1, -1, -1}, {1, 1, 1});
    const float angle = uniform_between(random, -tumble, tumble);
    const float turned = uniform_between(random, -pi, pi);
    const Vec3 velocity = random_vector(random, {-fast, -fast, -5}, {fast, fast, 3});
    return rider_at(settings, place, rotation_about(axis, angle) * yawed(turned), 0.8f, velocity);
}

inline RollingControls random_controls(std::mt19937 &random) {
    RollingControls controls;
    controls.push = uniform_between(random, -300, 300);
    controls.brake = std::max(0.f, uniform_between(random, -1, 1));
    controls.lean = uniform_between(random, -0.6f, 0.6f);
    controls.weight = random_vector(random, {-0.1f, -0.1f, 0.4f}, {0.1f, 0.1f, 1});
    controls.weight_speed = uniform_between(random, 1, 5);
    controls.weight_acceleration = uniform_between(random, 5, 50);
    controls.spin.z = std::max(0.f, uniform_between(random, -6, 6));
    controls.slide = uniform_between(random, 0, 1) < 0.6f;
    return controls;
}

inline float depth(const std::vector<Solid> &solids, const RollingBody &body) {
    const auto &settings = body.settings();
    float room = std::numeric_limits<float>::infinity();
    for (const auto &solid : solids) {
        for (std::size_t i = 0; i < RollingState::wheel_count; ++i)
            room = std::min(room, nearest_surface(solid, body.wheel(i)).distance - settings.wheel_radius);
        room =
            std::min(room, nearest_surface(solid, body.state().position).distance - settings.weight_radius);
    }
    return -room;
}

struct StandStill {
    int steps{};
    void step(RollingBody &body, const SolidScene &scene, const RollingControls &controls) {
        const Vec3 before = body.state().position;
        body.step(scene, controls, rolling_rides::step);
        const float speed = length(body.state().velocity);
        const float moved = length(body.state().position - before);
        steps = speed > 0.5f && moved < 0.1f * speed * rolling_rides::step ? steps + 1 : 0;
    }
};

struct Rides {
    int slides{}, falls{}, wheels{};
};

inline Rides ride_at_random(unsigned seed, int rides, int steps, float settle_help = 0,
                            std::optional<float> landing_help = {}) {
    const auto solids = park();
    const SolidScene scene = scene_of(solids);
    std::mt19937 random{seed};
    Rides seen;
    for (int ride = 0; ride < rides; ++ride) {
        RollingBody body = random_rider(random, settle_help);
        if (landing_help) {
            RollingSettings settings = body.settings();
            settings.landing_help = *landing_help;
            body.settings(settings);
        }
        RollingControls controls;
        StandStill still;
        bool slid = false, fell = false, rolled = false;
        for (int i = 0; i < steps; ++i) {
            if (i % 30 == 0)
                controls = random_controls(random);
            still.step(body, scene, controls);
            const float sunk = depth(solids, body), speed = length(body.state().velocity);
            if (!(sunk <= 0.2f * wheel_radius && speed < 40 && still.steps < 5)) {
                CAPTURE(seed);
                CAPTURE(ride);
                CAPTURE(i);
                CAPTURE(sunk);
                CAPTURE(speed);
                CAPTURE(still.steps);
                FAIL_CHECK("a ride left the free space or stood still at speed");
                break;
            }
            slid = slid || body.state().sliding();
            fell = fell || body.state().weight_contact.has_value();
            rolled = rolled || body.state().wheels_touching() == 4;
        }
        seen.slides += slid;
        seen.falls += fell;
        seen.wheels += rolled;
    }
    return seen;
}

}
