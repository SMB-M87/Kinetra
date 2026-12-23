#include <kinetra/view/edge_mark.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <numbers>
#include <optional>
#include <stdexcept>

using kinetra::angled_view;
using kinetra::at_height;
using kinetra::Camera2D;
using kinetra::edge_mark;
using kinetra::edge_mark_toward;
using kinetra::EdgeMark;
using kinetra::perspective_view;
using kinetra::rotated;
using kinetra::SceneCamera;
using kinetra::SceneView;
using kinetra::Vec2;
using kinetra::Vec3;

namespace {
constexpr Vec2 viewport{800, 600}, inset{40, 30}, middle{400, 300};
constexpr float not_a_number = std::numeric_limits<float>::quiet_NaN();
constexpr float infinity = std::numeric_limits<float>::infinity();

bool close(Vec2 a, Vec2 b, float tolerance = 1e-3f) {
    return kinetra::length(a - b) < tolerance;
}
}

TEST_CASE("a target inside the inset rectangle, its edge included, has no mark") {
    for (const Vec2 target : {middle, Vec2{41, 31}, Vec2{40, 30}, Vec2{760, 570}, Vec2{40, 300}}) {
        CAPTURE(target.x);
        CHECK_FALSE(edge_mark(viewport, inset, target));
    }
    CHECK(edge_mark(viewport, inset, {39, 300}));
    CHECK(edge_mark(viewport, inset, {400, 571}));
}

TEST_CASE("a mark stands on the edge, on the line from the middle to its target") {
    CHECK(edge_mark(viewport, inset, {5000, 300}) == EdgeMark{{760, 300}, {1, 0}});
    CHECK(edge_mark(viewport, inset, {-20, 300}) == EdgeMark{{40, 300}, {-1, 0}});
    CHECK(edge_mark(viewport, inset, {400, -1}) == EdgeMark{{400, 30}, {0, -1}});
    CHECK(edge_mark(viewport, inset, {400, 601}) == EdgeMark{{400, 570}, {0, 1}});
    for (const Vec2 target : {Vec2{1000, 500}, Vec2{-300, -900}, Vec2{790, 599}, Vec2{390, 5000}}) {
        CAPTURE(target.x);
        const auto mark = edge_mark(viewport, inset, target);
        REQUIRE(mark);
        const Vec2 along = target - middle;
        CHECK(close(mark->direction, along / kinetra::length(along)));
        CHECK(close(mark->place, middle + mark->direction * kinetra::distance(mark->place, middle)));
        CHECK((mark->place.x == 40 || mark->place.x == 760 || mark->place.y == 30 || mark->place.y == 570));
        CHECK_FALSE(edge_mark(viewport, inset, mark->place));
    }
}

TEST_CASE("a direction of any length gives the mark of a target that way") {
    const Vec2 direction{3, -1};
    const auto mark = edge_mark(viewport, inset, middle + direction * 1000);
    REQUIRE(mark);
    for (const float length : {1e-30f, 1.f, 1e30f}) {
        CAPTURE(length);
        const auto same = edge_mark_toward(viewport, inset, direction * length);
        REQUIRE(same);
        CHECK(close(same->place, mark->place));
        CHECK(close(same->direction, mark->direction));
    }
    CHECK_FALSE(edge_mark_toward(viewport, inset, {0, 0}));
}

TEST_CASE("a viewport smaller than its insets keeps the mark in the middle") {
    for (const Vec2 small : {Vec2{60, 50}, Vec2{0, 0}}) {
        CAPTURE(small.x);
        const Vec2 center = small / 2;
        CHECK_FALSE(edge_mark(small, inset, center));
        CHECK(edge_mark(small, inset, center + Vec2{0, 900}) == EdgeMark{center, {0, 1}});
        const auto slanted = edge_mark(small, inset, center + Vec2{-30, 40});
        REQUIRE(slanted);
        CHECK(slanted->place == center);
        CHECK(close(slanted->direction, {-0.6f, 0.8f}));
    }
    CHECK(edge_mark({60, 600}, inset, {30, 5000}) == EdgeMark{{30, 570}, {0, 1}});
}

TEST_CASE("values that are not finite and negative sizes are refused") {
    for (const float bad : {not_a_number, infinity, -infinity}) {
        CHECK_THROWS_AS(edge_mark(viewport, inset, Vec2{bad, 0}), std::invalid_argument);
        CHECK_THROWS_AS(edge_mark({800, bad}, inset, Vec2{0, 0}), std::invalid_argument);
        CHECK_THROWS_AS(edge_mark(viewport, {bad, 0}, Vec2{0, 0}), std::invalid_argument);
        CHECK_THROWS_AS(edge_mark_toward(viewport, inset, {0, bad}), std::invalid_argument);
        const SceneCamera eye{Camera2D{{0, 0}, 20, viewport}, perspective_view};
        CHECK_THROWS_AS(edge_mark(eye, inset, Vec3{bad, 0, 0}), std::invalid_argument);
    }
    CHECK_THROWS_AS(edge_mark({-1, 600}, inset, Vec2{0, 0}), std::invalid_argument);
    CHECK_THROWS_AS(edge_mark(viewport, {0, -1}, Vec2{0, 0}), std::invalid_argument);
}

