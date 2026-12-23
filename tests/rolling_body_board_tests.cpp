#include "rolling_rides.h"

#include <cmath>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <vector>

using namespace rolling_rides;
using doctest::Approx;

namespace {

constexpr float gravity = 9.81f;
constexpr float wall_top = 0.5f;

RollingControls holding(float weight_height) {
    RollingControls controls;
    controls.weight = {0, 0, weight_height};
    return controls;
}

RollingSettings helped() {
    RollingSettings settings;
    settings.balance_help = 400;
    settings.settle_help = 1000;
    settings.landing_help = 500;
    return settings;
}

Solid floor_block() {
    return Solid{box_block({40, 40, 0.5f}), Pose{{0, 0, -0.5f}, {}}};
}

struct Pipe {
    std::vector<Solid> solids;
    float lip;
};

Pipe pipe_without_a_deck(float height) {
    constexpr float radius = 2;
    const float arc = arc_to_height(radius, height);
    return {{floor_block(), Solid{Curve{{.radius = radius, .height = height, .width = 20, .arc = arc}},
                                  Pose{{2, 0, 0}, {}}}},
            2 + radius * kinetra::sin(arc)};
}

std::vector<Solid> wall_across(float thickness) {
    return {floor_block(),
            Solid{box_block({thickness / 2, 10, wall_top / 2}), Pose{{0, 0, wall_top / 2}, {}}}};
}

float underside_in_a_solid(const std::vector<Solid> &solids, const RollingBody &body) {
    const auto &settings = body.settings();
    const Pose pose = body.state().pose();
    float deepest = 0;
    for (const auto &solid : solids)
        for (const float aside : {-settings.track / 2, 0.f, settings.track / 2})
            for (int i = 0; i <= 64; ++i) {
                const float along = settings.wheelbase * (static_cast<float>(i) / 64 - 0.5f);
                const Vec3 point = to_world(pose, {along, aside, settings.board_height});
                deepest = std::max(deepest, -nearest_surface(solid, point).distance);
            }
    return deepest;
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

RollingBody laid_across(const SolidScene &scene, const RollingSettings &settings, Vec3 velocity = {}) {
    RollingBody body = rider_at(settings, {0, 0, wall_top - settings.board_height + 0.01f}, {}, 0.6f);
    for (int i = 0; i < 120; ++i)
        body.step(scene, holding(0.6f), step);
    RollingState state = body.state();
    state.velocity = velocity;
    body.state(state);
    return body;
}

Vec3 mirrored(Vec3 v) {
    return {v.x, -v.y, v.z};
}

}

TEST_CASE("a body that comes down on a thin lip lies on it with its board and not in it") {
    constexpr int rides = 16;
    for (const float height : {1.2f, 1.6f}) {
        const Pipe pipe = pipe_without_a_deck(height);
        const SolidScene scene = scene_of(pipe.solids);
        for (const int rate : {60, 120}) {
            CAPTURE(height);
            CAPTURE(rate);
            std::mt19937 random{827};
            int reported = 0, around_the_lip = 0, on_the_board = 0;
            float deepest = 0, gained = 0;
            for (int ride = 0; ride < rides; ++ride) {
                const float speed = uniform_between(random, 5, 7.5f);
                const float yaw = uniform_between(random, -0.3f, 0.3f);
                RollingBody body = rider_at(helped(), {0, 0, wheel_radius}, yawed(yaw), 0.6f,
                                            rotated({speed, 0, 0}, yawed(yaw)));
                const float before = energy(body);
                bool touched = false;
                for (int i = 0; i < 5 * rate; ++i) {
                    body.step(scene, holding(0.6f), 1.f / static_cast<float>(rate));
                    deepest = std::max(deepest, underside_in_a_solid(pipe.solids, body));
                    gained = std::max(gained, (energy(body) - before) / gravity);
                    touched = touched || body.state().board_contact.has_value();
                }
                on_the_board += touched;
                const bool still = length(body.state().velocity) < 0.25f;
                const float front = body.wheel(0).x - pipe.lip, back = body.wheel(2).x - pipe.lip;
                const bool around = still && front * back < 0;
                around_the_lip += around;
                reported += around && (body.state().board_contact || body.state().wheels_touching() > 0);
            }
            CHECK(around_the_lip >= rides / 8);
            CHECK(reported == around_the_lip);
            CHECK(on_the_board >= rides / 4);
            CHECK(deepest < 0.3f * wheel_radius);
            CHECK(gained < 1e-3f);
        }
    }
}

TEST_CASE("a board never passes a wall between its axles, however fast it comes down and whatever the step") {
    const auto solids = wall_across(0.04f);
    const SolidScene scene = scene_of(solids);
    for (const float seconds : {1.f / 30, 1.f / 60, 1.f / 120})
        for (const float speed : {1.f, 4.f, 9.f, 16.f})
            for (const float yaw : {0.f, 0.4f, -0.8f}) {
                CAPTURE(seconds);
                CAPTURE(speed);
                CAPTURE(yaw);
                RollingBody body =
                    rider_at({}, {0.03f, 0, wall_top + 0.4f}, yawed(yaw), 0.6f, {0, 0, -speed});
                float deepest = 0;
                for (float time = 0; time < 0.5f; time += seconds) {
                    body.step(scene, holding(0.6f), seconds);
                    deepest = std::max(deepest, underside_in_a_solid(solids, body));
                }
                CHECK(deepest < 0.3f * wheel_radius);
                CHECK(body.state().pose().position.z > wall_top - RollingSettings{}.board_height - 0.01f);
            }
}

TEST_CASE("a body laid across a wall rests on its board with its whole weight and says so") {
    const auto solids = wall_across(0.2f);
    SolidScene scene;
    scene.insert(solids[0]);
    const SolidHandle wall = scene.insert(solids[1]);
    const RollingSettings settings;
    const RollingBody body = laid_across(scene, settings);
    const auto &state = body.state();
    REQUIRE(state.board_contact);
    CHECK(state.wheels_touching() == 0);
    CHECK_FALSE(state.weight_contact);
    CHECK(state.board_contact->solid == wall);
    CHECK(state.board_contact->load == Approx(settings.mass * gravity).epsilon(0.01));
    CHECK(state.board_contact->normal.z == Approx(1).epsilon(1e-4));
    CHECK(state.board_contact->point.z == Approx(wall_top).epsilon(1e-3));
    CHECK(std::abs(state.board_contact->point.y) < 1e-3f);
    CHECK(state.pose().position.z == Approx(wall_top - settings.board_height).epsilon(2e-3));
    CHECK(length(state.velocity) < 1e-3f);
    CHECK(state.up().z == Approx(1).epsilon(1e-4));
    CHECK(underside_in_a_solid(solids, body) < 1e-3f);
}

TEST_CASE("a body on wheels or in the air reports no board, and neither does a body in a bowl") {
    const SolidScene scene = scene_of(park());
    RollingBody rolling =
        rider_at(helped(), {-2, 0, 1.8f + wheel_radius}, yawed(0.3f), 0.6f, rotated({5, 0, 0}, yawed(0.3f)));
    int on_wheels = 0;
    for (int i = 0; i < 480; ++i) {
        rolling.step(scene, holding(0.6f), step);
        on_wheels += rolling.state().wheels_touching() == 4;
        CHECK_FALSE(rolling.state().board_contact);
    }
    CHECK(on_wheels > 240);
    RollingBody flying = rider_at({}, {0, 0, 6}, {}, 0.6f);
    for (int i = 0; i < 30; ++i) {
        flying.step(scene, holding(0.6f), step);
        CHECK_FALSE(flying.state().board_contact);
    }
}

TEST_CASE("a board slides along the top of a wall, slowed by the slide grip and by nothing else") {
    const SolidScene scene = scene_of(wall_across(0.2f));
    for (const float grip : {0.f, 0.05f, 0.12f}) {
        CAPTURE(grip);
        RollingSettings settings;
        settings.air_drag = 0;
        settings.slide_grip = grip;
        RollingBody body = laid_across(scene, settings, {0, 2, 0});
        for (int i = 0; i < 36; ++i)
            body.step(scene, holding(0.6f), step);
        REQUIRE(body.state().board_contact);
        CHECK(body.state().velocity.y == Approx(2 - grip * gravity * 0.3f).epsilon(0.02));
        CHECK(std::abs(body.state().velocity.x) < 0.02f);
        CHECK(body.state().wheels_touching() == 0);
    }
}

TEST_CASE("balance help leans a body on its board as asked, and without help nothing turns it") {
    const SolidScene scene = scene_of(wall_across(0.2f));
    const auto tilt_after = [&](float help) {
        RollingSettings settings;
        settings.balance_help = help;
        RollingBody body = laid_across(scene, settings);
        RollingControls controls = holding(0.6f);
        controls.lean = 0.3f;
        for (int i = 0; i < 60; ++i)
            body.step(scene, controls, step);
        const Vec3 up = body.state().up();
        return kinetra::atan2(up.y, up.z);
    };
    CHECK(std::abs(tilt_after(0)) < 1e-3f);
    CHECK(std::abs(tilt_after(400)) > 0.05f);
    CHECK(std::abs(tilt_after(400)) < 0.5f);
}

TEST_CASE("a ride onto a thin lip to the left is the mirror image of the one to the right") {
    const Pipe pipe = pipe_without_a_deck(1.6f);
    const SolidScene scene = scene_of(pipe.solids);
    int compared = 0, agreeing = 0;
    for (const float speed : {5.6f, 6.1f, 6.6f, 7.1f}) {
        CAPTURE(speed);
        RollingBody left =
            rider_at(helped(), {0, 0, wheel_radius}, yawed(0.2f), 0.6f, rotated({speed, 0, 0}, yawed(0.2f)));
        RollingBody right = rider_at(helped(), {0, 0, wheel_radius}, yawed(-0.2f), 0.6f,
                                     rotated({speed, 0, 0}, yawed(-0.2f)));
        bool touched = false;
        for (int i = 0; i < 240; ++i) {
            left.step(scene, holding(0.6f), step);
            right.step(scene, holding(0.6f), step);
            const auto &one = left.state().board_contact, &other = right.state().board_contact;
            REQUIRE(one.has_value() == other.has_value());
            touched = touched || one.has_value();
            if (!one)
                continue;
            ++compared;
            agreeing += length(other->point - mirrored(one->point)) < 0.01f &&
                        length(other->normal - mirrored(one->normal)) < 0.05f &&
                        std::abs(other->load - one->load) < 50 + 0.25f * one->load;
        }
        CHECK(length(right.state().position - mirrored(left.state().position)) < 0.02f);
        CHECK(length(right.state().velocity - mirrored(left.state().velocity)) < 0.1f);
        CHECK(touched);
    }
    CHECK(compared > 100);
    CHECK(agreeing * 4 >= compared * 3);
}

TEST_CASE("a state with a board contact is stored whole, rides on the same and counts in the fingerprint") {
    const SolidScene scene = scene_of(wall_across(0.2f));
    RollingBody body = laid_across(scene, {}, {0, 1, 0});
    REQUIRE(body.state().board_contact);
    std::stringstream text;
    body.state().store(text);
    RollingBody read{{}, RollingState::restored(text)};
    CHECK(read.state() == body.state());
    for (int i = 0; i < 60; ++i) {
        body.step(scene, holding(0.6f), step);
        read.step(scene, holding(0.6f), step);
    }
    CHECK(read.state() == body.state());
    RollingState without = body.state();
    without.board_contact.reset();
    CHECK(without.fingerprint() != body.state().fingerprint());
    RollingState harder = body.state();
    harder.board_contact->load += 1;
    CHECK(harder.fingerprint() != body.state().fingerprint());
}

TEST_CASE("a stored board contact that is not finite or pulls is refused") {
    RollingState endless, pulling;
    endless.board_contact = RollingContact{.point = {0, std::numeric_limits<float>::infinity(), 0}};
    pulling.board_contact = RollingContact{.load = -1};
    std::stringstream text;
    endless.store(text);
    CHECK_THROWS_AS(RollingState::restored(text), std::runtime_error);
    CHECK_THROWS_AS(RollingBody({}, pulling), std::invalid_argument);
    RollingSettings flat;
    flat.board_height = 0;
    CHECK_THROWS_AS(RollingBody{flat}, std::invalid_argument);
}

TEST_CASE("a body set down with a wall between its axles is lifted onto it and gains no speed") {
    const auto solids = wall_across(0.02f);
    const SolidScene scene = scene_of(solids);
    for (const float sunk : {0.1f, 0.25f})
        for (const float yaw : {0.f, 0.5f}) {
            CAPTURE(sunk);
            CAPTURE(yaw);
            RollingBody body = rider_at({}, {0, 0, wall_top - sunk}, yawed(yaw), 0.6f);
            REQUIRE(depth(solids, body) < 0);
            REQUIRE(underside_in_a_solid(solids, body) > 0.005f);
            body.step(scene, holding(0.6f), step);
            CHECK(underside_in_a_solid(solids, body) < 0.3f * wheel_radius);
            CHECK(length(body.state().velocity) < 0.2f);
            CHECK(body.state().pose().position.z > wall_top - RollingSettings{}.board_height - 0.01f);
        }
}

TEST_CASE("a board does not stop a body on plain ground, on a curve or over the crest of a bank") {
    std::vector<Solid> solids{floor_block()};
    solids.emplace_back(Block{std::array{Vec3{0, -5, 0}, Vec3{2, -5, 0}, Vec3{2, 5, 0}, Vec3{0, 5, 0},
                                         Vec3{2, -5, 0.8f}, Vec3{2, 5, 0.8f}}},
                        Pose{{2, 0, 0}, {}});
    solids.emplace_back(box_block({3, 5, 0.4f}), Pose{{7, 0, 0.4f}, {}});
    const SolidScene scene = scene_of(solids);
    for (const float speed : {5.f, 7.f}) {
        CAPTURE(speed);
        RollingBody body = rider_at(helped(), {0, 0, wheel_radius}, {}, 0.6f, {speed, 0, 0});
        bool touched = false;
        for (int i = 0; i < 480 && body.state().pose().position.x < 6; ++i) {
            body.step(scene, holding(0.6f), step);
            touched = touched || body.state().board_contact.has_value();
        }
        CHECK(body.state().pose().position.x >= 6);
        CHECK(body.state().pose().position.z == Approx(0.8f + wheel_radius).epsilon(0.01));
        CHECK_FALSE(touched);
        CHECK_FALSE(body.state().weight_contact);
    }
}
