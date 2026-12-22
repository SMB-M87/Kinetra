#include <kinetra/view/mesh.h>
#include <kinetra/view/scene_camera.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <numbers>
#include <stdexcept>
#include <vector>

using kinetra::Aabb;
using kinetra::angled_view;
using kinetra::at_height;
using kinetra::Camera2D;
using kinetra::Mat4;
using kinetra::perspective_view;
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
            for (const float field_of_view : {0.05f, 1.f, 45.f, 100.f})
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
                const float between = (eye.drawn_range(ray).nearest + reach) / 2;
                for (const float distance : {std::max(0.9f * reach, between), reach}) {
                    const auto seen = eye.screen(ray.at(distance));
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
    CHECK(limited(ViewMode::perspective, 10, 0).field_of_view == radians(0.05f));
    CHECK(kinetra::limited({ViewMode::angled, 0, radians(380), 0}).turn == doctest::Approx(radians(20)));
}

TEST_CASE("a view turns and tilts by the angles asked for, and stops at its limits") {
    using kinetra::angled_view;
    using kinetra::perspective_view;
    using kinetra::turned;
    const SceneView view = turned(perspective_view, radians(20), radians(-15));
    CHECK(view.mode == ViewMode::perspective);
    CHECK(view.turn == doctest::Approx(radians(20)));
    CHECK(view.tilt == doctest::Approx(radians(35)));
    CHECK(view.field_of_view == perspective_view.field_of_view);
    CHECK(turned(view, 0, 0) == view);
    CHECK(turned(perspective_view, 0, radians(90)).tilt == doctest::Approx(radians(57.5f)));
    CHECK(turned(angled_view, 0, radians(90)).tilt == radians(80));
    CHECK(turned(angled_view, 0, radians(-90)).tilt == 0);
    SceneView dragged = perspective_view;
    for (int i = 0; i < 40; ++i)
        dragged = turned(dragged, radians(30), radians(5));
    CHECK(dragged.turn == doctest::Approx(radians(120)));
    CHECK_MESSAGE(turned(dragged, 0, radians(-10)).tilt == doctest::Approx(radians(47.5f)),
                  "tilting back works at once after a drag past the limit");
    const SceneView beyond{ViewMode::angled, radians(500), 0, 0};
    CHECK(turned(beyond, 0, radians(-10)).tilt == doctest::Approx(radians(70)));
    CHECK(turned({}, 1, 1) == SceneView{});
    for (const float bad : {not_a_number, infinity}) {
        CHECK_THROWS_AS(turned(angled_view, bad, 0), std::invalid_argument);
        CHECK_THROWS_AS(turned(angled_view, 0, bad), std::invalid_argument);
        CHECK_THROWS_AS(turned({ViewMode::angled, bad, 0, 0}, 0, 0), std::invalid_argument);
    }
}

TEST_CASE("turning a view always gives a view within the limits, however far the step") {
    constexpr float most = std::numeric_limits<float>::max();
    for (const float field_of_view : {0.f, 45.f, 120.f, 170.f})
        for (const ViewMode mode : {ViewMode::angled, ViewMode::perspective})
            for (const float tilt : {-most, -100.f, -2.f, 0.f, 2.f, 100.f, most})
                for (const float turn : {-most, -1e6f, -4.f, 0.f, 4.f, 1e6f, most}) {
                    CAPTURE(field_of_view);
                    CAPTURE(int(mode));
                    CAPTURE(tilt);
                    CAPTURE(turn);
                    const SceneView view = kinetra::turned(
                        {mode, radians(10), radians(170), radians(field_of_view)}, turn, tilt);
                    CHECK(view.mode == mode);
                    CHECK(view.tilt >= 0);
                    CHECK(view.tilt + view.field_of_view / 2 <= doctest::Approx(radians(80)));
                    CHECK(std::abs(view.turn) <= doctest::Approx(std::numbers::pi_v<float>));
                    if (tilt != 0)
                        CHECK(view.tilt == (tilt < 0 ? 0.f : radians(80) - view.field_of_view / 2));
                }
}

TEST_CASE("a turn within the limits can be undone, across the half turn too") {
    for (const float start : {-175.f, 0.f, 175.f})
        for (const float turn : {-30.f, 30.f}) {
            CAPTURE(start);
            CAPTURE(turn);
            const SceneView view{ViewMode::perspective, radians(30), radians(start), radians(45)};
            const SceneView there = kinetra::turned(view, radians(turn), radians(20));
            const Vec2 wanted = kinetra::unit_vector(radians(start + turn));
            CHECK(kinetra::length(kinetra::unit_vector(there.turn) - wanted) < 1e-5f);
            CHECK(there.tilt == doctest::Approx(radians(50)));
            const SceneView back = kinetra::turned(there, radians(-turn), radians(-20));
            CHECK(back.tilt == doctest::Approx(view.tilt));
            CHECK(back.turn == doctest::Approx(view.turn));
        }
}

