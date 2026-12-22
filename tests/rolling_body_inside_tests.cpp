#include "rolling_corners.h"

using namespace rolling_corners;

namespace {

RollingControls crouched(float height) {
    RollingControls controls;
    controls.weight = {0, 0, height};
    return controls;
}

struct Passage {
    float deepest{};
    int longest_still{};
    bool lost_support{}, turned_back{};
};

Passage pass(const std::vector<Solid> &solids, std::size_t solid, RollingBody body, std::size_t wheel,
             float weight_height) {
    const SolidScene scene = scene_of(solids);
    const std::size_t axle = wheel / 2;
    const float first_lean = body.state().axle_lean[axle];
    Passage seen;
    StandStill still;
    for (int i = 0; i < 120; ++i) {
        still.step(body, scene, crouched(weight_height));
        seen.deepest = std::max(seen.deepest, depth(solids, body));
        seen.longest_still = std::max(seen.longest_still, still.steps);
        const SurfacePoint surface = nearest_surface(solids[solid], body.wheel(wheel));
        const bool touches = surface.distance < wheel_radius + 1e-3f;
        seen.lost_support = seen.lost_support || (touches && dot(surface.normal, body.state().up()) < 0.5f);
        seen.turned_back = seen.turned_back || body.state().axle_lean[axle] < first_lean / 2;
    }
    return seen;
}

RollingBody over_the_side_of_the_slope() {
    RollingState state;
    state.position = {-0.23041f, 0.09748f, 1.21838f};
    state.rotation = normalized(Quaternion{-0.76088f, -0.41013f, 0.48725f, -0.12426f});
    state.velocity = {-1.12598f, -1.15583f, -1.90611f};
    state.angular_velocity = {0.38139f, -7.26033f, 1.18348f};
    state.weight = {0, 0, 0.45361f};
    state.weight_velocity = {0, 0, -0.80603f};
    state.axle_lean = {0, 0.5f};
    return RollingBody{{}, state};
}

RollingBody over_the_edge_of_the_ledge() {
    RollingState state;
    state.position = {-0.23627f, 1.60132f, 0.54933f};
    state.rotation = normalized(Quaternion{-0.21006f, 0.08905f, 0.14138f, 0.96331f});
    state.velocity = {-1.05538f, -0.08794f, 0.06119f};
    state.angular_velocity = {-0.75718f, -0.79439f, 2.37235f};
    state.weight = {0, 0, 0.49818f};
    state.weight_velocity = {0, 0, 0.24269f};
    state.axle_lean = {0.5f, -0.24392f};
    return RollingBody{{}, state};
}

}

TEST_CASE("an axle that leans over the side of a slope turns back without a wheel in the slope") {
    const auto solids = slope_beside_a_field();
    const RollingBody body = over_the_side_of_the_slope();
    const SurfacePoint on = nearest_surface(solids[slope], body.wheel(2)),
                       beside = nearest_surface(solids[slope], body.wheel(3));
    REQUIRE(on.distance == doctest::Approx(wheel_radius).epsilon(0.01));
    REQUIRE(on.normal.z > 0.8f);
    REQUIRE(beside.normal.x > 0.99f);
    REQUIRE(depth(solids, body) < 1e-4f);
    const Passage seen = pass(solids, slope, body, 2, 0.45f);
    CHECK(seen.deepest <= 0.2f * wheel_radius);
    CHECK(seen.longest_still < 5);
    CHECK(seen.lost_support);
    CHECK(seen.turned_back);
}

TEST_CASE("an axle that leans over a low ledge comes down beside it and does not stop the body") {
    const auto solids = low_ledge_beside_a_high_one();
    const RollingBody body = over_the_edge_of_the_ledge();
    const SurfacePoint on = nearest_surface(solids[low_ledge], body.wheel(0));
    REQUIRE(on.distance == doctest::Approx(wheel_radius).epsilon(0.01));
    REQUIRE(on.kind == SurfaceKind::edge);
    REQUIRE(depth(solids, body) < 1e-4f);
    const Passage seen = pass(solids, low_ledge, body, 0, 0.45f);
    CHECK(seen.deepest <= 0.2f * wheel_radius);
    CHECK(seen.longest_still < 5);
    CHECK(seen.lost_support);
    CHECK(seen.turned_back);
}

