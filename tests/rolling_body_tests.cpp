#include <kinetra/simulation/fingerprint.h>
#include <kinetra/simulation/random.h>
#include <kinetra/simulation/rolling_body.h>
#include <kinetra/simulation/snapshot.h>

#include "rolling_rides.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <numbers>
#include <optional>
#include <random>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace kinetra;
using namespace rolling_rides;

static_assert(Snapshot<RollingState>);

namespace {

constexpr float gravity = 9.81f;

RollingSettings without_friction() {
    RollingSettings settings;
    settings.rolling_drag = settings.air_drag = 0;
    return settings;
}

RollingSettings with_help() {
    RollingSettings settings;
    settings.balance_help = 300;
    settings.landing_help = 150;
    return settings;
}

RollingControls holding(float weight_height) {
    RollingControls controls;
    controls.weight = {0, 0, weight_height};
    return controls;
}

Solid floor_block() {
    return Solid{box_block({40, 40, 0.5f}), Pose{{0, 0, -0.5f}, {}}};
}

void run(RollingBody &body, const SolidScene &scene, const RollingControls &controls, int steps) {
    for (int i = 0; i < steps; ++i)
        body.step(scene, controls, step);
}

float energy(const RollingBody &body) {
    const auto &state = body.state();
    const auto &settings = body.settings();
    const Vec3 turn = rotated(state.angular_velocity, conjugate(state.rotation));
    const float turning = settings.inertia.x * turn.x * turn.x + settings.inertia.y * turn.y * turn.y +
                          settings.inertia.z * turn.z * turn.z;
    return dot(state.velocity, state.velocity) / 2 + turning / (2 * settings.mass) +
           gravity * state.position.z;
}

struct Bowl {
    static constexpr float radius = 1.8f;
    static constexpr float flat = 5.4f;
    Solid solid{Basin{{.flat_half_extents = {flat, 1.8f},
                       .radius = radius,
                       .slab_half_extents = {10, 6},
                       .slab_depth = 2.5f}},
                Pose{{0, 0, radius}, {}}};

    static RollingBody on_wall(const RollingSettings &settings, float height, float turned,
                               float weight_height) {
        const float angle = std::acos(1 - height / radius);
        const float reach = radius - settings.wheel_radius, half = settings.wheelbase / 2;
        const float arm = std::sqrt(reach * reach - half * half);
        const Vec3 place{flat + arm * kinetra::sin(angle), 0, radius - arm * kinetra::cos(angle)};
        return rider_at(settings, place, rotation_about({0, 1, 0}, -angle) * yawed(turned), weight_height);
    }
};

std::vector<float> turning_heights(RollingBody &body, const SolidScene &scene,
                                   const RollingControls &controls, std::size_t turns) {
    std::vector<float> heights;
    float last = body.state().pose().position.z;
    bool climbing = false;
    for (int i = 0; i < 120 * 60 && heights.size() < turns; ++i) {
        body.step(scene, controls, step);
        const float height = body.state().pose().position.z;
        if (climbing && height < last && last > 0.3f)
            heights.push_back(last);
        climbing = height > last;
        last = height;
    }
    return heights;
}

float load_of(const RollingState &state) {
    float load = 0;
    for (const auto &wheel : state.wheels)
        load += wheel ? wheel->load : 0;
    return load;
}

}

TEST_CASE("a body gains speed down a slope as computed by hand") {
    for (const float angle : {0.05f, 0.2f, 0.4f}) {
        CAPTURE(angle);
        const Quaternion slope = rotation_about({0, 1, 0}, angle);
        SolidScene scene;
        scene.insert(Solid{box_block({40, 5, 0.5f}), Pose{rotated({0, 0, -0.5f}, slope), slope}});
        const Vec3 start = rotated({0, 0, wheel_radius}, slope);
        RollingBody free = rider_at(without_friction(), start, slope, 0.6f);
        run(free, scene, holding(0.6f), 120);
        CHECK(length(free.state().velocity) == doctest::Approx(gravity * std::sin(angle)).epsilon(1e-4));
        const float travelled = length(free.state().pose().position - start);
        CHECK(travelled == doctest::Approx(gravity * std::sin(angle) / 2).epsilon(1e-3));
        CHECK(free.state().wheels_touching() == 4);

        RollingSettings dragging = without_friction();
        dragging.rolling_drag = 0.03f;
        RollingBody slowed = rider_at(dragging, start, slope, 0.6f);
        run(slowed, scene, holding(0.6f), 120);
        CHECK(length(slowed.state().velocity) ==
              doctest::Approx(gravity * (std::sin(angle) - 0.03f * std::cos(angle))).epsilon(2e-3));
    }
}

TEST_CASE("a body rolls on level ground at the same speed, and drag slows it as computed by hand") {
    SolidScene scene;
    scene.insert(floor_block());
    RollingBody free = rider_at(without_friction(), {0, 0, wheel_radius}, yawed(0.3f), 0.9f,
                                rotated({5, 0, 0}, yawed(0.3f)));
    run(free, scene, holding(0.9f), 600);
    CHECK(length(free.state().velocity) == doctest::Approx(5).epsilon(1e-4));
    CHECK(free.state().pose().position.z == doctest::Approx(wheel_radius).epsilon(1e-2));

    RollingSettings airy = without_friction();
    airy.air_drag = 0.05f;
    RollingBody slowed = rider_at(airy, {0, 0, wheel_radius}, {}, 0.9f, {8, 0, 0});
    run(slowed, scene, holding(0.9f), 240);
    CHECK(slowed.state().forward_speed() == doctest::Approx(8 / (1 + 0.05f * 8 * 2)).epsilon(5e-3));
}

TEST_CASE("without friction a bowl gives back the height for six turns") {
    SolidScene scene;
    scene.insert(Bowl{}.solid);
    RollingSettings compact = without_friction(), helped = without_friction();
    compact.inertia = {2, 2, 1};
    helped.balance_help = 300;
    const auto check = [&](const RollingSettings &settings, float height) {
        CAPTURE(height);
        CAPTURE(settings.balance_help);
        RollingBody body = Bowl::on_wall(settings, height, 0, 0.5f);
        const float start = body.state().pose().position.z;
        const auto heights = turning_heights(body, scene, holding(0.5f), 7);
        REQUIRE(heights.size() == 7);
        CHECK(*std::ranges::min_element(heights) >= 0.99f * start);
        CHECK(*std::ranges::max_element(heights) <= 1.005f * start);
    };
    for (const float height : {1.f, 1.4f, 1.6f})
        check(compact, height);
    for (const float height : {1.f, 1.4f})
        check(helped, height);
}

TEST_CASE("a bowl crossed at an angle also gives the height back, turn after turn") {
    SolidScene scene;
    scene.insert(Bowl{}.solid);
    RollingSettings settings = without_friction();
    settings.balance_help = 300;
    for (const float turned : {0.1f, 0.4f}) {
        CAPTURE(turned);
        RollingBody body = Bowl::on_wall(settings, 1, turned, 0.5f);
        const float start = body.state().pose().position.z;
        const auto heights = turning_heights(body, scene, holding(0.5f), 7);
        REQUIRE(heights.size() == 7);
        CHECK(*std::ranges::min_element(heights) >= 0.99f * heights[1]);
        CHECK(*std::ranges::max_element(heights) <= 1.005f * start);
    }
}

TEST_CASE("the brake holds a body at rest on a slope, and without it the body rolls away") {
    const Quaternion slope = rotation_about({0, 1, 0}, 0.25f);
    SolidScene scene;
    scene.insert(Solid{box_block({40, 5, 0.5f}), Pose{rotated({0, 0, -0.5f}, slope), slope}});
    const Vec3 start = rotated({0, 0, wheel_radius}, slope);
    RollingBody body = rider_at({}, start, slope, 0.6f);
    RollingControls controls = holding(0.6f);
    controls.brake = 1;
    run(body, scene, controls, 1200);
    CHECK(length(body.state().pose().position - start) < 1e-3f);
    CHECK(length(body.state().velocity) < 1e-3f);
    controls.brake = 0;
    run(body, scene, controls, 120);
    CHECK(body.state().forward_speed() > 1);
}

TEST_CASE("a sideways body stays on a slope by its grip and slips when that is too small") {
    const Quaternion slope = rotation_about({0, 1, 0}, 0.15f);
    SolidScene scene;
    scene.insert(Solid{box_block({40, 5, 0.5f}), Pose{rotated({0, 0, -0.5f}, slope), slope}});
    const Vec3 start = rotated({0, 0, wheel_radius}, slope);
    RollingSettings settings;
    settings.balance_help = 300;
    for (const float grip : {0.9f, 0.05f}) {
        CAPTURE(grip);
        settings.grip = grip;
        RollingBody body = rider_at(settings, start, slope * yawed(pi / 2), 0.5f);
        run(body, scene, holding(0.5f), 120);
        const float moved = length(body.state().pose().position - start);
        if (grip > 0.5f)
            CHECK(moved < 0.01f);
        else
            CHECK(moved ==
                  doctest::Approx(gravity * (std::sin(0.15f) - grip * std::cos(0.15f)) / 2).epsilon(0.03));
    }
}

