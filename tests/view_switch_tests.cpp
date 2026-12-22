#include <kinetra/view/view_switch.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <vector>

using namespace kinetra;

namespace {
constexpr ui::Motion moving{};
constexpr double frame = 1.0 / 60;

SceneView at_rest(ViewMode mode) {
    switch (mode) {
    case ViewMode::flat:
        return {};
    case ViewMode::angled:
        return angled_view;
    case ViewMode::perspective:
        return perspective_view;
    }
    throw std::invalid_argument("Unknown ViewMode value");
}

std::vector<Vec2> picture(const SceneView &view) {
    Camera2D camera;
    camera.viewport = {1280, 720};
    camera.position = {3, -2};
    camera.pixels_per_unit = 40;
    const SceneCamera eye{camera, view};
    std::vector<Vec2> pixels;
    for (const float height : {0.f, 1.f})
        for (const float x : {-10.f, 0.f, 10.f})
            for (const float y : {-6.f, 0.f, 6.f}) {
                const auto pixel = eye.screen({camera.position.x + x, camera.position.y + y, height});
                REQUIRE(pixel.has_value());
                pixels.push_back(*pixel);
            }
    return pixels;
}

float furthest_move(const std::vector<Vec2> &before, const std::vector<Vec2> &after) {
    REQUIRE(before.size() == after.size());
    float furthest = 0;
    for (std::size_t i = 0; i < before.size(); ++i)
        furthest = std::max(furthest, distance(before[i], after[i]));
    return furthest;
}

template <typename Check> void for_each_way(Check &&check) {
    for (const ViewMode from : view_modes)
        for (const ViewMode to : view_modes) {
            if (from == to)
                continue;
            CAPTURE(view_name(from));
            CAPTURE(view_name(to));
            check(from, to);
        }
}
}

TEST_CASE("the view settings start in 2D and every mode has a name that finds it again") {
    CHECK(ViewSettings{}.mode == ViewMode::flat);
    CHECK(view_name(ViewMode::flat) == "2D");
    CHECK(view_name(ViewMode::angled) == "2.5D");
    CHECK(view_name(ViewMode::perspective) == "3D");
    for (const ViewMode mode : view_modes)
        CHECK(view_named(view_name(mode)) == mode);
    for (const char *unknown : {"", "2d", "2.5", "4D", " 2D"})
        CHECK_FALSE(view_named(unknown).has_value());
    CHECK_THROWS_AS(view_name(static_cast<ViewMode>(3)), std::invalid_argument);
}

TEST_CASE("a view switch starts at rest on its mode's own view") {
    CHECK(ViewSwitch{}.view() == SceneView{});
    for (const ViewMode mode : view_modes) {
        CAPTURE(view_name(mode));
        ViewSwitch view{mode};
        CHECK(view.mode() == mode);
        CHECK(view.settled());
        CHECK(view.view() == at_rest(mode));
        view.follow(mode);
        view.advance(frame, moving);
        CHECK(view.view() == at_rest(mode));
    }
}

TEST_CASE("every way between two views is one smooth move of 0.4 s that ends exactly on the target") {
    for_each_way([](ViewMode from, ViewMode to) {
        ViewSwitch view{from};
        const auto start = picture(view.view()), target = picture(at_rest(to));
        const float whole = furthest_move(start, target);
        REQUIRE(whole > 50);
        view.follow(to);
        CHECK(view.mode() == to);
        CHECK_FALSE(view.settled());
        CHECK_MESSAGE(view.view() == at_rest(from), "choosing alone moves nothing");
        constexpr int steps = 400;
        auto before = start;
        float left = whole;
        for (int step = 1; step <= steps; ++step) {
            CAPTURE(step);
            view.advance(ViewSwitch::seconds / steps * (step == steps ? 1.001 : 1), moving);
            const auto now = picture(view.view());
            CHECK(furthest_move(before, now) < 4);
            const float remaining = furthest_move(now, target);
            CHECK(remaining < left + 0.1f);
            left = remaining;
            before = now;
            CHECK(view.settled() == (step == steps));
        }
        CHECK(view.view() == at_rest(to));
        view.advance(frame, moving);
        CHECK(view.view() == at_rest(to));
    });
}

TEST_CASE("the way takes 0.4 s, at any frame rate") {
    CHECK(ViewSwitch::seconds == 0.4);
    for (const double rate : {30.0, 60.0, 144.0}) {
        CAPTURE(rate);
        ViewSwitch view;
        view.follow(ViewMode::perspective);
        double passed = 0;
        while (!view.settled()) {
            view.advance(1 / rate, moving);
            passed += 1 / rate;
        }
        CHECK(passed >= doctest::Approx(0.4));
        CHECK(passed < 0.4 + 1.01 / rate);
    }
}

