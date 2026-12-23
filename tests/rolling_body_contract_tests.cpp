#include <kinetra/simulation/rolling_body.h>

#include "rolling_rides.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <random>
#include <sstream>
#include <stdexcept>
#include <vector>

using namespace kinetra;
using namespace rolling_rides;

namespace {

constexpr float gravity = 9.81f;
constexpr float height = 0.6f;

RollingSettings without_drag() {
    RollingSettings settings;
    settings.rolling_drag = settings.air_drag = 0;
    return settings;
}

Solid slab(float left, float right) {
    const float half = (right - left) / 2;
    return Solid{box_block({half, 40, 0.5f}), Pose{{left + half, 0, -0.5f}, {}}};
}

SolidScene floor_scene() {
    return scene_of({slab(-40, 40)});
}

RollingBody rider(const RollingSettings &settings, Vec3 velocity, float weight_height = height) {
    return rider_at(settings, {0, 0, wheel_radius}, {}, weight_height, velocity);
}

void run(RollingBody &body, const SolidScene &scene, const RollingControls &controls, int steps) {
    for (int i = 0; i < steps; ++i)
        body.step(scene, controls, step);
}

void check_near(Vec3 value, Vec3 expected, float room) {
    CHECK(std::abs(value.x - expected.x) <= room);
    CHECK(std::abs(value.y - expected.y) <= room);
    CHECK(std::abs(value.z - expected.z) <= room);
}

Vec3 mirrored(Vec3 v) {
    return {v.x, -v.y, v.z};
}

Vec3 quarter_turned(Vec3 v) {
    return {-v.y, v.x, v.z};
}

SolidScene valley_and_ridge(const Pose &pose = {}) {
    const std::vector<float> across{-30, 30};
    SolidScene scene;
    scene.insert(Solid{Field{{.x = {-8, 0, 1.2f, 2.4f, 30}, .y = across, .bottom = -2},
                             {0, 0, 0.3f, 0, 0, 0, 0, 0.3f, 0, 0}},
                       pose});
    return scene;
}

RollingControls carving() {
    RollingControls controls;
    controls.lean = 0.25f;
    controls.push = 80;
    controls.weight = {0.02f, 0.03f, 0.65f};
    return controls;
}

struct Ball {
    Vec3 place{};
    float radius{};
};

constexpr std::size_t ball_count = RollingState::wheel_count + 1;

Ball ball(const RollingBody &body, std::size_t index) {
    if (index < RollingState::wheel_count)
        return {body.wheel(index), body.settings().wheel_radius};
    return {body.state().position, body.settings().weight_radius};
}

RollingBody flier(float speed) {
    RollingSettings settings = without_drag();
    settings.gravity = {};
    return rider_at(settings, {0, 0, 3}, {}, height, {speed, 0, 0});
}

Solid pebble(Vec3 place) {
    return Solid{box_block({0.002f, 0.002f, 0.002f}), Pose{place, {}}};
}

RollingState stepped(RollingBody body, const SolidScene &scene) {
    RollingControls controls;
    controls.weight = {0, 0, height};
    body.step(scene, controls, step);
    return body.state();
}

}

TEST_CASE("a ride to the left is the mirror image of the same ride to the right") {
    const SolidScene scene = floor_scene();
    RollingBody left = rider({}, {4, 0, 0}), right = left;
    RollingControls to_left = carving(), to_right = to_left;
    to_right.lean = -to_left.lean;
    to_right.weight.y = -to_left.weight.y;
    run(left, scene, to_left, 120);
    run(right, scene, to_right, 120);
    CHECK(left.state().position.y > 0.5f);
    check_near(right.state().position, mirrored(left.state().position), 0.002f);
    check_near(right.state().velocity, mirrored(left.state().velocity), 0.002f);
}

TEST_CASE("a ride does not depend on the direction or the place it happens in") {
    const SolidScene scene = floor_scene();
    RollingBody here = rider({}, {4, 0, 0});
    RollingBody there = rider_at({}, {8, -6, wheel_radius}, yawed(pi / 2), height, {0, 4, 0});
    run(here, scene, carving(), 120);
    run(there, scene, carving(), 120);
    check_near(there.state().position - Vec3{8, -6, 0}, quarter_turned(here.state().position), 0.002f);
    check_near(there.state().velocity, quarter_turned(here.state().velocity), 0.002f);
}

