#include <kinetra/simulation/random.h>
#include <kinetra/view/camera_rig.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <numbers>
#include <random>
#include <stdexcept>
#include <vector>

using kinetra::CameraFeel;
using kinetra::EyeCamera;
using kinetra::EyeView;
using kinetra::FlyCamera;
using kinetra::FlyInput;
using kinetra::FlySettings;
using kinetra::FollowCamera;
using kinetra::Followed;
using kinetra::FollowSettings;
using kinetra::OrbitCamera;
using kinetra::OrbitPlace;
using kinetra::OrbitSettings;
using kinetra::Pose;
using kinetra::Solid;
using kinetra::SolidScene;
using kinetra::Vec2;
using kinetra::Vec3;

namespace {
constexpr float pi = std::numbers::pi_v<float>;
constexpr float not_a_number = std::numeric_limits<float>::quiet_NaN();
constexpr CameraFeel feel{0.2f, 0.25f, 0.3f, 0.1f};
constexpr FollowSettings follow{4.5f, 2.4f, 1.4f, 0.5f, pi * 57 / 180, pi * 65 / 180, 8, feel};
constexpr OrbitSettings orbit{{1.5f, 20}, pi / 12, pi * 0.55f, pi / 3, feel};
constexpr FlySettings fly{6, 0.15f, 0.2f, 0.1f, pi - 0.1f, pi / 3};
constexpr std::array frame_rates{24., 30., 60., 144., 240.};

Solid box(Vec3 at, Vec3 half) {
    return Solid{kinetra::box_block(half), Pose{at}};
}

SolidScene floor_only() {
    SolidScene scene;
    scene.insert(box({0, 0, -0.5f}, {60, 60, 0.5f}));
    return scene;
}

SolidScene park() {
    SolidScene scene = floor_only();
    for (int x = -2; x <= 2; ++x)
        for (int y = -2; y <= 2; ++y) {
            const Vec3 at{static_cast<float>(x) * 6 + 3, static_cast<float>(y) * 6 + 3, 0};
            switch ((x * 5 + y + 20) % 4) {
            case 0:
                scene.insert(box(at + Vec3{0, 0, 2}, {0.15f, 0.15f, 2}));
                break;
            case 1:
                scene.insert(box(at + Vec3{0, 0, 1.5f}, {1.5f, 0.1f, 1.5f}));
                break;
            case 2:
                scene.insert(kinetra::tube_between(at + Vec3{-2, 0, 1.2f}, at + Vec3{2, 0.5f, 1.2f}, 0.03f));
                break;
            default:
                scene.insert(box(at + Vec3{0, 0, 2.5f}, {1.2f, 1.2f, 0.2f}));
            }
        }
    return scene;
}

float clearance(const SolidScene &scene, Vec3 at) {
    const auto near = scene.nearest(at);
    return near ? near->surface.distance : std::numeric_limits<float>::infinity();
}

float sight_change(const EyeView &a, const EyeView &b) {
    return length(kinetra::sight_direction(a.turn, a.tilt) - kinetra::sight_direction(b.turn, b.tilt));
}

Followed curving(double time) {
    const auto at = [](double t) {
        const auto s = static_cast<float>(t);
        return Vec3{11 * kinetra::sin(s * 0.41f), 11 * kinetra::sin(s * 0.67f + 1),
                    0.9f + 0.4f * kinetra::sin(s * 2.3f)};
    };
    const Vec3 velocity = (at(time + 0.01) - at(time - 0.01)) / 0.02f;
    return {at(time), velocity, length(velocity)};
}

Followed through_park(double time) {
    constexpr float speed = 6;
    constexpr std::array corners{Vec2{0, -12}, Vec2{0, 0},    Vec2{6, -6},  Vec2{6, 6},
                                 Vec2{12, 6},  Vec2{12, 0},   Vec2{0, 0},   Vec2{-6, 6},
                                 Vec2{-12, 0}, Vec2{-12, -6}, Vec2{-6, -6}, Vec2{-6, -12}};
    float left = static_cast<float>(time) * speed;
    for (std::size_t i = 0;; i = (i + 1) % corners.size()) {
        const Vec2 way = corners[(i + 1) % corners.size()] - corners[i];
        const float size = length(way);
        if (left <= size)
            return {kinetra::at_height(corners[i] + way * (left / size), 0.6f),
                    kinetra::at_height(way * (speed / size), 0), speed};
        left -= size;
    }
}
}

