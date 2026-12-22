#pragma once

#include "rolling_rides.h"

namespace rolling_corners {

using namespace rolling_rides;

constexpr std::size_t slope = 1, low_ledge = 1;

inline std::vector<Solid> slope_beside_a_field() {
    std::vector<Solid> solids;
    solids.emplace_back(box_block({4, 4, 0.5f}), Pose{{0, 0, -0.5f}, {}});
    solids.emplace_back(Block{std::array{Vec3{-2, 1.17f, 0}, Vec3{0, 1.17f, 0}, Vec3{-2, -1.17f, 0},
                                         Vec3{0, -1.17f, 0}, Vec3{-2, 1.17f, 1.35f}, Vec3{0, 1.17f, 1.35f}}});
    solids.emplace_back(Field{{.x = {-0.18f, 0, 0.36f, 2}, .y = {-1.17f, -0.09f, 0.09f, 1.17f}, .bottom = -1},
                              {-0.15f, -0.15f, 0.54f, 1.5f, -0.15f, -0.15f, 0.54f, 1.5f, -0.15f, 0.54f, 0.54f,
                               1.5f, -0.15f, 1.35f, 1.36f, 1.5f}});
    return solids;
}

inline std::vector<Solid> low_ledge_beside_a_high_one() {
    std::vector<Solid> solids;
    solids.emplace_back(box_block({4, 4, 0.5f}), Pose{{0, 0, -0.5f}, {}});
    solids.emplace_back(box_block({0.225f, 1.35f, 0.09f}), Pose{{-0.2045f, 0, 0.09f}, {}});
    solids.emplace_back(box_block({0.18f, 3, 0.27f}), Pose{{0.205f, 0, 0.27f}, {}});
    return solids;
}

inline bool straddles(const Solid &solid, const RollingBody &body, std::size_t axle) {
    const auto rests = [&](std::size_t wheel) {
        const auto &held = body.state().wheels[wheel];
        const SurfacePoint surface = nearest_surface(solid, body.wheel(wheel));
        return held && held->normal.z > 0.5f && std::abs(surface.distance - wheel_radius) < 1e-3f;
    };
    const auto hangs = [&](std::size_t wheel) {
        const SurfacePoint surface = nearest_surface(solid, body.wheel(wheel));
        return surface.distance > wheel_radius + 1e-3f && surface.normal.z < 0.5f;
    };
    const std::size_t left = 2 * axle, right = left + 1;
    return (rests(left) && hangs(right)) || (rests(right) && hangs(left));
}

inline int straddling_rides(const std::vector<Solid> &solids, std::size_t solid, unsigned seed, int rides,
                            float help) {
    const SolidScene scene = scene_of(solids);
    std::mt19937 random{seed};
    int straddled = 0;
    for (int ride = 0; ride < rides; ++ride) {
        RollingSettings settings;
        settings.balance_help = uniform_between(random, 0, 400) * help;
        settings.settle_help = uniform_between(random, 0, 1000) * help;
        settings.landing_help = uniform_between(random, 0, 300) * help;
        const Vec3 place = random_vector(random, {-0.6f, -0.9f, 1.5f}, {0.4f, 0.9f, 1.8f});
        const Vec3 axis = random_vector(random, {-1, -1, -1}, {1, 1, 1});
        const float angle = uniform_between(random, -0.8f, 0.8f);
        const float turned = uniform_between(random, -pi, pi);
        const Vec3 velocity = random_vector(random, {-3, -3, -4}, {3, 3, 0});
        RollingBody body =
            rider_at(settings, place, rotation_about(axis, angle) * yawed(turned), 0.5f, velocity);
        if (depth(solids, body) > 0)
            continue;
        RollingControls controls;
        StandStill still;
        bool on_the_side = false;
        for (int i = 0; i < 180; ++i) {
            if (i % 30 == 0)
                controls = random_controls(random);
            still.step(body, scene, controls);
            const float sunk = depth(solids, body);
            if (!(sunk <= 0.2f * wheel_radius && still.steps < 5)) {
                CAPTURE(seed);
                CAPTURE(ride);
                CAPTURE(i);
                CAPTURE(sunk);
                CAPTURE(still.steps);
                FAIL_CHECK("a wheel entered a solid or a body stood still at speed");
                break;
            }
            for (std::size_t axle = 0; axle < RollingState::axle_count; ++axle)
                on_the_side = on_the_side || straddles(solids[solid], body, axle);
        }
        straddled += on_the_side;
    }
    return straddled;
}

}