TEST_CASE("random rides over the side of a slope and of a ledge neither enter it nor stand still") {
    CHECK(straddling_rides(slope_beside_a_field(), slope, 1, 25, 1) > 1);
    CHECK(straddling_rides(low_ledge_beside_a_high_one(), low_ledge, 1, 25, 1) > 1);
}

TEST_CASE("a body that starts inside a solid is out of it after one step, whatever its speed") {
    std::vector<Solid> solids;
    solids.emplace_back(box_block({4, 4, 0.5f}), Pose{{0, 0, -0.5f}, {}});
    solids.emplace_back(box_block({0.5f, 0.5f, 0.6f}), Pose{{0, 0, 0.5f}, {}});
    const SolidScene scene = scene_of(solids);
    struct Start {
        Vec3 place;
        float turned, tilted;
    };
    for (const Start start :
         {Start{{0, 0, 1.1f}, 0, 0}, Start{{0.72f, 0, wheel_radius}, 0, 0},
          Start{{0, 0.59f, wheel_radius}, 0.1f, 0}, Start{{0, 0, 0.4f}, 0.3f, 0}, Start{{0, 0, 0}, 0, 0},
          Start{{1.05f, 0, 0.3f}, 0, -1.2f}, Start{{0.45f, 0.45f, -0.05f}, 0.8f, 0.2f}})
        for (const Vec3 velocity : {Vec3{}, Vec3{-8, 0, 0}, Vec3{0, 0, -8}, Vec3{3, 7, 2}}) {
            CAPTURE(start.place.x);
            CAPTURE(start.place.z);
            CAPTURE(length(velocity));
            RollingBody body =
                rider_at({}, start.place, yawed(start.turned) * rotation_about({0, 1, 0}, start.tilted), 0.6f,
                         velocity);
            REQUIRE(depth(solids, body) > 0.6f * wheel_radius);
            StandStill still;
            int longest = 0;
            for (int i = 0; i < 60; ++i) {
                still.step(body, scene, {});
                longest = std::max(longest, still.steps);
                CHECK(depth(solids, body) <= 0.2f * wheel_radius);
                CHECK(length(body.state().velocity) <=
                      length(velocity) + 0.1f + 9.81f * step * static_cast<float>(i + 1));
            }
            CHECK(longest < 5);
        }
}

TEST_CASE("a body a little inside a solid is moved no further than it takes") {
    std::vector<Solid> solids;
    solids.emplace_back(box_block({4, 4, 0.5f}), Pose{{0, 0, -0.5f}, {}});
    const SolidScene scene = scene_of(solids);
    for (const float sunk : {0.01f, 0.03f, 0.1f}) {
        RollingBody body = rider_at({}, {0, 0, wheel_radius - sunk}, {}, 0.6f);
        const Vec3 before = body.state().position;
        body.step(scene, {}, step);
        CHECK(length(body.state().position - before) == doctest::Approx(sunk).epsilon(0.02));
        CHECK(depth(solids, body) < 1e-4f);
        CHECK(length(body.state().velocity) < 0.01f);
        CHECK(body.state().wheels_touching() == 4);
    }
}

TEST_CASE("a body moved up out of a solid pays for the height with its speed") {
    std::vector<Solid> solids;
    solids.emplace_back(box_block({4, 4, 0.5f}), Pose{{0, 0, -0.5f}, {}});
    const SolidScene scene = scene_of(solids);
    RollingSettings strict;
    strict.rolling_drag = strict.air_drag = 0;
    const float sunk = 0.1f, speed = 4;
    RollingBody body = rider_at(strict, {0, 0, wheel_radius - sunk}, {}, 0.6f, {speed, 0, 0});
    body.step(scene, {}, step);
    CHECK(body.state().velocity.x ==
          doctest::Approx(std::sqrt(speed * speed - 2 * 9.81f * sunk)).epsilon(0.001));
}
