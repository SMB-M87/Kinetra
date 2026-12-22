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

struct Moved {
    Vec3 by{};
    bool reported{};
};

template <class Camera, class Goal> Moved covered_by_a_box(Camera camera, const Goal &goal, float half) {
    SolidScene scene = floor_only();
    camera.cut(scene, goal);
    const Vec3 before = camera.view().place;
    scene.insert(box(before, {half, half, half}));
    const bool reported = camera.advance(scene, goal, 1. / 60);
    return {camera.view().place - before, reported};
}

Vec3 within(std::mt19937 &random, Vec3 least, Vec3 most) {
    const float x = kinetra::uniform_between(random, least.x, most.x);
    const float y = kinetra::uniform_between(random, least.y, most.y);
    const float z = kinetra::uniform_between(random, least.z, most.z);
    return {x, y, z};
}

SolidScene clutter(std::mt19937 &random) {
    SolidScene scene;
    std::vector<float> heights;
    for (int i = 0; i < 25 * 25; ++i)
        heights.push_back(kinetra::uniform_between(random, 0.f, 1.2f));
    const std::vector<float> lines = kinetra::even_lines(25, 1);
    scene.insert(Solid{kinetra::Field{{lines, lines, -1}, heights}, Pose{{-12, -12, 0}}});
    for (int i = 0; i < 16; ++i) {
        const Vec3 at = within(random, {-8, -8, 0}, {8, 8, 4});
        const Vec3 half = within(random, {0.02f, 0.02f, 0.02f}, {1.5f, 1.5f, 1.5f});
        const Vec3 axis = within(random, {-1, -1, 0.3f}, {1, 1, 1});
        const float angle = kinetra::uniform_between(random, 0.f, 3.f);
        scene.insert(Solid{kinetra::box_block(half),
                           Pose{at, kinetra::rotation_about(kinetra::normalized(axis), angle)}});
    }
    return scene;
}

class Wanderer {
  public:
    explicit Wanderer(std::mt19937 &random) : random_(random) {
        point_ = within(random_, {-7, -7, 1.5f}, {7, 7, 3});
        turn_away();
    }
    Followed now() const { return {point_, velocity_, length(velocity_)}; }
    Followed later(float seconds) {
        if (kinetra::uniform_between(random_, 0.f, 1.f) < 2 * seconds)
            turn_away();
        point_ = point_ + velocity_ * seconds;
        const auto back = [](float at, float speed, float least, float most) {
            return (at < least && speed < 0) || (at > most && speed > 0) ? -speed : speed;
        };
        velocity_ = {back(point_.x, velocity_.x, -8, 8), back(point_.y, velocity_.y, -8, 8),
                     back(point_.z, velocity_.z, 0.5f, 4)};
        return now();
    }

  private:
    void turn_away() { velocity_ = within(random_, {-6, -6, -1}, {6, 6, 1}); }

    std::mt19937 &random_;
    Vec3 point_, velocity_;
};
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

TEST_CASE("a follow camera right above a board turns with it") {
    const SolidScene scene = floor_only();
    FollowSettings above = follow;
    above.back = above.look_ahead = 0;
    above.above = 6;
    const Vec3 point{1, 2, 0.5f};
    FollowCamera camera{above};
    camera.cut(scene, {point, {0, 1, 0}, 1});
    CHECK(camera.view().turn == doctest::Approx(0));
    for (int i = 0; i < 300; ++i)
        CHECK_FALSE(camera.advance(scene, {point, {1, 0, 0}, 1}, 1. / 60));
    CHECK(camera.view().tilt == doctest::Approx(EyeView::straight_down));
    CHECK(camera.view().turn == doctest::Approx(-pi / 2).epsilon(1e-3));
}

TEST_CASE("a drag turns an orbit camera that looks straight down") {
    const SolidScene scene = floor_only();
    OrbitSettings settings = orbit;
    settings.least_tilt = EyeView::straight_down;
    OrbitCamera camera{settings, {0, EyeView::straight_down, 8}};
    const Vec3 point{1, 2, 0.5f};
    camera.cut(scene, point);
    camera.turn(1, 0);
    for (int i = 0; i < 300; ++i)
        CHECK_FALSE(camera.advance(scene, point, 1. / 60));
    CHECK(camera.view().tilt == doctest::Approx(EyeView::straight_down));
    CHECK(camera.view().turn == doctest::Approx(1).epsilon(1e-3));
}

