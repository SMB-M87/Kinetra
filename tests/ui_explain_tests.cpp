#include <kinetra/runtime/inspector_layout.h>
#include <kinetra/runtime/ui/explain_mode.h>
#include <kinetra/runtime/ui/touch_controls.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <array>
#include <functional>
#include <string>
#include <vector>

using kinetra::Camera2D;
using kinetra::ConvexShape;
using kinetra::Input;
using kinetra::MouseButton;
using kinetra::SyntheticInput;
using kinetra::Vec2;
namespace ui = kinetra::ui;

namespace {
const ui::Theme theme = ui::default_theme();

const ui::CardCatalog catalog({
    ui::ExplainCard{.id = "test.ball",
                    .title = "Ball",
                    .what = "A ball.",
                    .why = "It rolls.",
                    .try_this = "Push it.",
                    .source = "tools/cards/test.md#ball"},
    ui::ExplainCard{.id = "test.panel",
                    .title = "Panel",
                    .what = "A panel.",
                    .why = "",
                    .try_this = "",
                    .source = "tools/cards/test.md#panel"},
    ui::ExplainCard{.id = "test.run",
                    .title = "Run",
                    .what = "Runs.",
                    .why = "",
                    .try_this = "",
                    .source = "tools/cards/test.md#run"},
});

ConvexShape circle(Vec2 center, float radius) {
    ConvexShape shape;
    shape.points[0] = center;
    shape.count = 1;
    shape.radius = radius;
    return shape;
}

struct Screen {
    SyntheticInput device;
    ui::FrameState state{.active = 0};
    ui::ExplainModeState explain{.on = true, .resting = "", .rested = 0};
    Camera2D camera{.position = {0, 0}, .pixels_per_unit = 20, .viewport = {800, 600}};
    std::function<void(ui::Frame &)> draw = [](ui::Frame &) {};
    ui::ExplainShown shown{};
    std::vector<ui::Rect> avoid{};

    void frame(double elapsed = 0.25) {
        const Input input = device.next_frame();
        ui::Frame frame(input, theme, 1, state);
        draw(frame);
        shown = ui::explain_mode(frame, explain, catalog, camera, elapsed, avoid);
    }
    void rest() {
        for (int i = 0; i < 4; ++i)
            frame();
    }
    std::string shown_id() const { return shown.card ? shown.card->id : std::string(); }
};

constexpr ui::Rect panel_rect{{100, 100}, {200, 200}};
constexpr ui::Rect run_rect{{120, 140}, {80, 16}};
}

TEST_CASE("a card shows only after the pointer rests on one element for the delay") {
    Screen screen;
    screen.draw = [](ui::Frame &frame) { ui::panel(frame, panel_rect, "PANEL", "test.panel"); };
    screen.device.move_to(panel_rect.center());
    screen.frame(0.1);
    CHECK(screen.shown.card == nullptr);
    screen.frame(0.2);
    CHECK(screen.shown.card == nullptr);
    screen.frame(0.3);
    CHECK(screen.shown_id() == "test.panel");
    CHECK(screen.shown.rect.left() > panel_rect.center().x);
    CHECK(screen.shown.rect.top() > panel_rect.center().y);
    CHECK(screen.shown.rect.right() <= screen.camera.viewport.x);
    screen.device.move_to(panel_rect.center() + Vec2{30, 0});
    screen.frame();
    CHECK(screen.shown_id() == "test.panel");
    screen.device.move_to({600, 500});
    screen.frame();
    CHECK(screen.shown.card == nullptr);
    screen.device.move_to(panel_rect.center());
    screen.frame();
    CHECK(screen.shown.card == nullptr);
}

TEST_CASE("the top-most element under the pointer wins") {
    Screen screen;
    screen.draw = [](ui::Frame &frame) {
        ui::explain(frame, circle({0, 0}, 50), "test.ball");
        ui::panel(frame, panel_rect, "PANEL", "test.panel");
        ui::button(frame, run_rect, "RUN", "test.run");
    };
    screen.device.move_to(run_rect.center());
    screen.rest();
    CHECK(screen.shown_id() == "test.run");
    screen.device.move_to(panel_rect.corner + Vec2{5, 190});
    screen.rest();
    CHECK(screen.shown_id() == "test.panel");
    screen.device.move_to({600, 500});
    screen.rest();
    CHECK(screen.shown_id() == "test.ball");
}

