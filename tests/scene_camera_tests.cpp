#include <kinetra/view/scene_camera.h>

#include <doctest/doctest.h>

#include <array>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <vector>

using kinetra::Aabb;
using kinetra::at_height;
using kinetra::Camera2D;
using kinetra::Mat4;
using kinetra::radians;
using kinetra::SceneCamera;
using kinetra::SceneView;
using kinetra::Vec2;
using kinetra::Vec3;
using kinetra::Vec4;
using kinetra::ViewMode;

namespace {
constexpr float not_a_number = std::numeric_limits<float>::quiet_NaN();
constexpr float infinity = std::numeric_limits<float>::infinity();
constexpr float pixel_tolerance = 0.02f;

const std::array cameras{Camera2D{{0, 0}, 20, {1280, 800}}, Camera2D{{1920, -1200}, 0.3f, {1280, 800}},
                         Camera2D{{-37.5f, 412.25f}, 4, {390, 844}}};
constexpr std::array turns{0.f, 20.f, 45.f, -90.f, 180.f};

std::vector<SceneView> tilted_views() {
    std::vector<SceneView> views;
    for (const float turn : turns)
        for (const float tilt : {0.f, 30.f, 45.f, 57.5f, 80.f}) {
            views.push_back({ViewMode::angled, radians(tilt), radians(turn), 0});
            for (const float field_of_view : {1.f, 45.f, 100.f})
                views.push_back(
                    {ViewMode::perspective, radians(tilt), radians(turn), radians(field_of_view)});
        }
    return views;
}

std::vector<Vec2> window_grid(Vec2 viewport) {
    constexpr int steps = 4;
    std::vector<Vec2> pixels;
    for (int y = 0; y <= steps; ++y)
        for (int x = 0; x <= steps; ++x)
            pixels.push_back({viewport.x * float(x) / steps, viewport.y * float(y) / steps});
    return pixels;
}

float pixels_between(Vec2 a, Vec2 b) {
    return kinetra::length(a - b);
}

Vec3 clip_position(const Mat4 &matrix, Vec3 point) {
    const Vec4 clip = matrix * Vec4{point.x, point.y, point.z, 1};
    return Vec3{clip.x, clip.y, clip.z} / clip.w;
}
Vec2 drawn_pixel(const SceneCamera &eye, Vec3 point) {
    const Vec3 clip = clip_position(eye.matrix(), point);
    const Vec2 viewport = eye.camera().viewport;
    return {(1 + clip.x) * viewport.x / 2, (1 - clip.y) * viewport.y / 2};
}
}

TEST_CASE("a flat view places and picks exactly like Camera2D, whatever its angles say") {
    for (const auto &camera : cameras)
        for (const SceneView view : {SceneView{}, SceneView{ViewMode::flat, 1, 2, 3}}) {
            const SceneCamera eye{camera, view};
            CHECK(eye.view() == SceneView{});
            for (const Vec2 pixel : window_grid(camera.viewport)) {
                const Vec2 point = camera.screen_to_world(pixel);
                CHECK(eye.ground(pixel) == point);
                CHECK(eye.screen(at_height(point, 0)) == camera.world_to_screen(point));
                CHECK(eye.screen(at_height(point, 50)) == camera.world_to_screen(point));
            }
        }
}

TEST_CASE("a floor point comes back from the pixel it is seen at, in every view, tilt and turn") {
    for (const auto &camera : cameras)
        for (const SceneView view : tilted_views()) {
            CAPTURE(int(view.mode));
            CAPTURE(view.tilt);
            CAPTURE(view.turn);
            CAPTURE(view.field_of_view);
            const SceneCamera eye{camera, view};
            for (const Vec2 pixel : window_grid(camera.viewport)) {
                CAPTURE(pixel.x);
                CAPTURE(pixel.y);
                const Vec2 point = eye.ground(pixel);
                REQUIRE(kinetra::finite(point));
                const auto seen = eye.screen(at_height(point, 0));
                REQUIRE(seen);
                CHECK(pixels_between(*seen, pixel) < 0.05f);
            }
        }
}