TEST_CASE("a camera that jumps out of a shape put on it reports the jump") {
    const Vec3 point{0, 0, 0.6f};
    for (const float half : {1.f, 2.f}) {
        CAPTURE(half);
        const Moved following = covered_by_a_box(FollowCamera{follow}, Followed{point, {0, 1, 0}, 0}, half);
        CHECK(length(following.by) > half);
        CHECK(following.reported);
        const Moved circling = covered_by_a_box(OrbitCamera{orbit, {0, 1.2f, 6}}, point, half);
        CHECK(length(circling.by) > half);
        CHECK(circling.reported);
    }
}

TEST_CASE("a camera whose rider walks through a wall reports the frame in which it jumps after it") {
    SolidScene scene;
    scene.insert(box({0, 3, 0}, {50, 0.5f, 50}));
    const auto chase = [&](auto &camera, const auto &rider, Vec3 wanted) {
        camera.cut(scene, rider(0));
        int cuts = 0;
        for (int i = 1; i <= 600; ++i) {
            const Vec3 before = camera.view().place;
            const bool cut = camera.advance(scene, rider(std::min(i, 200)), 1. / 60);
            cuts += cut;
            CHECK(cut == (length(camera.view().place - before) > 1));
        }
        CHECK(cuts == 1);
        CHECK(length(camera.view().place - wanted) < 0.01f);
    };
    const auto point = [](int frame) { return Vec3{0, 0.05f * static_cast<float>(frame), 1}; };
    FollowCamera following{follow};
    chase(following, [&](int frame) { return Followed{point(frame), {0, 3, 0}, 3}; }, {0, 5.5f, 3.4f});
    OrbitCamera circling{orbit, {0, pi / 2, 5}};
    chase(circling, point, {0, 5, 1});
}

TEST_CASE("a new camera refuses a first step back in time or without an end") {
    const SolidScene scene;
    for (const double bad :
         {-1., std::numeric_limits<double>::quiet_NaN(), std::numeric_limits<double>::infinity()}) {
        CAPTURE(bad);
        FollowCamera following{follow};
        CHECK_THROWS_AS(following.advance(scene, {}, bad), std::invalid_argument);
        OrbitCamera circling{orbit, {0, 1, 5}};
        CHECK_THROWS_AS(circling.advance(scene, {}, bad), std::invalid_argument);
    }
}

TEST_CASE("a follow camera trails a steady climb by the climb's speed times its easing time") {
    const SolidScene scene;
    const Vec3 start{0, 0, 1}, velocity{3, 4, 2};
    const float lag = 2 * feel.place_seconds * (1 - std::exp(-1 / feel.place_seconds));
    const Vec3 wanted = start + velocity + Vec3{-0.6f * 4.5f, -0.8f * 4.5f, 2.4f - lag};
    for (const double rate : {1., 7., 60., 1000.}) {
        CAPTURE(rate);
        FollowCamera camera{follow};
        camera.cut(scene, {start, velocity, 5});
        for (int i = 1; i <= static_cast<int>(rate); ++i)
            camera.advance(scene, {start + velocity * static_cast<float>(i / rate), velocity, 5}, 1 / rate);
        CHECK(length(camera.view().place - wanted) < 1e-3f);
    }
}

TEST_CASE("a camera turns the short way past straight back") {
    const SolidScene scene;
    const auto heading = [](float turn) { return kinetra::sight_direction(turn, EyeView::level); };
    FollowCamera following{follow};
    following.cut(scene, {{}, heading(3), 1});
    OrbitCamera circling{orbit, {3, 1.2f, 5}};
    circling.cut(scene, {});
    circling.go({-3, 1.2f, 5});
    for (int i = 0; i < 300; ++i) {
        following.advance(scene, {{}, heading(-3), 1}, 1. / 60);
        circling.advance(scene, {}, 1. / 60);
        CHECK(std::abs(following.view().turn) > 2.9f);
        CHECK(std::abs(circling.view().turn) > 2.9f);
    }
    CHECK(following.view().turn == doctest::Approx(-3).epsilon(1e-3));
    CHECK(circling.view().turn == doctest::Approx(-3).epsilon(1e-3));
}