TEST_CASE("a world circle is hit where the camera shows it, after a move and a zoom") {
    Screen screen;
    const Vec2 center{10, 5};
    screen.draw = [&](ui::Frame &frame) { ui::explain(frame, circle(center, 1), "test.ball"); };

    screen.device.move_to(screen.camera.world_to_screen(center));
    screen.rest();
    CHECK(screen.shown_id() == "test.ball");

    const Vec2 old_point = screen.camera.world_to_screen(center);
    screen.camera.position = {12, 3};
    screen.camera.pixels_per_unit = 60;
    screen.device.move_to(old_point);
    screen.rest();
    CHECK(screen.shown.card == nullptr);
    screen.device.move_to(screen.camera.world_to_screen(center));
    screen.rest();
    CHECK(screen.shown_id() == "test.ball");
    screen.device.move_to(screen.camera.world_to_screen(center + Vec2{0.95f, 0}));
    screen.rest();
    CHECK(screen.shown_id() == "test.ball");
    screen.device.move_to(screen.camera.world_to_screen(center + Vec2{1.05f, 0}));
    screen.rest();
    CHECK(screen.shown.card == nullptr);
}

TEST_CASE("a world polygon is hit inside and within its radius, not beyond") {
    ui::ExplainRegistry registry;
    const std::vector<Vec2> square{{0, 0}, {2, 0}, {2, 2}, {0, 2}};
    registry.add_world(square, 0.5f, "test.box");
    const Camera2D camera{.position = {1, 1}, .pixels_per_unit = 10, .viewport = {100, 100}};
    const auto at = [&](Vec2 world) {
        return ui::explained_at(registry, camera.world_to_screen(world), camera);
    };
    CHECK(at({1, 1}) != nullptr);
    CHECK(at({2.4f, 1}) != nullptr);
    CHECK(at({2.4f, 2.2f}) != nullptr);
    CHECK(at({2.4f, 2.4f}) == nullptr);
    CHECK(at({1, -0.6f}) == nullptr);
}

TEST_CASE("a clockwise polygon is hit inside as well") {
    ui::ExplainRegistry registry;
    const std::vector<Vec2> square{{0, 0}, {0, 2}, {2, 2}, {2, 0}};
    registry.add_world(square, 0, "test.box");
    const Camera2D camera{.position = {1, 1}, .pixels_per_unit = 10, .viewport = {100, 100}};
    CHECK(ui::explained_at(registry, camera.world_to_screen({1, 1}), camera) != nullptr);
    CHECK(ui::explained_at(registry, camera.world_to_screen({1.9f, 0.1f}), camera) != nullptr);
    CHECK(ui::explained_at(registry, camera.world_to_screen({2.5f, 1}), camera) == nullptr);
}

TEST_CASE("a card taller than the screen is cut to it") {
    Screen screen;
    screen.camera.viewport = {800, 40};
    screen.draw = [](ui::Frame &frame) { ui::panel(frame, ui::Rect{{0, 0}, {800, 40}}, "", "test.ball"); };
    screen.device.move_to({100, 20});
    screen.rest();
    REQUIRE(screen.shown_id() == "test.ball");
    CHECK(screen.shown.rect.top() >= 0);
    CHECK(screen.shown.rect.bottom() <= 40);
}

TEST_CASE("input passes through to the widgets and the world while explain mode is on") {
    Screen screen;
    int presses = 0;
    screen.draw = [&](ui::Frame &frame) {
        presses += ui::button(frame, run_rect, "RUN", "test.run") ? 1 : 0;
    };
    screen.device.move_to(run_rect.center());
    screen.rest();
    REQUIRE(screen.shown_id() == "test.run");
    screen.device.click();
    const Input input = screen.device.next_frame();
    const Input before = input;
    ui::Frame frame(input, theme, 1, screen.state);
    presses += ui::button(frame, run_rect, "RUN", "test.run") ? 1 : 0;
    ui::explain_mode(frame, screen.explain, catalog, screen.camera, 0.25);
    CHECK(presses == 1);
    CHECK(frame.input().clicked == before.clicked);
    CHECK(frame.input().mouse_down == before.mouse_down);
    CHECK(frame.input().mouse == before.mouse);
}