TEST_CASE("mass alone changes no ride when inertia, push and torque grow with it") {
    const SolidScene scene = floor_scene();
    RollingSettings light, heavy;
    light.balance_help = 200;
    heavy = light;
    heavy.mass *= 2;
    heavy.inertia = heavy.inertia * 2.f;
    heavy.balance_help *= 2;
    heavy.spin_torque *= 2;
    heavy.slide_hold *= 2;
    RollingControls light_push = carving(), heavy_push = light_push;
    heavy_push.push *= 2;
    heavy.air_drag = light.air_drag = 0;
    RollingBody one = rider(light, {4, 0, 0}), two = rider(heavy, {4, 0, 0});
    run(one, scene, light_push, 120);
    run(two, scene, heavy_push, 120);
    check_near(two.state().position, one.state().position, 0.002f);
    check_near(two.state().velocity, one.state().velocity, 0.002f);
}

TEST_CASE(
    "a leaning ride over creases is the same mirrored, turned with its ground, or with twice the mass") {
    RollingSettings light = without_drag();
    light.balance_help = 300;
    RollingSettings heavy = light;
    heavy.mass *= 2;
    heavy.inertia = heavy.inertia * 2.f;
    heavy.balance_help *= 2;
    const SolidScene scene = valley_and_ridge();
    const Quaternion quarter = yawed(pi / 2);
    const SolidScene turned_scene = valley_and_ridge(Pose{{}, quarter});
    for (const float speed : {3.f, 6.f, 9.f})
        for (const float heading : {0.2f, 0.5f, 0.8f})
            for (const float lean : {-0.3f, 0.3f}) {
                CAPTURE(speed);
                CAPTURE(heading);
                CAPTURE(lean);
                const Vec3 start{-0.6f, 0, wheel_radius}, velocity = rotated({speed, 0, 0}, yawed(heading));
                RollingControls controls;
                controls.weight = {0, 0, height};
                controls.lean = lean;
                RollingControls other_side = controls;
                other_side.lean = -lean;
                RollingBody ride = rider_at(light, start, yawed(heading), height, velocity);
                RollingBody mirror = rider_at(light, start, yawed(-heading), height, mirrored(velocity));
                RollingBody turned = rider_at(light, quarter_turned(start), quarter * yawed(heading), height,
                                              quarter_turned(velocity));
                RollingBody massive = rider_at(heavy, start, yawed(heading), height, velocity);
                run(ride, scene, controls, 60);
                run(mirror, scene, other_side, 60);
                run(turned, turned_scene, controls, 60);
                run(massive, scene, controls, 60);
                CHECK(ride.state().position.x > 0);
                check_near(mirror.state().position, mirrored(ride.state().position), 0.005f);
                check_near(turned.state().position, quarter_turned(ride.state().position), 0.005f);
                check_near(massive.state().position, ride.state().position, 0.005f);
            }
}

TEST_CASE("a seam between two level blocks costs no speed and lifts no wheel") {
    const SolidScene whole = floor_scene(), split = scene_of({slab(-40, 0.7f), slab(0.7f, 40)});
    for (const float speed : {0.5f, 3.f, 12.f}) {
        CAPTURE(speed);
        RollingBody on_whole = rider(without_drag(), {speed, 0, 0}), on_split = on_whole;
        const int steps = static_cast<int>(1.5f / speed / step) + 1;
        for (int i = 0; i < steps; ++i) {
            on_whole.step(whole, {}, step);
            on_split.step(split, {}, step);
            CHECK(on_split.state().wheels_touching() == 4);
        }
        CHECK(on_split.wheel(3).x > 0.7f);
        CHECK(on_split.state().velocity.x == doctest::Approx(speed).epsilon(0.001));
        check_near(on_split.state().position, on_whole.state().position, 0.001f);
    }
}

TEST_CASE("the lines inside a flat field cost no speed") {
    const SolidScene scene =
        scene_of({Solid{Field{{.x = even_lines(21, 0.4f), .y = even_lines(11, 0.4f), .bottom = -0.5f},
                              std::vector<float>(21 * 11, 0.f)}}});
    RollingBody body = rider_at(without_drag(), {1, 2.03f, wheel_radius}, {}, height, {3, 0.f, 0});
    run(body, scene, {}, 120);
    CHECK(body.state().wheels_touching() == 4);
    CHECK(body.state().velocity.x == doctest::Approx(3).epsilon(0.001));
    CHECK(body.state().velocity.z == doctest::Approx(0).epsilon(0.001));
}