TEST_CASE("the turning circle follows from wheelbase, steering and lean, forward and backward") {
    SolidScene scene;
    scene.insert(floor_block());
    for (const float wheelbase : {0.35f, 0.6f})
        for (const float steer : {0.2f, 0.35f})
            for (const float lean : {-0.3f, 0.15f, 0.3f})
                for (const float speed : {2.5f, -2.5f}) {
                    CAPTURE(wheelbase);
                    CAPTURE(steer);
                    CAPTURE(lean);
                    CAPTURE(speed);
                    RollingSettings settings = without_friction();
                    settings.wheelbase = wheelbase;
                    settings.steer = steer;
                    settings.balance_help = 400;
                    RollingBody body = rider_at(settings, {0, 0, wheel_radius}, {}, 0.6f, {speed, 0, 0});
                    RollingControls controls = holding(0.6f);
                    controls.lean = lean;
                    run(body, scene, controls, 240);
                    const auto &state = body.state();
                    const float held = (state.axle_lean[0] + state.axle_lean[1]) / 2;
                    CHECK(held == doctest::Approx(lean).epsilon(0.25));
                    const Pose pose = state.pose();
                    const Vec3 rolling =
                        state.velocity + cross(state.angular_velocity, pose.position - state.position);
                    const float circle = dot(rolling, state.forward()) / state.angular_velocity.z;
                    CHECK(circle == doctest::Approx(wheelbase / (2 * steer * std::tan(held))).epsilon(0.03));
                    CHECK(length(state.velocity) == doctest::Approx(2.5f).epsilon(0.05));
                }
}

float most_gained(float lean_rate, float lean) {
    const auto solids = park();
    const SolidScene scene = scene_of(solids);
    std::mt19937 random{41};
    float most = 0;
    for (int ride = 0; ride < 60; ++ride) {
        RollingBody body = random_rider(random);
        RollingSettings strict = body.settings();
        strict.balance_help = strict.landing_help = 0;
        strict.lean_rate = lean_rate;
        body.settings(strict);
        RollingControls controls = holding(0.8f);
        controls.lean = lean;
        float least = energy(body);
        for (int i = 0; i < 480; ++i) {
            if (i % 60 == 0)
                controls.brake = std::max(0.f, uniform_between(random, -1, 1));
            body.step(scene, controls, step);
            const float now = energy(body);
            most = std::max(most, now - least);
            least = std::min(least, now);
        }
    }
    return most / gravity;
}

TEST_CASE("with a lean rate of zero nothing but a push, a moved weight or help adds energy") {
    CHECK(most_gained(0, 0) < 0.02f);
}

TEST_CASE("riding askew onto a slope of one field adds no energy to a strict body") {
    RollingSettings strict;
    strict.lean_rate = 0;
    for (const float height : {0.35f, 0.54f, 0.73f, 1.15f}) {
        CAPTURE(height);
        SolidScene scene;
        scene.insert(Solid{
            Field{{.x = {-8, 0, 2}, .y = {-20, 20}, .bottom = -1}, {0, 0, height, 0, 0, height}}, Pose{}});
        float most = 0;
        for (const float speed : {3.f, 5.f, 6.6f})
            for (const float yaw : {-0.1f, 0.f, 0.1f, 0.3f, 0.6f})
                for (int start = 0; start < 20; ++start) {
                    const float x = -1 - 0.01f * static_cast<float>(start);
                    RollingBody body = rider_at(strict, {x, 0, wheel_radius}, yawed(yaw), 0.6f,
                                                rotated({speed, 0, 0}, yawed(yaw)));
                    const float first = energy(body);
                    for (int i = 0; i < 120 && !body.state().weight_contact; ++i) {
                        body.step(scene, holding(0.6f), step);
                        most = std::max(most, energy(body) - first);
                    }
                }
        CHECK(most / gravity < 0.02f);
    }
}

TEST_CASE("at the default lean rate, leaning and coming upright add less than 10 centimetres of height") {
    for (const float lean : {-0.3f, 0.f, 0.3f}) {
        CAPTURE(lean);
        CHECK(most_gained(RollingSettings{}.lean_rate, lean) < 0.1f);
    }
}

struct SlopeRide {
    std::vector<float> lines{-8, 0}, heights{0, 0};
    float start{}, heading{}, speed{}, lean{};
    bool backward{};

    static SlopeRide drawn(std::mt19937 &random) {
        SlopeRide ride;
        const float kind = uniform_between(random, 0, 1);
        const int slopes = kind < 0.4f ? 1 : 5;
        const float steepest = slopes == 1 ? 40.f : 35.f;
        for (int i = 0; i < slopes; ++i) {
            const float angle = uniform_between(random, slopes == 1 ? 8 : -steepest, steepest) * pi / 180;
            const float length = slopes == 1 ? 6 : uniform_between(random, 0.4f, 1.5f);
            const float rise = kinetra::sin(angle) / kinetra::cos(angle);
            ride.lines.push_back(ride.lines.back() + length);
            ride.heights.push_back(ride.heights.back() + length * rise);
        }
        ride.start = uniform_between(random, -1.6f, -0.6f);
        ride.heading = uniform_between(random, -1, 1);
        ride.speed = uniform_between(random, 7.5f, 11);
        ride.lean = uniform_between(random, -0.4f, 0.4f);
        ride.backward = uniform_between(random, 0, 1) < 0.5f;
        return ride;
    }

    SolidScene field() const {
        std::vector<float> both = heights;
        both.insert(both.end(), heights.begin(), heights.end());
        SolidScene scene;
        scene.insert(Solid{Field{{.x = lines, .y = {-20, 20}, .bottom = -10}, both}, Pose{}});
        return scene;
    }

    SolidScene blocks() const {
        SolidScene scene;
        for (std::size_t i = 0; i + 1 < lines.size(); ++i) {
            const float x = lines[i], next = lines[i + 1], z = heights[i], top = heights[i + 1];
            scene.insert(Solid{Block{std::array{Vec3{x, -20, -10}, Vec3{next, -20, -10}, Vec3{x, 20, -10},
                                                Vec3{next, 20, -10}, Vec3{x, -20, z}, Vec3{next, -20, top},
                                                Vec3{x, 20, z}, Vec3{next, 20, top}}},
                               Pose{}});
        }
        return scene;
    }

    RollingBody rider(const RollingSettings &settings) const {
        return rider_at(settings, {start, 0, wheel_radius}, yawed(backward ? heading + pi : heading), 0.6f,
                        rotated({speed, 0, 0}, yawed(heading)));
    }
};

struct Crossing {
    float gained{};
    bool on_crease{}, leaning{};
};

Crossing cross_slopes(const SlopeRide &ride, const SolidScene &scene, float lean_rate, float seconds) {
    RollingSettings settings;
    settings.lean_rate = lean_rate;
    RollingBody body = ride.rider(settings);
    RollingControls controls = holding(0.6f);
    controls.lean = ride.lean;
    Crossing seen;
    float least = energy(body);
    for (float time = 0; time < 1 && !body.state().weight_contact; time += seconds) {
        body.step(scene, controls, seconds);
        const float now = energy(body);
        seen.gained = std::max(seen.gained, (now - least) / gravity);
        least = std::min(least, now);
        const auto &state = body.state();
        const float speed = length(state.velocity);
        if (speed < 7 || speed > 11)
            continue;
        for (std::size_t axle = 0; axle < RollingState::axle_count; ++axle) {
            const auto &left = state.wheels[2 * axle], &right = state.wheels[2 * axle + 1];
            if (!left || !right || dot(left->normal, right->normal) > 0.999f)
                continue;
            seen.on_crease = true;
            seen.leaning = seen.leaning || std::abs(state.axle_lean[axle]) > 0.05f;
        }
    }
    return seen;
}

TEST_CASE("leaning over the creases of a field at 7 to 11 metres per second adds no height, as on blocks") {
    std::mt19937 random{2760};
    constexpr int rides = 200;
    int leaning = 0;
    float on_field = 0, on_blocks = 0;
    for (int i = 0; i < rides; ++i) {
        const SlopeRide ride = SlopeRide::drawn(random);
        const Crossing field = cross_slopes(ride, ride.field(), RollingSettings{}.lean_rate, step);
        const Crossing blocks = cross_slopes(ride, ride.blocks(), RollingSettings{}.lean_rate, step);
        leaning += field.on_crease && field.leaning;
        on_field = std::max(on_field, field.gained);
        on_blocks = std::max(on_blocks, blocks.gained);
    }
    REQUIRE(leaning > rides / 4);
    CHECK(on_field < 0.02f);
    CHECK(on_blocks < 0.02f);
}

TEST_CASE("a strict body gains nothing at the creases of a field, also at 60 steps per second") {
    std::mt19937 random{3761};
    constexpr int rides = 200;
    for (const float seconds : {1.f / 60, 1.f / 120}) {
        CAPTURE(seconds);
        int crossed = 0;
        float most = 0;
        for (int i = 0; i < rides; ++i) {
            const SlopeRide ride = SlopeRide::drawn(random);
            const Crossing field = cross_slopes(ride, ride.field(), 0, seconds);
            crossed += field.on_crease;
            most = std::max(most, field.gained);
        }
        REQUIRE(crossed > rides / 4);
        CHECK(most < 0.01f);
    }
}

struct Leaning {
    float gained{};
    int crossings{};
};

Leaning lean_both_ways(RollingBody body, const SolidScene &scene, float lean) {
    RollingControls controls = holding(body.state().weight.z);
    Leaning seen;
    float least = energy(body);
    for (int i = 0; i < 144 && !body.state().weight_contact; ++i) {
        controls.lean = i / 24 % 2 == 0 ? lean : -lean;
        body.step(scene, controls, step);
        const float now = energy(body);
        seen.gained = std::max(seen.gained, (now - least) / gravity);
        least = std::min(least, now);
        const auto &wheels = body.state().wheels;
        for (std::size_t axle = 0; axle < RollingState::axle_count; ++axle) {
            const auto &left = wheels[2 * axle], &right = wheels[2 * axle + 1];
            seen.crossings += left && right && dot(left->normal, right->normal) < 0.999f &&
                              std::abs(body.state().axle_lean[axle]) > 0.05f;
        }
    }
    return seen;
}

