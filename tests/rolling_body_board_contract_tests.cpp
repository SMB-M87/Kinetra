#include "rolling_rides.h"

#include <cmath>
#include <limits>
#include <stdexcept>
#include <vector>

using namespace rolling_rides;
using doctest::Approx;

namespace {

constexpr float gravity = 9.81f;
constexpr float top = 0.5f;
constexpr float board_height = 0.052f;
constexpr float weight_height = 0.6f;

RollingControls still() {
    RollingControls controls;
    controls.weight = {0, 0, weight_height};
    return controls;
}

RollingSettings balanced() {
    RollingSettings settings;
    settings.balance_help = 400;
    return settings;
}

Solid ground() {
    return Solid{box_block({30, 30, 0.5f}), Pose{{0, 0, -0.5f}, {}}};
}

Solid wall(float thickness, float height, float from, float to) {
    return Solid{box_block({thickness / 2, (to - from) / 2, height / 2}),
                 Pose{{0, (from + to) / 2, height / 2}, {}}};
}

RollingBody resting(const SolidScene &scene, const RollingSettings &settings, Quaternion heading = {}) {
    RollingBody body = rider_at(settings, {0, 0, top - board_height + 0.002f}, heading, weight_height);
    for (int i = 0; i < 120; ++i)
        body.step(scene, still(), step);
    REQUIRE(body.state().board_contact);
    return body;
}

RollingBody sent(const RollingBody &body, Vec3 velocity) {
    RollingState state = body.state();
    state.velocity = velocity;
    return RollingBody{body.settings(), state};
}

float board_depth(const std::vector<Solid> &solids, const RollingBody &body) {
    const auto &settings = body.settings();
    float room = std::numeric_limits<float>::infinity();
    for (const auto &solid : solids)
        for (const float aside : {-settings.track / 2, settings.track / 2})
            for (int i = 0; i <= 32; ++i) {
                const float along = settings.wheelbase * (static_cast<float>(i) / 32 - 0.5f);
                const Vec3 point = to_world(body.state().pose(), {along, aside, settings.board_height});
                room = std::min(room, nearest_surface(solid, point).distance);
            }
    return -room;
}

float joules(const RollingBody &body) {
    const auto &state = body.state();
    const auto &settings = body.settings();
    const Vec3 turn = rotated(state.angular_velocity, conjugate(state.rotation));
    return settings.mass * (dot(state.velocity, state.velocity) / 2 + gravity * state.position.z) +
           (settings.inertia.x * turn.x * turn.x + settings.inertia.y * turn.y * turn.y +
            settings.inertia.z * turn.z * turn.z) /
               2;
}

}

TEST_CASE("a board that slides along a wall is stopped by a post on it, however fast and whatever the step") {
    constexpr float post = 1, post_end = 1.04f;
    const SolidScene scene =
        scene_of({ground(), wall(0.04f, top, -5, 5), wall(0.04f, top + 0.3f, post, post_end)});
    const RollingBody start = resting(scene, balanced());
    for (const float seconds : {1.f / 60, step})
        for (const float speed : {3.f, 6.f, 9.f, 12.f}) {
            CAPTURE(seconds);
            CAPTURE(speed);
            int passed = 0;
            for (int place = 0; place < 5; ++place) {
                RollingState state = start.state();
                state.position.y = 0.04f * static_cast<float>(place);
                state.velocity = {0, speed, 0};
                RollingBody body{start.settings(), state};
                for (float time = 0; time < 0.8f && body.state().up().z > 0.9f; time += seconds) {
                    body.step(scene, still(), seconds);
                    if (body.state().up().z > 0.9f &&
                        body.state().pose().position.y - start.settings().track / 2 > post_end) {
                        ++passed;
                        break;
                    }
                }
            }
            CHECK(passed == 0);
        }
}