TEST_CASE("off, explain mode shows nothing and forgets where the pointer rested") {
    Screen screen;
    screen.draw = [](ui::Frame &frame) { ui::panel(frame, panel_rect, "PANEL", "test.panel"); };
    screen.device.move_to(panel_rect.center());
    screen.rest();
    REQUIRE(screen.shown_id() == "test.panel");
    screen.explain.on = false;
    screen.frame();
    CHECK(screen.shown.card == nullptr);
    CHECK(screen.explain.resting.empty());
    screen.explain.on = true;
    screen.frame();
    CHECK(screen.shown.card == nullptr);
}

TEST_CASE("a card near the screen's edge flips to the other side of the pointer") {
    Screen screen;
    const ui::Rect corner_rect{{700, 520}, {100, 80}};
    screen.draw = [&](ui::Frame &frame) { ui::panel(frame, corner_rect, "PANEL", "test.panel"); };
    screen.device.move_to({790, 590});
    screen.rest();
    REQUIRE(screen.shown_id() == "test.panel");
    CHECK(screen.shown.rect.right() <= 790);
    CHECK(screen.shown.rect.bottom() <= 590);
    CHECK(screen.shown.rect.left() >= 0);
    CHECK(screen.shown.rect.top() >= 0);
}

TEST_CASE(
    "on a phone the card keeps clear of every touch control and of the finger, wherever the finger rests") {
    enum class Tool { pause, restart, count };
    for (const Vec2 viewport : {Vec2{844, 390}, Vec2{390, 844}, Vec2{1280, 800}}) {
        ui::TouchControls<Tool> controls{
            {ui::move_stick<Tool>(), ui::action_button(Tool::pause, "||"),
             ui::action_button(Tool::restart, "R"),
             ui::action_stick(Tool::restart, ui::TouchCorner::bottom_right, "FIRE")}};
        SyntheticInput fingers;
        const kinetra::Bindings<Tool> bindings{};
        kinetra::Actions<Tool> actions{};
        fingers.touch_tap(1, viewport / 2);
        actions = controls.read(fingers.next_frame(), bindings, actions, viewport);
        actions = controls.read(fingers.next_frame(), bindings, actions, viewport);
        const std::vector<ui::Rect> areas = controls.areas(ui::default_theme());
        REQUIRE(areas.size() == 4);
        std::vector<Vec2> points;
        for (float x = 10; x < viewport.x; x += 40)
            for (float y = 10; y < viewport.y; y += 40)
                points.push_back({x, y});
        for (const ui::Rect &area : areas)
            points.push_back(area.center());
        for (const Vec2 point : points) {
            Screen screen;
            screen.camera.viewport = viewport;
            screen.avoid = areas;
            screen.draw = [&](ui::Frame &frame) { frame.explain({{0, 0}, viewport}, "test.panel"); };
            screen.device.touch_down(1, point);
            screen.rest();
            REQUIRE(screen.shown_id() == "test.panel");
            const ui::Rect card = screen.shown.rect;
            CAPTURE(viewport.x);
            CAPTURE(point.x);
            CAPTURE(point.y);
            CHECK(card.left() >= 0);
            CHECK(card.top() >= 0);
            CHECK(card.right() <= viewport.x);
            CHECK(card.bottom() <= viewport.y);
            for (const ui::Rect &area : areas) {
                const float x = std::min(card.right(), area.right()) - std::max(card.left(), area.left());
                const float y = std::min(card.bottom(), area.bottom()) - std::max(card.top(), area.top());
                CHECK_FALSE((x >= 1 && y >= 1));
            }
            CHECK_FALSE(card.contains(point));
        }
    }
}

TEST_CASE(
    "a card that would cover a control moves to the nearest free spot, and with nothing to avoid stays put") {
    Screen screen;
    screen.draw = [&](ui::Frame &frame) { frame.explain({{0, 0}, {800, 600}}, "test.panel"); };
    screen.device.move_to({100, 100});
    screen.rest();
    REQUIRE(screen.shown_id() == "test.panel");
    const ui::Rect free = screen.shown.rect;
    CHECK(free.left() == 130);
    CHECK(free.top() == 130);

    Screen avoiding;
    avoiding.draw = screen.draw;
    avoiding.avoid = {ui::Rect{{90, 150}, {100, 100}}};
    avoiding.device.move_to({100, 100});
    avoiding.rest();
    const ui::Rect moved = avoiding.shown.rect;
    CHECK(moved.left() == 130);
    CHECK(moved.bottom() == 150);
}