SolidScene bumps(std::mt19937 &random) {
    constexpr std::size_t columns = 24, rows = 40;
    const float spacing = uniform_between(random, 0.5f, 1.5f);
    const float highest = 0.35f * spacing;
    FieldGrid grid{.x = {-8}, .y = {}, .bottom = -2};
    for (std::size_t column = 1; column < columns; ++column)
        grid.x.push_back(static_cast<float>(column - 1) * spacing);
    for (std::size_t row = 0; row < rows; ++row)
        grid.y.push_back((static_cast<float>(row) - static_cast<float>(rows) / 2) * spacing);
    std::vector<float> heights;
    for (std::size_t row = 0; row < rows; ++row)
        for (std::size_t column = 0; column < columns; ++column)
            heights.push_back(column < 2 ? 0 : uniform_between(random, -highest, highest));
    SolidScene scene;
    scene.insert(Solid{Field{std::move(grid), std::move(heights)}, Pose{}});
    return scene;
}

TEST_CASE("leaning to and fro over a field with creases in every direction adds no height at any speed") {
    std::mt19937 random{4790};
    constexpr int rides = 80;
    int crossed = 0;
    float most = 0;
    for (int i = 0; i < rides; ++i) {
        const SolidScene scene = bumps(random);
        const float heading = uniform_between(random, -1, 1);
        const float speed = uniform_between(random, 1, 11);
        const float lean = uniform_between(random, 0.1f, 0.5f);
        const float turned = i % 2 == 0 ? heading : heading + pi;
        const RollingBody body = rider_at({}, {-0.6f, 0, wheel_radius}, yawed(turned), 0.6f,
                                          rotated({speed, 0, 0}, yawed(heading)));
        const Leaning seen = lean_both_ways(body, scene, lean);
        crossed += seen.crossings > 0;
        most = std::max(most, seen.gained);
    }
    REQUIRE(crossed > rides / 4);
    CHECK(most < 0.04f);
}

TEST_CASE("a body of another build gains no height either when it leans over the creases of a field") {
    RollingSettings wide, longer, slim, stout;
    wide.track = 0.4f;
    longer.wheelbase = 0.9f;
    slim.inertia = {1.5f, 1.5f, 0.6f};
    stout.inertia = {12, 12, 5};
    for (const RollingSettings &build : {wide, longer, slim, stout})
        for (const float weight_height : {0.6f, 0.95f}) {
            CAPTURE(build.track);
            CAPTURE(build.wheelbase);
            CAPTURE(build.inertia.x);
            CAPTURE(weight_height);
            std::mt19937 random{5790};
            constexpr int rides = 24;
            int crossed = 0;
            float most = 0;
            for (int i = 0; i < rides; ++i) {
                const SlopeRide ride = SlopeRide::drawn(random);
                const RollingState start = ride.rider(build).state();
                const RollingBody body =
                    rider_at(build, start.pose().position, start.rotation, weight_height, start.velocity);
                const Leaning seen = lean_both_ways(body, ride.field(), ride.lean);
                crossed += seen.crossings > 0;
                most = std::max(most, seen.gained);
            }
            REQUIRE(crossed > rides / 4);
            CHECK(most < 0.04f);
        }
}

TEST_CASE("a leaning body that lands askew on slopes keeps none of the hit as height") {
    std::mt19937 random{6790};
    constexpr int rides = 100;
    int crossed = 0;
    float most = 0;
    for (int i = 0; i < rides; ++i) {
        const SlopeRide ride = SlopeRide::drawn(random);
        const float drop = uniform_between(random, 0.05f, 0.8f);
        const float tilt = uniform_between(random, -0.3f, 0.3f);
        const float facing = ride.backward ? ride.heading + pi : ride.heading;
        const RollingBody body = rider_at({}, {ride.start, 0, wheel_radius + drop},
                                          yawed(facing) * rotation_about({1, 0, 0}, tilt), 0.6f,
                                          rotated({ride.speed, 0, 0}, yawed(ride.heading)));
        const Leaning on_field = lean_both_ways(body, ride.field(), ride.lean);
        const Leaning on_blocks = lean_both_ways(body, ride.blocks(), ride.lean);
        crossed += on_field.crossings > 0;
        most = std::max({most, on_field.gained, on_blocks.gained});
    }
    REQUIRE(crossed > rides / 8);
    CHECK(most < 0.04f);
}

TEST_CASE("leaning through a bowl and up a curve adds no height") {
    SolidScene bowl, curve;
    bowl.insert(Bowl{}.solid);
    curve.insert(floor_block());
    curve.insert(Solid{Curve{{.radius = 1.5f, .height = 1.2f, .width = 8, .arc = arc_to_height(1.5f, 1.2f)}},
                       Pose{{2, 0, 0}, {}}});
    std::mt19937 random{7790};
    for (const SolidScene *scene : {&bowl, &curve}) {
        CAPTURE((scene == &bowl));
        float most = 0, highest = 0;
        for (int i = 0; i < 60; ++i) {
            const float heading = uniform_between(random, -0.9f, 0.9f);
            const float speed = uniform_between(random, 3, 8);
            const float lean = uniform_between(random, -0.5f, 0.5f);
            RollingBody body = rider_at({}, {0, 0, wheel_radius}, yawed(heading), 0.6f,
                                        rotated({speed, 0, 0}, yawed(heading)));
            RollingControls controls = holding(0.6f);
            controls.lean = lean;
            float least = energy(body);
            for (int steps = 0; steps < 240 && !body.state().weight_contact; ++steps) {
                body.step(*scene, controls, step);
                const float now = energy(body);
                most = std::max(most, (now - least) / gravity);
                least = std::min(least, now);
                highest = std::max(highest, body.state().pose().position.z);
            }
        }
        REQUIRE(highest > 0.5f);
        CHECK(most < 0.025f);
    }
}

TEST_CASE("a body in a narrowing gap never stands still while it reports speed") {
    for (const float turned : {0.05f, 0.1f, 0.2f, 0.3f})
        for (const float room : {0.2f, 0.3f})
            for (const float speed : {2.f, 5.f, 8.f})
                for (const float yaw : {-0.2f, -0.1f, 0.f, 0.1f, 0.2f, 0.3f}) {
                    CAPTURE(turned);
                    CAPTURE(room);
                    CAPTURE(speed);
                    CAPTURE(yaw);
                    SolidScene scene;
                    scene.insert(floor_block());
                    for (const float side : {-1.f, 1.f})
                        scene.insert(Solid{box_block({5, 0.5f, 1.5f}),
                                           Pose{{1.5f, side * (room + 0.5f), 1.5f}, yawed(-side * turned)}});
                    RollingBody body = rider_at({}, {-2, 0, wheel_radius}, yawed(yaw), 0.6f,
                                                rotated({speed, 0, 0}, yawed(yaw)));
                    StandStill still;
                    int longest = 0;
                    for (int i = 0; i < 240; ++i) {
                        still.step(body, scene, {});
                        longest = std::max(longest, still.steps);
                    }
                    CHECK(longest < 5);
                }
}

TEST_CASE("a body stops at an opening narrower than itself and says so") {
    for (int width = 0; width < 14; ++width)
        for (const float turned : {0.f, 0.05f, 0.2f})
            for (const float speed : {2.f, 5.f, 8.f}) {
                const float room = 0.08f + 0.005f * static_cast<float>(width);
                CAPTURE(room);
                CAPTURE(turned);
                CAPTURE(speed);
                SolidScene scene;
                scene.insert(floor_block());
                for (const float side : {-1.f, 1.f}) {
                    const Quaternion turn = yawed(-side * turned);
                    const Vec3 middle = Vec3{0, side * (room + 0.5f), 1.5f} + rotated({2, 0, 0}, turn);
                    scene.insert(Solid{box_block({2, 0.5f, 1.5f}), Pose{middle, turn}});
                }
                RollingBody body = rider_at({}, {-1, 0, wheel_radius}, {}, 0.6f, {speed, 0, 0});
                StandStill still;
                int longest = 0;
                for (int i = 0; i < 240; ++i) {
                    still.step(body, scene, {});
                    longest = std::max(longest, still.steps);
                }
                CHECK(longest < 5);
                CHECK(body.state().position.x < 0.1f);
            }
}

TEST_CASE("a body at rest in the crease of a floor and a ramp reports its whole weight") {
    for (const auto [angle, push, brake] :
         {std::array{0.8f, 100.f, 0.f}, {0.45f, 200.f, 0.f}, {0.2f, 0.f, 1.f}}) {
        CAPTURE(angle);
        SolidScene scene;
        scene.insert(floor_block());
        const Quaternion turn = rotation_about({0, 1, 0}, -angle);
        scene.insert(Solid{box_block({2, 20, 0.5f}), Pose{rotated({2, 0, -0.5f}, turn), turn}});
        const float x = -0.225f - wheel_radius * std::tan(angle / 2);
        RollingBody body = rider_at(with_help(), {x, 0, wheel_radius}, {}, 0.6f);
        RollingControls controls = holding(0.6f);
        controls.push = push;
        controls.brake = brake;
        run(body, scene, controls, 60);
        float load = 0;
        for (int i = 0; i < 180; ++i) {
            body.step(scene, controls, step);
            for (const auto &wheel : body.state().wheels)
                load += wheel ? wheel->load / 180 : 0;
        }
        CHECK(load == doctest::Approx(75 * gravity).epsilon(0.06));
    }
}