TEST_CASE("a board slides straight along a wall and loses the slide grip whatever way the wall runs") {
    constexpr float speed = 2, seconds = 0.25f;
    for (const float turned : {0.f, 0.4f, 0.8f, 1.2f, 2.5f}) {
        CAPTURE(turned);
        const Quaternion heading = yawed(turned);
        const SolidScene scene =
            scene_of({ground(), Solid{box_block({0.15f, 10, top / 2}), Pose{{0, 0, top / 2}, heading}}});
        const Vec3 along = rotated({0, 1, 0}, heading), across = rotated({1, 0, 0}, heading);
        RollingBody body = sent(resting(scene, balanced(), heading), along * speed);
        for (int i = 0; i < 30; ++i)
            body.step(scene, still(), step);
        const float slowed = body.settings().slide_grip * gravity * seconds;
        CHECK(std::abs(dot(body.state().velocity, along) - (speed - slowed)) < 0.05f);
        CHECK(std::abs(dot(body.state().velocity, across)) < 0.05f);
    }
}

TEST_CASE("a body set down across a wall is out of it after one step however deep, and moves as it says") {
    const std::vector<Solid> solids{ground(), wall(0.04f, top, -20, 20)};
    const SolidScene scene = scene_of(solids);
    for (const float depth : {0.02f, 0.1f, 0.2f, 0.3f, 0.4f}) {
        CAPTURE(depth);
        RollingBody body = rider_at({}, {0, 0, top - board_height - depth}, {}, weight_height, {0, 3, 0});
        body.step(scene, still(), step);
        CHECK(board_depth(solids, body) <= 0.3f * wheel_radius);
        StandStill stuck;
        int longest = 0;
        for (int i = 0; i < 60; ++i) {
            stuck.step(body, scene, still());
            longest = std::max(longest, stuck.steps);
        }
        CHECK(longest < 5);
    }
}

TEST_CASE("a body that lands on its board reports the momentum it loses there") {
    const SolidScene scene = scene_of({ground(), wall(0.2f, top, -5, 5)});
    for (const float seconds : {1.f / 60, step})
        for (const float fall : {1.f, 4.f, 9.f}) {
            CAPTURE(seconds);
            CAPTURE(fall);
            RollingBody body = rider_at(balanced(), {0, 0, 0.7f}, {}, weight_height, {0, 0, -fall});
            const float mass = body.settings().mass;
            float taken = 0, time = 0;
            for (; time < 0.5f; time += seconds) {
                body.step(scene, still(), seconds);
                CHECK(body.state().wheels_touching() == 0);
                if (const auto &board = body.state().board_contact)
                    taken += board->load * board->normal.z * seconds;
            }
            const float lost = mass * (body.state().velocity.z + fall + gravity * time);
            CHECK(taken == Approx(lost).epsilon(0.005));
        }
}

TEST_CASE("a strict body whose board meets walls, rails, joints and corners gains no energy and stays out") {
    std::vector<std::vector<Solid>> places{
        {ground(), wall(0.04f, top, -3, 3)},
        {ground(), tube_between({0, -3, 0.3f}, {0, 3, 0.9f}, 0.03f)},
        {ground(), wall(0.04f, top, -3, 0), wall(0.04f, top + 0.03f, 0, 3)},
        {ground(), wall(0.04f, top, -3, 0), wall(0.04f, top, 0, 3)},
        {ground(), Solid{box_block({0.5f, 0.5f, top / 2}), Pose{{0.5f, 0.5f, top / 2}, {}}}}};
    std::mt19937 random{7};
    int met = 0;
    for (const auto &solids : places) {
        const SolidScene scene = scene_of(solids);
        for (int ride = 0; ride < 24; ++ride) {
            CAPTURE(ride);
            RollingSettings settings;
            settings.lean_rate = 0;
            const Vec3 place = random_vector(random, {-0.2f, -0.4f, 1.f}, {0.2f, 0.4f, 1.3f});
            const Vec3 axis = random_vector(random, {-1, -1, -1}, {1, 1, 1});
            const float angle = uniform_between(random, -0.4f, 0.4f);
            const float turned = uniform_between(random, -0.7f, 0.7f);
            const Vec3 velocity = random_vector(random, {-1, -3, -5}, {1, 3, 0});
            RollingBody body = rider_at(settings, place, rotation_about(axis, angle) * yawed(turned),
                                        weight_height, velocity);
            float before = joules(body), gained = 0, deepest = 0;
            bool touched = false;
            for (int i = 0; i < 120; ++i) {
                body.step(scene, still(), step);
                const float now = joules(body);
                gained = std::max(gained, now - before);
                before = now;
                deepest = std::max(deepest, board_depth(solids, body));
                touched = touched || body.state().board_contact.has_value();
            }
            CHECK(gained < 1.f);
            CHECK(deepest <= 0.3f * wheel_radius);
            met += touched;
        }
    }
    CHECK(met > 40);
}