TEST_CASE(
    "areas away from the card's first spot leave the card where it would be without them, at an edge too") {
    for (const Vec2 pointer : {Vec2{100, 100}, Vec2{790, 590}}) {
        CAPTURE(pointer.x);
        Screen plain;
        plain.draw = [](ui::Frame &frame) { frame.explain({{0, 0}, {800, 600}}, "test.panel"); };
        plain.device.move_to(pointer);
        plain.rest();
        REQUIRE(plain.shown_id() == "test.panel");

        Screen avoiding;
        avoiding.draw = plain.draw;
        avoiding.avoid = {ui::Rect{{pointer.x > 400 ? 0.f : 700.f, pointer.y > 300 ? 0.f : 500.f}, {60, 60}}};
        avoiding.device.move_to(pointer);
        avoiding.rest();
        REQUIRE(avoiding.shown_id() == "test.panel");
        CHECK(avoiding.shown.rect.left() == plain.shown.rect.left());
        CHECK(avoiding.shown.rect.top() == plain.shown.rect.top());
    }
}

TEST_CASE("a control as tall as the screen beside the pointer puts the card just past it, at the pointer's "
          "height") {
    Screen screen;
    screen.draw = [](ui::Frame &frame) { frame.explain({{0, 0}, {800, 600}}, "test.panel"); };
    screen.avoid = {ui::Rect{{200, 0}, {100, 600}}};
    screen.device.move_to({100, 100});
    screen.rest();
    REQUIRE(screen.shown_id() == "test.panel");
    CHECK(screen.shown.rect.left() == 300);
    CHECK(screen.shown.rect.top() == 130);
}

TEST_CASE("with no free spot anywhere the card keeps its first spot") {
    Screen screen;
    screen.draw = [](ui::Frame &frame) { frame.explain({{0, 0}, {800, 600}}, "test.panel"); };
    screen.avoid = {ui::Rect{{0, 0}, {800, 600}}};
    screen.device.move_to({100, 100});
    screen.rest();
    REQUIRE(screen.shown_id() == "test.panel");
    CHECK(screen.shown.rect.left() == 130);
    CHECK(screen.shown.rect.top() == 130);
}

TEST_CASE("an element without a card id or with an unknown one shows nothing") {
    Screen screen;
    screen.draw = [](ui::Frame &frame) {
        ui::panel(frame, panel_rect, "PANEL", "test.missing");
        ui::button(frame, run_rect, "RUN", "");
    };
    screen.device.move_to(panel_rect.corner + Vec2{5, 190});
    screen.rest();
    CHECK(screen.shown.card == nullptr);
    screen.device.move_to(run_rect.center());
    screen.rest();
    CHECK(screen.shown.card == nullptr);
}

TEST_CASE("unexplained lists a widget without a card and an id without a catalog entry") {
    SyntheticInput device;
    ui::FrameState state{.active = 0};
    const Input input = device.next_frame();
    ui::Frame frame(input, theme, 1, state);
    ui::panel(frame, panel_rect, "PANEL", "test.panel");
    ui::button(frame, run_rect, "RUN", "");
    ui::explain(frame, circle({0, 0}, 1), "test.missing");
    ui::explain(frame, circle({3, 0}, 1), "test.ball");

    const std::vector<ui::ExplainEntry> missing = ui::unexplained(frame.explained(), catalog);
    REQUIRE(missing.size() == 2);
    CHECK(missing[0].card.empty());
    CHECK(missing[0].rect == run_rect);
    CHECK(missing[1].card == "test.missing");
    CHECK(missing[1].world);
    CHECK(ui::unexplained(ui::ExplainRegistry{}, catalog).empty());
}

TEST_CASE("a card's body is what, why and what to try, a blank line apart, the empty parts left out") {
    CHECK(ui::card_body(*catalog.find("test.ball")) == "A ball.\n\nIt rolls.\n\nTry: Push it.");
    CHECK(ui::card_body(*catalog.find("test.run")) == "Runs.");
}

