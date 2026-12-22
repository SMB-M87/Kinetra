#include <kinetra/runtime/ui/explain_mode.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/scene_camera.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <vector>

using kinetra::angled_view;
using kinetra::Camera2D;
using kinetra::perspective_view;
using kinetra::radians;
using kinetra::SceneCamera;
using kinetra::SceneView;
using kinetra::turned;
using kinetra::Vec2;
using kinetra::Vec3;
namespace ui = kinetra::ui;

namespace {
const ui::Theme theme = ui::default_theme();
const Camera2D camera{.position = {3, -2}, .pixels_per_unit = 20, .viewport = {800, 600}};

const std::array<SceneView, 6> views{SceneView{},
                                     angled_view,
                                     turned(angled_view, radians(20), 0),
                                     turned(angled_view, radians(45), 0),
                                     perspective_view,
                                     turned(perspective_view, radians(35), 0)};

const ui::CardCatalog catalog({ui::ExplainCard{.id = "test.crate",
                                               .title = "Crate",
                                               .what = "A crate.",
                                               .why = "",
                                               .try_this = "",
                                               .source = "tools/cards/test.md#crate"}});
}

TEST_CASE("a pointer over the drawn floor shape finds its card in every view") {
    ui::ExplainRegistry registry;
    const std::vector<Vec2> square{{5, 1}, {9, 1}, {9, 5}, {5, 5}};
    registry.add_world(square, 0, "test.crate");
    for (const SceneView &view : views) {
        CAPTURE(view.turn);
        const SceneCamera eye{camera, view};
        const auto at = [&](Vec2 floor) {
            return ui::explained_at(registry, *eye.screen(at_height(floor, 0)), eye);
        };
        CHECK(at({7, 3}) != nullptr);
        CHECK(at({5.1f, 1.1f}) != nullptr);
        CHECK(at({8.9f, 4.9f}) != nullptr);
        CHECK(at({4.9f, 3}) == nullptr);
        CHECK(at({7, 5.1f}) == nullptr);
        CHECK(ui::explains_point(registry, registry.entries().front(), *eye.screen({7, 3, 0}), eye));
        CHECK(ui::explained_at(registry, {-1, 10}, eye) == nullptr);
    }
}

TEST_CASE("explain mode opens the card of the floor shape under the pointer in a tilted view") {
    const SceneCamera eye{camera, turned(angled_view, radians(45), 0)};
    const std::vector<Vec2> square{{5, 1}, {9, 1}, {9, 5}, {5, 5}};
    kinetra::SyntheticInput device;
    device.move_to(*eye.screen({8.5f, 4.5f, 0}));
    ui::FrameState state{.active = 0};
    ui::ExplainModeState explain{.on = true, .resting = "", .rested = 0};
    ui::ExplainShown shown;
    for (int i = 0; i < 4; ++i) {
        const kinetra::Input input = device.next_frame();
        ui::Frame frame(input, theme, 1, state);
        frame.explain_world(square, 0, "test.crate");
        shown = ui::explain_mode(frame, explain, catalog, eye, 0.25);
    }
    REQUIRE(shown.card);
    CHECK(shown.card->id == "test.crate");
}

TEST_CASE("a tag stands above the object's circle at its height, and not for one behind the eye") {
    kinetra::SyntheticInput device;
    const kinetra::Input input = device.next_frame();
    ui::FrameState state;
    ui::Frame frame(input, theme, 1, state);
    const float radius = 1.5f;
    for (const SceneView &view : views) {
        CAPTURE(view.turn);
        const SceneCamera eye{camera, view};
        const Vec3 top{5, 1, 2};
        const auto rect = ui::tag_rect(frame, eye, top, radius, "SEEKING");
        REQUIRE(rect);
        float highest = camera.viewport.y;
        for (int degrees = 0; degrees < 360; degrees += 3) {
            const Vec2 rim = kinetra::unit_vector(radians(static_cast<float>(degrees))) * radius;
            highest = std::min(highest, eye.screen(top + at_height(rim, 0))->y);
        }
        CHECK(rect->center().x == doctest::Approx(eye.screen(top)->x));
        CHECK(rect->bottom() == doctest::Approx(highest - theme.metrics.gap).epsilon(0.001));
        const auto drawn = ui::tag(frame, eye, top, radius, "SEEKING", theme.colors.on, "test.crate");
        REQUIRE(drawn);
        CHECK(*drawn == *rect);
        CHECK(frame.explained().entries().back() == ui::ExplainEntry{*rect, "test.crate"});
    }
    const auto flat = ui::tag_rect(frame, SceneCamera{camera}, {5, 1, 2}, radius, "SEEKING");
    const auto plain = ui::tag_rect(frame, camera, {5, 1}, radius, "SEEKING");
    REQUIRE(flat);
    CHECK(flat->corner.x == doctest::Approx(plain.corner.x));
    CHECK(flat->corner.y == doctest::Approx(plain.corner.y));
    const SceneCamera perspective{camera, perspective_view};
    const std::size_t entries = frame.explained().entries().size();
    CHECK_FALSE(ui::tag(frame, perspective, {3, -500, 0}, 1, "SEEKING", theme.colors.on, "test.crate"));
    CHECK(frame.explained().entries().size() == entries);
}
