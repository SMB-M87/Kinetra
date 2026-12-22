#include <kinetra/view/eye_camera.h>
#include <kinetra/view/scene_camera.h>

#include <doctest/doctest.h>

#include <array>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <vector>

using kinetra::Camera2D;
using kinetra::EyeCamera;
using kinetra::EyeView;
using kinetra::radians;
using kinetra::SceneCamera;
using kinetra::SceneView;
using kinetra::Vec2;
using kinetra::Vec3;
using kinetra::Vec4;

namespace {
constexpr float not_a_number = std::numeric_limits<float>::quiet_NaN();
constexpr float infinity = std::numeric_limits<float>::infinity();
constexpr Vec2 window{1280, 800};

std::vector<Vec2> window_grid(Vec2 viewport) {
    std::vector<Vec2> pixels;
    for (const float y : {0.f, 0.25f, 0.5f, 0.75f, 1.f})
        for (const float x : {0.f, 0.25f, 0.5f, 0.75f, 1.f})
            pixels.push_back({viewport.x * x, viewport.y * y});
    return pixels;
}

template <class Eye> Vec3 clip_position(const Eye &eye, Vec3 point) {
    const Vec4 clip = eye.matrix() * Vec4{point.x, point.y, point.z, 1};
    return Vec3{clip.x, clip.y, clip.z} / clip.w;
}

EyeCamera same_eye(const SceneCamera &scene) {
    const SceneView view = scene.view();
    const Vec3 place = scene.ray(scene.camera().viewport / 2).origin;
    return {EyeView{place, view.turn, view.tilt, view.field_of_view}, scene.camera().viewport};
}
}

TEST_CASE("an eye camera sees what a perspective scene camera sees from the same place") {
    for (const Camera2D &camera : {Camera2D{{0, 0}, 20, window}, Camera2D{{-37.5f, 12.25f}, 40, {390, 844}}})
        for (const float turn : {0.f, 20.f, -90.f, 180.f})
            for (const float tilt : {0.f, 30.f, 57.5f})
                for (const float field : {20.f, 45.f, 65.f}) {
                    CAPTURE(turn);
                    CAPTURE(tilt);
                    CAPTURE(field);
                    const SceneCamera scene{
                        camera,
                        {kinetra::ViewMode::perspective, radians(tilt), radians(turn), radians(field)}};
                    const EyeCamera eye = same_eye(scene);
                    for (const Vec2 pixel : window_grid(camera.viewport)) {
                        const auto wanted = scene.ray(pixel), got = eye.ray(pixel);
                        CHECK(length(wanted.origin - got.origin) < 1e-5f);
                        CHECK(length(wanted.direction - got.direction) < 1e-5f);
                        for (const float height : {0.f, 1.5f}) {
                            const Vec3 point = kinetra::at_height(scene.ground(pixel), height);
                            const auto there = scene.screen(point), here = eye.screen(point);
                            REQUIRE(there);
                            REQUIRE(here);
                            CHECK(length(*there - *here) < 0.05f);
                            CHECK(eye.pixels_per_unit(point) ==
                                  doctest::Approx(scene.pixels_per_unit(point)).epsilon(1e-4));
                            const Vec3 drawn = clip_position(scene, point), clip = clip_position(eye, point);
                            CHECK(std::abs(drawn.x - clip.x) < 1e-4f);
                            CHECK(std::abs(drawn.y - clip.y) < 1e-4f);
                        }
                    }
                }
}

TEST_CASE("a point goes to its pixel and back, and is drawn there, in every direction") {
    for (const Vec2 viewport : {window, Vec2{390, 844}})
        for (const float turn : {0.f, 77.f, -135.f, 180.f})
            for (const float tilt : {0.f, 45.f, 90.f, 120.f, 180.f})
                for (const float field : {10.f, 57.f, 65.f, 120.f}) {
                    CAPTURE(turn);
                    CAPTURE(tilt);
                    CAPTURE(field);
                    const EyeCamera eye{{{3, -7, 1.7f}, radians(turn), radians(tilt), radians(field)},
                                        viewport};
                    for (const Vec2 pixel : window_grid(viewport)) {
                        const auto ray = eye.ray(pixel);
                        CHECK(length(ray.direction) == doctest::Approx(1));
                        for (const float distance : {0.5f, 6.f, 80.f}) {
                            const Vec3 point = ray.at(distance);
                            const auto seen = eye.screen(point);
                            REQUIRE(seen);
                            CHECK(length(*seen - pixel) < 0.05f);
                            const Vec3 clip = clip_position(eye, point);
                            CHECK(length(Vec2{(1 + clip.x) * viewport.x / 2, (1 - clip.y) * viewport.y / 2} -
                                         pixel) < 0.05f);
                            CHECK(std::abs(clip.z) < 1);
                        }
                    }
                }
}