TEST_CASE("the help button turns explain mode over without a tour") {
    SyntheticInput device;
    ui::FrameState state{.active = 0};
    ui::ExplainModeState explain{};
    const ui::Rect help_rect{{10, 10}, {20, 20}};
    const auto press = [&] {
        device.move_to(help_rect.center()).click();
        const Input input = device.next_frame();
        ui::Frame frame(input, theme, 1, state);
        return ui::help_button(frame, help_rect, explain, "test.run");
    };
    CHECK(press());
    CHECK(explain.on);
    CHECK(press());
    CHECK_FALSE(explain.on);
}

TEST_CASE("a tap beside the small help button reaches it, unless a rival control is nearer") {
    SyntheticInput device;
    ui::FrameState state{.active = 0};
    ui::ExplainModeState explain{};
    const ui::Rect help_rect{{67, 3}, {18, 18}};
    const std::array<ui::Rect, 1> rivals{ui::Rect{{0, 0}, {64, 24}}};
    const auto tap = [&](Vec2 at) {
        device.touch_tap(1, at);
        const Input input = device.next_frame();
        ui::Frame frame(input, theme, 1, state);
        return ui::help_button(frame, help_rect, explain, "test.run", rivals);
    };
    CHECK(tap({76, 32}));
    CHECK(explain.on);
    CHECK_FALSE(tap({62, 12}));
    CHECK_FALSE(tap({76, 40}));
    CHECK(explain.on);
    CHECK(tap({88, 12}));
    CHECK_FALSE(explain.on);
    device.move_to({76, 32}).click();
    const Input clicked = device.next_frame();
    ui::Frame frame(clicked, theme, 1, state);
    CHECK_FALSE_MESSAGE(ui::help_button(frame, help_rect, explain, "test.run", rivals),
                        "a mouse click keeps to the drawn button");
}

TEST_CASE("the indicator borders the viewport and puts the badge beside a mouse pointer") {
    const Vec2 viewport{800, 600};
    const ui::ExplainIndicator mouse = ui::explain_indicator(viewport, {100, 200}, 2, kinetra::Device::mouse);
    CHECK(mouse.border[0].corner == Vec2{0, 0});
    CHECK(mouse.border[0].size == Vec2{800, 4});
    CHECK(mouse.border[1].corner == Vec2{0, 596});
    CHECK(mouse.border[2].size == Vec2{4, 592});
    CHECK(mouse.border[3].corner == Vec2{796, 4});
    CHECK(mouse.mark.corner ==
          Vec2{100 + 2 * ui::explain_mark_offset.x, 200 + 2 * ui::explain_mark_offset.y});
    CHECK(mouse.mark.size == Vec2{2 * ui::explain_mark_size, 2 * ui::explain_mark_size});

    const ui::ExplainIndicator corner =
        ui::explain_indicator(viewport, {795, 595}, 1, kinetra::Device::mouse);
    CHECK(corner.mark.right() <= 795);
    CHECK(corner.mark.bottom() <= 595);

    const ui::ExplainIndicator finger =
        ui::explain_indicator(viewport, {100, 200}, 1, kinetra::Device::touch);
    CHECK(finger.mark.size == Vec2{0, 0});
    CHECK(finger.border[0].size == Vec2{800, 2});
    CHECK(ui::explain_indicator(viewport, {-1, -1}, 1, kinetra::Device::mouse).mark.size == Vec2{0, 0});
}

TEST_CASE("explain mode hides the badge after a touch and shows it again after a mouse move") {
    Screen screen;
    screen.device.move_to({100, 100});
    screen.frame();
    screen.device.move_to({120, 100});
    screen.frame();
    CHECK(screen.explain.actions.device == kinetra::Device::mouse);
    screen.device.touch_tap(1, {300, 300});
    screen.frame();
    screen.frame();
    CHECK(screen.explain.actions.device == kinetra::Device::touch);
    screen.device.move_to({140, 100});
    screen.frame();
    CHECK(screen.explain.actions.device == kinetra::Device::mouse);
}