TEST_CASE("a weight moved in the air leaves the path of the center of mass alone") {
    const SolidScene empty;
    RollingBody body = rider_at(without_drag(), {0, 0, 10}, {}, height, {3, 0, 2});
    RollingControls controls;
    controls.weight = {0.1f, -0.05f, 0.9f};
    controls.push = 500;
    controls.brake = 1;
    const Vec3 start = body.state().position;
    run(body, empty, controls, 60);
    const float time = 60 * step;
    check_near(body.state().velocity, {3, 0, 2 - gravity * time}, 0.001f);
    check_near(body.state().position, start + Vec3{3 * time, 0, 2 * time - gravity * time * time / 2}, 0.03f);
    check_near(body.state().weight, controls.weight, 0.001f);
    check_near(body.state().pose().position,
               body.state().position - rotated(controls.weight, body.state().rotation), 0.001f);
}

TEST_CASE("a weight keeps to its speed and its acceleration and stops at the place asked for") {
    const SolidScene empty;
    RollingControls controls;
    controls.weight = {0.1f, 0.f, 1.2f};
    controls.weight_speed = 1.5f;
    controls.weight_acceleration = 12;
    RollingBody body = rider_at({}, {0, 0, 10}, {}, height);
    float fastest = 0;
    for (int i = 0; i < 120; ++i) {
        const Vec3 weight = body.state().weight, speed = body.state().weight_velocity;
        body.step(empty, controls, step);
        const auto &state = body.state();
        fastest = std::max(fastest, length(state.weight_velocity));
        CHECK(length(state.weight_velocity) <= 1.5f * 1.001f);
        CHECK(length(state.weight - weight) <= 1.5f * step * 1.001f);
        CHECK(length(state.weight_velocity - speed) <= 12 * step * 1.01f);
        CHECK(state.weight.z <= 1.2f + 1.5f * step);
    }
    CHECK(fastest == doctest::Approx(1.5f).epsilon(0.01));
    check_near(body.state().weight, controls.weight, 0.0005f);
    CHECK(length(body.state().weight_velocity) == doctest::Approx(0).epsilon(0.001));
}

TEST_CASE("a brake stops a body within the distance of its grip and never sends it back") {
    const SolidScene scene = floor_scene();
    RollingSettings settings = without_drag();
    settings.brake_grip = 0.2f;
    settings.balance_help = 400;
    for (const float direction : {1.f, -1.f}) {
        CAPTURE(direction);
        RollingBody body = rider(settings, {3 * direction, 0, 0});
        RollingControls controls;
        controls.brake = 1;
        const float start = body.state().pose().position.x;
        for (int i = 0; i < 360; ++i) {
            body.step(scene, controls, step);
            CHECK(body.state().velocity.x * direction > -0.01f);
        }
        const float way = (body.state().pose().position.x - start) * direction;
        CHECK(way == doctest::Approx(9 / (2 * 0.2f * gravity)).epsilon(0.03));
        CHECK(length(body.state().velocity) < 0.01f);
    }
}

TEST_CASE("an axle leans up to its limit and no further, however much is asked") {
    const SolidScene scene = floor_scene();
    RollingSettings settings;
    settings.lean_limit = 0.2f;
    for (const float side : {1.f, -1.f}) {
        CAPTURE(side);
        RollingBody body = rider(settings, {4, 0, 0});
        RollingControls controls;
        controls.lean = 5 * side;
        float most = 0;
        for (int i = 0; i < 120; ++i) {
            body.step(scene, controls, step);
            for (const float lean : body.state().axle_lean) {
                CHECK(std::abs(lean) <= 0.2f + 1e-4f);
                most = std::max(most, lean * side);
            }
        }
        CHECK(most > 0.15f);
    }
}

TEST_CASE("a body whose ground is taken away falls, and one on ground that took its slot rolls on") {
    SolidScene scene;
    const SolidHandle ground = scene.insert(slab(-40, 40));
    RollingBody body = rider(without_drag(), {2, 0, 0});
    run(body, scene, {}, 30);
    REQUIRE(body.state().wheels_touching() == 4);
    RollingBody other = body;
    scene.remove(ground);
    const float speed = body.state().velocity.z;
    body.step(scene, {}, step);
    CHECK(body.state().wheels_touching() == 0);
    CHECK(body.state().velocity.z == doctest::Approx(speed - gravity * step).epsilon(0.001));
    const SolidHandle again = scene.insert(slab(-40, 40));
    run(other, scene, {}, 30);
    REQUIRE(other.state().wheels[0].has_value());
    CHECK(other.state().wheels[0]->solid == again);
    CHECK(other.state().velocity.x == doctest::Approx(2).epsilon(0.001));
}