TEST_CASE("a straight hit on a wall turns a body to neither side and is no load on the floor") {
    SolidScene scene;
    scene.insert(floor_block());
    scene.insert(Solid{box_block({0.5f, 5, 3}), Pose{{1.5f, 0, 3}, {}}});
    for (const float speed : {2.f, 5.f, 8.f}) {
        CAPTURE(speed);
        RollingBody body = rider_at({}, {0, 0, wheel_radius}, {}, 0.6f, {speed, 0, 0});
        float turned = 0, load = 0;
        for (int i = 0; i < 120; ++i) {
            body.step(scene, {}, step);
            turned = std::max(turned, std::abs(body.state().angular_velocity.z));
            for (const auto &wheel : body.state().wheels)
                if (wheel && wheel->normal.z > 0.9f)
                    load = std::max(load, wheel->load);
        }
        CHECK(body.state().velocity.x < 0.1f * speed);
        CHECK(turned < 0.02f * speed);
        CHECK(load < 75 * speed / step / 6);
    }
}

TEST_CASE("wheels that hit a wall report the momentum the body loses there and not the floor's load") {
    SolidScene scene;
    scene.insert(floor_block());
    scene.insert(Solid{box_block({0.5f, 5, 3}), Pose{{1.5f, 0, 3}, {}}});
    for (const float speed : {4.5f, 5.5f}) {
        CAPTURE(speed);
        RollingBody body = rider_at({}, {0, 0, wheel_radius}, {}, 0.6f, {speed, 0, 0});
        int hits = 0;
        for (int i = 0; i < 60 && hits == 0; ++i) {
            const float before = body.state().velocity.x;
            body.step(scene, {}, step);
            float load = 0;
            for (const auto &wheel : body.state().wheels)
                if (wheel && wheel->normal.x < -0.9f) {
                    load += wheel->load;
                    ++hits;
                }
            if (hits > 0)
                CHECK(load * step == doctest::Approx(75 * (before - body.state().velocity.x)).epsilon(0.03));
        }
        CHECK(hits == 2);
    }
}

TEST_CASE("a tilted body reports its hit on a wall, also when the hit turns it past the limit of support") {
    SolidScene scene;
    scene.insert(Solid{box_block({0.5f, 5, 3}), Pose{{1.5f, 0, 0}, {}}});
    for (int degrees = 23; degrees <= 35; ++degrees) {
        CAPTURE(degrees);
        const Quaternion tilt = rotation_about({0, 1, 0}, -pi * static_cast<float>(degrees) / 180);
        RollingBody body = rider_at({}, {0, 0, 1}, tilt, 0.6f, {5, 0, 0});
        float lost = 0;
        for (int i = 0; i < 60 && !(lost > 10); ++i) {
            const float before = body.state().velocity.x;
            body.step(scene, {}, step);
            lost = 75 * (before - body.state().velocity.x);
        }
        float load = 0;
        for (const auto &wheel : body.state().wheels)
            load += wheel ? wheel->load : 0;
        CHECK(lost > 10);
        CHECK(load * step == doctest::Approx(lost).epsilon(0.03));
    }
}

TEST_CASE("a weight keeps its acceleration when a hit cuts the step") {
    SolidScene scene;
    scene.insert(floor_block());
    for (int bar = 0; bar < 9; ++bar)
        scene.insert(tube_between({static_cast<float>(bar) * 0.2f - 0.8f, -2, 0.1f},
                                  {static_cast<float>(bar) * 0.2f - 0.8f, 2, 0.1f}, 0.02f));
    for (const float seconds : {step, 1.f / 30})
        for (const float fall : {2.f, 5.f, 9.f}) {
            RollingBody body = rider_at({}, {0, 0, 0.6f}, {}, 0.6f, {1, 0, -fall});
            float fastest = 0;
            for (int i = 0; i < 30 && !body.state().weight_contact; ++i) {
                const RollingControls controls = holding(i % 8 < 4 ? 0.9f : 0.5f);
                const Vec3 before = body.state().weight_velocity;
                body.step(scene, controls, seconds);
                fastest = std::max(fastest, length(body.state().weight_velocity - before) / seconds);
            }
            CHECK(fastest < 10.1f);
        }
}

TEST_CASE("a pose with a rotation of another size places the body as the turn it stands for") {
    const Vec3 weight{0.1f, 0, 0.6f};
    const auto large = rolling_state_at({{0, 0, 1}, {2, 0, 0, 2}}, weight);
    CHECK(length(large.pose().position - Vec3{0, 0, 1}) < 1e-5f);
}

TEST_CASE("a landing keeps the speed along the ground and loses the fall") {
    SolidScene scene;
    scene.insert(floor_block());
    RollingBody body = rider_at(without_friction(), {0, 0, 1}, {}, 0.6f, {4, 0, 0});
    run(body, scene, holding(0.6f), 120);
    CHECK(body.state().wheels_touching() == 4);
    CHECK(body.state().forward_speed() == doctest::Approx(4).epsilon(0.01));
    CHECK(std::abs(body.state().velocity.z) < 1e-3f);
    CHECK(body.state().pose().position.z == doctest::Approx(wheel_radius).epsilon(0.02));
}

TEST_CASE("a smooth foot of a curve keeps the speed and a sharp foot of a ramp costs the part into it") {
    const float climb = 0.5f, angle = 0.4f;
    const auto top_speed = [&](Solid ramp) {
        SolidScene scene;
        scene.insert(floor_block());
        scene.insert(std::move(ramp));
        RollingSettings settings = without_friction();
        settings.wheelbase = 0.1f;
        settings.inertia = {0.05f, 0.05f, 0.05f};
        settings.weight_radius = 0.05f;
        RollingBody body = rider_at(settings, {-1, 0, wheel_radius}, {}, 0.1f, {5, 0, 0});
        for (int i = 0; i < 240 && body.state().pose().position.z < climb; ++i)
            body.step(scene, holding(0.1f), step);
        REQUIRE(body.state().pose().position.z >= climb);
        return std::sqrt(2 * (energy(body) - gravity * (0.1f + wheel_radius)));
    };
    const float smooth = top_speed(Solid{Curve{{.radius = 2, .height = 1, .width = 4, .arc = pi / 3}}});
    const float run_out = 3, rise = run_out * std::tan(angle);
    const float sharp =
        top_speed(Solid{Block{std::array{Vec3{0, -2, 0}, Vec3{run_out, -2, 0}, Vec3{run_out, 2, 0},
                                         Vec3{0, 2, 0}, Vec3{run_out, -2, rise}, Vec3{run_out, 2, rise}}}});
    CHECK(smooth == doctest::Approx(5).epsilon(0.01));
    CHECK(sharp < 5 * std::cos(angle) + 0.1f);
    CHECK(sharp > 3.5f);
}

TEST_CASE("a fast body never passes a wall or a rail, whatever the length of the step") {
    SolidScene scene;
    scene.insert(floor_block());
    scene.insert(Solid{box_block({0.02f, 60, 60}), Pose{{5, 0, 60}, {}}});
    scene.insert(tube_between({-5, -5, 0.05f}, {-5, 5, 0.05f}, 0.02f));
    for (const float seconds : {1.f / 120, 1.f / 30})
        for (const float speed : {3.f, 15.f, -15.f, 30.f}) {
            CAPTURE(seconds);
            CAPTURE(speed);
            RollingBody body = rider_at({}, {0, 0, wheel_radius}, {}, 0.6f, {speed, 0, 0});
            for (int i = 0; i < 240; ++i) {
                body.step(scene, holding(0.6f), seconds);
                REQUIRE(body.state().position.x < 5);
                for (std::size_t wheel = 0; wheel < RollingState::wheel_count; ++wheel) {
                    REQUIRE(body.wheel(wheel).x < 5);
                    if (body.wheel(wheel).z < 0.04f)
                        REQUIRE(body.wheel(wheel).x > -5);
                }
                if (speed < 0 && body.state().pose().position.x < -5)
                    break;
            }
        }
}

TEST_CASE("a weight thrown up lifts the body off the ground by what the legs gave it") {
    SolidScene scene;
    scene.insert(floor_block());
    RollingBody body = rider_at({}, {0, 0, wheel_radius}, {}, 0.55f, {4, 0, 0});
    RollingControls controls = holding(0.9f);
    controls.weight_speed = 5;
    controls.weight_acceleration = 45;
    float top = 0;
    int air = 0;
    for (int i = 0; i < 180; ++i) {
        body.step(scene, controls, step);
        top = std::max(top, body.state().pose().position.z);
        air += body.state().wheels_touching() == 0;
    }
    CHECK(top == doctest::Approx(0.7f).epsilon(0.05));
    CHECK(air > 60);
    CHECK(body.state().wheels_touching() == 4);
    CHECK(body.state().weight.z == doctest::Approx(0.9f).epsilon(1e-4));

    RollingBody slow = rider_at({}, {0, 0, wheel_radius}, {}, 0.55f, {4, 0, 0});
    controls.weight_speed = 0.5f;
    controls.weight_acceleration = 3;
    for (int i = 0; i < 180; ++i) {
        slow.step(scene, controls, step);
        REQUIRE(slow.state().wheels_touching() == 4);
    }
}

TEST_CASE("a push of a real foot gives about 15 kilometres per hour") {
    SolidScene scene;
    scene.insert(floor_block());
    RollingBody body = rider_at({}, {0, 0, wheel_radius}, {}, 0.6f);
    RollingControls controls;
    controls.push = 520;
    run(body, scene, controls, 72);
    CHECK(body.state().forward_speed() * 3.6f == doctest::Approx(15).epsilon(0.05));
    CHECK(body.state().wheels_touching() == 4);
    const Vec3 before = body.state().velocity;
    run(body, scene, {}, 12);
    CHECK(body.state().forward_speed() < before.x);
}