TEST_CASE("the matrix draws a point at the pixel that screen names, inside the depth range") {
    for (const auto &camera : cameras)
        for (const SceneView view : tilted_views()) {
            CAPTURE(int(view.mode));
            CAPTURE(view.tilt);
            CAPTURE(view.turn);
            CAPTURE(view.field_of_view);
            const SceneCamera eye{camera, view};
            const float view_height = camera.world_length(camera.viewport.y);
            for (const Vec2 pixel : window_grid(camera.viewport))
                for (const float height : {-0.05f, 0.f, 0.1f, 0.3f}) {
                    const Vec3 point = at_height(eye.ground(pixel), height * view_height);
                    const auto seen = eye.screen(point);
                    if (!seen)
                        continue;
                    CHECK(pixels_between(drawn_pixel(eye, point), *seen) < 0.1f);
                    CHECK(std::abs(clip_position(eye.matrix(), point).z) <= 1);
                }
        }
}

TEST_CASE("the matrix has its columns in OpenGL's order") {
    const Mat4 matrix = Mat4::from_rows({1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16});
    CHECK(matrix.columns == std::array<float, 16>{1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11, 15, 4, 8, 12, 16});
    CHECK(matrix * Vec4{1, 0, 0, 1} == Vec4{5, 13, 21, 29});
    CHECK(Mat4{} * Vec4{1, 2, 3, 4} == Vec4{1, 2, 3, 4});

    const Mat4 flat = SceneCamera{Camera2D{{3, 4}, 10, {200, 100}}}.matrix();
    CHECK(flat.columns[0] == doctest::Approx(0.1f));
    CHECK(flat.columns[5] == doctest::Approx(0.2f));
    CHECK(flat.columns[12] == doctest::Approx(-0.3f));
    CHECK(flat.columns[13] == doctest::Approx(-0.8f));
    CHECK(flat.columns[15] == 1);
}

TEST_CASE("an angled view shortens the floor by the cosine of its tilt and lifts heights by the sine") {
    const Camera2D camera{{0, 0}, 10, {800, 600}};
    const SceneCamera eye{camera, {ViewMode::angled, radians(60), 0, 0}};
    CHECK(pixels_between(*eye.screen({5, 0, 0}), {450, 300}) < pixel_tolerance);
    CHECK(pixels_between(*eye.screen({0, 10, 0}), {400, 250}) < pixel_tolerance);
    CHECK(pixels_between(*eye.screen({0, 0, 10}), {400, 300 - 86.6025f}) < pixel_tolerance);
}

TEST_CASE("a turned angled view has known floor points and pixels") {
    const Camera2D camera{{100, 200}, 10, {800, 600}};
    for (const float degrees : {20.f, 45.f}) {
        CAPTURE(degrees);
        const float turn = radians(degrees), cosine = std::cos(turn), sine = std::sin(turn);
        const SceneCamera eye{camera, {ViewMode::angled, radians(60), turn, 0}};
        const auto seen = [&](Vec3 offset) { return *eye.screen(Vec3{100, 200, 0} + offset); };
        CHECK(pixels_between(seen({cosine * 10, sine * 10, 0}), {500, 300}) < pixel_tolerance);
        CHECK(pixels_between(seen({-sine * 10, cosine * 10, 0}), {400, 250}) < pixel_tolerance);
        CHECK(pixels_between(seen({10, 0, 0}), {400 + 100 * cosine, 300 + 50 * sine}) < pixel_tolerance);
        CHECK(pixels_between(seen({0, 0, 10}), {400, 300 - 86.6025f}) < pixel_tolerance);
        CHECK(kinetra::distance(eye.ground({500, 300}), {100 + cosine * 10, 200 + sine * 10}) < 0.001f);
        CHECK(kinetra::distance(eye.ground({400, 250}), {100 - sine * 10, 200 + cosine * 10}) < 0.001f);
    }
}

TEST_CASE("screen bounds under a turned angled view hold the whole solid and nothing more") {
    const Camera2D camera{{0, 0}, 10, {800, 600}};
    const Aabb box{{-2, -1}, {2, 1}};
    for (const float degrees : {20.f, 45.f}) {
        CAPTURE(degrees);
        const float turn = radians(degrees), cosine = std::cos(turn), sine = std::sin(turn);
        const SceneCamera eye{camera, {ViewMode::angled, radians(60), turn, 0}};
        const auto bounds = kinetra::screen_bounds(eye, box, 1, 3);
        REQUIRE(bounds);
        const float half_width = 10 * (2 * cosine + sine), half_depth = 5 * (2 * sine + cosine);
        const float rise = 10 * std::sin(radians(60));
        CHECK(bounds->left() == doctest::Approx(400 - half_width));
        CHECK(bounds->right() == doctest::Approx(400 + half_width));
        CHECK(bounds->bottom() == doctest::Approx(300 - rise + half_depth));
        CHECK(bounds->top() == doctest::Approx(300 - 4 * rise - half_depth));
    }
}