TEST_CASE("a refused step and refused settings leave the body as it was") {
    const SolidScene scene = floor_scene();
    RollingBody body = rider({}, {3, 0, 0});
    run(body, scene, carving(), 20);
    const RollingState before = body.state();
    RollingControls wrong = carving();
    wrong.brake = 1.01f;
    CHECK_THROWS_AS(body.step(scene, wrong, step), std::invalid_argument);
    CHECK_THROWS_AS(body.step(scene, carving(), 0), std::invalid_argument);
    RollingSettings settings;
    settings.mass = 0;
    CHECK_THROWS_AS(body.settings(settings), std::invalid_argument);
    CHECK(body.state() == before);
    CHECK(body.settings().mass == 75);
}

TEST_CASE("a rotation of another size is kept as the turn it stands for") {
    for (const float size : {1e-3f, 2.f, 1e10f}) {
        CAPTURE(size);
        RollingState state;
        state.rotation = {size, 0, 0, size};
        const Quaternion kept = RollingBody{{}, state}.state().rotation;
        CHECK(dot(kept, kept) == doctest::Approx(1));
        CHECK(rotated({1, 0, 0}, kept).y == doctest::Approx(1));
    }
}

TEST_CASE("a rotation too large to measure is refused or made a turn, never kept as none") {
    RollingState state;
    state.rotation = {0, 0, 0, 1e25f};
    float size = 1;
    try {
        const Quaternion kept = RollingBody{{}, state}.state().rotation;
        size = dot(kept, kept);
    } catch (const std::invalid_argument &) {
    }
    CHECK(size == doctest::Approx(1));
}

TEST_CASE("a stored contact or slide with a value that is not finite is refused") {
    const float infinite = std::numeric_limits<float>::infinity();
    RollingState load, slide, point;
    load.wheels[1] = RollingContact{.load = infinite};
    point.weight_contact = RollingContact{.point = {0, infinite, 0}};
    slide.slides[0] = SlideHold{.along = infinite};
    for (const auto &state : {load, point, slide}) {
        std::stringstream text;
        state.store(text);
        CHECK_THROWS_AS(RollingState::restored(text), std::runtime_error);
    }
}

TEST_CASE("a body rides on a wall when gravity points into it") {
    RollingSettings settings = without_drag();
    settings.gravity = {-gravity, 0, 0};
    const SolidScene scene = scene_of({Solid{box_block({0.5f, 40, 40}), Pose{{-0.5f, 0, 0}, {}}}});
    RollingBody body =
        rider_at(settings, {wheel_radius, 0, 0}, rotation_about({0, 1, 0}, pi / 2), height, {0, 0, -3});
    run(body, scene, {}, 120);
    CHECK(body.state().wheels_touching() == 4);
    check_near(body.state().velocity, {0, 0, -3}, 0.01f);
    float load = 0;
    for (const auto &wheel : body.state().wheels)
        load += wheel ? wheel->load : 0;
    CHECK(load == doctest::Approx(75 * gravity).epsilon(0.01));
}

TEST_CASE("one body taken through two scenes rides as two fresh bodies do") {
    const SolidScene full = scene_of(park()), flat = floor_scene();
    RollingBody used = rider_at({}, {0, -4.2f, 2.3f}, {}, height, {1, 0, 0});
    run(used, full, carving(), 60);
    const RollingState start = rider({}, {4, 0, 0}).state();
    used.state(start);
    RollingBody fresh{{}, start};
    run(used, flat, carving(), 60);
    run(fresh, flat, carving(), 60);
    CHECK(used.state() == fresh.state());
}

TEST_CASE("a slide runs the same both ways along an edge and ends when it is no longer asked for") {
    const SolidScene scene = scene_of({tube_between({-4, 0, 1}, {4, 0, 1}, 0.03f)});
    RollingControls controls;
    controls.slide = true;
    controls.weight = {0, 0, height};
    RollingSettings settings;
    settings.balance_help = 300;
    settings.landing_help = 150;
    RollingBody ahead = rider_at(settings, {0, 0, 1.05f}, {}, height, {3, 0, 0});
    RollingBody back = rider_at(settings, {0, 0, 1.05f}, yawed(pi), height, {-3, 0, 0});
    run(ahead, scene, controls, 40);
    run(back, scene, controls, 40);
    REQUIRE(ahead.state().sliding());
    REQUIRE(back.state().sliding());
    CHECK(ahead.state().velocity.x > 1);
    CHECK(back.state().velocity.x == doctest::Approx(-ahead.state().velocity.x).epsilon(0.005));
    controls.slide = false;
    ahead.step(scene, controls, step);
    CHECK_FALSE(ahead.state().sliding());
}