TEST_CASE("a weight that rises in the curve and sinks on the flat pumps a bowl") {
    SolidScene scene;
    scene.insert(Bowl{}.solid);
    RollingSettings settings = without_friction();
    settings.balance_help = 300;
    const auto turns = [&](float rise) {
        RollingBody body = Bowl::on_wall(settings, 0.5f, 0, 0.5f);
        RollingControls controls = holding(0.5f);
        controls.weight_speed = 1;
        controls.weight_acceleration = 8;
        float last = body.state().pose().position.z;
        std::vector<float> heights;
        bool climbing = false;
        while (heights.size() < 4) {
            const Vec3 place = body.state().pose().position;
            controls.weight.z = std::abs(place.x) > Bowl::flat ? 0.5f + rise : 0.5f;
            body.step(scene, controls, step);
            REQUIRE(!body.state().weight_contact);
            const float height = body.state().pose().position.z;
            if (climbing && height < last && last > 0.3f)
                heights.push_back(last);
            climbing = height > last;
            last = height;
        }
        return heights;
    };
    const auto still = turns(0), pumped = turns(0.1f);
    CHECK(still.back() == doctest::Approx(still.front()).epsilon(0.01));
    CHECK(pumped.back() > pumped.front() + 0.1f);
}

TEST_CASE("every wheel says whether it touches, what, and how hard") {
    SolidScene scene;
    const SolidHandle ground = scene.insert(floor_block());
    const SolidHandle curb = scene.insert(Solid{box_block({2, 1, 0.01f}), Pose{{0, 1.05f, 0.01f}, {}}});
    RollingBody body = rider_at({}, {0, 0, wheel_radius + 0.02f}, {}, 0.6f);
    run(body, scene, holding(0.6f), 120);
    const auto &state = body.state();
    REQUIRE(state.wheels_touching() == 4);
    for (const std::size_t left : {0u, 2u}) {
        CHECK(state.wheels[left]->solid == curb);
        CHECK(state.wheels[left]->point.z == doctest::Approx(0.02f).epsilon(0.02));
        CHECK(state.wheels[left + 1]->solid == ground);
        CHECK(std::abs(state.wheels[left + 1]->point.z) < 1e-3f);
        CHECK(state.wheels[left]->normal.z > 0.99f);
    }
    CHECK(load_of(state) == doctest::Approx(75 * gravity).epsilon(0.02));
    CHECK(!state.weight_contact);
    CHECK_THROWS_AS(body.wheel(4), std::out_of_range);

    RollingBody high = rider_at({}, {0, 0, 3}, {}, 0.6f);
    high.step(scene, holding(0.6f), step);
    CHECK(high.state().wheels_touching() == 0);
}

TEST_CASE("a leaning body puts more load on the wheels of that side, and all of it together is its weight") {
    SolidScene scene;
    scene.insert(floor_block());
    RollingSettings settings = without_friction();
    settings.balance_help = 300;
    RollingBody body = rider_at(settings, {0, 0, wheel_radius}, {}, 0.6f, {1, 0, 0});
    RollingControls controls = holding(0.6f);
    controls.lean = 0.1f;
    run(body, scene, controls, 120);
    const auto &wheels = body.state().wheels;
    REQUIRE(body.state().wheels_touching() == 4);
    CHECK(wheels[0]->load != doctest::Approx(wheels[1]->load));
    for (const auto &wheel : wheels)
        CHECK(wheel->load >= 0);
    CHECK(load_of(body.state()) == doctest::Approx(75 * gravity).epsilon(0.02));
}

TEST_CASE("a body that falls over lies on the ground with its weight and comes to rest") {
    SolidScene scene;
    scene.insert(floor_block());
    RollingBody body = rider_at({}, {0, 0, 0.5f}, rotation_about({1, 0, 0}, 1.2f), 0.8f, {2, 0, 0});
    run(body, scene, holding(0.8f), 600);
    const auto &state = body.state();
    REQUIRE(state.weight_contact);
    CHECK(state.weight_contact->load > 0);
    CHECK(state.position.z == doctest::Approx(body.settings().weight_radius).epsilon(0.01));
    CHECK(length(state.velocity) < 0.05f);
}

TEST_CASE("a turn in the air reaches its rate within its torque, and nothing else turns a body there") {
    const SolidScene empty;
    RollingBody still = rider_at(without_friction(), {0, 0, 10}, {}, 0.6f);
    run(still, empty, holding(0.6f), 60);
    CHECK(still.state().rotation == Quaternion{});

    RollingBody body = rider_at(without_friction(), {0, 0, 10}, {}, 0.6f);
    RollingControls controls = holding(0.6f);
    controls.spin.z = 5;
    body.step(empty, controls, step);
    const auto &settings = body.settings();
    CHECK(body.state().angular_velocity.z ==
          doctest::Approx(settings.spin_torque / settings.inertia.z * step).epsilon(1e-3));
    run(body, empty, controls, 60);
    CHECK(body.state().angular_velocity.z == doctest::Approx(5).epsilon(1e-3));
    controls.spin = {};
    run(body, empty, controls, 60);
    CHECK(body.state().angular_velocity.z == doctest::Approx(5).epsilon(1e-3));
}

TEST_CASE("a free tumble keeps its energy and its turning momentum") {
    const SolidScene empty;
    RollingState state = rolling_state_at({{0, 0, 5}, {}}, {0, 0, 0.6f});
    state.angular_velocity = {3, 0.2f, 4};
    RollingSettings settings = without_friction();
    settings.gravity = {};
    RollingBody body{settings, state};
    const auto momentum = [&] {
        const Vec3 turn = rotated(body.state().angular_velocity, conjugate(body.state().rotation));
        return rotated(
            {turn.x * settings.inertia.x, turn.y * settings.inertia.y, turn.z * settings.inertia.z},
            body.state().rotation);
    };
    const Vec3 before = momentum();
    const float start = energy(body) - gravity * body.state().position.z;
    run(body, empty, holding(0.6f), 600);
    CHECK(length(momentum() - before) < 1e-3f * length(before));
    CHECK(energy(body) - gravity * body.state().position.z == doctest::Approx(start).epsilon(0.01));
}

TEST_CASE("help turns a body toward its landing, and at zero it does nothing at all") {
    const Quaternion slope = rotation_about({0, 1, 0}, 0.4f);
    SolidScene scene;
    scene.insert(Solid{box_block({40, 40, 0.5f}), Pose{rotated({0, 0, -0.5f}, slope), slope}});
    const auto fall = [&](float help, float sight) {
        RollingSettings settings;
        settings.landing_help = help;
        settings.landing_sight = sight;
        RollingBody body = rider_at(settings, {0, 0, 1.5f}, yawed(0.4f), 0.6f, {4, 0, 1});
        while (body.state().wheels_touching() == 0 && !body.state().weight_contact)
            body.step(scene, holding(0.6f), step);
        return body.state();
    };
    const RollingState strict = fall(0, 0.8f), helped = fall(150, 0.8f);
    const Vec3 normal = rotated({0, 0, 1}, slope), course = rotated({1, 0, 0}, slope);
    CHECK(strict == fall(0, 0.1f));
    CHECK(dot(strict.up(), normal) < 0.93f);
    CHECK(dot(helped.up(), normal) > 0.99f);
    CHECK(std::abs(dot(helped.forward(), course)) > 0.98f);
}

namespace {

constexpr float same_path = 1e-3f;

struct Flights {
    int turned{};
    float height{}, aside{};
};

float angle_between(Quaternion a, Quaternion b) {
    return 2 * std::acos(std::min(1.f, std::abs(dot(a, b))));
}

struct FlightWatch {
    Flights seen;
    std::optional<RollingBody> strict;
    bool turned{};

    void step(RollingBody &body, const SolidScene &scene, const RollingControls &controls, float seconds) {
        const bool flying = body.state().wheels_touching() == 0;
        if (!flying)
            strict.reset();
        else if (!strict) {
            RollingSettings settings = body.settings();
            settings.landing_help = 0;
            strict.emplace(settings, body.state());
        }
        const float before = energy(body);
        body.step(scene, controls, seconds);
        if (!strict)
            return;
        strict->step(scene, controls, seconds);
        const auto free = [](const RollingState &state) {
            return state.wheels_touching() == 0 && !state.weight_contact;
        };
        if (!free(body.state()) || !free(strict->state())) {
            strict.reset();
            return;
        }
        seen.height = std::max(seen.height, (energy(body) - before) / gravity);
        const float aside = length(body.state().position - strict->state().position);
        seen.aside = std::max(seen.aside, aside);
        turned = turned ||
                 (aside < same_path && angle_between(body.state().rotation, strict->state().rotation) > 0.3f);
    }
    void end() {
        seen.turned += turned;
        turned = false;
        strict.reset();
    }
};

}

TEST_CASE("landing help turns a body on its way out of a quarter pipe and gives it no height") {
    SolidScene scene;
    scene.insert(floor_block());
    scene.insert(Solid{Curve{{.radius = 2, .height = 1.6f, .width = 20, .arc = arc_to_height(2.f, 1.6f)}},
                       Pose{{2, 0, 0}, {}}});
    for (const bool all : {false, true})
        for (const float seconds : {1.f / 60, 1.f / 120}) {
            CAPTURE(all);
            CAPTURE(seconds);
            RollingSettings settings = without_friction();
            settings.landing_help = 500;
            if (all) {
                settings.balance_help = 400;
                settings.settle_help = 1000;
            }
            std::mt19937 random{763};
            FlightWatch watch;
            float most = 0;
            for (int ride = 0; ride < 30; ++ride) {
                const float speed = uniform_between(random, 6, 9), yaw = uniform_between(random, -0.6f, 0.6f);
                RollingBody body = rider_at(settings, {0, 0, wheel_radius}, yawed(yaw), 0.6f,
                                            rotated({speed, 0, 0}, yawed(yaw)));
                const float first = energy(body);
                for (float time = 0; time < 2 && !body.state().weight_contact; time += seconds) {
                    watch.step(body, scene, holding(0.6f), seconds);
                    most = std::max(most, energy(body) - first);
                }
                watch.end();
            }
            REQUIRE(watch.seen.turned >= 20);
            CHECK(most / gravity < 0.01f);
        }
}