TEST_CASE("a card near the pointer stays clear of the badge") {
    for (const Vec2 pointer : {Vec2{200, 200}, Vec2{790, 590}, Vec2{790, 200}, Vec2{200, 590}}) {
        Screen screen;
        screen.draw = [](ui::Frame &frame) {
            ui::panel(frame, ui::Rect{{0, 0}, {800, 600}}, "", "test.ball");
        };
        screen.device.move_to(pointer - Vec2{1, 1});
        screen.frame();
        screen.device.move_to(pointer);
        screen.rest();
        REQUIRE(screen.shown_id() == "test.ball");
        const ui::Rect mark =
            ui::explain_indicator(screen.camera.viewport, pointer, 1, kinetra::Device::mouse).mark;
        REQUIRE(mark.size.x > 0);
        const ui::Rect card = screen.shown.rect;
        const bool apart = card.right() <= mark.left() || mark.right() <= card.left() ||
                           card.bottom() <= mark.top() || mark.bottom() <= card.top();
        CHECK(apart);
    }
}

TEST_CASE("at display density 2 the help button's finger target doubles, and a mouse keeps to the drawn "
          "button") {
    SyntheticInput device;
    ui::FrameState state{.active = 0};
    ui::ExplainModeState explain{};
    const ui::Rect help_rect{{67, 3}, {18, 18}};
    const auto press = [&](float density) {
        Input input = device.next_frame();
        input.density = density;
        ui::Frame frame(input, theme, 1, state);
        return ui::help_button(frame, help_rect, explain, "test.run");
    };
    device.touch_tap(1, {76, 50});
    CHECK_FALSE_MESSAGE(press(1), "at density 1 a tap 50 down is beside the 44 target");
    device.touch_tap(2, {76, 50});
    CHECK_MESSAGE(press(2), "at density 2 the 88 target reaches 50 down");
    CHECK(explain.on);
    device.touch_tap(3, {76, 60});
    CHECK_FALSE_MESSAGE(press(2), "the 88 target ends at 56");
    device.move_to({76, 50}).click();
    CHECK_FALSE(press(2));
    CHECK(explain.on);
}

namespace {
struct ExpectedCard {
    std::string card;
    ui::Rect rect;
};

struct InspectorScreen {
    Vec2 viewport{};
    bool menu{};
    bool frame_times{true};
    bool selected{true};
    Vec2 menu_origin{8, 8};

    std::vector<ui::ExplainEntry> explained() const {
        const kinetra::InspectorSnapshot snapshot{
            "AGENT", {{"MOTION", {{"SPEED", "1.5"}, {"GOAL", "2, 3"}}}}, true};
        const kinetra::InspectorView view;
        kinetra::DebugMenu debug;
        debug.visible = menu;
        debug.screen_origin = menu_origin;
        SyntheticInput device;
        const Input input = device.next_frame();
        ui::FrameState state{};
        ui::Frame frame(input, theme, 1, state);
        kinetra::explain_inspector(frame, debug, viewport, &view, selected ? &snapshot : nullptr, frame_times,
                                   30, {.panel = "panel", .close = "close", .lock = "lock"}, "frame_times");
        return frame.explained().entries();
    }
};

void check_cards(const std::vector<ui::ExplainEntry> &entries, const std::vector<ExpectedCard> &expected) {
    REQUIRE(entries.size() == expected.size());
    for (std::size_t i = 0; i < entries.size(); ++i) {
        CAPTURE(expected[i].card);
        CHECK(entries[i].card == expected[i].card);
        CHECK(entries[i].rect.corner.x == doctest::Approx(expected[i].rect.corner.x));
        CHECK(entries[i].rect.corner.y == doctest::Approx(expected[i].rect.corner.y));
        CHECK(entries[i].rect.size.x == doctest::Approx(expected[i].rect.size.x));
        CHECK(entries[i].rect.size.y == doctest::Approx(expected[i].rect.size.y));
    }
}
}