TEST_CASE("a level eye has the horizon on its middle row, with the sky above") {
    const EyeCamera eye{{{5, 2, 1.6f}, radians(30)}, window};
    CHECK(eye.ahead().z == doctest::Approx(0));
    const Vec3 far = eye.eye() + eye.ahead() * 900 + eye.right() * 100;
    CHECK(eye.screen(far)->y == doctest::Approx(window.y / 2));
    CHECK(eye.screen({far.x, far.y, 60})->y < window.y / 2);
    CHECK(eye.screen({far.x, far.y, 0})->y > window.y / 2);
    CHECK(eye.ray({0, 0}).direction.z > 0);
    CHECK(eye.ray(window).direction.z < 0);
}

TEST_CASE("turn 0 looks along y, a positive turn goes left, and tilt goes from down to up") {
    CHECK(length(kinetra::sight_direction(0, EyeView::level) - Vec3{0, 1, 0}) < 1e-6f);
    CHECK(length(kinetra::sight_direction(radians(90), EyeView::level) - Vec3{-1, 0, 0}) < 1e-6f);
    CHECK(length(kinetra::sight_direction(1, EyeView::straight_down) - Vec3{0, 0, -1}) < 1e-6f);
    CHECK(length(kinetra::sight_direction(1, EyeView::straight_up) - Vec3{0, 0, 1}) < 1e-6f);
    const EyeCamera eye{{{}, 0.7f, 1.1f}, window};
    CHECK(length(cross(eye.right(), eye.ahead()) - eye.up()) < 1e-6f);
}

TEST_CASE("the matrix puts the ends of the sight range on the ends of the depth range") {
    const EyeCamera eye{{{1, 2, 3}, 0.4f, 1.2f}, window, {0.1f, 200}};
    CHECK(clip_position(eye, eye.eye() + eye.ahead() * 0.1f).z == doctest::Approx(-1).epsilon(1e-3));
    CHECK(clip_position(eye, eye.eye() + eye.ahead() * 200).z == doctest::Approx(1).epsilon(1e-4));
}

TEST_CASE("a point behind the eye or nearer than the sight range has no pixel") {
    const EyeCamera eye{{{0, 0, 2}}, window, {0.1f, 100}};
    CHECK_FALSE(eye.screen({0, -1, 2}));
    CHECK_FALSE(eye.screen({0, 0, 2}));
    CHECK_FALSE(eye.screen({0, 0.09f, 2}));
    CHECK(eye.screen({0, 0.11f, 2}));
    CHECK(eye.pixels_per_unit({0, -1, 2}) == 0);
}

TEST_CASE("looking at a point puts it in the middle, and keeps the turn straight up and down") {
    const EyeView from{{4, -3, 2}, 0.3f, 1, radians(60)};
    for (const Vec3 target :
         {Vec3{0, 0, 0}, Vec3{4, 9, 2}, Vec3{-20, -3, 14}, Vec3{4, -3, 9}, Vec3{4, -3, 0}}) {
        const EyeView view = looking_at(from, target);
        const auto pixel = EyeCamera{view, window}.screen(target);
        REQUIRE(pixel);
        CHECK(length(*pixel - window / 2) < 0.05f);
    }
    CHECK(looking_at(from, {4, -3, 9}).turn == from.turn);
    CHECK(looking_at(from, {4, -3, 9}).tilt == doctest::Approx(EyeView::straight_up));
    CHECK(looking_at(from, {4, -3, 0}).tilt == doctest::Approx(EyeView::straight_down));
    CHECK(looking_at(from, from.place) == from);
}

TEST_CASE("an eye view is kept within what a camera can show") {
    const EyeView view = EyeCamera{{{}, radians(370), 9, 9}, window}.view();
    CHECK(view.turn == doctest::Approx(radians(10)));
    CHECK(view.tilt == EyeView::straight_up);
    CHECK(view.field_of_view == EyeView::widest_field);
    CHECK(EyeCamera{{{}, 0, -1, 0}, window}.view().tilt == EyeView::straight_down);
}

TEST_CASE("an eye camera refuses numbers it cannot look with") {
    for (const float bad : {not_a_number, infinity}) {
        CHECK_THROWS_AS((EyeCamera{{{bad, 0, 0}}, window}), std::invalid_argument);
        CHECK_THROWS_AS((EyeCamera{{{}, bad}, window}), std::invalid_argument);
        CHECK_THROWS_AS((EyeCamera{{{}, 0, bad}, window}), std::invalid_argument);
        CHECK_THROWS_AS((EyeCamera{{{}, 0, 1, bad}, window}), std::invalid_argument);
        CHECK_THROWS_AS((EyeCamera{{}, {bad, 800}}), std::invalid_argument);
        CHECK_THROWS_AS((EyeCamera{{}, window, {0.1f, bad}}), std::invalid_argument);
    }
    CHECK_THROWS_AS((EyeCamera{{}, {0, 800}}), std::invalid_argument);
    CHECK_THROWS_AS((EyeCamera{{}, window, {0, 10}}), std::invalid_argument);
    CHECK_THROWS_AS((EyeCamera{{}, window, {10, 10}}), std::invalid_argument);
}