TEST_CASE("a helped body out of a quarter pipe with a deck behind it comes down on its wheels") {
    struct Pipe {
        float radius, height, slowest;
    };
    constexpr int rides = 100;
    for (const Pipe pipe : {Pipe{1.5f, 1.2f, 5}, Pipe{2, 1.6f, 6}, Pipe{2, 1.9f, 6.5f}}) {
        const float arc = arc_to_height(pipe.radius, pipe.height);
        const float lip = 2 + pipe.radius * kinetra::sin(arc);
        SolidScene scene;
        scene.insert(floor_block());
        scene.insert(Solid{Curve{{.radius = pipe.radius, .height = pipe.height, .width = 20, .arc = arc}},
                           Pose{{2, 0, 0}, {}}});
        scene.insert(Solid{box_block({3, 10, pipe.height / 2}), Pose{{lip + 3, 0, pipe.height / 2}, {}}});
        for (const int rate : {60, 120}) {
            CAPTURE(pipe.height);
            CAPTURE(rate);
            RollingSettings settings;
            settings.balance_help = 400;
            settings.settle_help = 1000;
            settings.landing_help = 500;
            std::mt19937 random{786};
            int landed = 0, fell = 0;
            for (int ride = 0; ride < rides; ++ride) {
                const float speed = uniform_between(random, pipe.slowest, 8.5f);
                const float yaw = uniform_between(random, -0.6f, 0.6f);
                RollingBody body = rider_at(settings, {0, 0, wheel_radius}, yawed(yaw), 0.6f,
                                            rotated({speed, 0, 0}, yawed(yaw)));
                const auto advance = [&] {
                    body.step(scene, holding(0.6f), 1.f / static_cast<float>(rate));
                    return body.state().wheels_touching() == 0 && !body.state().weight_contact;
                };
                int flown = 0;
                for (int i = 0; i < 4 * rate; ++i) {
                    if (advance())
                        ++flown;
                    else if (flown >= rate / 6)
                        break;
                    else
                        flown = 0;
                }
                if (flown < rate / 6)
                    continue;
                ++landed;
                for (int i = 0; i < rate && !body.state().weight_contact; ++i)
                    advance();
                fell += body.state().weight_contact.has_value();
            }
            REQUIRE(landed >= rides * 3 / 4);
            CHECK(fell <= landed / 20);
        }
    }
}

TEST_CASE("landing help levels a body over an edge at the pace of its fall and not at once") {
    SolidScene scene;
    scene.insert(floor_block());
    scene.insert(Solid{box_block({1.5f, 1.5f, 0.15f}), Pose{{0, 0, 0.15f}, {}}});
    for (const float seconds : {1.f / 60, 1.f / 120})
        for (const float gap : {0.003f, 0.01f})
            for (const float tilt : {0.02f, 0.04f, 0.06f}) {
                CAPTURE(seconds);
                CAPTURE(gap);
                CAPTURE(tilt);
                const auto tilt_after = [&](float help) {
                    RollingSettings settings;
                    settings.landing_help = help;
                    RollingState state = rolling_state_at(
                        {{1.42f, 0, 0.3f + wheel_radius + gap}, rotation_about({0, 1, 0}, tilt)},
                        {0, 0, 0.6f});
                    state.velocity = {2.5f, 0, -0.05f};
                    RollingBody body{settings, state};
                    body.step(scene, holding(0.6f), seconds);
                    const Vec3 up = body.state().up();
                    return kinetra::atan2(up.x, up.z);
                };
                const float rate = (tilt_after(0) - tilt_after(500)) / (tilt * seconds);
                CHECK(rate > 8);
                CHECK(rate < 16);
            }
}

TEST_CASE("a helped body that leans back when its nose drops rolls off a low ledge") {
    constexpr int headings = 20;
    const auto falls = [](float height) {
        SolidScene scene;
        scene.insert(floor_block());
        scene.insert(Solid{box_block({1.5f, 0.3f, height / 2}), Pose{{0, 0, height / 2}, {}}});
        RollingSettings settings;
        settings.balance_help = 400;
        settings.settle_help = 1000;
        settings.landing_help = 500;
        int rides = 0, dropped = 0, fell = 0;
        for (const int rate : {60, 120})
            for (int pace = 0; pace < 12; ++pace)
                for (int heading = 0; heading < headings; ++heading) {
                    const float speed = 1 + 0.2f * static_cast<float>(pace);
                    const Quaternion ahead = yawed(2 * pi * (static_cast<float>(heading) + 0.5f) / headings);
                    RollingBody body = rider_at(settings, {0, 0, height + wheel_radius}, ahead, 0.6f,
                                                rotated({speed, 0, 0}, ahead));
                    bool nose_down = false;
                    for (int i = 0; i < 3 * rate && !body.state().weight_contact; ++i) {
                        const auto &wheels = body.state().wheels;
                        RollingControls controls = holding(0.6f);
                        controls.weight_speed = 1.2f;
                        controls.weight_acceleration = 8;
                        const bool one_axle = (wheels[0] || wheels[1]) != (wheels[2] || wheels[3]);
                        if ((one_axle || body.state().board_contact) && body.state().forward().z < -0.1f) {
                            controls.weight = {-0.3f, 0, 0.42f};
                            nose_down = true;
                        }
                        body.step(scene, controls, 1.f / static_cast<float>(rate));
                    }
                    ++rides;
                    dropped += nose_down;
                    fell += body.state().weight_contact.has_value();
                }
        REQUIRE(dropped > rides * 3 / 4);
        return static_cast<float>(fell) / static_cast<float>(rides);
    };
    CHECK(falls(0.3f) < 0.02f);
    CHECK(falls(0.35f) < 0.65f);
}

TEST_CASE("landing help brings a tumbling body to its wheels with no more energy, however large its limit") {
    const Quaternion slope = rotation_about({0, 1, 0}, 0.4f);
    const Vec3 normal = rotated({0, 0, 1}, slope);
    SolidScene scene;
    scene.insert(Solid{box_block({40, 40, 0.5f}), Pose{rotated({0, 0, -0.5f}, slope), slope}});
    for (const float help : {150.f, 500.f, 1e4f, 1e6f}) {
        CAPTURE(help);
        RollingSettings settings = without_friction();
        settings.landing_help = help;
        std::mt19937 random{31};
        FlightWatch watch;
        int level = 0;
        for (int fall = 0; fall < 40; ++fall) {
            const Vec3 axis = random_vector(random, {-1, -1, -1}, {1, 1, 1});
            const float tilt = uniform_between(random, -1, 1), yaw = uniform_between(random, -pi, pi);
            RollingState state =
                rolling_state_at({{0, 0, 2.5f}, rotation_about(axis, tilt) * yawed(yaw)}, {0, 0, 0.6f});
            state.velocity = random_vector(random, {-3, -3, 0}, {3, 3, 3});
            state.angular_velocity = random_vector(random, {-10, -10, -10}, {10, 10, 10});
            RollingBody body{settings, state};
            while (body.state().wheels_touching() == 0 && !body.state().weight_contact)
                watch.step(body, scene, holding(0.6f), step);
            level += dot(body.state().up(), normal) > 0.98f;
            watch.end();
        }
        REQUIRE(watch.seen.turned >= 35);
        CHECK(level >= 38);
        CHECK(watch.seen.height < 0.001f);
        CHECK(watch.seen.aside < same_path);
    }
}

TEST_CASE("a turn asked for in the air keeps its rate while landing help levels the body") {
    SolidScene scene;
    scene.insert(floor_block());
    RollingSettings settings = without_friction();
    settings.landing_help = 500;
    RollingBody body = rider_at(settings, {0, 0, 2}, rotation_about({1, 0, 0}, 0.8f), 0.6f, {3, 0, 2});
    RollingControls controls = holding(0.6f);
    controls.spin.z = 5;
    run(body, scene, controls, 60);
    const RollingState &state = body.state();
    REQUIRE(state.wheels_touching() == 0);
    CHECK(rotated(state.angular_velocity, conjugate(state.rotation)).z == doctest::Approx(5).epsilon(0.01));
    CHECK(state.up().z > 0.99f);
}

TEST_CASE("balance help holds a standing body up, and without it the body falls over") {
    SolidScene scene;
    scene.insert(floor_block());
    const auto stand = [&](float help) {
        RollingSettings settings;
        settings.balance_help = help;
        RollingState state =
            rolling_state_at({{0, 0, wheel_radius}, rotation_about({1, 0, 0}, 0.25f)}, {0, 0, 0.9f});
        state.axle_lean = {-0.25f, -0.25f};
        RollingBody body{settings, state};
        run(body, scene, holding(0.9f), 360);
        return body.state();
    };
    CHECK(stand(300).up().z > 0.99f);
    CHECK(stand(0).weight_contact);
}