TEST_CASE("a follow camera keeps its place behind a board at every speed, and looks ahead of it") {
    const SolidScene scene = floor_only();
    for (const float speed : {0.6f, 4.f, 15.f}) {
        FollowCamera camera{follow};
        Vec3 point{0, -30, 0.5f};
        camera.cut(scene, {point, {0, speed, 0}, speed});
        for (int i = 0; i < 180; ++i) {
            point.y += speed / 60;
            CHECK_FALSE(camera.advance(scene, {point, {0, speed, 0}, speed}, 1. / 60));
        }
        const EyeView view = camera.view();
        CHECK(length(view.place - (point + Vec3{0, -4.5f, 2.4f})) < 0.01f);
        CHECK(sight_change(view, looking_at(view, point + Vec3{0, 1.4f, 0})) < 0.01f);
        const float share = std::min(1.f, speed / 8);
        CHECK(view.field_of_view == doctest::Approx(pi * (57 + 8 * share) / 180).epsilon(1e-3));
    }
}

TEST_CASE("following has no jump, never enters a shape and never cuts, at any frame rate") {
    const SolidScene scene = park();
    for (const double rate : frame_rates) {
        CAPTURE(rate);
        FollowCamera camera{follow};
        Followed board = through_park(0);
        camera.cut(scene, board);
        EyeView before = camera.view();
        float least = 1, room = 1, fastest = 0, quickest = 0;
        int cuts = 0;
        for (int i = 1; i < static_cast<int>(40 * rate); ++i) {
            const Vec3 was = board.point;
            board = through_park(i / rate);
            room = std::min(room, clearance(scene, board.point));
            cuts += camera.advance(scene, board, 1 / rate);
            const EyeView view = camera.view();
            least = std::min(least, clearance(scene, view.place));
            const float own = length(view.place - before.place) - length(board.point - was);
            fastest = std::max(fastest, own * static_cast<float>(rate));
            quickest = std::max(quickest, sight_change(view, before) * static_cast<float>(rate));
            before = view;
        }
        CHECK(cuts == 0);
        CHECK(least > 0.09f);
        CHECK(fastest < 40);
        CHECK(quickest < 5);
        CHECK(room > 0.3f);
    }
}

TEST_CASE("following ends in the same place at every frame rate, and after one long frame") {
    const SolidScene scene = floor_only();
    const auto end = [&](double rate) {
        FollowCamera camera{follow};
        camera.cut(scene, curving(0));
        for (int i = 1; i <= static_cast<int>(6 * rate); ++i)
            camera.advance(scene, curving(i / rate), 1 / rate);
        return camera.view();
    };
    const EyeView wanted = end(960);
    for (const double rate : frame_rates) {
        CAPTURE(rate);
        CHECK(length(end(rate).place - wanted.place) < 0.03f);
        CHECK(sight_change(end(rate), wanted) < 0.02f);
    }
    const Followed still{{0, 0, 0.5f}, {0, 1, 0}, 0}, turned{{0, 0, 0.5f}, {1, 0, 0}, 0};
    FollowCamera once{follow}, often{follow};
    once.cut(scene, still);
    often.cut(scene, still);
    once.advance(scene, turned, 0);
    CHECK(once.view() == often.view());
    once.advance(scene, turned, 0.5);
    for (int i = 1; i <= 60; ++i) {
        const float angle = pi / 2 * (1 - static_cast<float>(i) / 60);
        often.advance(scene, {still.point, kinetra::at_height(kinetra::unit_vector(angle), 0), 0}, 0.5 / 60);
    }
    CHECK(length(once.view().place - often.view().place) < 0.02f);
}

TEST_CASE("a follow camera hidden behind a wall finds its way back to the board without a cut") {
    SolidScene scene = floor_only();
    scene.insert(box({0, 0, 3}, {0.1f, 6, 3}));
    FollowCamera camera{follow};
    Vec3 point{-8, 5, 0.6f};
    camera.cut(scene, {point, {1, 0, 0}, 4});
    const std::array corners{Vec3{-2, 5, 0.6f}, Vec3{-1, 7.5f, 0.6f}, Vec3{1.5f, 7, 0.6f}, Vec3{1, -4, 0.6f}};
    for (const Vec3 corner : corners)
        while (length(corner - point) > 0.05f) {
            const Vec3 way = normalized(corner - point);
            point = point + way * 0.05f;
            CHECK_FALSE(camera.advance(scene, {point, way, 3}, 1. / 60));
            CHECK(clearance(scene, camera.view().place) > 0.09f);
        }
    for (int i = 0; i < 120; ++i)
        CHECK_FALSE(camera.advance(scene, {point, {0, -1, 0}, 0}, 1. / 60));
    CHECK_FALSE(scene.sweep(camera.view().place, point, 0.05f));
    CHECK(length(camera.view().place - (point + Vec3{0, 4.5f, 2.4f})) < 0.02f);
}