TEST_CASE("turning a 2D view refuses angles that are not finite too") {
    for (const float bad : {not_a_number, infinity, -infinity}) {
        CHECK_THROWS_AS(kinetra::turned({}, bad, 0), std::invalid_argument);
        CHECK_THROWS_AS(kinetra::turned({}, 0, bad), std::invalid_argument);
    }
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

TEST_CASE("a perspective view of one degree looks like the angled view at the same tilt and turn") {
    const Camera2D camera{{50, -20}, 2, {1280, 800}};
    const SceneCamera angled{camera, {ViewMode::angled, radians(45), radians(20), 0}};
    const SceneCamera narrow{camera, {ViewMode::perspective, radians(45), radians(20), radians(1)}};
    for (const Vec2 pixel : window_grid(camera.viewport)) {
        const auto seen = narrow.screen(at_height(angled.ground(pixel), 0));
        CHECK(pixels_between(*seen, pixel) < 0.01f * camera.viewport.x);
    }
}

TEST_CASE("the narrowest field of view is as exact as an angled view, at any zoom and far from the origin") {
    constexpr float distinct_height = 0.001f;
    for (const Camera2D &camera :
         {Camera2D{{0, 0}, 0.001f, {1280, 720}}, Camera2D{{3, 2}, 2000, {1280, 720}},
          Camera2D{{2000, -1500}, 8, {1280, 720}}, Camera2D{{-37.5f, 412.25f}, 4, {390, 844}}})
        for (const float tilt : {0.f, 45.f, 60.f, 79.9f})
            for (const float turn : turns) {
                CAPTURE(camera.pixels_per_unit);
                CAPTURE(tilt);
                CAPTURE(turn);
                const SceneCamera angled{camera, {ViewMode::angled, radians(tilt), radians(turn), 0}};
                const SceneCamera narrow{
                    camera,
                    {ViewMode::perspective, radians(tilt), radians(turn), kinetra::minimum_field_of_view}};
                const float window = camera.world_length(camera.viewport.y);
                for (const Vec2 pixel : window_grid(camera.viewport)) {
                    CAPTURE(pixel.x);
                    CAPTURE(pixel.y);
                    const Vec3 floor = at_height(narrow.ground(pixel), 0);
                    const auto seen = narrow.screen(floor);
                    REQUIRE(seen);
                    CHECK(pixels_between(*seen, pixel) < 0.01f);
                    CHECK(pixels_between(drawn_pixel(narrow, floor), pixel) < 0.01f);
                    CHECK(pixels_between(*angled.screen(floor), pixel) < 0.004f * camera.viewport.y);
                    const auto ray = narrow.ray(pixel);
                    const Vec3 hit = ray.at(-ray.origin.z / ray.direction.z);
                    CHECK(pixels_between(*narrow.screen(hit), pixel) < 0.2f);
                    float drawn = 1;
                    for (const float height : {0.f, distinct_height, 1.f, 1 + distinct_height}) {
                        const Vec3 point = at_height({floor.x, floor.y}, height * window);
                        const float next = clip_position(narrow.matrix(), point).z;
                        CHECK(next < drawn);
                        CHECK(next > -1);
                        drawn = next;
                    }
                }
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

namespace {
struct Seen {
    double x, y, distance;
};

Seen look_at_reference(const Camera2D &camera, double tilt, double turn, double field_of_view, Vec3 point) {
    const double degree = std::numbers::pi / 180;
    const double lean = tilt * degree, heading = turn * degree;
    const double half_height = double(camera.viewport.y) / 2;
    const double focal_pixels = half_height / std::tan(field_of_view * degree / 2);
    const double eye_distance = focal_pixels / double(camera.pixels_per_unit);
    const std::array forward{-std::sin(lean) * std::sin(heading), std::sin(lean) * std::cos(heading),
                             -std::cos(lean)};
    const std::array right{std::cos(heading), std::sin(heading), 0.0};
    const std::array up{right[1] * forward[2] - right[2] * forward[1],
                        right[2] * forward[0] - right[0] * forward[2],
                        right[0] * forward[1] - right[1] * forward[0]};
    const std::array from_eye{double(point.x) - double(camera.position.x) + forward[0] * eye_distance,
                              double(point.y) - double(camera.position.y) + forward[1] * eye_distance,
                              double(point.z) + forward[2] * eye_distance};
    const auto along = [&](const std::array<double, 3> &axis) {
        return axis[0] * from_eye[0] + axis[1] * from_eye[1] + axis[2] * from_eye[2];
    };
    const double distance = along(forward);
    return {double(camera.viewport.x) / 2 + focal_pixels * along(right) / distance,
            half_height - focal_pixels * along(up) / distance, distance / eye_distance};
}

std::vector<SceneView> usual_views() {
    return {{ViewMode::angled, radians(45), 0, 0},
            {ViewMode::angled, radians(30), radians(20), 0},
            {ViewMode::angled, radians(80), radians(-130), 0},
            {ViewMode::perspective, radians(50), 0, radians(45)},
            {ViewMode::perspective, radians(35), radians(20), radians(90)},
            {ViewMode::perspective, radians(57.5f), radians(-130), radians(45)}};
}
}

TEST_CASE("a perspective view sees what a camera with that lens, tilt and turn sees") {
    const Camera2D camera{{60, -35}, 8, {1280, 800}};
    struct Angles {
        float tilt, turn, field_of_view;
    };
    for (const auto &[tilt, turn, field_of_view] :
         {Angles{50, 0, 45}, Angles{0, 0, 60}, Angles{35, 25, 90}, Angles{60, -110, 30}}) {
        CAPTURE(tilt);
        CAPTURE(turn);
        const SceneCamera eye{camera,
                              {ViewMode::perspective, radians(tilt), radians(turn), radians(field_of_view)}};
        for (const Vec3 offset : {Vec3{0, 0, 0}, Vec3{20, 5, 0}, Vec3{-15, 30, 4}, Vec3{10, -20, 12},
                                  Vec3{-25, -10, -6}, Vec3{0, 0, 25}}) {
            const Vec3 point = at_height(camera.position, 0) + offset;
            const Seen expected = look_at_reference(camera, tilt, turn, field_of_view, point);
            const auto seen = eye.screen(point);
            REQUIRE(seen);
            CHECK(double(seen->x) == doctest::Approx(expected.x).epsilon(1e-4));
            CHECK(double(seen->y) == doctest::Approx(expected.y).epsilon(1e-4));
            CHECK(double(eye.pixels_per_unit(point)) == doctest::Approx(8 / expected.distance).epsilon(1e-4));
        }
    }
}

TEST_CASE("the ray of a pixel meets the floor at the point that ground names") {
    const Camera2D camera{{60, -35}, 8, {1280, 800}};
    std::vector<SceneView> views = usual_views();
    views.push_back({});
    for (const SceneView view : views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.tilt);
        const SceneCamera eye{camera, view};
        for (const Vec2 pixel : window_grid(camera.viewport)) {
            const auto ray = eye.ray(pixel);
            REQUIRE(ray.direction.z < 0);
            const Vec3 hit = ray.at(-ray.origin.z / ray.direction.z);
            const Vec2 floor = eye.ground(pixel);
            const float reach = kinetra::length(hit - at_height(camera.position, 0));
            CHECK(kinetra::distance({hit.x, hit.y}, floor) < 0.001f + reach * 1e-4f);
        }
    }
}

TEST_CASE("of two points at one pixel the one nearer the eye is drawn in front, by depth and by matrix") {
    const Camera2D camera{{60, -35}, 8, {1280, 800}};
    std::vector<SceneView> views = usual_views();
    views.push_back({});
    for (const SceneView view : views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.tilt);
        const SceneCamera eye{camera, view};
        const Mat4 matrix = eye.matrix();
        for (const Vec2 pixel : window_grid(camera.viewport)) {
            const auto ray = eye.ray(pixel);
            const float reach = -ray.origin.z / ray.direction.z;
            float depth = -infinity, drawn = -1;
            for (const float share : {0.25f, 0.5f, 0.75f, 0.9f, 1.f}) {
                const Vec3 point = ray.at(reach * share);
                const float next_depth = eye.depth(point), next_drawn = clip_position(matrix, point).z;
                CHECK(next_depth > depth);
                CHECK(next_drawn > drawn);
                CHECK(next_drawn < 1);
                depth = next_depth;
                drawn = next_drawn;
            }
        }
    }
}

TEST_CASE("a solid ten windows high stays inside the depth range of an angled view") {
    for (const auto &camera : cameras)
        for (const float tilt : {0.f, 45.f, 80.f}) {
            CAPTURE(tilt);
            const SceneCamera eye{camera, {ViewMode::angled, radians(tilt), radians(20), 0}};
            const float window = camera.world_length(camera.viewport.y);
            for (const Vec2 pixel : window_grid(camera.viewport))
                for (const float height : {-10.f, 10.f}) {
                    const float drawn =
                        clip_position(eye.matrix(), at_height(eye.ground(pixel), height * window)).z;
                    CHECK(drawn > -1);
                    CHECK(drawn < 1);
                }
        }
}

TEST_CASE("a perspective view gives a pixel exactly where the matrix does not cut the point away") {
    const Camera2D camera{{60, -35}, 8, {1280, 800}};
    for (const float field_of_view : {1.f, 45.f, 120.f}) {
        CAPTURE(field_of_view);
        const SceneCamera eye{camera,
                              {ViewMode::perspective, radians(20), radians(20), radians(field_of_view)}};
        const Mat4 matrix = eye.matrix();
        const auto ray = eye.ray(camera.viewport / 2);
        const float reach = -ray.origin.z / ray.direction.z;
        int cut = 0, kept = 0;
        for (int step = -20; step <= 200; ++step) {
            const Vec3 point = ray.at(reach * (float(step) + 0.5f) / 200);
            const Vec4 clip = matrix * Vec4{point.x, point.y, point.z, 1};
            const bool drawn = clip.w > 0 && clip.z >= -clip.w;
            CAPTURE(step);
            CHECK(eye.screen(point).has_value() == drawn);
            CHECK((eye.pixels_per_unit(point) > 0) == drawn);
            ++(drawn ? kept : cut);
        }
        CHECK(cut > 20);
        CHECK(kept > 20);
    }
}

TEST_CASE("turning the view is turning the world the other way around the point looked at") {
    const Camera2D camera{{60, -35}, 8, {1280, 800}};
    for (const SceneView straight : {kinetra::angled_view, kinetra::perspective_view})
        for (const float degrees : {20.f, 90.f, -160.f}) {
            CAPTURE(degrees);
            SceneView turned = straight;
            turned.turn = radians(degrees);
            const SceneCamera before{camera, straight}, after{camera, turned};
            for (const Vec3 offset : {Vec3{20, 5, 0}, Vec3{-15, 30, 4}, Vec3{10, -20, 9}}) {
                const Vec2 around = kinetra::rotated(Vec2{offset.x, offset.y}, radians(degrees));
                const auto expected = before.screen(at_height(camera.position, 0) + offset);
                const auto seen = after.screen(at_height(camera.position + around, offset.z));
                REQUIRE(expected);
                REQUIRE(seen);
                CHECK(pixels_between(*seen, *expected) < pixel_tolerance);
            }
        }
}

TEST_CASE("screen bounds hold the drawn mesh of a solid exactly, in front of the eye") {
    const Camera2D camera{{60, -35}, 8, {1280, 800}};
    const Vec2 half{6, 3};
    for (const SceneView view : usual_views())
        for (const Vec2 offset : {Vec2{0, 0}, Vec2{-20, 15}, Vec2{25, -10}}) {
            CAPTURE(int(view.mode));
            CAPTURE(view.tilt);
            const SceneCamera eye{camera, view};
            const Vec2 center = camera.position + offset;
            const float base = -2, height = 7;
            Vec2 low{infinity, infinity}, high{-infinity, -infinity};
            for (const auto &vertex : kinetra::box_mesh().vertices) {
                const Vec3 at = vertex.position;
                const Vec2 pixel = drawn_pixel(
                    eye, {center.x + at.x * half.x, center.y + at.y * half.y, base + at.z * height});
                low = {std::min(low.x, pixel.x), std::min(low.y, pixel.y)};
                high = {std::max(high.x, pixel.x), std::max(high.y, pixel.y)};
            }
            const auto bounds = kinetra::screen_bounds(eye, {center - half, center + half}, base, height);
            REQUIRE(bounds);
            CHECK(pixels_between(bounds->corner, low) < 0.05f);
            CHECK(pixels_between({bounds->right(), bounds->bottom()}, high) < 0.05f);
        }
}

TEST_CASE("screen bounds of a solid that reaches past the eye hold every point of it that has a pixel") {
    const Camera2D camera{{60, -35}, 8, {1280, 800}};
    const SceneCamera eye{camera, {ViewMode::perspective, radians(50), radians(20), radians(45)}};
    const Vec3 origin = eye.ray(camera.viewport / 2).origin;
    const Vec2 below{origin.x, origin.y};
    constexpr int steps = 24;
    for (const Aabb box :
         {Aabb{below - Vec2{9, 9}, below + Vec2{9, 9}}, Aabb{below + Vec2{5, 5}, below + Vec2{40, 30}},
          Aabb{below - Vec2{200, 3}, below + Vec2{200, 60}}}) {
        const float height = 2 * origin.z;
        const auto bounds = kinetra::screen_bounds(eye, box, 0, height);
        REQUIRE(bounds);
        int seen = 0, unseen = 0;
        for (int x = 0; x <= steps; ++x)
            for (int y = 0; y <= steps; ++y)
                for (int z = 0; z <= steps; ++z) {
                    const Vec3 point{std::lerp(box.min.x, box.max.x, float(x) / steps),
                                     std::lerp(box.min.y, box.max.y, float(y) / steps),
                                     height * float(z) / steps};
                    const auto pixel = eye.screen(point);
                    ++(pixel ? seen : unseen);
                    if (!pixel)
                        continue;
                    const float slack = 0.5f + kinetra::length(*pixel) * 1e-4f;
                    CHECK(pixel->x >= bounds->left() - slack);
                    CHECK(pixel->x <= bounds->right() + slack);
                    CHECK(pixel->y >= bounds->top() - slack);
                    CHECK(pixel->y <= bounds->bottom() + slack);
                }
        CHECK(seen > 0);
        CHECK(unseen > 0);
    }
}

TEST_CASE("a triangle that runs counterclockwise from outside does so on the screen when it faces the eye") {
    const Camera2D camera{{0, 0}, 40, {1280, 800}};
    for (const SceneView view : usual_views()) {
        CAPTURE(int(view.mode));
        CAPTURE(view.turn);
        const SceneCamera eye{camera, view};
        const kinetra::Mesh box = kinetra::box_mesh();
        int front = 0;
        for (std::size_t i = 0; i < box.indices.size(); i += 3) {
            const auto corner = [&](std::size_t j) { return box.vertices[box.indices[i + j]]; };
            const auto a = clip_position(eye.matrix(), corner(0).position);
            const auto b = clip_position(eye.matrix(), corner(1).position);
            const auto c = clip_position(eye.matrix(), corner(2).position);
            const Vec3 middle = (corner(0).position + corner(1).position + corner(2).position) / 3;
            const Vec3 sight = eye.ray(*eye.screen(middle)).direction;
            const float facing = -kinetra::dot(corner(0).normal, sight);
            if (std::abs(facing) < 0.01f)
                continue;
            const bool counterclockwise = kinetra::cross(b - a, c - a).z > 0;
            CHECK(counterclockwise == (facing > 0));
            front += counterclockwise;
        }
        CHECK(front >= 4);
        CHECK(front <= 6);
    }
}

TEST_CASE("dragging up out of a perspective window only moves the floor point away, and then holds it") {
    const Camera2D camera{{60, -35}, 8, {1280, 800}};
    for (const SceneView view :
         {kinetra::perspective_view, SceneView{ViewMode::perspective, 0, 0, radians(120)},
          SceneView{ViewMode::perspective, radians(79.5f), 0, radians(1)},
          SceneView{ViewMode::perspective, radians(79.975f), 0, kinetra::minimum_field_of_view}}) {
        CAPTURE(view.tilt);
        const SceneCamera eye{camera, view};
        const auto away = [&](float y) { return eye.ground({640, y}).y - camera.position.y; };
        float last = away(800);
        for (float y = 780; y >= -4000; y -= 20) {
            CAPTURE(y);
            const float next = away(y);
            CHECK(next >= last);
            last = next;
        }
        const Vec2 held = eye.ground({640, -1e6f});
        CHECK(eye.ground({640, -1e7f}) == held);
        CHECK(eye.screen(at_height(held, 0)));
        const float eye_height = eye.ray({640, 400}).origin.z;
        const float behind = eye_height * std::tan(eye.view().tilt);
        CHECK((held.y - camera.position.y + behind) / eye_height ==
              doctest::Approx(std::tan(radians(85))).epsilon(0.001));
    }
}

TEST_CASE("a flat view has the camera's zoom at every height, and the higher of two points is nearer") {
    const SceneCamera eye{Camera2D{{60, -35}, 8, {1280, 800}}, {ViewMode::flat, 1, 1, 1}};
    for (const float height : {-100.f, 0.f, 3.f, 1000.f})
        CHECK(eye.pixels_per_unit({200, 10, height}) == 8);
    CHECK(eye.depth({200, 10, 3}) < eye.depth({-50, 90, 2}));
    CHECK(eye.depth({200, 10, 0}) == eye.depth({-50, 90, 0}));
}

TEST_CASE("a flat view refuses angles that are not finite too") {
    for (const float bad : {not_a_number, infinity})
        for (const SceneView view :
             {SceneView{ViewMode::flat, bad, 0, 0}, SceneView{ViewMode::flat, 0, bad, 0},
              SceneView{ViewMode::flat, 0, 0, bad}})
            CHECK_THROWS_AS((SceneCamera{Camera2D{}, view}), std::invalid_argument);
}

TEST_CASE("a solid without height or width still has screen bounds") {
    const Camera2D camera{{0, 0}, 10, {800, 600}};
    const SceneCamera eye{camera, {ViewMode::angled, radians(60), 0, 0}};
    const auto plate = kinetra::screen_bounds(eye, {{-2, -1}, {2, 1}}, 0, 0);
    REQUIRE(plate);
    CHECK(pixels_between(plate->corner, {380, 295}) < pixel_tolerance);
    CHECK(pixels_between(plate->size, {40, 10}) < pixel_tolerance);
    const auto point = kinetra::screen_bounds(eye, {{5, 0}, {5, 0}}, 0, 0);
    REQUIRE(point);
    CHECK(pixels_between(point->corner, {450, 300}) < pixel_tolerance);
    CHECK(point->size == Vec2{});
}

TEST_CASE("the point under a pixel at a height is seen at that pixel, in every view, tilt and turn") {
    for (const Camera2D &camera : cameras)
        for (const SceneView &view : tilted_views()) {
            const SceneCamera eye{camera, view};
            const float tall = camera.world_length(camera.viewport.y);
            for (const Vec2 pixel : window_grid(camera.viewport)) {
                CHECK(eye.ground(pixel, 0) == eye.ground(pixel));
                for (const float height : {-0.3f * tall, 0.01f * tall, 0.2f * tall}) {
                    CAPTURE(view.tilt);
                    CAPTURE(view.turn);
                    CAPTURE(view.field_of_view);
                    CAPTURE(height);
                    const auto back = eye.screen(at_height(eye.ground(pixel, height), height));
                    if (back)
                        CHECK(pixels_between(*back, pixel) < 0.05f);
                    else
                        CHECK(view.field_of_view > radians(45));
                }
            }
        }
}

TEST_CASE("in a flat view a height changes nothing about the point under a pixel") {
    for (const Camera2D &camera : cameras)
        for (const Vec2 pixel : window_grid(camera.viewport))
            CHECK(SceneCamera{camera}.ground(pixel, 7) == camera.screen_to_world(pixel));
}

TEST_CASE("on a plane at or above the eye the point is the nearest one the pixel shows") {
    const Camera2D camera{{12, -7}, 20, {1280, 800}};
    for (const SceneView &view : tilted_views()) {
        if (view.mode != ViewMode::perspective)
            continue;
        CAPTURE(view.tilt);
        CAPTURE(view.field_of_view);
        const SceneCamera eye{camera, view};
        for (const Vec2 pixel : window_grid(camera.viewport)) {
            const kinetra::Ray3 ray = eye.ray(pixel);
            const Vec3 nearest = ray.at(eye.drawn_range(ray).nearest);
            const float slack = 1e-3f * ray.origin.z;
            for (const float height : {ray.origin.z, 2 * ray.origin.z, 1e6f * ray.origin.z}) {
                const Vec2 point = eye.ground(pixel, height);
                CHECK(kinetra::length(point - Vec2{nearest.x, nearest.y}) < slack);
            }
        }
    }
}

TEST_CASE("the floor in view is the rectangle between two Camera2D corners in a flat view") {
    for (const Camera2D &camera : cameras) {
        const Aabb floor = floor_in_view(SceneCamera{camera}, 3);
        CHECK(floor.min == camera.screen_to_world({0, camera.viewport.y}));
        CHECK(floor.max == camera.screen_to_world({camera.viewport.x, 0}));
    }
}

TEST_CASE("the floor in view holds the floor point of every pixel and is no larger than it must be") {
    for (Camera2D camera : cameras) {
        camera.viewport = {64, 40};
        for (const SceneView &view : tilted_views()) {
            CAPTURE(view.tilt);
            CAPTURE(view.turn);
            CAPTURE(view.field_of_view);
            const SceneCamera eye{camera, view};
            const Aabb floor = floor_in_view(eye);
            Aabb seen{eye.ground({0, 0}), eye.ground({0, 0})};
            for (int y = 0; y <= 40; ++y)
                for (int x = 0; x <= 64; ++x) {
                    const Vec2 point = eye.ground({float(x), float(y)});
                    CHECK(floor.overlaps({point, point}));
                    seen = seen.merged({point, point});
                }
            const float slack = 1e-4f * kinetra::length(floor.max - floor.min);
            CHECK(kinetra::length(floor.min - seen.min) < slack);
            CHECK(kinetra::length(floor.max - seen.max) < slack);
        }
    }
}

TEST_CASE("the floor in view for tall solids holds the foot of everything whose top is in the window") {
    const Camera2D camera{{5, 9}, 10, {640, 400}};
    for (const SceneView &view : tilted_views()) {
        CAPTURE(view.tilt);
        CAPTURE(view.turn);
        CAPTURE(view.field_of_view);
        const SceneCamera eye{camera, view};
        const float tall = 6;
        const Aabb floor = floor_in_view(eye, tall).expanded({0.01f, 0.01f});
        for (int y = -60; y <= 60; ++y)
            for (int x = -60; x <= 60; ++x) {
                const Vec2 foot = camera.position + Vec2{float(x), float(y)} * 1.5f;
                for (const float height : {0.f, tall / 2, tall}) {
                    const auto pixel = eye.screen(at_height(foot, height));
                    if (pixel && Aabb{{0, 0}, camera.viewport}.overlaps({*pixel, *pixel}))
                        CHECK(floor.overlaps({foot, foot}));
                }
            }
    }
    CHECK_THROWS_AS(floor_in_view(SceneCamera{camera}, -1), std::invalid_argument);
    CHECK_THROWS_AS(floor_in_view(SceneCamera{camera}, not_a_number), std::invalid_argument);
}

namespace {
struct Margins {
    float left, right, top, bottom;
    float least() const { return std::min({left, right, top, bottom}); }
};

Margins margins(const SceneCamera &eye, Aabb box, float height, kinetra::ui::Rect area) {
    const auto shown = screen_bounds(eye, box, 0, height);
    REQUIRE(shown);
    return {shown->left() - area.left(), area.right() - shown->right(), shown->top() - area.top(),
            area.bottom() - shown->bottom()};
}
}

TEST_CASE(
    "a fitted box lies inside its area, touches two opposite sides and is centered between the others") {
    const kinetra::ui::Rect window{{0, 0}, {1280, 800}}, beside{{40, 90}, {700, 640}},
        wide{{0, 500}, {1280, 220}};
    const Aabb factory{{-3, 12}, {57, 48}}, tower{{100, -40}, {102, -38}}, far{{19000, 7000}, {19400, 7200}};
    for (const SceneView &view : tilted_views())
        for (const auto &area : {window, beside, wide})
            for (const auto &[box, height] : {std::pair{factory, 0.f}, std::pair{factory, 5.f},
                                              std::pair{tower, 3.f}, std::pair{far, 9.f}}) {
                CAPTURE(int(view.mode));
                CAPTURE(view.tilt);
                CAPTURE(view.turn);
                CAPTURE(view.field_of_view);
                CAPTURE(area.size.x);
                CAPTURE(box.min.x);
                CAPTURE(height);
                const SceneCamera eye{Camera2D{{7, 7}, 3, window.size}, view};
                const Camera2D camera = fitted(eye, box, height, area);
                CHECK(camera.viewport == window.size);
                const Margins left = margins(SceneCamera{camera, view}, box, height, area);
                constexpr float slack = 0.2f;
                CHECK(left.least() > -slack);
                const bool touches =
                    std::min(std::max(left.left, left.right), std::max(left.top, left.bottom)) < slack;
                const SceneCamera fit{camera, view};
                float nearest = 1;
                for (const float x : {box.min.x, box.max.x})
                    for (const float y : {box.min.y, box.max.y})
                        nearest = std::min(nearest, clip_position(fit.matrix(), {x, y, height}).z);
                CAPTURE(nearest);
                CHECK_MESSAGE((touches || nearest < -0.9f), "closer would cut the top away");
                CHECK(std::abs(left.left - left.right) < 2 * slack);
                CHECK(std::abs(left.top - left.bottom) < 2 * slack);
            }
}

TEST_CASE("in a flat view a box fits as the labs fit it today, whatever its height") {
    const Camera2D before{{7, 7}, 3, {1280, 800}};
    const Aabb floor{{0, -36}, {60, 0}};
    const Camera2D whole = fitted(SceneCamera{before}, floor, 4, {{0, 0}, before.viewport});
    CHECK(whole.position == floor.center());
    CHECK(whole.pixels_per_unit == std::min(1280.f / 60, 800.f / 36));

    constexpr float margin = 24, footer = 96;
    const Camera2D above_footer =
        fitted(SceneCamera{before}, floor, 0, {{margin, margin}, {1280 - 2 * margin, 800 - margin - footer}});
    const float zoom = std::min((1280 - 2 * margin) / 60, (800 - margin - footer) / 36);
    CHECK(above_footer.pixels_per_unit == zoom);
    CHECK(above_footer.position.x == floor.center().x);
    CHECK(above_footer.position.y == doctest::Approx(floor.center().y - (footer - margin) / (2 * zoom)));
}

TEST_CASE("a tower seen from straight above is fitted from far enough that nothing of it is cut") {
    for (const SceneView &view : {SceneView{ViewMode::angled}, SceneView{ViewMode::angled, radians(2), 0, 0},
                                  SceneView{ViewMode::perspective, 0, 0, radians(45)},
                                  SceneView{ViewMode::perspective, 0, 0, kinetra::minimum_field_of_view},
                                  SceneView{ViewMode::perspective, radians(20), 1, radians(120)}}) {
        CAPTURE(int(view.mode));
        CAPTURE(view.field_of_view);
        const Aabb box{{-1, -1}, {1, 1}};
        const kinetra::ui::Rect area{{0, 0}, {640, 400}};
        const SceneCamera eye{fitted(SceneCamera{Camera2D{{}, 1, area.size}, view}, box, 200, area), view};
        CHECK(margins(eye, box, 200, area).least() > -0.2f);
        for (const float x : {-1.f, 1.f})
            for (const float y : {-1.f, 1.f})
                for (const float z : {0.f, 200.f})
                    CHECK(std::abs(clip_position(eye.matrix(), {x, y, z}).z) < 1);
    }
}

TEST_CASE("a box still fits when the window leaves no room, and when it is a line") {
    const Camera2D small{{0, 0}, 20, {30, 20}};
    for (const SceneView &view : {SceneView{}, angled_view, perspective_view}) {
        const Camera2D camera =
            fitted(SceneCamera{small, view}, {{0, 0}, {10, 10}}, 1, {{24, 24}, {-18, -100}});
        CHECK(camera.pixels_per_unit > 0);
        CHECK(camera.pixels_per_unit <= 0.2f);
        const Camera2D line = fitted(SceneCamera{small, view}, {{2, 0}, {2, 10}}, 0, {{0, 0}, {30, 20}});
        CHECK(line.position.x == doctest::Approx(2));
        CHECK(line.pixels_per_unit > 1);
    }
}

TEST_CASE("fitting refuses a box without size, a bad height and a bad area") {
    const kinetra::ui::Rect area{{0, 0}, {100, 100}};
    for (const SceneView &view : {SceneView{}, angled_view, perspective_view}) {
        const SceneCamera eye{Camera2D{}, view};
        CHECK_THROWS_AS(fitted(eye, {{1, 1}, {1, 1}}, 2, area), std::invalid_argument);
        CHECK_THROWS_AS(fitted(eye, {{1, 1}, {0, 2}}, 2, area), std::invalid_argument);
        CHECK_THROWS_AS(fitted(eye, {{0, 0}, {not_a_number, 2}}, 2, area), std::invalid_argument);
        CHECK_THROWS_AS(fitted(eye, {{0, 0}, {1, 1}}, -1, area), std::invalid_argument);
        CHECK_THROWS_AS(fitted(eye, {{0, 0}, {1, 1}}, infinity, area), std::invalid_argument);
        CHECK_THROWS_AS(fitted(eye, {{0, 0}, {1, 1}}, 1, {{0, 0}, {infinity, 1}}), std::invalid_argument);
    }
}

TEST_CASE("a matrix brought nearer moves depths toward the eye by that much and moves no pixel") {
    const Camera2D camera{{3, 4}, 20, {1280, 800}};
    for (const SceneView &view : tilted_views()) {
        CAPTURE(view.tilt);
        CAPTURE(view.field_of_view);
        const SceneCamera eye{camera, view};
        const float nearer = 0.5f;
        const Vec3 middle = at_height(camera.position, 0);
        const Vec3 moved = middle + eye.ray(camera.viewport / 2).direction * -nearer;
        CHECK(eye.matrix(0) == eye.matrix());
        const Vec3 before = clip_position(eye.matrix(), middle),
                   after = clip_position(eye.matrix(nearer), middle);
        CHECK(after.x == before.x);
        CHECK(after.y == before.y);
        const float wanted = clip_position(eye.matrix(), moved).z - before.z;
        CHECK(wanted < 0);
        CHECK(std::abs((after.z - before.z) / wanted - 1) < 0.05f);
    }
}

TEST_CASE("in perspective a matrix is brought nearer in proportion to the distance to the eye") {
    const Camera2D camera{{3, 4}, 20, {320, 240}};
    const float view_height = camera.world_length(camera.viewport.y), nearer = 0.001f * view_height;
    for (const SceneView &view :
         {perspective_view, SceneView{ViewMode::perspective, radians(40), 0, radians(80)},
          SceneView{ViewMode::perspective, radians(20), radians(70), kinetra::maximum_field_of_view}}) {
        const SceneCamera eye{camera, view};
        const float eye_distance = length(eye.ray({0, 0}).origin - at_height(camera.position, 0));
        for (const float row : {2.f, 60.f, 120.f, 238.f})
            for (const float share : {-0.3f, 0.f, 0.5f, 0.8f}) {
                const Vec2 pixel{100, row};
                const kinetra::Ray3 ray = eye.ray(pixel);
                const float height = share * ray.origin.z;
                const Vec3 point = ray.at((height - ray.origin.z) / ray.direction.z);
                const float step = nearer * (1 + eye.depth(point) / eye_distance);
                const float along = dot(ray.direction, eye.ray(camera.viewport / 2).direction);
                const Vec3 moved = point - ray.direction * (step / along);
                CAPTURE(view.tilt);
                CAPTURE(row);
                CAPTURE(share);
                const Vec3 before = clip_position(eye.matrix(), point);
                const Vec3 after = clip_position(eye.matrix(nearer), point);
                const float wanted = clip_position(eye.matrix(), moved).z - before.z;
                CHECK(after.x == before.x);
                CHECK(after.y == before.y);
                CHECK(wanted < 0);
                CHECK(std::abs((after.z - before.z) / wanted - 1) < 0.02f);
            }
    }
}

TEST_CASE("a fit depends on the view and the window, not on where the camera was or how far it was zoomed") {
    const Aabb factory{{-3, 12}, {57, 48}};
    const kinetra::ui::Rect area{{40, 90}, {700, 640}};
    std::vector<SceneView> views = tilted_views();
    views.push_back({});
    for (const SceneView &view : views) {
        CAPTURE(int(view.mode));
        CAPTURE(view.tilt);
        CAPTURE(view.turn);
        const Camera2D wanted = fitted(SceneCamera{Camera2D{{}, 1, {1280, 800}}, view}, factory, 5, area);
        for (const Camera2D &before :
             {Camera2D{{-4000, 900}, 0.02f, {1280, 800}}, Camera2D{{30, 30}, 250, {1280, 800}}, wanted}) {
            const Camera2D camera = fitted(SceneCamera{before, view}, factory, 5, area);
            CHECK(camera.position == wanted.position);
            CHECK(camera.pixels_per_unit == wanted.pixels_per_unit);
        }
    }
}