TEST_CASE("a frame without time moves no camera and loses nothing") {
    const SolidScene scene = floor_only();
    const Followed before{{0, 0, 1}, {0, 1, 0}, 0}, after{{1, 1, 1.5f}, {1, 0, 0}, 5};
    FollowCamera paused{follow}, steady{follow};
    paused.cut(scene, before);
    steady.cut(scene, before);
    const EyeView still = paused.view();
    CHECK_FALSE(paused.advance(scene, after, 0));
    CHECK(paused.view() == still);
    paused.advance(scene, after, 1. / 60);
    steady.advance(scene, after, 1. / 60);
    CHECK(paused.view() == steady.view());
}

TEST_CASE("refused settings leave a camera with those it had") {
    FollowCamera following{follow};
    FollowSettings no_lens = follow;
    no_lens.back = 9;
    no_lens.feel.look_seconds = 0;
    CHECK_THROWS_AS(following.set(no_lens), std::invalid_argument);
    CHECK(following.settings().back == follow.back);
    OrbitCamera circling{orbit, {0, 1, 5}};
    OrbitSettings no_radius = orbit;
    no_radius.distance = {8, 9};
    no_radius.feel.radius = 0;
    CHECK_THROWS_AS(circling.set(no_radius), std::invalid_argument);
    CHECK(circling.settings().distance.maximum == orbit.distance.maximum);
    CHECK(circling.goal().distance == 5);
    FlyCamera flying{fly};
    FlySettings no_field = fly;
    no_field.speed = 60;
    no_field.field_of_view = 0;
    CHECK_THROWS_AS(flying.set(no_field), std::invalid_argument);
    CHECK(flying.settings().speed == fly.speed);
}

TEST_CASE("a flying camera takes a half push at half speed, and goes level to the side") {
    const SolidScene scene;
    const EyeView upward{{}, 0, 2.5f, 1};
    const float reached = 6 * (2 - 0.15f);
    const auto flown = [&](const FlyInput &input) {
        FlyCamera camera{fly, upward};
        for (int i = 0; i < 120; ++i)
            camera.advance(scene, input, 1. / 60);
        return camera.view().place;
    };
    CHECK(length(flown({0, 0.5f, 0, 0, 0}) - kinetra::sight_direction(0, 2.5f) * (reached / 2)) < 0.01f);
    CHECK(length(flown({1, 0, 0, 0, 0}) - Vec3{reached, 0, 0}) < 0.01f);
    CHECK(length(flown({0, 0, -1, 0, 0}) - Vec3{0, 0, -reached}) < 0.01f);
}

TEST_CASE("a fast flying camera does not pass through a thin wall in one long frame") {
    SolidScene scene;
    scene.insert(box({0, 5, 0}, {20, 0.005f, 20}));
    FlySettings fast = fly;
    fast.speed = 200;
    for (const double seconds : {1. / 24, 1., 10.}) {
        CAPTURE(seconds);
        FlyCamera camera{fast};
        for (int i = 0; i < 5; ++i)
            camera.advance(scene, {0, 1, 0, 0, 0}, seconds);
        CHECK(camera.view().place.y < 5);
        CHECK(camera.view().place.y > 4.5f);
    }
}

TEST_CASE("in random clutter a camera stays out of every shape and reports every jump") {
    for (unsigned seed = 0; seed < 12; ++seed) {
        CAPTURE(seed);
        std::mt19937 random{seed};
        const SolidScene scene = clutter(random);
        const float rate = std::array{24.f, 60.f, 144.f}[seed % 3];
        Wanderer rider{random};
        FollowCamera following{follow};
        OrbitCamera circling{orbit, {0, 1.2f, 6}};
        following.cut(scene, rider.now());
        circling.cut(scene, rider.now().point);
        float room = 1, fastest = 0;
        for (int i = 0; i < static_cast<int>(3 * rate); ++i) {
            const Vec3 rider_before = rider.now().point;
            const Vec3 follow_before = following.view().place, orbit_before = circling.view().place;
            const Followed now = rider.later(1 / rate);
            const float ridden = length(now.point - rider_before);
            circling.turn(kinetra::uniform_between(random, -2.f, 2.f) / rate, 0);
            const bool follow_cut = following.advance(scene, now, 1. / static_cast<double>(rate));
            const bool orbit_cut = circling.advance(scene, now.point, 1. / static_cast<double>(rate));
            room = std::min(
                {room, clearance(scene, following.view().place), clearance(scene, circling.view().place)});
            if (!follow_cut)
                fastest = std::max(fastest, (length(following.view().place - follow_before) - ridden) * rate);
            if (!orbit_cut)
                fastest = std::max(fastest, (length(circling.view().place - orbit_before) - ridden) * rate);
        }
        CHECK(room > 0.099f);
        CHECK(fastest < 60);
    }
}