TEST_CASE("a slide goes on over the joint of two rails that meet") {
    const SolidScene whole = scene_of({tube_between({-6, 0, 1}, {6, 0, 1}, 0.03f)});
    const SolidScene split = scene_of(
        {tube_between({-6, 0, 1}, {0.8f, 0, 1}, 0.03f), tube_between({0.8f, 0, 1}, {6, 0, 1}, 0.03f)});
    RollingControls controls;
    controls.slide = true;
    RollingSettings settings;
    settings.balance_help = 300;
    RollingBody on_whole = rider_at(settings, {0, 0, 1.05f}, {}, height, {4, 0, 0}), on_split = on_whole;
    for (int i = 0; i < 50; ++i) {
        on_whole.step(whole, controls, step);
        on_split.step(split, controls, step);
        REQUIRE(on_whole.state().sliding() == on_split.state().sliding());
    }
    REQUIRE(on_split.state().pose().position.x > 1.2f);
    CHECK(on_split.state().sliding());
    check_near(on_split.state().velocity, on_whole.state().velocity, 0.02f);
}

namespace {

RollingSettings landing_with(float help) {
    RollingSettings settings = without_drag();
    settings.landing_help = help;
    return settings;
}

bool in_the_air(const RollingState &state) {
    return state.wheels_touching() == 0 && !state.weight_contact;
}

Vec3 turn_between(Quaternion before, Quaternion after) {
    const Quaternion turn = after * conjugate(before);
    const Vec3 half{turn.x, turn.y, turn.z};
    const float size = length(half);
    if (size == 0)
        return {};
    return half * ((turn.w < 0 ? -2 : 2) * std::atan2(size, std::abs(turn.w)) / size);
}

struct Wobble {
    static constexpr float least = 2 * pi / 180;
    Vec3 last{};
    int run{}, longest{};

    void add(Vec3 turn) {
        const float size = length(turn), before = length(last);
        const bool back = size > least && before > least && dot(turn, last) < -0.5f * size * before;
        run = back ? run + 1 : 0;
        longest = std::max(longest, run);
        last = turn;
    }
    void land() {
        last = {};
        run = 0;
    }
};

float height_held(const RollingBody &body) {
    const RollingState &state = body.state();
    const Vec3 turn = rotated(state.angular_velocity, conjugate(state.rotation));
    const Vec3 inertia = body.settings().inertia;
    const float turning =
        inertia.x * turn.x * turn.x + inertia.y * turn.y * turn.y + inertia.z * turn.z * turn.z;
    return state.position.z +
           (dot(state.velocity, state.velocity) / 2 + turning / (2 * body.settings().mass)) / gravity;
}

}

TEST_CASE("landing help does not turn a body back and forth above the lip of a quarter pipe") {
    SolidScene scene = floor_scene();
    scene.insert(Solid{Curve{{.radius = 2, .height = 1.6f, .width = 20, .arc = arc_to_height(2.f, 1.6f)}},
                       Pose{{2, 0, 0}, {}}});
    RollingControls controls;
    controls.weight = {0, 0, height};
    for (const float help : {150.f, 500.f})
        for (const int rate : {60, 120}) {
            CAPTURE(help);
            CAPTURE(rate);
            int wobbling = 0, flown = 0;
            for (int ride = 0; ride < 25; ++ride) {
                const float speed = 6 + 0.5f * static_cast<float>(ride / 5);
                const Quaternion heading = yawed(0.25f * static_cast<float>(ride % 5 - 2));
                RollingBody body = rider_at(landing_with(help), {0, 0, wheel_radius}, heading, height,
                                            rotated({speed, 0, 0}, heading));
                Wobble wobble;
                bool flew = false;
                for (int i = 0; i < 2 * rate && !body.state().weight_contact; ++i) {
                    const Quaternion before = body.state().rotation;
                    body.step(scene, controls, 1 / static_cast<float>(rate));
                    if (!in_the_air(body.state())) {
                        wobble.land();
                        continue;
                    }
                    flew = true;
                    wobble.add(turn_between(before, body.state().rotation));
                }
                flown += flew;
                wobbling += wobble.longest >= 3;
            }
            REQUIRE(flown == 25);
            CHECK(wobbling == 0);
        }
}