TEST_CASE("settling brings a lifted axle down on a ramp, where a strict body pitches over") {
    const float angle = 0.52f;
    const Quaternion slope = rotation_about({0, 1, 0}, -angle);
    SolidScene scene;
    scene.insert(floor_block());
    scene.insert(Solid{box_block({4, 4, 0.5f}), Pose{rotated({4, 0, -0.5f}, slope), slope}});
    const auto climb = [&](float help, float way) {
        RollingSettings settings;
        settings.balance_help = 400;
        settings.settle_help = help;
        const Quaternion facing = way > 0 ? Quaternion{} : yawed(pi);
        RollingBody body = rider_at(settings, {-1, 0, wheel_radius}, facing, 0.6f, {4, 0, 0});
        for (int i = 0; i < 90 && !body.state().weight_contact; ++i)
            body.step(scene, holding(0.6f), step);
        return body.state();
    };
    const Vec3 normal = rotated({0, 0, 1}, slope);
    for (const float way : {1.f, -1.f}) {
        CAPTURE(way);
        CHECK(climb(0, way).weight_contact);
        const RollingState settled = climb(1000, way);
        CHECK_FALSE(settled.weight_contact);
        CHECK(settled.wheels_touching() == RollingState::wheel_count);
        CHECK(dot(settled.up(), normal) > 0.999f);
    }
}

TEST_CASE("settling lifts nobody: a body in a bowl comes back no higher than it started") {
    const Bowl bowl;
    SolidScene scene;
    scene.insert(bowl.solid);
    RollingSettings settings = without_friction();
    settings.balance_help = 300;
    settings.settle_help = 1000;
    for (const float height : {1.f, 1.4f, 1.6f}) {
        CAPTURE(height);
        RollingBody body = Bowl::on_wall(settings, height, 0, 0.5f);
        const float start = energy(body);
        float most = start;
        for (int i = 0; i < 1800; ++i) {
            body.step(scene, holding(0.5f), step);
            most = std::max(most, energy(body));
        }
        CHECK((most - start) / gravity < 0.02f);
    }
}

TEST_CASE("settling changes nothing with both axles down or no ground within a wheelbase below") {
    SolidScene flat, lip;
    flat.insert(floor_block());
    lip.insert(Solid{box_block({5, 5, 0.5f}), Pose{{-5, 0, -0.5f}, {}}});
    const auto ride = [](const SolidScene &scene, float help, float along, Vec3 velocity, int steps) {
        RollingSettings settings;
        settings.balance_help = 400;
        settings.settle_help = help;
        RollingBody body = rider_at(settings, {along, 0, wheel_radius}, {}, 0.6f, velocity);
        run(body, scene, holding(0.6f), steps);
        return body.state();
    };
    for (const Vec3 velocity : {Vec3{0, 2, 0}, Vec3{0, 9, 0}, Vec3{4, 4, 0}}) {
        CAPTURE(velocity.y);
        CHECK(ride(flat, 1000, 0, velocity, 60) == ride(flat, 0, 0, velocity, 60));
    }
    const RollingState over = ride(lip, 1000, 0.1f, {2, 0, 0}, 5);
    CHECK(over.wheels_touching() == 2);
    CHECK(over == ride(lip, 0, 0.1f, {2, 0, 0}, 5));
    const auto fall = [&](float help) {
        RollingSettings settings;
        settings.settle_help = help;
        RollingBody body =
            rider_at(settings, {0, 0, wheel_radius + 0.2f}, rotation_about({0, 1, 0}, 0.1f), 0.6f, {});
        run(body, flat, holding(0.6f), 15);
        return body.state();
    };
    CHECK(fall(1000).wheels_touching() == 0);
    CHECK(fall(1000) == fall(0));
}

TEST_CASE("a slow body on one axle settles with no more work than its ride holds") {
    SolidScene scene;
    scene.insert(floor_block());
    for (const float help : {1000.f, 1e6f})
        for (const float tilt : {-0.6f, -0.3f, 0.3f, 0.6f})
            for (const float speed : {0.f, 0.3f, 1.f}) {
                CAPTURE(help);
                CAPTURE(tilt);
                CAPTURE(speed);
                RollingSettings settings;
                settings.lean_rate = 0;
                settings.settle_help = help;
                const float height = wheel_radius + settings.wheelbase / 2 * std::abs(kinetra::sin(tilt));
                RollingBody body =
                    rider_at(settings, {0, 0, height}, rotation_about({0, 1, 0}, tilt), 0.6f, {speed, 0, 0});
                const float first = energy(body);
                float most = first;
                for (int i = 0; i < 240 && !body.state().weight_contact; ++i) {
                    body.step(scene, holding(0.6f), step);
                    most = std::max(most, energy(body));
                }
                CHECK((most - first) / gravity < 0.01f);
            }
}

TEST_CASE("settling adds no height on a ramp from any side, however large its limit") {
    const float angle = 0.52f;
    const Quaternion slope = rotation_about({0, 1, 0}, -angle);
    SolidScene scene;
    scene.insert(floor_block());
    scene.insert(Solid{box_block({4, 20, 0.5f}), Pose{rotated({4, 0, -0.5f}, slope), slope}});
    for (const float help : {1000.f, 1e4f, 1e6f}) {
        CAPTURE(help);
        RollingSettings settings;
        settings.settle_help = help;
        std::mt19937 random{12};
        float most = 0;
        for (int ride = 0; ride < 40; ++ride) {
            const float yaw = uniform_between(random, -3.1f, 3.1f);
            const float speed = uniform_between(random, 1, 7);
            RollingBody body = rider_at(settings, {-1.5f, 0, wheel_radius}, yawed(yaw), 0.6f, {speed, 0, 0});
            const float first = energy(body);
            for (int i = 0; i < 240 && !body.state().weight_contact; ++i) {
                body.step(scene, holding(0.6f), step);
                most = std::max(most, energy(body) - first);
            }
        }
        CHECK(most / gravity < 0.02f);
    }
}

TEST_CASE("a helped body never moves slower than it reports for more than a moment") {
    const float angle = 0.52f;
    const Quaternion slope = rotation_about({0, 1, 0}, -angle);
    SolidScene scene;
    scene.insert(floor_block());
    scene.insert(Solid{box_block({4, 20, 0.5f}), Pose{rotated({4, 0, -0.5f}, slope), slope}});
    RollingSettings settings;
    settings.balance_help = 400;
    settings.settle_help = 1000;
    settings.landing_help = 500;
    std::mt19937 random{14};
    int longest = 0;
    for (int ride = 0; ride < 50; ++ride) {
        const float x = uniform_between(random, -2, -0.5f), yaw = uniform_between(random, -1.5f, 1.5f);
        const float speed = uniform_between(random, 2, 7);
        const float back = ride % 2 == 1 ? pi : 0;
        RollingBody body = rider_at(settings, {x, 0, wheel_radius}, yawed(yaw + back), 0.6f,
                                    rotated({speed, 0, 0}, yawed(yaw)));
        int slow = 0;
        for (int i = 0; i < 240 && !body.state().weight_contact; ++i) {
            const RollingState before = body.state();
            body.step(scene, holding(0.6f), step);
            const float moved = length(body.state().position - before.position) / step;
            const float least = std::min(length(before.velocity), length(body.state().velocity));
            slow = least > 1 && moved < 0.75f * least ? slow + 1 : 0;
            longest = std::max(longest, slow);
        }
    }
    CHECK(longest < 5);
}

TEST_CASE("a body slides along an edge until its end, slowed by the edge") {
    SolidScene scene;
    scene.insert(floor_block());
    const SolidHandle rail = scene.insert(tube_between({0, 0, 0.4f}, {3, 0, 0.4f}, 0.03f));
    RollingSettings settings;
    settings.balance_help = 300;
    settings.air_drag = 0;
    RollingBody body = rider_at(settings, {0.4f, 0.05f, 0.5f}, yawed(0.1f), 0.6f, {4, 0, 0});
    RollingControls controls = holding(0.6f);
    controls.slide = true;
    run(body, scene, controls, 30);
    REQUIRE(body.state().slides[0]);
    REQUIRE(body.state().slides[1]);
    CHECK(body.state().slides[0]->solid == rail);
    CHECK(body.state().slides[0]->along - body.state().slides[1]->along ==
          doctest::Approx(settings.wheelbase).epsilon(0.02));
    const float before = body.state().velocity.x;
    run(body, scene, controls, 24);
    REQUIRE(body.state().sliding());
    CHECK(std::abs(body.state().pose().position.y) < 0.01f);
    CHECK(body.state().pose().position.z == doctest::Approx(0.43f + wheel_radius).epsilon(0.01));
    CHECK(before - body.state().velocity.x ==
          doctest::Approx(settings.slide_grip * gravity * 0.2f).epsilon(0.05));
    run(body, scene, controls, 120);
    CHECK(!body.state().sliding());
    CHECK(body.state().pose().position.x > 3);
    CHECK(body.state().wheels_touching() == 4);
}

TEST_CASE("a slide starts only close to an edge, at a small angle and when asked, and a jump ends it") {
    SolidScene scene;
    const std::array pairs{Block::CornerPair{6, 7}};
    scene.insert(Solid{Block{box_block({3, 0.4f, 0.2f}).corners(), pairs}, Pose{{3, 0, 0.2f}, {}}});
    scene.insert(floor_block());
    const auto slides = [&](float aside, float turned, bool asked) {
        RollingBody body = rider_at({}, {1, 0.4f + aside, 0.45f}, yawed(turned), 0.6f, {3, 0, 0});
        RollingControls controls = holding(0.6f);
        controls.slide = asked;
        body.step(scene, controls, step);
        return body.state().sliding();
    };
    CHECK(slides(0.02f, 0, true));
    CHECK(slides(0.02f, pi, true));
    CHECK(!slides(0.02f, 0, false));
    CHECK(!slides(0.2f, 0, true));
    CHECK(!slides(0, 0.8f, true));

    RollingSettings settings;
    settings.balance_help = 300;
    RollingBody body = rider_at(settings, {1, 0.4f, 0.43f}, {}, 0.55f, {4, 0, 0});
    RollingControls controls = holding(0.55f);
    controls.slide = true;
    run(body, scene, controls, 24);
    REQUIRE(body.state().sliding());
    controls = holding(0.9f);
    controls.slide = true;
    controls.weight_speed = 5;
    controls.weight_acceleration = 45;
    run(body, scene, controls, 36);
    CHECK(!body.state().sliding());
    CHECK(body.state().pose().position.z > 0.7f);
}