TEST_CASE("a flying camera keeps a tilt outside its limits until it is turned back, and reports a jump") {
    SolidScene scene;
    FlyCamera camera{fly, {{0, 0, 5}, 0, 0.02f, 1}};
    CHECK_FALSE(camera.advance(scene, {}, 1. / 60));
    CHECK(camera.view().tilt == 0.02f);
    camera.advance(scene, {0, 0, 0, 0, -1}, 1. / 60);
    CHECK(camera.view().tilt == 0.02f);
    camera.advance(scene, {0, 0, 0, 0, 0.5f}, 1. / 60);
    camera.advance(scene, {0, 0, 0, 0, -1}, 1. / 60);
    CHECK(camera.view().tilt == fly.least_tilt);
    scene.insert(box({0, 0, 5}, {1, 1, 1}));
    CHECK(camera.advance(scene, {}, 1. / 60));
    CHECK(clearance(scene, camera.view().place) > 0.18f);
    CHECK_FALSE(camera.advance(scene, {}, 1. / 60));
}

TEST_CASE("a camera that eases into straight up or down keeps turning with its rule") {
    const SolidScene scene;
    const Vec3 point{2, 3, 0.5f};
    OrbitSettings settings = orbit;
    settings.least_tilt = EyeView::straight_down;
    settings.most_tilt = EyeView::straight_up;
    for (const float side : {-1.f, 1.f}) {
        CAPTURE(side);
        OrbitCamera camera{settings, {1.2f, pi / 2 + side, 5}};
        const auto wait = [&] {
            for (int i = 0; i < 600; ++i)
                CHECK_FALSE(camera.advance(scene, point, 1. / 60));
        };
        camera.cut(scene, point);
        camera.turn(0, side * 9);
        wait();
        CHECK(camera.view().turn == doctest::Approx(1.2f).epsilon(1e-3));
        camera.turn(1, 0);
        wait();
        CHECK(camera.view().turn == doctest::Approx(2.2f).epsilon(1e-3));
        camera.cut(scene, point);
        CHECK(camera.view().turn == doctest::Approx(2.2f).epsilon(1e-3));
        CHECK(camera.view().tilt == doctest::Approx(pi / 2 + side * pi / 2).epsilon(1e-3));
    }
    FollowSettings above = follow;
    above.back = above.look_ahead = 0;
    above.above = 6;
    FollowCamera camera{above};
    CHECK(camera.start(scene, {{6, 6, 5}, 1, 1.2f, 1}, {point, {0, 1, 0}, 1}));
    for (const Vec3 heading : {Vec3{0, 1, 0}, Vec3{1, 0, 0}}) {
        for (int i = 0; i < 600; ++i)
            CHECK_FALSE(camera.advance(scene, {point, heading, 1}, 1. / 60));
        CHECK(sight_change({{}, camera.view().turn}, looking_at({}, heading)) < 1e-3f);
    }
}

TEST_CASE("a shape placed on the way a camera follows makes it cut, and it says so") {
    SolidScene scene = floor_only();
    scene.insert(box({0, 0, 3}, {0.1f, 6, 3}));
    FollowSettings slow = follow;
    slow.feel.place_seconds = 3;
    FollowCamera camera{slow};
    Vec3 point{-8, 5, 0.6f};
    camera.cut(scene, {point, {1, 0, 0}, 4});
    const auto ride = [&](Vec3 corner) {
        int cuts = 0;
        while (length(corner - point) > 0.05f) {
            const Vec3 way = normalized(corner - point);
            point = point + way * 0.05f;
            cuts += camera.advance(scene, {point, way, 3}, 1. / 60);
        }
        return cuts;
    };
    for (const Vec3 corner :
         {Vec3{-2, 5, 0.6f}, Vec3{-1, 7.5f, 0.6f}, Vec3{1.5f, 7, 0.6f}, Vec3{1, -1, 0.6f}})
        CHECK(ride(corner) == 0);
    REQUIRE(scene.sweep(camera.view().place, point, 0.1f));
    scene.insert(box({5, 5, 3}, {4.8f, 0.02f, 3}));
    int cuts = 0;
    for (int i = 0; i < 600; ++i) {
        const Vec3 before = camera.view().place;
        const bool cut = camera.advance(scene, {point, {0, -1, 0}, 0}, 1. / 60);
        cuts += cut;
        CHECK((cut || length(camera.view().place - before) < 0.5f));
    }
    CHECK(cuts == 1);
    CHECK_FALSE(scene.sweep(camera.view().place, point, 0.1f));
}

