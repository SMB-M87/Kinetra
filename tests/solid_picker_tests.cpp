#include <kinetra/view/scene_camera.h>
#include <kinetra/view/solid_picker.h>

#include <doctest/doctest.h>

#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <memory>
#include <optional>
#include <stdexcept>
#include <vector>

using namespace kinetra;

namespace {
const Camera2D camera{{3, -2}, 20, {800, 600}};
const std::array<SceneView, 6> tilted_views{
    angled_view,
    turned(angled_view, radians(25), radians(10)),
    turned(angled_view, radians(-160), 0),
    perspective_view,
    turned(perspective_view, radians(70), radians(-20)),
    {ViewMode::perspective, radians(45), radians(20), minimum_field_of_view}};
constexpr float not_a_number = std::numeric_limits<float>::quiet_NaN();

std::shared_ptr<const SolidMesh> shared_mesh(Mesh mesh) {
    return std::make_shared<const SolidMesh>(std::move(mesh));
}

Vec2 toward_viewer(const SceneView &view, float distance) {
    return rotated({0, -distance}, view.turn);
}
}

TEST_CASE("of two solids under a pixel the one nearer the eye is picked, whatever the order") {
    for (const SceneView &view : tilted_views)
        for (const bool near_first : {true, false}) {
            CAPTURE(int(view.mode));
            CAPTURE(view.turn);
            const SceneCamera eye{camera, view};
            const Vec2 near = camera.position + toward_viewer(view, 1), far = camera.position;
            SolidPicker solids;
            solids.box(near_first ? near : far, {0.4f, 0.4f}, view.turn, {0, 3});
            solids.box(near_first ? far : near, {0.4f, 0.4f}, view.turn, {0, 3});
            const std::size_t near_index = near_first ? 0 : 1;
            CHECK(solids.nearest(eye, *eye.screen(at_height(far, 0.1f))) == near_index);
            CHECK(solids.nearest(eye, *eye.screen(at_height(near, 3))) == near_index);
            CHECK(solids.nearest(eye, *eye.screen(at_height(far, 3))) == 1 - near_index);
            CHECK_FALSE(solids.nearest(eye, *eye.screen(at_height(far + toward_viewer(view, 5), 0))));
        }
}

TEST_CASE("a pick is exact on the solid and misses the empty corners of its screen rectangle") {
    const SceneCamera eye{camera, turned(angled_view, radians(45), 0)};
    SolidPicker solids;
    solids.box({3, -2}, {2, 2}, 0, {0, 1});
    const auto bounds = screen_bounds(eye, {{1, -4}, {5, 0}}, 0, 1);
    REQUIRE(bounds);
    const Vec2 corner = bounds->corner + Vec2{2, 2};
    CHECK(bounds->contains(corner));
    CHECK_FALSE(solids.nearest(eye, corner));
    CHECK(solids.nearest(eye, bounds->center()) == 0);
}

TEST_CASE("in a flat view the last solid over the floor point is picked, as it is drawn") {
    const SceneCamera eye{camera};
    SolidPicker solids;
    solids.box({3, -2}, {2, 2}, 0, {0, 9});
    solids.circle({4, -2}, 1, {0, 1});
    solids.line({0, 5}, {6, 5}, 0.5f, {0, 1});
    solids.polygon(std::array{Vec2{-4, 0}, Vec2{-2, 0}, Vec2{-3, 2}}, {0, 1});
    solids.mesh(shared_mesh(sphere_mesh()), {-3, -6, 0}, {1, 1, 2}, 0);
    const auto at = [&](Vec2 point) { return solids.nearest(eye, camera.world_to_screen(point)); };
    CHECK(at({2, -2}) == 0);
    CHECK(at({4, -2}) == 1);
    CHECK(at({4.9f, -2}) == 1);
    CHECK(at({4.9f, -1.2f}) == 0);
    CHECK(at({3, 5.2f}) == 2);
    CHECK_FALSE(at({3, 5.3f}));
    CHECK(at({-3, 0.5f}) == 3);
    CHECK_FALSE(at({-2.2f, 1.5f}));
    CHECK(at({-3.9f, -6}) == 4);
    CHECK_FALSE(at({-3.9f, -6.9f}));
}