Solid ledge(float half_width) {
    const std::array pairs{Block::CornerPair{4, 5}, Block::CornerPair{6, 7}};
    return Solid{Block{box_block({6, half_width, 0.2f}).corners(), pairs}, Pose{{0, 0, 0.5f}, {}}};
}

int steps_slid(RollingBody &body, const Solid &solid, float lean, int steps) {
    SolidScene scene;
    scene.insert(solid);
    RollingControls controls = holding(0.6f);
    controls.slide = true;
    controls.lean = lean;
    int slid = 0;
    for (int i = 0; i < steps; ++i) {
        body.step(scene, controls, step);
        slid += body.state().sliding();
    }
    return slid;
}

TEST_CASE("a body that lands on a square rail slides, also when it is turned or off the middle") {
    for (const float half_width : {0.025f, 0.04f})
        for (const float turned : {-0.4f, -0.05f, 0.f, 0.01f, 0.05f, 0.2f, 0.4f})
            for (const float aside : {0.f, 0.01f}) {
                CAPTURE(half_width);
                CAPTURE(turned);
                CAPTURE(aside);
                RollingBody body = rider_at(with_help(), {-3, aside, 0.82f}, yawed(turned), 0.6f, {4, 0, 0});
                CHECK(steps_slid(body, ledge(half_width), 0, 90) > 75);
                CHECK(body.state().sliding());
                CHECK(body.state().velocity.x > 2.5f);
            }
}

TEST_CASE("a lean to either side neither brakes nor ends a slide on the edge of a block") {
    for (const float side : {-1.f, 1.f})
        for (const float lean : {-0.3f, -0.1f, -0.03f, 0.f, 0.03f, 0.1f, 0.3f}) {
            CAPTURE(side);
            CAPTURE(lean);
            RollingBody body = rider_at(with_help(), {-3, side, 0.7f + wheel_radius}, {}, 0.6f, {5, 0, 0});
            CHECK(steps_slid(body, ledge(1), lean, 60) == 60);
            CHECK(body.state().velocity.x > 4.1f);
            CHECK(std::abs(body.state().pose().position.z - 0.7f - wheel_radius) < 0.01f);
        }
}

TEST_CASE("a body on its side or upside down catches no edge") {
    for (const float roll : {1.2f, 2.4f, pi}) {
        CAPTURE(roll);
        RollingBody body = rider_at({}, {-5, 0, 1.1f}, rotation_about({1, 0, 0}, roll), 0.6f, {4, 0, -1});
        CHECK(steps_slid(body, tube_between({-9, 0, 1}, {9, 0, 1}, 0.03f), 0, 200) == 0);
    }
}

TEST_CASE("a slide on a solid that is gone ends") {
    SolidScene scene;
    const SolidHandle rail = scene.insert(tube_between({0, 0, 0.4f}, {6, 0, 0.4f}, 0.03f));
    RollingBody body = rider_at({}, {1, 0, 0.46f}, {}, 0.6f, {3, 0, 0});
    RollingControls controls = holding(0.6f);
    controls.slide = true;
    run(body, scene, controls, 12);
    REQUIRE(body.state().sliding());
    scene.remove(rail);
    body.step(scene, controls, step);
    CHECK(!body.state().sliding());
}

TEST_CASE("a ride forward and one backward are the same ride") {
    SolidScene scene;
    scene.insert(floor_block());
    RollingSettings settings;
    settings.balance_help = 300;
    RollingBody ahead = rider_at(settings, {0, 0, wheel_radius}, {}, 0.6f, {3, 0, 0});
    RollingBody back = rider_at(settings, {0, 0, wheel_radius}, yawed(pi), 0.6f, {3, 0, 0});
    RollingControls left = holding(0.6f), right = holding(0.6f);
    left.lean = 0.2f;
    right.lean = -0.2f;
    run(ahead, scene, left, 240);
    run(back, scene, right, 240);
    CHECK(length(ahead.state().position - back.state().position) < 0.02f);
    CHECK(back.state().forward_speed() == doctest::Approx(-ahead.state().forward_speed()).epsilon(1e-3));
}

TEST_CASE("a stored state goes on exactly as the ride it was taken from") {
    const SolidScene scene = scene_of(park());
    std::mt19937 random{97};
    for (int ride = 0; ride < 12; ++ride) {
        CAPTURE(ride);
        RollingBody first = random_rider(random);
        std::vector<RollingControls> script;
        for (int i = 0; i < 8; ++i)
            script.push_back(random_controls(random));
        for (std::size_t i = 0; i < 120; ++i)
            first.step(scene, script[i / 30], step);
        std::stringstream text;
        first.state().store(text);
        const RollingState taken = RollingState::restored(text);
        REQUIRE(taken == first.state());
        REQUIRE(taken.fingerprint() == first.state().fingerprint());
        RollingBody second{first.settings(), taken};
        for (std::size_t i = 120; i < 240; ++i) {
            first.step(scene, script[i / 30], step);
            second.step(scene, script[i / 30], step);
            REQUIRE(first.state() == second.state());
        }
    }
}

TEST_CASE("a stored state that is cut off or not finite is refused") {
    std::stringstream text;
    RollingState{}.store(text);
    const std::string whole = text.str();
    std::stringstream cut{whole.substr(0, whole.size() / 2)};
    CHECK_THROWS_AS(RollingState::restored(cut), std::runtime_error);
    RollingState broken;
    broken.velocity.x = std::numeric_limits<float>::quiet_NaN();
    CHECK_THROWS_AS(RollingBody(RollingSettings{}, broken), std::invalid_argument);
    RollingState turnless, pulled;
    turnless.rotation = {0, 0, 0, 0};
    pulled.wheels[2] = RollingContact{.load = -1};
    for (const auto &state : {turnless, pulled}) {
        std::stringstream stored;
        state.store(stored);
        CHECK_THROWS_AS(RollingState::restored(stored), std::runtime_error);
        CHECK_THROWS_AS(RollingBody(RollingSettings{}, state), std::invalid_argument);
    }
}

TEST_CASE("a fingerprint covers every part of a state") {
    const RollingState plain;
    std::vector<RollingState> changed(9);
    changed[0].position.x = 1;
    changed[1].rotation = yawed(0.1f);
    changed[2].velocity.y = 1;
    changed[3].angular_velocity.z = 1;
    changed[4].weight.z = 1;
    changed[5].weight_velocity.z = 1;
    changed[6].axle_lean[1] = 1;
    changed[7].wheels[3] = RollingContact{};
    changed[8].slides[1] = SlideHold{};
    for (const auto &state : changed)
        CHECK(state.fingerprint() != plain.fingerprint());
}

TEST_CASE("wrong settings, controls and steps are refused") {
    const SolidScene scene;
    const auto refused = [](auto change) {
        RollingSettings settings;
        change(settings);
        CHECK_THROWS_AS(RollingBody{settings}, std::invalid_argument);
    };
    refused([](RollingSettings &s) { s.mass = 0; });
    refused([](RollingSettings &s) { s.inertia.y = -1; });
    refused([](RollingSettings &s) { s.settle_help = -1; });
    refused([](RollingSettings &s) { s.wheelbase = 0; });
    refused([](RollingSettings &s) { s.grip = -0.1f; });
    refused([](RollingSettings &s) { s.lean_limit = 1.2f; });
    refused([](RollingSettings &s) { s.gravity.z = std::numeric_limits<float>::infinity(); });
    RollingBody body{RollingSettings{}};
    const auto declined = [&](auto change) {
        RollingControls controls;
        change(controls);
        CHECK_THROWS_AS(body.step(scene, controls, step), std::invalid_argument);
    };
    declined([](RollingControls &c) { c.brake = 1.5f; });
    declined([](RollingControls &c) { c.push = std::numeric_limits<float>::quiet_NaN(); });
    declined([](RollingControls &c) { c.weight_speed = -1; });
    CHECK_THROWS_AS(body.step(scene, {}, 0), std::invalid_argument);
    CHECK(body.state() == RollingState{});
}

TEST_CASE("random rides stay finite and outside the concrete") {
    const Rides seen = ride_at_random(5, 100, 240);
    CHECK(seen.slides > 5);
    CHECK(seen.falls > 10);
    CHECK(seen.wheels > 25);
}

std::uint64_t ride_fingerprint(float settle_help) {
    const SolidScene scene = scene_of(park());
    std::mt19937 random{2026};
    Fingerprint hash;
    for (int ride = 0; ride < 20; ++ride) {
        RollingBody body = random_rider(random, settle_help);
        RollingControls controls;
        for (int i = 0; i < 240; ++i) {
            if (i % 30 == 0)
                controls = random_controls(random);
            body.step(scene, controls, step);
            hash.add(body.state().fingerprint());
        }
    }
    return hash.value();
}

TEST_CASE("one ride has one fingerprint on every platform") {
    CHECK(ride_fingerprint(0) == 11325844009915346829u);
    CHECK(ride_fingerprint(1000) == 18082144987473164368u);
}