TEST_CASE("a camera that starts from inside a shape says that it cut") {
    SolidScene scene = floor_only();
    scene.insert(box({8, 0, 3}, {2, 2, 2}));
    const EyeView inside{{8, 0, 3}, 0, 1.2f, 1};
    FollowCamera following{follow};
    CHECK_FALSE(following.start(scene, inside, {{0, 0, 1}, {0, 1, 0}, 0}));
    CHECK(length(following.view().place - Vec3{0, -4.5f, 3.4f}) < 1e-4f);
    OrbitCamera circling{orbit, {0, 1, 5}};
    CHECK_FALSE(circling.start(scene, inside, {0, 0, 1}));
    CHECK(clearance(scene, circling.view().place) > 0.09f);
    const EyeView close{{8, -2.12f, 3}, 0, 1.2f, 1};
    CHECK(following.start(scene, close, {{0, -4, 1}, {0, 1, 0}, 0}));
    CHECK(following.view() == close);
}

TEST_CASE("a camera keeps its direction when its rider comes up against the wall behind them") {
    SolidScene scene;
    scene.insert(box({0, -1, 0}, {50, 1, 50}));
    OrbitCamera circling{orbit, {0, pi / 2, 5}};
    FollowSettings close = follow;
    close.look_ahead = 0;
    FollowCamera following{close};
    circling.cut(scene, {0, 1, 0});
    following.cut(scene, {{0, 1, 0}, {0, 1, 0}, 1});
    for (int i = 0; i <= 300; ++i) {
        const Vec3 rider{0, std::max(0.01f, 1 - static_cast<float>(i) / 200), 0};
        CHECK_FALSE(circling.advance(scene, rider, 1. / 60));
        CHECK_FALSE(following.advance(scene, {rider, {0, 1, 0}, 1}, 1. / 60));
        CHECK(std::abs(circling.view().turn) < 0.01f);
        CHECK(std::abs(following.view().turn) < 0.01f);
    }
    circling.cut(scene, {0, 0.19f, 0});
    CHECK(circling.view().turn == doctest::Approx(0));
}

TEST_CASE("a fast drag turns an orbit camera all the way, in the direction of the drag") {
    const SolidScene scene;
    OrbitCamera camera{orbit, {0, 1.2f, 5}};
    camera.cut(scene, {});
    float turned = 0;
    const auto advance = [&] {
        const float before = camera.view().turn;
        camera.advance(scene, {}, 1. / 60);
        const float step = kinetra::wrapped_angle(camera.view().turn - before);
        CHECK(step > -1e-3f);
        turned += step;
    };
    camera.turn(3.5f, 0);
    for (int i = 0; i < 300; ++i)
        advance();
    CHECK(turned == doctest::Approx(3.5f).epsilon(1e-3));
    for (int i = 0; i < 360; ++i) {
        if (i < 60)
            camera.turn(0.2f, 0);
        advance();
    }
    CHECK(turned == doctest::Approx(15.5f).epsilon(1e-3));
    CHECK(camera.goal().turn == doctest::Approx(15.5f - 4 * pi).epsilon(1e-3));
}

TEST_CASE("a camera stays under a low roof with its rider, down to a gap as wide as its radius") {
    for (const float gap : {0.22f, 0.25f, 0.3f, 0.35f, 0.45f, 1.f})
        for (const float share : {0.1f, 0.5f, 0.9f}) {
            CAPTURE(gap);
            CAPTURE(share);
            SolidScene scene = floor_only();
            scene.insert(box({0, 0, gap + 0.5f}, {20, 20, 0.5f}));
            FollowCamera camera{follow};
            camera.cut(scene, {{0, 0, gap * share}, {0, 1, 0}, 1});
            CHECK(camera.view().place.z < gap);
            CHECK(clearance(scene, camera.view().place) > 0.09f);
        }
}