TEST_CASE("landing help lifts no body that lies still, however large its limit") {
    const SolidScene scene = scene_of(park());
    std::mt19937 random{3};
    float most = 0;
    int resting = 0;
    for (int ride = 0; ride < 600; ++ride) {
        RollingBody body = random_rider(random);
        RollingSettings settings = landing_with(1e4f);
        settings.lean_rate = 0;
        RollingState state = body.state();
        state.angular_velocity = random_vector(random, {-10, -10, -10}, {10, 10, 10});
        body = RollingBody{settings, state};
        RollingControls controls;
        controls.weight = state.weight;
        const auto slow = [&] { return length(body.state().velocity) < 0.5f; };
        float gained = 0;
        bool rested = false;
        for (int i = 0; i < 240; ++i) {
            const bool still = slow();
            const float before = height_held(body);
            body.step(scene, controls, 1.f / 60);
            if (!still || !slow())
                continue;
            rested = true;
            gained += std::max(0.f, height_held(body) - before);
        }
        resting += rested;
        most = std::max(most, gained);
    }
    REQUIRE(resting > 125);
    CHECK(most < 0.02f);
}

TEST_CASE("landing help turns a body no faster than its torque could stop before the landing attitude") {
    const SolidScene scene = floor_scene();
    RollingControls controls;
    controls.weight = {0, 0, height};
    for (const Vec3 axis : {Vec3{1, 0, 0}, Vec3{0, 1, 0}})
        for (const float help : {5.f, 20.f, 80.f}) {
            CAPTURE(help);
            RollingBody body = rider_at(landing_with(help), {0, 0, 2}, rotation_about(axis, 1), height);
            const float inertia = axis.x > 0 ? body.settings().inertia.x : body.settings().inertia.y;
            float left = 1;
            int steps = 0;
            for (; steps < 40; ++steps) {
                body.step(scene, controls, step);
                REQUIRE(in_the_air(body.state()));
                const float now = std::acos(std::min(1.f, body.state().up().z));
                CHECK(left - now <= std::sqrt(2 * help * left / inertia) * step + 1e-3f);
                left = now;
            }
            CHECK(left < 0.95f);
        }
}

TEST_CASE("landing help slows the spin of a body within its torque and never turns it round") {
    const SolidScene scene = floor_scene();
    RollingControls controls;
    controls.weight = {0, 0, height};
    for (const float help : {20.f, 150.f, 1e5f}) {
        CAPTURE(help);
        const RollingSettings settings = landing_with(help);
        RollingState state = rolling_state_at({{0, 0, 2}, {}}, {0, 0, height});
        state.angular_velocity = {0, 0, 6};
        RollingBody body{settings, state};
        for (int i = 0; i < 40; ++i) {
            const float before = body.state().angular_velocity.z;
            body.step(scene, controls, step);
            const float now = body.state().angular_velocity.z;
            REQUIRE(in_the_air(body.state()));
            CHECK(now >= -1e-3f);
            CHECK(now <= before + 1e-3f);
            CHECK(settings.inertia.z * (before - now) <= help * step * 1.01f + 1e-3f);
        }
        CHECK(body.state().angular_velocity.z < 5.9f);
    }
}

TEST_CASE("landing help leaves a body alone that sees no landing or whose every turn is asked for") {
    const SolidScene scene = floor_scene();
    const auto flown = [&](float help, float sight, Vec3 spin) {
        RollingSettings settings = landing_with(help);
        settings.landing_sight = sight;
        RollingState state =
            rolling_state_at({{0, 0, 3}, rotation_about({1, 0.4f, 0}, 0.8f)}, {0, 0, height});
        state.velocity = {3, 0, 0};
        state.angular_velocity = {1, -2, 0.5f};
        RollingBody body{settings, state};
        RollingControls controls;
        controls.weight = {0, 0, height};
        controls.spin = spin;
        run(body, scene, controls, 30);
        return body.state();
    };
    CHECK(flown(500, 0.1f, {}) == flown(0, 0.1f, {}));
    CHECK(flown(500, 2, {2, 3, 4}) == flown(0, 2, {2, 3, 4}));
    CHECK_FALSE(flown(500, 2, {}) == flown(0, 2, {}));
}