TEST_CASE("a body that tumbles end over end onto a thin rail does not turn its board through it") {
    constexpr float rail_radius = 0.01f, rail_height = 1;
    const SolidScene scene =
        scene_of({ground(), tube_between({0, -3, rail_height}, {0, 3, rail_height}, rail_radius)});
    int met = 0;
    for (const float seconds : {1.f / 60, step})
        for (const float turning : {-25.f, -15.f, 15.f, 25.f})
            for (const float fall : {2.f, 6.f})
                for (const float aside : {-0.1f, 0.f, 0.1f}) {
                    CAPTURE(seconds);
                    CAPTURE(turning);
                    CAPTURE(fall);
                    CAPTURE(aside);
                    const float ahead = 0.15f / fall;
                    RollingState state =
                        rolling_state_at({{aside, 0, 1.15f}, rotation_about({0, 1, 0}, -turning * ahead)},
                                         {0, 0, weight_height});
                    state.angular_velocity = {0, turning, 0};
                    state.velocity = {0, 0, -fall};
                    RollingBody body{{}, state};
                    const auto rail_seen = [&] {
                        return to_local(body.state().pose(), Vec3{0, body.state().position.y, rail_height}) -
                               Vec3{0, 0, board_height};
                    };
                    Vec3 before = rail_seen();
                    int passed = 0;
                    for (float time = 0; time < 0.4f; time += seconds) {
                        body.step(scene, still(), seconds);
                        const Vec3 now = rail_seen();
                        const float half = body.settings().wheelbase / 2;
                        if ((before.z > 0) != (now.z > 0)) {
                            const float part = before.z / (before.z - now.z);
                            passed += std::abs(before.x + (now.x - before.x) * part) < 0.9f * half;
                        }
                        before = now;
                        met += body.state().board_contact.has_value();
                    }
                    CHECK(passed == 0);
                }
    CHECK(met > 0);
}

TEST_CASE("a board on a round rail names the rail, its highest line and the whole weight") {
    SolidScene scene;
    scene.insert(ground());
    scene.insert(wall(0.04f, 0.2f, -5, 5));
    const SolidHandle rail = scene.insert(tube_between({0, -3, 0.6f}, {0, 3, 0.6f}, 0.03f));
    RollingBody body = rider_at(balanced(), {0, 0, 0.6f}, {}, weight_height);
    for (int i = 0; i < 240; ++i)
        body.step(scene, still(), step);
    const auto &board = body.state().board_contact;
    REQUIRE(board);
    CHECK(board->solid == rail);
    CHECK(body.state().wheels_touching() == 0);
    CHECK(board->point.z == Approx(0.63f).epsilon(0.001));
    CHECK(std::abs(board->point.x) < 0.005f);
    CHECK(board->normal.z > 0.99f);
    CHECK(board->load == Approx(75 * gravity).epsilon(0.03));
}