TEST_CASE("every shape is met on its side and on its top, and just beside it nothing is") {
    const std::vector<Vec2> outline{{1, 0}, {0.3f, 0.9f}, {-0.8f, 0.6f}, {-0.8f, -0.6f}, {0.3f, -0.9f}};
    const auto ball = shared_mesh(sphere_mesh()), brick = shared_mesh(box_mesh());
    for (const SceneView &view : tilted_views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        const SceneCamera eye{camera, view};
        std::array<SolidPicker, 6> shapes;
        shapes[0].box({}, {1, 1}, view.turn, {0.5f, 1});
        shapes[1].circle({}, 1, {0.5f, 1});
        shapes[2].polygon(outline, {0.5f, 1});
        shapes[3].line(rotated({-1, 0}, view.turn), rotated({1, 0}, view.turn), 2, {0.5f, 1});
        shapes[4].mesh(brick, {0, 0, 0.5f}, {1, 1, 1}, view.turn);
        shapes[5].mesh(ball, {0, 0, 0.5f}, {1, 1, 1}, 0);
        for (std::size_t i = 0; i < shapes.size(); ++i) {
            CAPTURE(i);
            CHECK(shapes[i].nearest(eye, *eye.screen({0, 0, 1.5f})) == 0);
            CHECK(shapes[i].nearest(eye, *eye.screen({0, 0, 1})) == 0);
            CHECK_FALSE(shapes[i].nearest(eye, *eye.screen(at_height(toward_viewer(view, 1.05f), 0.4f))));
            const Vec2 aside = rotated({1.05f, 0}, view.turn);
            CHECK_FALSE(shapes[i].nearest(eye, *eye.screen(at_height(aside, 1))));
        }
        for (const std::size_t i : {0u, 1u, 3u, 4u})
            CHECK(shapes[i].nearest(eye, *eye.screen(at_height(toward_viewer(view, 0.98f), 0.6f))) == 0);
    }
}

TEST_CASE("a rounded shape is met where its corner is round") {
    const std::array square{Vec2{-1, -1}, Vec2{1, -1}, Vec2{1, 1}, Vec2{-1, 1}};
    const SceneView from_above{ViewMode::angled};
    for (const SceneView &view : {SceneView{}, from_above}) {
        const SceneCamera eye{camera, view};
        SolidPicker solids;
        solids.shape(convex_hull(square, 0.5f), {0, 1});
        const auto at = [&](Vec2 point) { return solids.nearest(eye, *eye.screen(at_height(point, 1))); };
        CHECK(at({0, 0}) == 0);
        CHECK(at({1.45f, 0.5f}) == 0);
        CHECK(at({1.34f, 1.34f}) == 0);
        CHECK_FALSE(at({1.37f, 1.37f}));
        CHECK_FALSE(at({1.55f, 0}));
    }
}

TEST_CASE("equal heights go to the last one added, and what stands on a top is above it") {
    for (const SceneView &view : tilted_views) {
        const SceneCamera eye{camera, view};
        SolidPicker solids;
        solids.box({3, -2}, {1, 1}, 0, {0.1f, 0.2f});
        solids.circle({3, -2}, 0.5f, {0.3f, 0});
        CHECK(solids.nearest(eye, *eye.screen({3, -2, 0.3f})) == 1);
        SolidPicker other;
        other.circle({3, -2}, 0.5f, {0.3f, 0});
        other.box({3, -2}, {1, 1}, 0, {0.1f, 0.2f});
        CHECK(other.nearest(eye, *eye.screen({3, -2, 0.3f})) == 1);
        other.box({3, -2}, {0.2f, 0.2f}, 0, {0.3f, 0.5f});
        other.box({3, -2}, {1, 1}, 0, {0, 0.3f});
        CHECK(other.nearest(eye, *eye.screen({3, -2, 0.8f})) == 2);
    }
}