TEST_CASE("solids nearby that a body never touches do not change its ride") {
    const auto solids = park();
    std::mt19937 random{864};
    auto crowded = solids;
    while (crowded.size() < solids.size() + 700) {
        const bool under_floor = crowded.size() % 2 == 0;
        const Vec3 place = under_floor ? random_vector(random, {-3, -1.8f, -0.6f}, {3, 1.8f, -0.2f})
                                       : random_vector(random, {-7, -5, -0.7f}, {7, 5, 2.5f});
        float distance = 1;
        for (const auto &solid : solids)
            distance = std::min(distance, nearest_surface(solid, place).distance);
        if (distance < -0.2f)
            crowded.emplace_back(box_block({0.03f, 0.03f, 0.03f}), Pose{place, {}});
    }
    const SolidScene plain = scene_of(solids), full = scene_of(crowded);
    std::vector<SceneSurface> near;
    full.surfaces_within({0, 0, 0.6f}, 1.2f, near);
    REQUIRE(near.size() > 32);
    int touching = 0;
    for (int ride = 0; ride < 40; ++ride) {
        CAPTURE(ride);
        RollingBody alone = random_rider(random, ride % 2 == 0 ? 0.f : 200.f), among = alone;
        RollingControls controls;
        for (int i = 0; i < 240; ++i) {
            if (i % 30 == 0)
                controls = random_controls(random);
            alone.step(plain, controls, step);
            among.step(full, controls, step);
            REQUIRE(alone.state() == among.state());
            touching += alone.state().wheels_touching() > 0;
        }
    }
    CHECK(touching > 1000);
}

TEST_CASE("a body stands on a floor that is farther from it than forty other solids") {
    std::vector<Solid> solids{Solid{box_block({4, 4, 0.5f}), Pose{{0, 0, -0.5f}, {}}}};
    const SolidScene plain = scene_of(solids);
    for (int x = -3; x <= 3; ++x)
        for (int y = -3; y <= 3; ++y)
            solids.emplace_back(
                box_block({0.002f, 0.002f, 0.002f}),
                Pose{{0.01f * static_cast<float>(x), 0.01f * static_cast<float>(y), 0.01f}, {}});
    const SolidScene full = scene_of(solids);
    RollingBody alone = rider({}, {}), among = alone;
    std::vector<SceneSurface> near;
    full.surfaces_within(alone.state().position, 1, near);
    REQUIRE(near.size() == solids.size());
    REQUIRE(near.back().surface.distance > near[near.size() - 2].surface.distance);
    for (int i = 0; i < 120; ++i) {
        RollingControls controls;
        controls.weight = {0.05f * std::sin(0.1f * static_cast<float>(i)), 0.02f, 0.6f};
        alone.step(plain, controls, step);
        among.step(full, controls, step);
        REQUIRE(among.state() == alone.state());
    }
    CHECK(among.state().wheels_touching() == 4);
}

TEST_CASE("solids nearby that a large and fast body never touches do not change its ride in long steps") {
    const std::vector<Solid> solids{
        Solid{box_block({60, 60, 1.5f}), Pose{{0, 0, -1.5f}, {}}},
        Solid{box_block({4, 60, 1.5f}), Pose{{9, 0, -1.2f}, rotation_about({0, 1, 0}, -0.15f)}},
        Solid{box_block({2, 60, 1.5f}), Pose{{-9, 0, -1.1f}, {}}}};
    std::mt19937 random{869};
    auto crowded = solids;
    for (int i = 0; i < 1500; ++i)
        crowded.emplace_back(box_block({0.05f, 0.05f, 0.05f}),
                             Pose{random_vector(random, {-14, -14, -1.6f}, {14, 14, -1.1f}), {}});
    const SolidScene plain = scene_of(solids), full = scene_of(crowded);
    RollingSettings settings;
    settings.wheelbase = 1.1f;
    settings.track = 0.6f;
    settings.wheel_radius = 0.08f;
    settings.weight_radius = 0.35f;
    settings.balance_help = 400;
    int touching = 0;
    std::size_t most_near = 0;
    std::vector<SceneSurface> near;
    for (int ride = 0; ride < 40; ++ride) {
        CAPTURE(ride);
        const Vec3 place = random_vector(random, {-7, -7, 0.6f}, {7, 7, 1.5f});
        const Vec3 velocity = random_vector(random, {-15, -15, -12}, {15, 15, 2});
        const float turned = uniform_between(random, -pi, pi);
        RollingBody alone = rider_at(settings, place, yawed(turned), 0.8f, velocity), among = alone;
        const RollingControls controls = random_controls(random);
        for (int i = 0; i < 40; ++i) {
            alone.step(plain, controls, 1.f / 40);
            among.step(full, controls, 1.f / 40);
            REQUIRE(alone.state() == among.state());
            touching += alone.state().wheels_touching() > 0;
            full.surfaces_within(among.state().position, 2.5f, near);
            most_near = std::max(most_near, near.size());
        }
    }
    CHECK(touching > 400);
    CHECK(most_near > 32);
}