TEST_CASE("a body whose wall is taken away falls and reports no board") {
    SolidScene scene;
    scene.insert(ground());
    const SolidHandle gone = scene.insert(wall(0.1f, top, -5, 5));
    RollingBody body = resting(scene, balanced());
    CHECK(body.state().board_contact->solid == gone);
    scene.remove(gone);
    const float height = body.state().position.z;
    for (int i = 0; i < 24; ++i) {
        body.step(scene, still(), step);
        CHECK(!body.state().board_contact);
    }
    CHECK(height - body.state().position.z == Approx(gravity * 0.2f * 0.2f / 2).epsilon(0.05));
}

TEST_CASE("a board finds its wall among many other solids and rides on it the same") {
    const auto ride = [](int others) {
        std::vector<Solid> solids{ground()};
        for (int i = 0; i < others; ++i)
            for (const float side : {-0.4f, 0.4f})
                for (const float height : {0.95f, 1.05f})
                    solids.emplace_back(box_block({0.01f, 0.01f, 0.01f}),
                                        Pose{{side, 0.05f * static_cast<float>(i) - 0.6f, height}, {}});
        solids.push_back(wall(0.04f, top, -5, 5));
        const SolidScene scene = scene_of(solids);
        RollingBody body =
            rider_at(balanced(), {0, 0, 0.52f}, rotation_about({1, 0, 0}, 0.1f), weight_height, {0, 1, -2});
        for (int i = 0; i < 90; ++i)
            body.step(scene, still(), step);
        return body.state();
    };
    const RollingState alone = ride(0), among = ride(40);
    REQUIRE(alone.board_contact);
    REQUIRE(among.board_contact);
    CHECK(among.position == alone.position);
    CHECK(among.velocity == alone.velocity);
    CHECK(among.board_contact->load == alone.board_contact->load);
}

TEST_CASE("a body of another size meets a wall with its board as the default one does") {
    const auto ride = [](float size) {
        const float pace = std::sqrt(size);
        const SolidScene scene = scene_of(
            {Solid{box_block({20 * size, 20 * size, size}), Pose{{0, 0, -size}, {}}},
             Solid{box_block({0.02f * size, 5 * size, 0.25f * size}), Pose{{0, 0, 0.25f * size}, {}}}});
        RollingSettings settings = balanced();
        settings.balance_help *= size;
        settings.inertia = settings.inertia * (size * size);
        settings.lean_rate /= pace;
        for (float *length : {&settings.wheelbase, &settings.track, &settings.wheel_radius,
                              &settings.weight_radius, &settings.board_height, &settings.slide_reach})
            *length *= size;
        RollingState state = rolling_state_at({{0, 0, 0.52f * size}, rotation_about({1, 0, 0}, 0.1f)},
                                              {0, 0, weight_height * size});
        state.velocity = Vec3{0, 1, -2} * pace;
        RollingBody body{settings, state};
        RollingControls controls;
        controls.weight = {0, 0, weight_height * size};
        controls.weight_speed *= pace;
        for (int i = 0; i < 60; ++i)
            body.step(scene, controls, step * pace);
        REQUIRE(body.state().board_contact);
        CHECK(body.state().board_contact->load == Approx(75 * gravity).epsilon(0.03));
        return body.state().position / size;
    };
    const Vec3 usual = ride(1);
    for (const float size : {0.5f, 2.f}) {
        CAPTURE(size);
        CHECK(length(ride(size) - usual) < 0.005f);
    }
}

TEST_CASE("a board height that is no size is refused and the body keeps the one it had") {
    RollingBody body{RollingSettings{}};
    const float infinite = std::numeric_limits<float>::infinity();
    for (const float height : {0.f, -0.05f, infinite, std::numeric_limits<float>::quiet_NaN()}) {
        CAPTURE(height);
        RollingSettings settings;
        settings.board_height = height;
        CHECK_THROWS_AS(body.settings(settings), std::invalid_argument);
        CHECK_THROWS_AS(RollingBody{settings}, std::invalid_argument);
    }
    CHECK(body.settings().board_height == board_height);
}