TEST_CASE("screen bounds in a flat view equal the box between two Camera2D corners") {
    for (const auto &camera : cameras) {
        const Aabb box{camera.position - Vec2{3, 2}, camera.position + Vec2{5, 1}};
        const auto bounds = kinetra::screen_bounds(SceneCamera{camera}, box, 0, 100);
        REQUIRE(bounds);
        const Vec2 low = camera.world_to_screen({box.min.x, box.max.y});
        const Vec2 high = camera.world_to_screen({box.max.x, box.min.y});
        CHECK(*bounds == kinetra::ui::Rect{low, high - low});
    }
}

TEST_CASE("screen bounds cut a solid at the eye and are empty behind it") {
    const Camera2D camera{{0, 0}, 1, {800, 600}};
    const SceneCamera eye{camera, kinetra::perspective_view};
    const Vec3 origin = eye.ray({400, 300}).origin;
    const Vec2 below{origin.x, origin.y};
    const Aabb tower{below + Vec2{-5, 150}, below + Vec2{5, 160}};
    const auto cut = kinetra::screen_bounds(eye, tower, 0, 10000);
    const auto low = kinetra::screen_bounds(eye, tower, 0, 100);
    REQUIRE(cut);
    REQUIRE(low);
    CHECK(kinetra::finite(cut->corner));
    CHECK(kinetra::finite(cut->size));
    CHECK(cut->top() < 0);
    CHECK(cut->top() < low->top());
    CHECK(cut->bottom() >= low->bottom());
    CHECK_FALSE(kinetra::screen_bounds(eye, tower, 2 * origin.z, 100));
}

TEST_CASE("the zoom at the point looked at is the camera's in every view") {
    for (const auto &camera : cameras)
        for (const SceneView view : tilted_views()) {
            const SceneCamera eye{camera, view};
            const Vec3 focus = at_height(camera.position, 0);
            CHECK(eye.pixels_per_unit(focus) == camera.pixels_per_unit);
            CHECK(eye.depth(focus) == 0);
            CHECK(pixels_between(*eye.screen(focus), camera.viewport / 2) == 0);
            const Vec2 step = kinetra::unit_vector(eye.view().turn) / camera.pixels_per_unit;
            const auto seen = eye.screen(at_height(camera.position + step, 0));
            CHECK(pixels_between(*seen, camera.viewport / 2) == doctest::Approx(1).epsilon(0.002));
        }
}

TEST_CASE("in perspective what is nearer the eye is larger and has a smaller depth") {
    const Camera2D camera{{0, 0}, 1, {800, 600}};
    const SceneCamera eye{camera, kinetra::perspective_view};
    const Vec3 near = at_height(eye.ground({400, 600}), 0), far = at_height(eye.ground({400, 0}), 0);
    CHECK(eye.depth(near) < 0);
    CHECK(eye.depth(far) > 0);
    CHECK(eye.pixels_per_unit(near) > camera.pixels_per_unit);
    CHECK(eye.pixels_per_unit(far) < camera.pixels_per_unit);
    CHECK(eye.depth({0, 0, 10}) < eye.depth({0, 0, 0}));
}

TEST_CASE("a point behind the eye has no pixel and no zoom") {
    const SceneCamera eye{Camera2D{}, kinetra::perspective_view};
    const kinetra::Ray3 ray = eye.ray({640, 400});
    CHECK(eye.screen(ray.at(10)));
    CHECK_FALSE(eye.screen(ray.at(-10)));
    CHECK(eye.pixels_per_unit(ray.at(-10)) == 0);
}

TEST_CASE("a ray runs from the eye's side through every point seen at its pixel") {
    for (const auto &camera : cameras)
        for (const SceneView view : tilted_views()) {
            CAPTURE(int(view.mode));
            CAPTURE(view.tilt);
            CAPTURE(view.turn);
            const SceneCamera eye{camera, view};
            for (const Vec2 pixel : window_grid(camera.viewport)) {
                const auto ray = eye.ray(pixel);
                CHECK(kinetra::length(ray.direction) == doctest::Approx(1));
                CHECK(ray.direction.z < 0);
                const float reach = -ray.origin.z / ray.direction.z;
                CHECK(reach > 0);
                for (const float share : {0.9f, 1.f}) {
                    const auto seen = eye.screen(ray.at(reach * share));
                    REQUIRE(seen);
                    CHECK(pixels_between(*seen, pixel) < 0.2f);
                }
            }
        }
}