TEST_CASE("in every view a point in the world has the mark of its place on the screen") {
    const Camera2D camera{{12, -7}, 20, viewport};
    for (const SceneView &view :
         {SceneView{}, angled_view, perspective_view, turned(perspective_view, 1, 0)}) {
        CAPTURE(int(view.mode));
        const SceneCamera eye{camera, view};
        CHECK_FALSE(edge_mark(eye, inset, at_height(camera.position, 0)));
        for (const Vec2 aside : {Vec2{60, 5}, Vec2{-60, 5}, Vec2{8, 90}, Vec2{-3, -28}}) {
            CAPTURE(aside.x);
            const Vec3 point = at_height(camera.position + rotated(aside, view.turn), 0);
            const auto pixel = eye.screen(point);
            REQUIRE(pixel);
            CHECK(edge_mark(eye, inset, point) == edge_mark(viewport, inset, *pixel));
            const auto mark = edge_mark(eye, inset, point);
            REQUIRE(mark);
            const auto toward = edge_mark_toward(viewport, inset, eye.screen_direction(point));
            REQUIRE(toward);
            CHECK(close(toward->place, mark->place, 0.1f));
            CHECK(close(toward->direction, mark->direction));
        }
    }
}

TEST_CASE("a target behind the eye has a mark on the side one turns to") {
    const Camera2D camera{{0, 0}, 20, viewport};
    for (const float turn : {0.f, 2.f}) {
        CAPTURE(turn);
        const SceneView view = turned(perspective_view, turn, 0);
        const SceneCamera eye{camera, view};
        const auto mark = [&](Vec2 floor) {
            const Vec3 point = at_height(rotated(floor, view.turn), 0);
            REQUIRE_FALSE(eye.screen(point));
            const auto found = edge_mark(eye, inset, point);
            REQUIRE(found);
            return *found;
        };
        const EdgeMark back = mark({0, -500}), left = mark({-300, -500}), right = mark({300, -500});
        CHECK(close(back.place, {400, 570}, 0.1f));
        CHECK(close(back.direction, {0, 1}));
        CHECK(left.direction.x < -0.3f);
        CHECK(left.direction.y > 0.3f);
        CHECK(right.direction.x > 0.3f);
        CHECK(close(right.place + left.place, {800, 2 * right.place.y}, 0.1f));
        CHECK(close(edge_mark(eye, inset, at_height(rotated({0, -20}, view.turn), 0))->place, back.place,
                    0.1f));
    }
}

TEST_CASE("a mark stands on the rectangle and never outside it, for any viewport and way") {
    constexpr int ways = 360;
    for (const Vec2 size : {Vec2{1279, 719}, Vec2{333.3f, 1000.1f}, Vec2{4096, 90.7f}})
        for (const Vec2 room : {Vec2{0, 0}, Vec2{33.3f, 17.7f}, Vec2{0.1f, 45}}) {
            CAPTURE(size.x);
            CAPTURE(room.x);
            const kinetra::ui::Rect area = kinetra::ui::inset(kinetra::ui::Rect{{0, 0}, size}, room);
            int astray = 0;
            for (int way = 0; way < ways; ++way) {
                const float angle = 2 * std::numbers::pi_v<float> * float(way) / ways;
                const auto mark = edge_mark_toward(size, room, kinetra::unit_vector(angle));
                REQUIRE(mark);
                const float to_edge = std::min({mark->place.x - area.left(), area.right() - mark->place.x,
                                                mark->place.y - area.top(), area.bottom() - mark->place.y});
                if (edge_mark(size, room, mark->place) || to_edge > 1e-3f)
                    ++astray;
            }
            CHECK(astray == 0);
        }
}

TEST_CASE("the mark of a target that moves past the eye slides on without a jump") {
    const Camera2D camera{{12, -7}, 20, viewport};
    constexpr int steps = 3000;
    for (const float turn : {0.f, 2.f, -1.f})
        for (const float height : {0.f, 3.f})
            for (const float side : {-20.f, 5.f}) {
                CAPTURE(turn);
                CAPTURE(height);
                CAPTURE(side);
                const SceneView view = turned(perspective_view, turn, 0);
                const SceneCamera eye{camera, view};
                std::optional<EdgeMark> last;
                int seen = 0, behind = 0;
                float widest = 0;
                for (int step = 0; step < steps; ++step) {
                    const Vec2 floor{side, -20 - 0.01f * float(step)};
                    const Vec3 point = at_height(camera.position + rotated(floor, view.turn), height);
                    const auto mark = edge_mark(eye, inset, point);
                    REQUIRE(mark);
                    ++(eye.screen(point) ? seen : behind);
                    if (last)
                        widest = std::max(widest, kinetra::distance(mark->place, last->place));
                    last = mark;
                }
                CHECK(seen > 0);
                CHECK(behind > 0);
                CHECK(widest < 1);
            }
}