TEST_CASE("going back or on to a third view halfway starts from where the camera is") {
    for_each_way([](ViewMode from, ViewMode to) {
        for (const ViewMode then : view_modes) {
            if (then == to)
                continue;
            CAPTURE(view_name(then));
            for (const double share : {0.05, 0.5, 0.95}) {
                CAPTURE(share);
                ViewSwitch view{from};
                view.follow(to);
                view.advance(ViewSwitch::seconds * share, moving);
                const SceneView halfway = view.view();
                REQUIRE(halfway != at_rest(from));
                view.follow(then);
                CHECK(view.view() == halfway);
                auto before = picture(halfway);
                for (int step = 0; step < 400; ++step) {
                    view.advance(ViewSwitch::seconds / 400, moving);
                    const auto now = picture(view.view());
                    CHECK(furthest_move(before, now) < 4);
                    before = now;
                }
                view.advance(ViewSwitch::seconds / 400, moving);
                CHECK(view.view() == at_rest(then));
            }
        }
    });
}

TEST_CASE("between 2.5D and 3D the field of view grows from 1 degree, and 2D to 2.5D never leaves 2.5D") {
    ViewSwitch view{ViewMode::angled};
    view.follow(ViewMode::perspective);
    view.advance(1e-6, moving);
    CHECK(view.view().mode == ViewMode::perspective);
    CHECK(view.view().field_of_view == doctest::Approx(minimum_field_of_view));
    CHECK(view.view().tilt == doctest::Approx(angled_view.tilt));
    float field = view.view().field_of_view;
    while (!view.settled()) {
        view.advance(frame, moving);
        CHECK(view.view().field_of_view > field);
        field = view.view().field_of_view;
    }
    CHECK(field == perspective_view.field_of_view);

    ViewSwitch flat;
    flat.follow(ViewMode::angled);
    while (!flat.settled()) {
        flat.advance(frame, moving);
        CHECK(flat.view().mode == ViewMode::angled);
        CHECK(flat.view().field_of_view == 0);
    }
}

TEST_CASE("in calm mode the view jumps, also from halfway a move") {
    for_each_way([](ViewMode from, ViewMode to) {
        ViewSwitch view{from};
        view.follow(to);
        view.advance(frame, ui::calm_motion);
        CHECK(view.settled());
        CHECK(view.view() == at_rest(to));
        view.follow(from);
        view.advance(ViewSwitch::seconds / 2, moving);
        REQUIRE_FALSE(view.settled());
        view.advance(0, ui::calm_motion);
        CHECK(view.view() == at_rest(from));
    });
}

TEST_CASE("no time, or time that is no number, moves nothing") {
    ViewSwitch view;
    view.follow(ViewMode::angled);
    view.advance(0.1, moving);
    const SceneView halfway = view.view();
    for (const double seconds :
         {0.0, -1.0, std::numeric_limits<double>::quiet_NaN(), std::numeric_limits<double>::infinity()}) {
        view.advance(seconds, moving);
        CHECK(view.view() == halfway);
    }
}

TEST_CASE("an application's own turn is kept at rest and reached the short way round") {
    const SceneViews turned{.angled = {ViewMode::angled, radians(40), radians(170), 0},
                            .perspective = {ViewMode::perspective, radians(50), radians(-170), radians(40)}};
    ViewSwitch view{ViewMode::angled, turned};
    CHECK(view.view().tilt == radians(40));
    CHECK(view.view().turn == doctest::Approx(radians(170)));
    view.follow(ViewMode::perspective);
    while (!view.settled()) {
        CHECK(std::abs(view.view().turn) >= radians(169.9f));
        view.advance(frame, moving);
    }
    CHECK(view.view().turn == doctest::Approx(radians(-170)));
    CHECK(view.view().field_of_view == radians(40));
}

TEST_CASE("a view switch refuses views of another mode and an unknown mode") {
    CHECK_THROWS_AS(ViewSwitch(ViewMode::flat, {.angled = perspective_view}), std::invalid_argument);
    CHECK_THROWS_AS(ViewSwitch(ViewMode::flat, {.perspective = angled_view}), std::invalid_argument);
    CHECK_THROWS_AS(ViewSwitch(ViewMode::flat, {.angled = {}}), std::invalid_argument);
    ViewSwitch view{ViewMode::angled};
    CHECK_THROWS_AS(view.follow(static_cast<ViewMode>(3)), std::invalid_argument);
    CHECK(view.view() == angled_view);
}