TEST_CASE("a body rolls off a ledge between rows of beads that are nearer than what it rolls on") {
    const std::vector<Solid> solids{slab(-40, 0.5f),
                                    Solid{box_block({20, 40, 0.5f}), Pose{{20.5f, 0, -0.6f}, {}}}};
    auto beaded = solids;
    for (int along = -60; along <= 120; ++along)
        for (const float aside : {-0.36f, 0.36f})
            beaded.emplace_back(box_block({0.002f, 0.002f, 0.002f}),
                                Pose{{0.02f * static_cast<float>(along), aside, 0.6f}, {}});
    const SolidScene plain = scene_of(solids), full = scene_of(beaded);
    RollingSettings settings;
    settings.balance_help = 400;
    RollingBody alone = rider_at(settings, {-0.6f, 0, wheel_radius}, {}, height, {3, 0, 0}), among = alone;
    std::vector<SceneSurface> near;
    int above = 0, below = 0;
    for (int i = 0; i < 90; ++i) {
        CAPTURE(i);
        full.surfaces_within(among.state().position, 0.55f, near);
        REQUIRE(near.size() > 32);
        alone.step(plain, {}, step);
        among.step(full, {}, step);
        REQUIRE(among.state() == alone.state());
        if (among.state().wheels_touching() > 0)
            ++(among.state().pose().position.z > 0 ? above : below);
    }
    CHECK(above > 20);
    CHECK(below > 20);
}

TEST_CASE("each wheel and the weight stop at a pebble in their own way, though it lies between two steps") {
    const RollingBody start = flier(60);
    const float path = 60 * step;
    for (std::size_t index = 0; index < ball_count; ++index) {
        CAPTURE(index);
        const auto [place, radius] = ball(start, index);
        const Vec3 middle = place + Vec3{path / 2, 0, 0};
        const RollingBody ended{start.settings(), stepped(start, scene_of({pebble(middle)}))};
        CHECK(ball(ended, index).place.x < middle.x);
        CHECK(depth({pebble(middle)}, ended) <= 0.2f * wheel_radius);
        CHECK(ended.state().velocity.x < 60);
    }
}

TEST_CASE("each wheel and the weight touch what lies within their own radius of their path and no more") {
    const RollingBody start = flier(60);
    const float path = 60 * step;
    const RollingState free = stepped(start, SolidScene{});
    CHECK(free.velocity == start.state().velocity);
    for (std::size_t index = 0; index < ball_count; ++index) {
        CAPTURE(index);
        const auto [place, radius] = ball(start, index);
        const float side = index < RollingState::wheel_count ? -1.f : 1.f;
        const auto beside = [&](float share) {
            return scene_of({pebble(place + Vec3{path / 2, 0, side * (share * radius + 0.002f)})});
        };
        CHECK_FALSE(stepped(start, beside(0.7f)).velocity == start.state().velocity);
        const RollingState past = stepped(start, beside(1.1f));
        CHECK(past.velocity == start.state().velocity);
        CHECK(past.position.x == doctest::Approx(free.position.x).epsilon(1e-5));
    }
}

TEST_CASE("a step on the path of the step before sees the scene and the settings of now") {
    const RollingBody start = flier(60);
    const float path = 60 * step;
    RollingControls controls;
    controls.weight = {0, 0, height};
    const RollingState free = stepped(start, SolidScene{});
    for (std::size_t index = 0; index < ball_count; ++index) {
        CAPTURE(index);
        const auto [place, radius] = ball(start, index);
        const float side = index < RollingState::wheel_count ? -1.f : 1.f;
        RollingBody used = start;
        SolidScene scene;
        const auto again = [&] {
            used.state(start.state());
            used.step(scene, controls, step);
            return used.state();
        };
        CHECK(again() == free);
        const SolidHandle near = scene.insert(pebble(place + Vec3{path / 2, 0, side * 0.5f * radius}));
        const RollingState hit = again();
        CHECK_FALSE(hit == free);
        CHECK(hit == stepped(start, scene));
        scene.remove(near);
        CHECK(again() == free);
        scene.insert(pebble(place + Vec3{path / 2, 0, side * 1.2f * radius}));
        CHECK(again().velocity == free.velocity);
        RollingSettings larger = start.settings();
        larger.wheel_radius *= 1.6f;
        larger.weight_radius *= 1.6f;
        used.settings(larger);
        const RollingState wide = again();
        CHECK_FALSE(wide.velocity == free.velocity);
        CHECK(wide == stepped(RollingBody{larger, start.state()}, scene));
    }
}