TEST_CASE("a follow camera stands in front of a wall behind the board") {
    SolidScene scene = floor_only();
    scene.insert(box({0, -2, 3}, {6, 0.1f, 3}));
    FollowCamera camera{follow};
    const Vec3 point{0, 0, 0.6f};
    camera.cut(scene, {point, {0, 1, 0}, 0});
    const Vec3 place = camera.view().place;
    CHECK(place.y > -1.71f);
    CHECK(place.y < -1.5f);
    CHECK(clearance(scene, place) == doctest::Approx(0.2f).epsilon(0.02));
}

TEST_CASE("a heading that is too short is held, also from standstill") {
    const SolidScene scene = floor_only();
    FollowCamera camera{follow};
    camera.cut(scene, {{0, 0, 1}, {3, 0, 0}, 3});
    const EyeView before = camera.view();
    for (int i = 0; i < 60; ++i)
        camera.advance(scene, {{0, 0, 1}, {-0.4f, 0.1f, 5}, 3}, 1. / 60);
    CHECK(length(camera.view().place - before.place) < 1e-4f);
    CHECK(before.place.x == doctest::Approx(-4.5f));
}

TEST_CASE("a new camera cuts at its first step, and a cut is reported") {
    const SolidScene scene = floor_only();
    FollowCamera camera{follow};
    CHECK(camera.advance(scene, {{0, 0, 1}, {0, 1, 0}, 0}, 0));
    CHECK_FALSE(camera.advance(scene, {{0, 0, 1}, {0, 1, 0}, 0}, 0.1));
    camera.cut(scene, {{20, 0, 1}, {0, 1, 0}, 0});
    CHECK(length(camera.view().place - Vec3{20, -4.5f, 3.4f}) < 1e-4f);
}

TEST_CASE("taking over a view glides from it, or cuts when a wall stands between") {
    SolidScene scene = floor_only();
    const EyeView from{{6, 6, 5}, 1, 1.2f, 1};
    const Followed board{{0, 0, 1}, {0, 1, 0}, 0};
    FollowCamera camera{follow};
    CHECK(camera.start(scene, from, board));
    CHECK(camera.view() == from);
    Vec3 place = from.place;
    for (int i = 0; i < 240; ++i) {
        CHECK_FALSE(camera.advance(scene, board, 1. / 60));
        CHECK(length(camera.view().place - place) < 1);
        place = camera.view().place;
    }
    CHECK(length(place - Vec3{0, -4.5f, 3.4f}) < 0.01f);
    scene.insert(box({3, 3, 5}, {0.5f, 6, 5}));
    CHECK_FALSE(camera.start(scene, from, board));
    CHECK(length(camera.view().place - Vec3{0, -4.5f, 3.4f}) < 0.01f);
}

TEST_CASE("a shape put on the camera, or a point inside a shape, leaves the camera free") {
    SolidScene scene = floor_only();
    FollowCamera camera{follow};
    const Followed board{{0, 0, 0.6f}, {0, 1, 0}, 0};
    camera.cut(scene, board);
    scene.insert(box(camera.view().place, {0.7f, 0.7f, 0.7f}));
    for (int i = 0; i < 60; ++i) {
        camera.advance(scene, board, 1. / 60);
        CHECK(clearance(scene, camera.view().place) > 0.09f);
    }
    scene.insert(box({0, 0, 1}, {2, 2, 1}));
    scene.insert(box({1, 0, 1.5f}, {2, 2, 1.5f}));
    for (int i = 0; i < 60; ++i) {
        camera.advance(scene, board, 1. / 60);
        CHECK(clearance(scene, camera.view().place) > 0.09f);
    }
    camera.cut(scene, board);
    CHECK(clearance(scene, camera.view().place) > 0.09f);
}