TEST_CASE("far from the origin a pick stays exact") {
    const Camera2D far{{90000, -80000}, 20, {800, 600}};
    for (const SceneView &view : tilted_views) {
        const SceneCamera eye{far, view}, near{Camera2D{{0, 0}, 20, {800, 600}}, view};
        SolidPicker there, here;
        there.box(far.position + Vec2{1, 1}, {2, 1}, 0.5f, {0, 2});
        here.box({1, 1}, {2, 1}, 0.5f, {0, 2});
        int differing = 0;
        for (int y = 200; y < 400; y += 5)
            for (int x = 300; x < 500; x += 5)
                differing +=
                    there.nearest(eye, {float(x), float(y)}) != here.nearest(near, {float(x), float(y)});
        CHECK(differing <= 3);
    }
}

TEST_CASE("a solid cut by the eye does not hide what is seen through the cut") {
    const SceneCamera eye{camera, perspective_view};
    const Vec2 pixel{400, 590};
    const Ray3 ray = eye.ray(pixel);
    const Vec2 foot = eye.ground(pixel);
    SolidPicker solids;
    solids.box({ray.origin.x, ray.origin.y}, {0.5f, 0.5f}, 0, {0, 2 * ray.origin.z});
    CHECK_FALSE(solids.nearest(eye, pixel));
    solids.box(foot, {1, 1}, 0, {0, 0.1f});
    CHECK(solids.nearest(eye, pixel) == 1);
}

TEST_CASE("a wall without thickness is met from the side, and nothing outside the window is met") {
    const SceneCamera eye{camera, angled_view};
    SolidPicker solids;
    solids.box({3, -2}, {2, 0}, 0, {0, 2});
    CHECK(solids.nearest(eye, *eye.screen({3, -2, 1})) == 0);
    solids.box({3, -2}, {1000, 1000}, 0, {0, 0});
    for (const SceneView &view : {SceneView{}, angled_view, perspective_view}) {
        CHECK(solids.nearest(SceneCamera{camera, view}, {0, 0}) == 1);
        CHECK_FALSE(solids.nearest(SceneCamera{camera, view}, {-1, 5}));
        CHECK_FALSE(solids.nearest(SceneCamera{camera, view}, camera.viewport));
    }
    CHECK(solids.size() == 2);
    solids.clear();
    CHECK(solids.size() == 0);
    CHECK_FALSE(solids.nearest(eye, {400, 300}));
}

TEST_CASE("a picker refuses what the solids refuse") {
    SolidPicker solids;
    CHECK_THROWS_AS(solids.box({not_a_number, 0}, {1, 1}, 0, {0, 1}), std::invalid_argument);
    CHECK_THROWS_AS(solids.box({}, {1, -1}, 0, {0, 1}), std::invalid_argument);
    CHECK_THROWS_AS(solids.circle({}, -1, {0, 1}), std::invalid_argument);
    CHECK_THROWS_AS(solids.circle({}, 1, {0, -1}), std::invalid_argument);
    CHECK_THROWS_AS(solids.line({}, {1, 1}, -1, {0, 1}), std::invalid_argument);
    CHECK_THROWS_AS(solids.polygon(std::array{Vec2{0, 0}, Vec2{4, 0}, Vec2{1, 1}, Vec2{0, 4}}, {0, 1}),
                    std::invalid_argument);
    CHECK_THROWS_AS(solids.shape(ConvexShape{}, {0, 1}), std::invalid_argument);
    CHECK_THROWS_AS(solids.mesh(nullptr, {0, 0, 0}, {1, 1, 1}, 0), std::invalid_argument);
    const SolidMesh brick{box_mesh()};
    CHECK_THROWS_AS(solids.mesh({std::shared_ptr<const SolidMesh>{}, &brick}, {0, 0, 0}, {1, 1, 1}, 0),
                    std::invalid_argument);
    CHECK(solids.size() == 0);
}
