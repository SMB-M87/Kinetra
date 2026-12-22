#include <kinetra/runtime/scene.h>
#include <kinetra/runtime/settings_view.h>
#include <kinetra/runtime/solids.h>
#include <kinetra/view/synthetic_input.h>
#include <kinetra/view/view_switch.h>

#include <doctest/doctest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <vector>

using namespace kinetra;

namespace {
bool shows(const Runtime &runtime, Vec2 point, Color color) {
    const FramePixels &frame = runtime.reader().frame();
    const auto pixel = frame.pixel(int(point.x * float(frame.width) / runtime.camera.viewport.x),
                                   int(point.y * float(frame.height) / runtime.camera.viewport.y));
    const auto near = [](std::uint8_t value, float wanted) {
        return std::abs(int(value) - int(wanted * 255 + 0.5f)) <= 2;
    };
    return near(pixel[0], color.r) && near(pixel[1], color.g) && near(pixel[2], color.b);
}

void draw_floor(Runtime &runtime) {
    runtime.renderer().box({0, 0}, {6, 4}, 0, {0.2f, 0.3f, 0.4f});
}

void draw_world(Runtime &runtime) {
    draw_floor(runtime);
    runtime.solids().box({-2, 0}, {1, 1}, 0.4f, {0, 2}, {1, 0, 0});
    runtime.solids().circle({2, 1}, 1, {0, 1}, {0, 1, 0});
}

std::vector<std::uint8_t> flat_pixels(Runtime &runtime) {
    runtime.begin({0, 0, 0, 1});
    draw_floor(runtime);
    runtime.renderer().box({-2, 0}, {1, 1}, 0.4f, {1, 0, 0});
    runtime.renderer().circle({2, 1}, 1, {0, 1, 0});
    runtime.end();
    return runtime.reader().frame().rgba;
}

std::vector<std::uint8_t> scene_pixels(Runtime &runtime, const SceneView &view) {
    runtime.begin({0, 0, 0, 1});
    {
        const auto scene = runtime.scene(view);
        draw_world(runtime);
    }
    runtime.end();
    return runtime.reader().frame().rgba;
}
}

TEST_CASE("the VIEW row lights the chosen option alone, at a desktop and a phone size") {
    for (const Vec2 size : {Vec2{1280, 800}, Vec2{412, 915}, Vec2{915, 412}}) {
        CAPTURE(size.x);
        Runtime runtime("Kinetra view row", int(size.x), int(size.y));
        runtime.reader().read_back(true);
        REQUIRE(runtime.poll());
        REQUIRE(runtime.camera.viewport == size);
        ViewSettings settings;
        SettingsOverlay overlay({view_row(settings)});
        SyntheticInput device;
        overlay.update(device.tap(Key::control).next_frame(), runtime.camera);
        overlay.update(device.move_to({1, 1}).next_frame(), runtime.camera);
        const auto &colors = runtime.theme().colors;
        for (const ViewMode mode : view_modes) {
            CAPTURE(view_name(mode));
            settings.mode = mode;
            runtime.begin({0, 0, 0, 1});
            overlay.draw(runtime);
            runtime.end();
            for (std::size_t option = 0; option < view_modes.size(); ++option) {
                CAPTURE(option);
                const ui::Rect cell = overlay.choice_rect(0, option);
                const Vec2 inside = overlay.screen_point(size, {cell.left() + 3, cell.center().y});
                CHECK(shows(runtime, inside, view_modes[option] == mode ? colors.accent : colors.button));
            }
        }
    }
}

TEST_CASE(
    "a scene drawn through a view switch is today's 2D picture before a switch and after the way back") {
    Runtime runtime("Kinetra view switch", 320, 240);
    runtime.reader().read_back(true);
    REQUIRE(runtime.poll());
    runtime.camera.pixels_per_unit = 20;
    const std::vector<std::uint8_t> flat = flat_pixels(runtime);
    ViewSwitch view;
    CHECK(scene_pixels(runtime, view.view()) == flat);
    for (const ViewMode away : {ViewMode::angled, ViewMode::perspective}) {
        CAPTURE(view_name(away));
        for (const ViewMode next : {away, ViewMode::flat}) {
            view.follow(next);
            while (!view.settled()) {
                view.advance(ViewSwitch::seconds / 8, {});
                const std::vector<std::uint8_t> now = scene_pixels(runtime, view.view());
                CHECK((now == flat) == (view.view() == SceneView{}));
            }
        }
    }
}