TEST_CASE("an orbit camera circles, tilts and zooms around a rider within its limits") {
    const SolidScene scene = floor_only();
    OrbitCamera camera{orbit, {0, 1, 5}};
    const Vec3 rider{2, 3, 1};
    camera.cut(scene, rider);
    CHECK(length(camera.view().place - rider) == doctest::Approx(5));
    const auto settle = [&] {
        for (int i = 0; i < 300; ++i)
            CHECK_FALSE(camera.advance(scene, rider, 1. / 60));
    };
    camera.turn(pi / 2, 0.2f);
    camera.zoom(3);
    settle();
    const EyeView view = camera.view();
    CHECK(length(view.place - rider) == doctest::Approx(5 / std::pow(1.1f, 3.f)).epsilon(1e-3));
    CHECK(view.turn == doctest::Approx(pi / 2).epsilon(1e-3));
    CHECK(view.tilt == doctest::Approx(1.2f).epsilon(1e-3));
    camera.turn(0, -9);
    camera.zoom(-500);
    CHECK(camera.goal().tilt == orbit.least_tilt);
    CHECK(camera.goal().distance == orbit.distance.maximum);
    camera.zoom(500);
    CHECK(camera.goal().distance == orbit.distance.minimum);
}

TEST_CASE("an orbit camera follows a rider without a jump or a shape at any frame rate") {
    const SolidScene scene = park();
    for (const double rate : frame_rates) {
        CAPTURE(rate);
        OrbitCamera camera{orbit, {0.3f, 1.1f, 7}};
        Vec3 rider = through_park(0).point;
        camera.cut(scene, rider);
        Vec3 before = camera.view().place;
        float least = 1, fastest = 0;
        int cuts = 0;
        for (int i = 1; i < static_cast<int>(30 * rate); ++i) {
            const Vec3 was = rider;
            rider = through_park(i / rate).point;
            camera.turn(static_cast<float>(1.5 / rate), 0);
            cuts += camera.advance(scene, rider, 1 / rate);
            const Vec3 place = camera.view().place;
            least = std::min(least, clearance(scene, place));
            fastest =
                std::max(fastest, (length(place - before) - length(rider - was)) * static_cast<float>(rate));
            before = place;
        }
        CHECK(cuts == 0);
        CHECK(least > 0.09f);
        CHECK(fastest < 65);
    }
}

TEST_CASE("an orbit camera takes over the place of another camera") {
    const SolidScene scene = floor_only();
    OrbitCamera camera{orbit, {0, 1, 5}};
    const EyeView from{{5, -4, 4}, 0.2f, 1.3f, 1.1f};
    CHECK(camera.start(scene, from, {0, 0, 1}));
    CHECK(camera.view() == from);
    for (int i = 0; i < 200; ++i)
        camera.advance(scene, {0, 0, 1}, 1. / 60);
    CHECK(length(camera.view().place - from.place) < 0.01f);
    CHECK(sight_change(camera.view(), looking_at(from, {0, 0, 1})) < 0.01f);
}

TEST_CASE("a flying camera goes where it looks, as far at every frame rate") {
    const SolidScene scene;
    const EyeView from{{0, 0, 5}, -pi / 2, pi / 2, 1};
    for (const double rate : frame_rates) {
        CAPTURE(rate);
        FlyCamera camera{fly, from};
        for (int i = 0; i < static_cast<int>(2 * rate); ++i)
            camera.advance(scene, {0, 1, 0, 0, 0}, 1 / rate);
        CHECK(length(camera.view().place - Vec3{6 * (2 - 0.15f), 0, 5}) < 0.01f);
        const float reached = camera.view().place.x;
        for (int i = 0; i < static_cast<int>(2 * rate); ++i)
            camera.advance(scene, {}, 1 / rate);
        CHECK(camera.view().place.x - reached == doctest::Approx(6 * 0.15f).epsilon(0.01));
    }
    FlyCamera camera{fly, from};
    camera.advance(scene, {1, 0, 0, 0, 0}, 1);
    CHECK(camera.view().place.y < -4);
    camera.start(from);
    camera.advance(scene, {1, 1, 1, 0.5f, 9}, 0);
    CHECK(camera.view().turn == doctest::Approx(0.5f - pi / 2));
    CHECK(camera.view().tilt == fly.most_tilt);
    camera.start(from);
    camera.advance(scene, {1, 1, 1, 0, 0}, 1);
    CHECK(length(camera.view().place - from.place) <= 6);
}