TEST_CASE("the tilt plus half the field of view stays at 80 degrees or less") {
    const auto limited = [](ViewMode mode, float tilt, float field_of_view) {
        return kinetra::limited({mode, radians(tilt), 0, radians(field_of_view)});
    };
    CHECK(limited(ViewMode::angled, 89, 70).tilt == radians(80));
    CHECK(limited(ViewMode::angled, 89, 70).field_of_view == 0);
    CHECK(limited(ViewMode::angled, -5, 0).tilt == 0);
    CHECK(limited(ViewMode::perspective, 89, 45).tilt == doctest::Approx(radians(57.5f)));
    CHECK(limited(ViewMode::perspective, 57, 45).tilt == radians(57));
    CHECK(limited(ViewMode::perspective, 89, 179).field_of_view == radians(120));
    CHECK(limited(ViewMode::perspective, 89, 179).tilt == doctest::Approx(radians(20)));
    CHECK(limited(ViewMode::perspective, 10, 0).field_of_view == radians(1));
    CHECK(kinetra::limited({ViewMode::angled, 0, radians(380), 0}).turn == doctest::Approx(radians(20)));
}

TEST_CASE("a pixel far above the window still has a floor point ahead of the eye") {
    for (const auto &camera : cameras) {
        const SceneCamera eye{camera, {ViewMode::perspective, radians(80), radians(20), radians(45)}};
        const Vec2 ahead = kinetra::perpendicular(kinetra::unit_vector(radians(20)));
        const auto away = [&](float y) {
            return kinetra::dot(eye.ground({camera.viewport.x / 2, y}) - camera.position, ahead);
        };
        CHECK(away(-10) > away(0));
        CHECK(away(-100000) >= away(-10));
        CHECK(std::isfinite(away(-100000)));
        CHECK(away(100000) < 0);
    }
}

TEST_CASE("a perspective view of one degree looks like the angled view it starts from") {
    const Camera2D camera{{50, -20}, 2, {1280, 800}};
    const SceneCamera angled{camera, {ViewMode::angled, radians(45), radians(20), 0}};
    const SceneCamera narrow{camera, {ViewMode::perspective, radians(45), radians(20), radians(1)}};
    for (const Vec2 pixel : window_grid(camera.viewport)) {
        const auto seen = narrow.screen(at_height(angled.ground(pixel), 0));
        CHECK(pixels_between(*seen, pixel) < 0.01f * camera.viewport.x);
    }
}

TEST_CASE("a view or camera that is not finite, or has no viewport, is refused") {
    const auto refuses = [](const Camera2D &camera, SceneView view) {
        CHECK_THROWS_AS((SceneCamera{camera, view}), std::invalid_argument);
    };
    for (const float bad : {not_a_number, infinity, -infinity}) {
        refuses({}, {ViewMode::angled, bad, 0, 0});
        refuses({}, {ViewMode::angled, 0, bad, 0});
        refuses({}, {ViewMode::perspective, 0, 0, bad});
        refuses({{bad, 0}, 20, {1280, 800}}, {});
        refuses({{0, 0}, bad, {1280, 800}}, {});
    }
    refuses({{0, 0}, 20, {0, 800}}, kinetra::angled_view);
    refuses({{0, 0}, 20, {1280, 0}}, kinetra::perspective_view);
    refuses({{0, 0}, 0, {1280, 800}}, {});
    refuses({}, {static_cast<ViewMode>(7), 0, 0, 0});
}

TEST_CASE("screen bounds refuse a box that is not one") {
    const SceneCamera eye{Camera2D{}};
    const auto refuses = [&](Aabb box, float base, float height) {
        CHECK_THROWS_AS(kinetra::screen_bounds(eye, box, base, height), std::invalid_argument);
    };
    refuses({{1, 0}, {0, 1}}, 0, 1);
    refuses({{0, 1}, {1, 0}}, 0, 1);
    refuses({{0, 0}, {not_a_number, 1}}, 0, 1);
    refuses({{0, 0}, {1, 1}}, infinity, 1);
    refuses({{0, 0}, {1, 1}}, 0, -1);
}