TEST_CASE("explain_inspector gives the inspector's parts and the frame graph below it their cards") {
    const std::vector<ExpectedCard> wide{{"panel", {{928, 8}, {344, 71}}},
                                         {"close", {{1251, 11}, {18, 18}}},
                                         {"lock", {{1193, 11}, {54, 18}}},
                                         {"frame_times", {{1024, 87}, {248, 92}}}};
    check_cards(InspectorScreen{.viewport = {1280, 800}}.explained(), wide);
    check_cards(InspectorScreen{.viewport = {1280, 800}, .menu = true}.explained(), wide);
    check_cards(InspectorScreen{.viewport = {240, 600}}.explained(),
                {{"panel", {{8, 8}, {224, 71}}},
                 {"close", {{211, 11}, {18, 18}}},
                 {"lock", {{153, 11}, {54, 18}}},
                 {"frame_times", {{8, 87.3934402f}, {223.606552f, 82.9508209f}}}});
}

TEST_CASE("explain_inspector leaves out what draw_inspector does not draw") {
    check_cards(InspectorScreen{.viewport = {1280, 800}, .selected = false}.explained(),
                {{"frame_times", {{1024, 4}, {248, 92}}}});
    check_cards(InspectorScreen{.viewport = {1280, 800}, .frame_times = false}.explained(),
                {{"panel", {{928, 8}, {344, 71}}},
                 {"close", {{1251, 11}, {18, 18}}},
                 {"lock", {{1193, 11}, {54, 18}}}});
    check_cards(InspectorScreen{.viewport = {400, 600}, .menu = true}.explained(),
                {{"frame_times", {{304, 6.62295055f}, {85.3770523f, 31.6721325f}}}});
    check_cards(InspectorScreen{.viewport = {1280, 60}}.explained(),
                {{"frame_times", {{1024, 4}, {248, 92}}}});
    check_cards(InspectorScreen{.viewport = {1280, 800}, .menu = true, .menu_origin = {1000, 8}}.explained(),
                {});
}

TEST_CASE("the frame graph's card shrinks with a narrow window and is gone where no room is left") {
    const auto explained = [](float width) {
        return InspectorScreen{.viewport = {width, 600}, .selected = false}.explained();
    };
    check_cards(explained(142), {{"frame_times", {{8, 6}, {124, 46}}}});
    check_cards(explained(20), {});
    check_cards(explained(10), {});
}

TEST_CASE("the cards of a full inspector and the graph below it end at the space the caller keeps free") {
    constexpr Vec2 viewport{1280, 240};
    kinetra::InspectorGroup group{"MOTION", {}};
    for (int i = 0; i < 40; ++i)
        group.rows.push_back({"SPEED", "1.5"});
    const kinetra::InspectorSnapshot snapshot{"AGENT", {group}};
    const kinetra::InspectorView view;
    const kinetra::DebugMenu menu;
    SyntheticInput device;
    const Input input = device.next_frame();
    const auto lowest = [&](bool frame_times, float bottom_space) {
        ui::FrameState state{};
        ui::Frame frame(input, theme, 1, state);
        kinetra::explain_inspector(frame, menu, viewport, &view, &snapshot, frame_times, bottom_space,
                                   {.panel = "panel", .close = "close", .lock = "lock"}, "frame_times");
        const auto &entries = frame.explained().entries();
        REQUIRE_FALSE(entries.empty());
        CHECK(entries.front().card == "panel");
        CHECK((entries.back().card == "frame_times") == frame_times);
        return frame_times ? entries.back().rect.bottom() : entries.front().rect.bottom();
    };
    const auto fills_up_to = [](float bottom, float limit) {
        constexpr float text_line = 13;
        CHECK(bottom <= limit);
        CHECK(bottom > limit - text_line);
    };
    fills_up_to(lowest(true, 60), 180);
    fills_up_to(lowest(true, 40), 200);
    fills_up_to(lowest(false, 150), 90);
    fills_up_to(lowest(false, 0), viewport.y / 2 - kinetra::inspector_margin);
}

TEST_CASE("without an inspector view the frame graph keeps its card in the corner") {
    const kinetra::InspectorSnapshot snapshot{"AGENT", {}};
    const kinetra::DebugMenu menu;
    SyntheticInput device;
    const Input input = device.next_frame();
    ui::FrameState state{};
    ui::Frame frame(input, theme, 1, state);
    kinetra::explain_inspector(frame, menu, {1280, 800}, nullptr, &snapshot, true, 30, {}, "frame_times");
    check_cards(frame.explained().entries(), {{"frame_times", {{1024, 4}, {248, 92}}}});
}