TEST_CASE("a flying camera slides along a wall and stays out of every shape") {
    SolidScene scene = floor_only();
    scene.insert(box({0, 5, 3}, {50, 0.05f, 3}));
    FlyCamera along{fly, {{0, 0, 1}, -pi / 4, pi / 2, 1}};
    for (int i = 0; i < 300; ++i)
        along.advance(scene, {0, 1, 0, 0, 0}, 1. / 60);
    CHECK(along.view().place.x > 15);
    CHECK(along.view().place.y == doctest::Approx(4.75f).epsilon(0.01));

    SolidScene full = park();
    full.insert(Solid{kinetra::Basin{{{2, 1}, 1.8f, {6, 5}, 2.2f}}, Pose{{30, 30, 3}}});
    std::mt19937 random{7};
    FlyCamera camera{fly, {{0, 0, 2}, 0, pi / 2, 1}};
    float least = 1;
    const auto within = [&] { return kinetra::uniform_between(random, -1.f, 1.f); };
    for (int i = 0; i < 600; ++i) {
        if (i % 200 == 100)
            camera.start({{30, 30, 4}, 0, pi / 2, 1});
        FlyInput input;
        input.right = within();
        input.ahead = 1;
        input.up = within();
        input.turn = within() * 2;
        input.tilt = within();
        for (int frame = 0; frame < 20; ++frame) {
            camera.advance(full, input, 1. / 30);
            input.turn = input.tilt = 0;
            least = std::min(least, clearance(full, camera.view().place));
        }
    }
    CHECK(least > 0.18f);
}

TEST_CASE("a camera slides on through a bowl") {
    SolidScene scene;
    scene.insert(Solid{kinetra::Basin{{{2, 1}, 1.8f, {6, 5}, 2.2f}}});
    FlyCamera camera{fly, {{0, 0, -0.5f}, -pi / 2, 1.2f, 1}};
    for (int i = 0; i < 240; ++i)
        camera.advance(scene, {0, 1, 0.6f, 0, 0}, 1. / 60);
    CHECK(camera.view().place.x > 5);
    CHECK(clearance(scene, camera.view().place) > 0.18f);
}

TEST_CASE("the camera rules refuse settings and input they cannot use") {
    const SolidScene scene;
    const auto bad_follow = [](auto change) {
        FollowSettings settings = follow;
        change(settings);
        CHECK_THROWS_AS(FollowCamera{settings}, std::invalid_argument);
    };
    bad_follow([](auto &s) { s.back = -1; });
    bad_follow([](auto &s) { s.back = s.above = 0; });
    bad_follow([](auto &s) { s.look_ahead = not_a_number; });
    bad_follow([](auto &s) { s.hold_heading_below = -1; });
    bad_follow([](auto &s) { s.field_of_view = 0; });
    bad_follow([](auto &s) { s.field_at_full_speed = 3; });
    bad_follow([](auto &s) { s.full_speed = 0; });
    bad_follow([](auto &s) { s.feel.radius = 0; });
    bad_follow([](auto &s) { s.feel.place_seconds = 0; });
    bad_follow([](auto &s) { s.feel.turn_seconds = not_a_number; });
    bad_follow([](auto &s) { s.feel.look_seconds = -1; });
    FollowCamera camera{follow};
    CHECK_THROWS_AS(camera.advance(scene, {{not_a_number, 0, 0}, {}, 0}, 1), std::invalid_argument);
    camera.cut(scene, {});
    CHECK_THROWS_AS(camera.advance(scene, {}, -1), std::invalid_argument);
    CHECK_THROWS_AS(camera.advance(scene, {}, std::numeric_limits<double>::infinity()),
                    std::invalid_argument);

    OrbitSettings turned_over = orbit;
    std::swap(turned_over.least_tilt, turned_over.most_tilt);
    CHECK_THROWS_AS((OrbitCamera{turned_over, OrbitPlace{}}), std::invalid_argument);
    CHECK_THROWS_AS((OrbitCamera{orbit, {not_a_number, 0, 1}}), std::invalid_argument);
    OrbitCamera around{orbit, {}};
    CHECK_THROWS_AS(around.zoom(not_a_number), std::invalid_argument);

    FlySettings standing = fly;
    standing.speed = 0;
    CHECK_THROWS_AS((FlyCamera{standing, {}}), std::invalid_argument);
    FlyCamera flying{fly, {}};
    CHECK_THROWS_AS(flying.advance(scene, {not_a_number, 0, 0, 0, 0}, 1), std::invalid_argument);
    CHECK_THROWS_AS(flying.advance(scene, {}, -1), std::invalid_argument);
}
