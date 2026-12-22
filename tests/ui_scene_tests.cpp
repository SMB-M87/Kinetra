#include <kinetra/runtime/ui/explain_mode.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/scene_camera.h>
#include <kinetra/view/solid_picker.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using kinetra::angled_view;
using kinetra::at_height;
using kinetra::Camera2D;
using kinetra::perspective_view;
using kinetra::radians;
using kinetra::rotated;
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

TEST_CASE("of explained shapes the one nearest the eye comes first, whatever the order") {
    const std::vector<Vec2> square{{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
    const std::vector<Vec2> middle{{0, 0}};
    for (const SceneView &view : views) {
        if (view.mode == kinetra::ViewMode::flat)
            continue;
        CAPTURE(view.turn);
        const SceneCamera eye{camera, view};
        const auto behind = [&](float distance) { return rotated({0, distance}, view.turn); };
        const Vec2 far = behind(2.5f);
        const std::vector<Vec2> spot{far};
        for (const bool tower_first : {true, false}) {
            ui::ExplainRegistry registry;
            if (tower_first)
                registry.add_world(middle, 1, "tower", kinetra::SolidHeight{0, 4});
            registry.add_world(square, 20, "floor");
            registry.add_world(spot, 0.5f, "spot");
            if (!tower_first)
                registry.add_world(middle, 1, "tower", kinetra::SolidHeight{0, 4});
            const auto card = [&](Vec3 point) -> std::string {
                const auto *entry = ui::explained_at(registry, *eye.screen(point), eye);
                return entry ? entry->card : "";
            };
            CHECK(card({0, 0, 4}) == "tower");
            CHECK_MESSAGE(card(at_height(behind(1.2f), 0)) == "tower",
                          "the floor behind the tower is hidden");
            CHECK(card(at_height(behind(-1.1f), 0)) == "floor");
            CHECK(card(at_height(behind(-1.1f), 0.5f)) == "tower");
        }
    }
}

TEST_CASE("an explained shape on a top comes before the solid under it, and the screen before the world") {
    const std::vector<Vec2> square{{4, 0}, {8, 0}, {8, 4}, {4, 4}}, spot{{6, 2}};
    for (const SceneView &view : views) {
        const SceneCamera eye{camera, view};
        kinetra::SyntheticInput device;
        const kinetra::Input input = device.next_frame();
        ui::FrameState state;
        ui::Frame frame(input, theme, 1, state);
        kinetra::Body body;
        body.position = {6, 2};
        ui::explain(frame, kinetra::convex_shape(body), {0.1f + 0.2f, 0}, "ring");
        frame.explain_world(square, 0, {0.1f, 0.2f}, "block");
        frame.explain_world(spot, 0.5f, {0.1f + 0.2f, 0}, "arrow");
        const Vec2 pixel = *eye.screen({6, 2, 0.1f + 0.2f});
        const auto card = [&] { return ui::explained_at(frame.explained(), pixel, eye)->card; };
        CHECK(card() == "arrow");
        frame.explain({pixel - Vec2{5, 5}, {10, 10}}, "panel");
        CHECK(card() == "panel");
        frame.explain_world(spot, 0.5f, "over the panel");
        CHECK(card() == "over the panel");
    }
}

TEST_CASE("an explained shape without a side to the eye does not cover the solid behind it") {
    const std::vector<Vec2> block{{2, -0.5f}, {4, -0.5f}, {4, 0.5f}, {2, 0.5f}};
    const std::vector<Vec2> wall{{3, -4}, {3, 0}}, line{{0, -2}, {6, -2}};
    const std::vector<Vec2> plate{{0, -4}, {6, -4}, {6, 0}, {0, 0}};
    for (const SceneView &view : {angled_view, perspective_view}) {
        CAPTURE(int(view.mode));
        const SceneCamera eye{Camera2D{{3, -2}, 20, {800, 600}}, view};
        ui::ExplainRegistry registry;
        registry.add_world(block, 0, "block", kinetra::SolidHeight{0, 1});
        registry.add_world(wall, 0, "wall", kinetra::SolidHeight{0, 2});
        const auto *seen = ui::explained_at(registry, *eye.screen({3, -0.5f, 0.5f}), eye);
        REQUIRE(seen);
        CHECK(seen->card == "block");
        ui::ExplainRegistry flat;
        flat.add_world(plate, 0, "plate", kinetra::SolidHeight{0, 0});
        flat.add_world(line, 0, "line", kinetra::SolidHeight{0, 0});
        const auto *under = ui::explained_at(flat, *eye.screen({2, -2, 0}), eye);
        REQUIRE(under);
        CHECK(under->card == "plate");
    }
}

TEST_CASE("explaining refuses a height that is negative or not finite, as drawing a solid does") {
    kinetra::SyntheticInput device;
    const kinetra::Input input = device.next_frame();
    ui::FrameState state;
    ui::Frame frame(input, theme, 1, state);
    const std::vector<Vec2> spot{{6, 2}};
    constexpr float infinity = std::numeric_limits<float>::infinity();
    for (const kinetra::SolidHeight rise : {kinetra::SolidHeight{0, -1},
                                            {0, infinity},
                                            {infinity, 1},
                                            {0, std::nanf("")},
                                            {std::nanf(""), 1}}) {
        CHECK_THROWS_AS(frame.explain_world(spot, 0.5f, rise, "test.crate"), std::invalid_argument);
        CHECK_THROWS_AS(frame.explain_world({}, 0.5f, rise, "test.crate"), std::invalid_argument);
    }
    CHECK(frame.explained().entries().empty());
}

TEST_CASE("a height changes nothing about explaining in 2D") {
    ui::ExplainRegistry registry;
    const std::vector<Vec2> square{{4, 0}, {8, 0}, {8, 4}, {4, 4}};
    registry.add_world(square, 0.5f, "tall", kinetra::SolidHeight{0, 9});
    registry.add_world(square, 0.25f, "low", kinetra::SolidHeight{0, 1});
    for (const Vec2 at : {Vec2{6, 2}, Vec2{8.3f, 2}, Vec2{8.2f, 4.1f}, Vec2{9, 2}}) {
        const Vec2 pixel = camera.world_to_screen(at);
        const auto *in_2d = ui::explained_at(registry, pixel, camera);
        CHECK(in_2d == ui::explained_at(registry, pixel, SceneCamera{camera}));
        CHECK((in_2d ? in_2d->card : "") == (at.x < 8.25f ? "low" : at.x < 8.5f ? "tall" : ""));
    }
}

TEST_CASE("the explained shape under a pixel is the solid a picker names there") {
    const std::vector<Vec2> block{{-2, -1}, {1, -1}, {1, 1}, {-2, 1}}, wall{{-4, 2}, {4, 3}}, tower{{2, -1}};
    const std::array<std::pair<const std::vector<Vec2> *, float>, 3> shapes{
        std::pair{&block, 0.f}, std::pair{&wall, 0.3f}, std::pair{&tower, 0.7f}};
    const std::array<kinetra::SolidHeight, 3> rises{{{0, 1}, {0.5f, 2}, {0, 4}}};
    for (const SceneView &view : views)
        for (const bool reversed : {false, true}) {
            CAPTURE(reversed);
            CAPTURE(int(view.mode));
            CAPTURE(view.turn);
            const SceneCamera eye{camera, view};
            ui::ExplainRegistry registry;
            kinetra::SolidPicker picker;
            for (std::size_t place = 0; place < shapes.size(); ++place) {
                const std::size_t i = reversed ? shapes.size() - 1 - place : place;
                const auto &[core, radius] = shapes[i];
                registry.add_world(*core, radius, std::to_string(place), rises[i]);
                picker.shape(kinetra::convex_hull(*core, radius), rises[i]);
            }
            std::array<int, 3> met{};
            int differing = 0;
            const Vec2 middle = *eye.screen({0, 0, 0});
            for (int y = -200; y <= 200; y += 5)
                for (int x = -200; x <= 200; x += 5) {
                    const Vec2 pixel = middle + Vec2{float(x), float(y)};
                    const auto *entry = ui::explained_at(registry, pixel, eye);
                    const auto picked = picker.nearest(eye, pixel);
                    if (picked)
                        ++met[*picked];
                    differing += (entry ? entry->card : "") != (picked ? std::to_string(*picked) : "");
                }
            CHECK(differing == 0);
            for (const int count : met)
                CHECK(count > 0);
        }
}
