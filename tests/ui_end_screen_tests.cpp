#include <kinetra/runtime/settings_view.h>
#include <kinetra/runtime/ui/draw.h>
#include <kinetra/runtime/ui/end_screen.h>
#include <kinetra/runtime/ui/explain_mode.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <span>
#include <string>
#include <utility>
#include <variant>
#include <vector>

using kinetra::Input;
using kinetra::Key;
using kinetra::MouseButton;
using kinetra::SyntheticInput;
using kinetra::Vec2;
namespace ui = kinetra::ui;

namespace {
const ui::Theme theme = ui::default_theme();

struct Screen {
    SyntheticInput device;
    ui::FrameState state;
    float scale = 1;

    template <typename Draw> void frame(Draw draw) {
        const Input input = device.next_frame();
        ui::Frame frame(input, theme, scale, state);
        draw(frame);
    }
};

ui::EndScreen full_screen() {
    ui::EndScreen screen;
    screen.title = "ROUND OVER";
    screen.subtitle = "Hit from the left by an arrow, after a long and careful run through the maze";
    screen.badge = "NEW RECORD";
    screen.sections.emplace_back(ui::EndFigures{{{"TIME", "1:42", "best 1:30", ui::Trend::better},
                                                 {"KILLS", "17", "best 20", ui::Trend::worse},
                                                 {"FASTEST", "12.5", "", ui::Trend::none},
                                                 {"LEVEL", "4", "", ui::Trend::none}}});
    screen.sections.emplace_back(ui::EndSeries{"HEALTH", {1.f, 0.8f, 0.8f, 0.5f, 0.2f, 0.f}, 0.f, 1.f});
    screen.sections.emplace_back(ui::EndNotes{{"Not counted: a slower speed.", "Stalls: 3"}});
    screen.action = "CONTINUE";
    screen.hint = "Space, Enter or click";
    screen.card = "test.end_screen";
    return screen;
}

bool inside(ui::Rect inner, ui::Rect outer) {
    constexpr float slack = 0.01f;
    return inner.left() >= outer.left() - slack && inner.top() >= outer.top() - slack &&
           inner.right() <= outer.right() + slack && inner.bottom() <= outer.bottom() + slack;
}

void check_fits(Screen &screen, ui::Rect area, const ui::EndScreen &end) {
    screen.frame([&](ui::Frame &frame) {
        const ui::EndScreenLayout layout = ui::end_screen_layout(frame, area, end);
        CHECK(inside(layout.card, area));
        for (const ui::Rect part : {layout.title, layout.badge, layout.subtitle, layout.action, layout.hint})
            CHECK(inside(part, layout.card));
        REQUIRE(layout.sections.size() == end.sections.size());
        for (const ui::Rect section : layout.sections) {
            CHECK(inside(section, layout.card));
            CHECK(section.size.y > 0);
            CHECK(section.bottom() <= layout.action.top());
        }
        CHECK(layout.badge.top() >= layout.title.top() - 0.01f);
        CHECK(layout.badge.bottom() <= layout.title.bottom() + 0.01f);
        CHECK(layout.badge.left() >= layout.title.right());
        CHECK(layout.action.size.x > 0);
        CHECK(layout.action.size.y > 0);
        CHECK(layout.card.center().x == doctest::Approx(area.center().x));
        CHECK(layout.card.center().y == doctest::Approx(area.center().y));
    });
}
}

TEST_CASE("the end screen's parts lie inside the area at a desktop and a phone size") {
    const ui::EndScreen end = full_screen();
    Screen screen;
    SUBCASE("desktop: figures in one row of four") {
        const ui::Rect area{{0, 0}, {1280, 720}};
        check_fits(screen, area, end);
        screen.frame(
            [&](ui::Frame &frame) { CHECK(ui::end_screen_layout(frame, area, end).figure_columns == 4); });
    }
    SUBCASE("phone in portrait, scale 2: figures two by two") {
        screen.scale = 2;
        const ui::Rect area{{0, 0}, {390, 844}};
        check_fits(screen, area, end);
        screen.frame(
            [&](ui::Frame &frame) { CHECK(ui::end_screen_layout(frame, area, end).figure_columns == 2); });
    }
    SUBCASE("an area off the origin") {
        const ui::Rect area{{100, 50}, {800, 600}};
        check_fits(screen, area, end);
    }
}

TEST_CASE("an end screen too tall for its area keeps the card and the action inside it") {
    ui::EndScreen end = full_screen();
    end.sections.emplace_back(ui::EndNotes{std::vector<std::string>(40, "Another note")});
    Screen screen;
    const ui::Rect area{{0, 0}, {640, 300}};
    screen.frame([&](ui::Frame &frame) {
        const ui::EndScreenLayout layout = ui::end_screen_layout(frame, area, end);
        CHECK(inside(layout.card, area));
        CHECK(inside(layout.action, layout.card));
        CHECK(inside(layout.hint, layout.card));
        CHECK(layout.sections.back().size.y == 0);
        for (const ui::Rect section : layout.sections)
            if (section.size.y > 0)
                CHECK(section.bottom() <= layout.action.top());
    });
}

TEST_CASE("an end screen without badge, subtitle or hint leaves those parts empty") {
    ui::EndScreen end;
    end.title = "DONE";
    end.action = "OK";
    Screen screen;
    screen.frame([&](ui::Frame &frame) {
        const ui::EndScreenLayout layout = ui::end_screen_layout(frame, {{0, 0}, {800, 600}}, end);
        CHECK(layout.badge.size.x == 0);
        CHECK(layout.subtitle.size.y == 0);
        CHECK(layout.hint.size.y == 0);
        CHECK(layout.sections.empty());
        CHECK(layout.card.size.y > 0);
    });
}

TEST_CASE("the end screen's action is taken by a press on it once the lock is over") {
    const ui::EndScreen end = full_screen();
    const ui::Rect area{{0, 0}, {1280, 720}};
    Screen screen;
    ui::EndScreenState state;
    ui::Rect action;
    screen.frame([&](ui::Frame &frame) { action = ui::end_screen_layout(frame, area, end).action; });
    int taken = 0;
    const auto run = [&](ui::Frame &frame) { taken += ui::end_screen(frame, area, end, state) ? 1 : 0; };

    screen.device.move_to(action.center()).click();
    screen.frame(run);
    screen.device.tap(Key::space);
    screen.frame(run);
    screen.device.tap(Key::enter);
    screen.frame(run);
    state.advance(0.49);
    screen.device.click();
    screen.frame(run);
    CHECK(taken == 0);

    state.advance(0.01);
    CHECK(state.unlocked());
    screen.frame(run);
    CHECK(taken == 0);
    screen.device.move_to(action.center()).click();
    screen.frame(run);
    CHECK(taken == 1);
}

TEST_CASE("the end screen takes Space, Enter, or a click anywhere, each only as a fresh press") {
    const ui::EndScreen end = full_screen();
    const ui::Rect area{{0, 0}, {1280, 720}};
    Screen screen;
    ui::EndScreenState state;
    int taken = 0;
    const auto run = [&](ui::Frame &frame) { taken += ui::end_screen(frame, area, end, state) ? 1 : 0; };

    screen.device.press(Key::space).press(Key::enter).move_to({10, 10}).press_button(MouseButton::left);
    screen.frame(run);
    state.advance(1.0);
    for (int i = 0; i < 3; ++i)
        screen.frame(run);
    CHECK(taken == 0);
    screen.device.release(Key::space).release(Key::enter).release_button(MouseButton::left);
    screen.frame(run);
    CHECK(taken == 0);

    SUBCASE("Space") {
        screen.device.tap(Key::space);
    }
    SUBCASE("Enter") {
        screen.device.press(Key::enter);
    }
    SUBCASE("a click outside the card") {
        screen.device.move_to({5, 5}).click();
    }
    SUBCASE("a tap") {
        screen.device.touch_tap(1, {600, 20});
    }
    screen.frame(run);
    CHECK(taken == 1);
    screen.frame(run);
    CHECK(taken == 1);
}

TEST_CASE("another widget holding the pointer keeps a click on it from the end screen") {
    const ui::EndScreen end = full_screen();
    const ui::Rect area{{0, 0}, {1280, 720}};
    const ui::Rect other{{10, 10}, {60, 20}};
    Screen screen;
    ui::EndScreenState state;
    state.advance(1.0);
    int taken = 0, others = 0;
    screen.device.move_to(other.center()).click();
    screen.frame([&](ui::Frame &frame) {
        others += ui::button(frame, other, "MENU", "test.menu") ? 1 : 0;
        taken += ui::end_screen(frame, area, end, state) ? 1 : 0;
    });
    CHECK(others == 1);
    CHECK(taken == 0);
}

TEST_CASE("an end screen state locks, fades in and starts over") {
    ui::EndScreenState state;
    CHECK_FALSE(state.unlocked());
    CHECK(state.opacity() == 0.f);
    state.advance(0.125);
    CHECK(state.opacity() == doctest::Approx(0.5f));
    state.advance(-1);
    CHECK(state.shown == doctest::Approx(0.125));
    state.advance(1);
    CHECK(state.opacity() == 1.f);
    CHECK(state.unlocked());
    state.reset();
    CHECK_FALSE(state.unlocked());

    ui::EndScreenState calm{.lock = 0.5, .fade = 0};
    CHECK(calm.opacity() == 1.f);
    ui::EndScreenState open{.lock = 0, .fade = 0};
    CHECK(open.unlocked());
}

TEST_CASE("an end screen fades on the theme's motion: calm shows it at once, a larger scale takes longer") {
    ui::EndScreenState state;
    state.advance(0.125);
    CHECK(state.opacity(ui::Motion{}) == doctest::Approx(0.5f));
    CHECK(state.opacity(ui::calm_motion) == 1.f);
    CHECK(state.opacity(ui::Motion{.transition_scale = 2}) == doctest::Approx(0.25f));
    CHECK(state.opacity(ui::Motion{.transition_scale = 0.5f}) == 1.f);
    CHECK_MESSAGE(!state.unlocked(), "calm mode does not shorten the lock against a stray tap");
}

TEST_CASE("the end screen registers its card") {
    const ui::EndScreen end = full_screen();
    Screen screen;
    screen.frame([&](ui::Frame &frame) {
        ui::EndScreenState state;
        ui::end_screen(frame, {{0, 0}, {800, 600}}, end, state);
        CHECK_FALSE(frame.explained().entries().empty());
        CHECK(frame.explained().entries().front().card == "test.end_screen");
    });
}

namespace {
struct Unlocked {
    ui::EndScreen end = full_screen();
    ui::Rect area{{0, 0}, {1280, 720}};
    Screen screen;
    ui::EndScreenState state;
    int taken = 0;

    Unlocked() { state.advance(1.0); }
    void frame() {
        screen.frame([&](ui::Frame &frame) { taken += ui::end_screen(frame, area, end, state) ? 1 : 0; });
    }
};
}

TEST_CASE("the end screen leaves Escape and other keys to the caller and takes a controller's A") {
    Unlocked s;
    s.frame();
    for (const Key key : {Key::escape, Key::w, Key::left, Key::tab, Key::backspace}) {
        s.screen.device.tap(key);
        s.frame();
    }
    CHECK(s.taken == 0);
    s.screen.device.tap(Key::pad_a);
    s.frame();
    CHECK(s.taken == 1);
}

TEST_CASE("the end screen takes no click or tap outside its area, nor one on a covered part") {
    Unlocked s;
    s.area = {{200, 100}, {800, 500}};
    s.frame();
    SUBCASE("a click left of the area") {
        s.screen.device.move_to({100, 300}).click();
    }
    SUBCASE("a click below the area") {
        s.screen.device.move_to({600, 700}).click();
    }
    SUBCASE("a tap outside the area") {
        s.screen.device.touch_tap(2, {1200, 20});
    }
    SUBCASE("a click in the area on a rectangle an overlay covers") {
        s.screen.device.move_to({220, 120}).click();
        s.screen.frame([&](ui::Frame &frame) {
            frame.cover({{200, 100}, {100, 100}});
            s.taken += ui::end_screen(frame, s.area, s.end, s.state) ? 1 : 0;
        });
        CHECK(s.taken == 0);
        return;
    }
    s.frame();
    CHECK(s.taken == 0);
}

TEST_CASE("a press on a control above the end screen reaches the control and not the end screen") {
    const ui::EndScreen end = full_screen();
    const ui::Rect area{{0, 0}, {1280, 720}};
    const ui::Rect settings{{0, 0}, {40, 24}}, help{{44, 0}, {20, 24}};
    const std::vector<ui::Rect> above{settings, help};
    Screen screen;
    ui::EndScreenState state;
    state.advance(1.0);
    ui::ExplainModeState explain;
    int taken = 0;
    const auto run = [&](ui::Frame &frame) {
        taken += ui::end_screen(frame, area, end, state, above) ? 1 : 0;
        ui::help_button(frame, help, explain, "test.help", std::span(&settings, 1));
    };
    screen.frame(run);

    SUBCASE("a click on the drawn button") {
        screen.device.move_to(help.center()).click();
        screen.frame(run);
        CHECK(explain.on);
        CHECK(taken == 0);
    }
    SUBCASE("a tap on the drawn button") {
        screen.device.touch_tap(1, help.center());
        screen.frame(run);
        CHECK(explain.on);
        CHECK(taken == 0);
    }
    SUBCASE("a tap below the drawn button, in its touch target") {
        screen.device.touch_tap(1, {help.center().x, help.bottom() + 6});
        screen.frame(run);
        CHECK(explain.on);
        CHECK(taken == 0);
    }
    SUBCASE("a tap in the touch target of the control beside it") {
        screen.device.touch_tap(1, {settings.left() + 4, settings.bottom() + 6});
        screen.frame(run);
        CHECK_FALSE(explain.on);
        CHECK(taken == 0);
    }
    SUBCASE("a click below the drawn button, where a mouse has no touch target") {
        screen.device.move_to({help.center().x, help.bottom() + 6}).click();
        screen.frame(run);
        CHECK_FALSE(explain.on);
        CHECK(taken == 1);
    }
    SUBCASE("a tap elsewhere") {
        screen.device.touch_tap(1, {40, 300});
        screen.frame(run);
        CHECK_FALSE(explain.on);
        CHECK(taken == 1);
    }
    SUBCASE("Space with the pointer on the control") {
        screen.device.move_to(help.center());
        screen.frame(run);
        screen.device.press(Key::space);
        screen.frame(run);
        CHECK(taken == 1);
    }
}

TEST_CASE("a control above the end screen's action keeps its press, and the caller's cover stays") {
    const ui::EndScreen end = full_screen();
    const ui::Rect area{{0, 0}, {1280, 720}};
    const ui::Rect cover{{0, 0}, {30, 30}};
    Screen screen;
    ui::EndScreenState state;
    state.advance(1.0);
    ui::Rect action;
    screen.frame([&](ui::Frame &frame) { action = ui::end_screen_layout(frame, area, end).action; });
    const ui::Rect above{action.corner, {action.size.x / 2, action.size.y}};
    int taken = 0, presses = 0;
    const auto run = [&](ui::Frame &frame) {
        frame.cover(cover);
        taken += ui::end_screen(frame, area, end, state, std::span(&above, 1)) ? 1 : 0;
        CHECK(frame.covered(cover.center()));
        presses += ui::button(frame, above, "REPLAY", "test.replay") ? 1 : 0;
    };
    screen.device.move_to(above.center()).click();
    screen.frame(run);
    CHECK(presses == 1);
    CHECK(taken == 0);
    screen.device.move_to({action.right() - 4, action.center().y}).click();
    screen.frame(run);
    CHECK(presses == 1);
    CHECK(taken == 1);
}

namespace {
struct HelpAbove : Unlocked {
    ui::Rect help{{100, 100}, {20, 24}};
    ui::ExplainModeState explain;
    float density = 1;
    int helped = 0;

    void frame() {
        Input input = screen.device.next_frame();
        input.density = density;
        ui::Frame frame(input, theme, screen.scale, screen.state);
        taken += ui::end_screen(frame, area, end, state, std::span(&help, 1)) ? 1 : 0;
        helped += ui::help_button(frame, help, explain, "test.help") ? 1 : 0;
    }
};
}

TEST_CASE(
    "a tap near a control above the end screen goes to one of the two, split at the touch target's edge") {
    for (const float density : {1.f, 2.f}) {
        const float reach = 22 * density;
        for (const Vec2 way : {Vec2{1, 0}, Vec2{-1, 0}, Vec2{0, 1}, Vec2{0, -1}}) {
            CAPTURE(density);
            CAPTURE(way.x);
            CAPTURE(way.y);
            HelpAbove s;
            s.density = density;
            s.frame();
            s.screen.device.touch_tap(1, s.help.center() + way * (reach - 1));
            s.frame();
            CHECK(s.helped == 1);
            CHECK(s.taken == 0);
            s.screen.device.touch_tap(2, s.help.center() + way * (reach + 1));
            s.frame();
            CHECK(s.helped == 1);
            CHECK(s.taken == 1);
        }
    }
}

TEST_CASE("a finger resting in the touch target of a control above the end screen presses only the control") {
    HelpAbove s;
    s.frame();
    s.screen.device.touch_down(1, {s.help.center().x, s.help.bottom() + 6});
    for (int i = 0; i < 4; ++i)
        s.frame();
    s.screen.device.touch_up(1);
    for (int i = 0; i < 3; ++i)
        s.frame();
    CHECK(s.helped == 1);
    CHECK(s.taken == 0);
}

TEST_CASE(
    "a tap just below SETTINGS or DEBUG above the end screen reaches that button alone, also as a key goes "
    "down") {
    using kinetra::SettingsOverlay;
    const ui::EndScreen end = full_screen();
    const auto toolbar = SettingsOverlay::toolbar_targets();
    for (const bool key : {false, true})
        for (const std::size_t button : {std::size_t{0}, std::size_t{2}}) {
            CAPTURE(key);
            CAPTURE(button);
            Screen screen;
            ui::EndScreenState state;
            state.advance(1.0);
            bool debug = true;
            SettingsOverlay settings({}, &debug);
            kinetra::DebugMenu menu;
            kinetra::Camera2D camera;
            camera.viewport = {1280, 720};
            screen.device.touch_tap(1, {toolbar[button].center().x, toolbar[button].bottom() + 6});
            if (key)
                screen.device.press(Key::w);
            screen.frame([&](ui::Frame &frame) {
                settings.update(frame.input(), camera);
                settings.update_debug(frame.input(), camera.viewport, menu, {});
                CHECK_FALSE(ui::end_screen(frame, {{0, 0}, camera.viewport}, end, state, toolbar));
            });
            CHECK(settings.visible() == (button == 0));
            CHECK(menu.visible == (button == 2));
        }
}

TEST_CASE("a tap in the touch target of a control above the end screen stays with it as a key goes down") {
    HelpAbove s;
    s.frame();
    s.screen.device.press(Key::w).touch_tap(1, {s.help.center().x, s.help.bottom() + 6});
    s.frame();
    CHECK(s.helped == 1);
    CHECK(s.taken == 0);
}

TEST_CASE("a mouse press on a control above the end screen does not take the action when dragged onto it") {
    HelpAbove s;
    s.frame();
    s.screen.device.move_to(s.help.center()).press_button(MouseButton::left);
    s.frame();
    ui::Rect action;
    s.screen.frame([&](ui::Frame &frame) { action = ui::end_screen_layout(frame, s.area, s.end).action; });
    s.screen.device.move_to(action.center());
    s.frame();
    s.screen.device.release_button(MouseButton::left);
    s.frame();
    CHECK(s.helped == 1);
    CHECK(s.taken == 0);
}

TEST_CASE(
    "a control above the end screen takes its press during the lock, and the action waits for a new one") {
    HelpAbove s;
    s.state.reset();
    s.frame();
    s.screen.device.touch_tap(1, {s.help.center().x, s.help.bottom() + 6});
    s.frame();
    CHECK(s.helped == 1);
    s.state.advance(1.0);
    s.frame();
    CHECK(s.taken == 0);
    s.screen.device.touch_tap(2, {600, 300});
    s.frame();
    CHECK(s.helped == 1);
    CHECK(s.taken == 1);
}

TEST_CASE("a touch target that reaches over the end screen's action wins there, and a mouse click does not") {
    HelpAbove s;
    ui::Rect action;
    s.screen.frame([&](ui::Frame &frame) { action = ui::end_screen_layout(frame, s.area, s.end).action; });
    s.help = {{action.center().x - 10, action.top() - 26}, {20, 24}};
    const Vec2 point{action.center().x, action.top() + 3};
    s.frame();
    s.screen.device.touch_tap(1, point);
    s.frame();
    CHECK(s.helped == 1);
    CHECK(s.taken == 0);
    s.screen.device.move_to(point).click();
    s.frame();
    CHECK(s.helped == 1);
    CHECK(s.taken == 1);
}

TEST_CASE("a control above the end screen that is not shown keeps no press from it") {
    HelpAbove s;
    s.help.size = {0, 0};
    s.frame();
    SUBCASE("a tap") {
        s.screen.device.touch_tap(1, s.help.corner + Vec2{3, 3});
    }
    SUBCASE("a click") {
        s.screen.device.move_to(s.help.corner).click();
    }
    s.frame();
    CHECK(s.helped == 0);
    CHECK(s.taken == 1);
}

TEST_CASE("covering a frame anew gives back the rectangle it covered before") {
    Screen screen;
    screen.frame([](ui::Frame &frame) {
        const ui::Rect first{{10, 20}, {30, 40}}, second{{200, 200}, {5, 5}};
        CHECK(frame.cover(first).size == Vec2{0, 0});
        const ui::Rect before = frame.cover(second);
        CHECK(before.corner == first.corner);
        CHECK(before.size == first.size);
        CHECK(frame.covered(second.center()));
        CHECK_FALSE(frame.covered(first.center()));
    });
}

TEST_CASE("a press that began during the lock and is held past it does not take the action") {
    const ui::EndScreen end = full_screen();
    const ui::Rect area{{0, 0}, {1280, 720}};
    Screen screen;
    ui::EndScreenState state;
    ui::Rect action;
    screen.frame([&](ui::Frame &frame) { action = ui::end_screen_layout(frame, area, end).action; });
    int taken = 0;
    const auto run = [&](ui::Frame &frame) { taken += ui::end_screen(frame, area, end, state) ? 1 : 0; };
    screen.frame(run);
    state.advance(0.3);

    SUBCASE("Space") {
        screen.device.press(Key::space);
    }
    SUBCASE("a controller's A") {
        screen.device.press(Key::pad_a);
    }
    SUBCASE("the left button on the action") {
        screen.device.move_to(action.center()).press_button(MouseButton::left);
    }
    screen.frame(run);
    state.advance(0.3);
    CHECK(state.unlocked());
    for (int i = 0; i < 5; ++i)
        screen.frame(run);
    CHECK(taken == 0);
}

TEST_CASE("a finger put down during the lock and lifted after it does not take the action") {
    const ui::EndScreen end = full_screen();
    const ui::Rect area{{0, 0}, {1280, 720}};
    Screen screen;
    ui::EndScreenState state;
    int taken = 0;
    const auto run = [&](ui::Frame &frame) { taken += ui::end_screen(frame, area, end, state) ? 1 : 0; };
    screen.frame(run);
    state.advance(0.3);
    screen.device.touch_down(3, {40, 40});
    screen.frame(run);
    state.advance(0.3);
    REQUIRE(state.unlocked());
    screen.frame(run);
    screen.device.touch_up(3);
    screen.frame(run);
    CHECK(taken == 0);
    screen.device.touch_tap(4, {40, 40});
    screen.frame(run);
    CHECK(taken == 1);
}

TEST_CASE("the end screen's card is as wide as max_width at the frame's scale allows in the area") {
    const ui::EndScreen end = full_screen();
    Screen screen;
    SUBCASE("desktop at scale 1") {
        screen.frame([&](ui::Frame &frame) {
            CHECK(ui::end_screen_layout(frame, {{0, 0}, {1280, 720}}, end).card.size.x ==
                  doctest::Approx(560));
        });
    }
    SUBCASE("desktop at scale 2: wider, still four figures in a row") {
        screen.scale = 2;
        screen.frame([&](ui::Frame &frame) {
            const ui::EndScreenLayout layout = ui::end_screen_layout(frame, {{0, 0}, {2560, 1440}}, end);
            CHECK(layout.card.size.x == doctest::Approx(1120));
            CHECK(layout.figure_columns == 4);
        });
    }
    SUBCASE("an area narrower than max_width: the area's width") {
        screen.frame([&](ui::Frame &frame) {
            CHECK(ui::end_screen_layout(frame, {{0, 0}, {400, 720}}, end).card.size.x ==
                  doctest::Approx(400));
        });
    }
}

TEST_CASE("figures stand two by two only below the narrow width, and otherwise in their columns") {
    ui::EndScreen end = full_screen();
    end.narrow_width = 480;
    Screen screen;
    const auto columns = [&](float width) {
        std::size_t result = 0;
        screen.frame([&](ui::Frame &frame) {
            result = ui::end_screen_layout(frame, {{0, 0}, {width, 900}}, end).figure_columns;
        });
        return result;
    };
    CHECK(columns(480) == 4);
    CHECK(columns(479) == 2);
    CHECK(columns(320) == 2);
    std::get<ui::EndFigures>(end.sections.front()).columns = 3;
    CHECK(columns(1280) == 3);
    CHECK(columns(320) == 2);
}

TEST_CASE("the end screen stacks its parts top to bottom in their order without overlap") {
    const ui::EndScreen end = full_screen();
    Screen screen;
    for (const float scale : {1.f, 2.f}) {
        screen.scale = scale;
        const ui::Rect area = scale == 1 ? ui::Rect{{0, 0}, {1280, 720}} : ui::Rect{{0, 0}, {390, 844}};
        screen.frame([&](ui::Frame &frame) {
            const ui::EndScreenLayout layout = ui::end_screen_layout(frame, area, end);
            float bottom = layout.title.bottom();
            CHECK(layout.subtitle.top() >= bottom);
            bottom = layout.subtitle.bottom();
            for (const ui::Rect section : layout.sections) {
                CHECK(section.top() >= bottom);
                bottom = section.bottom();
            }
            CHECK(layout.action.top() >= bottom);
            CHECK(layout.hint.top() >= layout.action.bottom());
            CHECK(layout.action.center().x == doctest::Approx(layout.card.center().x));
        });
    }
}

TEST_CASE("an end screen in a tiny area keeps its card, action and hint inside the area") {
    const ui::EndScreen end = full_screen();
    Screen screen;
    struct Case {
        float scale;
        ui::Rect area;
    };
    for (const Case c :
         {Case{1, {{0, 0}, {200, 120}}}, Case{1, {{30, 40}, {300, 60}}}, Case{2, {{0, 0}, {300, 120}}}}) {
        screen.scale = c.scale;
        screen.frame([&](ui::Frame &frame) {
            const ui::EndScreenLayout layout = ui::end_screen_layout(frame, c.area, end);
            CAPTURE(c.scale);
            CAPTURE(c.area.size.y);
            CHECK(inside(layout.card, c.area));
            CHECK(inside(layout.action, layout.card));
            CHECK(inside(layout.hint, layout.card));
            CHECK(layout.action.size.y > 0);
        });
    }
}

TEST_CASE("a widget called after the end screen under its backdrop takes no click") {
    const ui::EndScreen end = full_screen();
    const ui::Rect area{{0, 0}, {1280, 720}};
    const ui::Rect hud{{10, 10}, {60, 20}};
    Screen screen;
    ui::EndScreenState state;
    state.advance(1.0);
    int taken = 0, hud_presses = 0;
    screen.device.move_to(hud.center()).click();
    screen.frame([&](ui::Frame &frame) {
        taken += ui::end_screen(frame, area, end, state) ? 1 : 0;
        hud_presses += ui::button(frame, hud, "PAUSE", "test.pause") ? 1 : 0;
    });
    CHECK(taken == 1);
    CHECK(hud_presses == 0);

    ui::EndScreenState locked;
    screen.device.click();
    screen.frame([&](ui::Frame &frame) {
        taken += ui::end_screen(frame, area, end, locked) ? 1 : 0;
        hud_presses += ui::button(frame, hud, "PAUSE", "test.pause") ? 1 : 0;
    });
    CHECK(taken == 1);
    CHECK(hud_presses == 0);
}

TEST_CASE("a series' view stands beside its plot, above it on a narrow card, and other sections have none") {
    const ui::EndScreen plain = full_screen();
    ui::EndScreen end = plain;
    std::get<ui::EndSeries>(end.sections[1]).view = ui::EndView{"REPLAY", 0.5f, 16.f / 9.f};
    Screen screen;
    for (const float scale : {1.f, 2.f}) {
        screen.scale = scale;
        const ui::Rect area = scale == 1 ? ui::Rect{{0, 0}, {1280, 720}} : ui::Rect{{0, 0}, {390, 1000}};
        check_fits(screen, area, end);
        screen.frame([&](ui::Frame &frame) {
            const ui::EndScreenLayout layout = ui::end_screen_layout(frame, area, end);
            const ui::EndScreenLayout before = ui::end_screen_layout(frame, area, plain);
            REQUIRE(layout.views.size() == end.sections.size());
            REQUIRE(before.views.size() == plain.sections.size());
            const ui::Rect view = layout.views[1];
            const ui::Rect section = layout.sections[1];
            CHECK(view.size.x > 0);
            CHECK(inside(view, section));
            CHECK(view.size.x / view.size.y == doctest::Approx(16.f / 9.f).epsilon(0.05));
            CHECK(section.size.y > before.sections[1].size.y);
            CHECK(layout.views[0].size.x == 0);
            CHECK(layout.views[2].size.x == 0);
            CHECK(before.views[1].size.x == 0);
            if (layout.card.size.x < end.narrow_width) {
                CHECK(view.size.x == doctest::Approx(section.size.x).epsilon(0.02));
            } else {
                CHECK(view.size.x > 0.45f * section.size.x);
                CHECK(view.size.x < 0.55f * section.size.x);
            }
        });
    }
}

TEST_CASE("a series' view takes no share it is not given and no aspect that is not a number") {
    ui::EndScreen end = full_screen();
    auto &series = std::get<ui::EndSeries>(end.sections[1]);
    Screen screen;
    for (const ui::EndView &view : {ui::EndView{"", 0.f}, ui::EndView{"", std::nanf(""), 1.f},
                                    ui::EndView{"", 0.5f, 0.f}, ui::EndView{"", 0.5f, std::nanf("")}}) {
        series.view = view;
        check_fits(screen, {{0, 0}, {1280, 720}}, end);
        screen.frame([&](ui::Frame &frame) {
            const ui::EndScreenLayout layout = ui::end_screen_layout(frame, {{0, 0}, {1280, 720}}, end);
            CHECK(layout.views[1].size.y == 0);
        });
    }
}

TEST_CASE("a series' view taller than its plot keeps its aspect, and its section grows to hold it") {
    ui::EndScreen end = full_screen();
    std::get<ui::EndSeries>(end.sections[1]).view = ui::EndView{"REPLAY", 0.9f, 1.f};
    Screen screen;
    const ui::Rect area{{0, 0}, {1280, 1400}};
    check_fits(screen, area, end);
    screen.frame([&](ui::Frame &frame) {
        const ui::EndScreenLayout layout = ui::end_screen_layout(frame, area, end);
        REQUIRE(layout.card.size.x >= end.narrow_width);
        const ui::Rect view = layout.views[1];
        CHECK(view.size.x > 0.8f * layout.sections[1].size.x);
        CHECK(view.size.x / view.size.y == doctest::Approx(1.f).epsilon(0.03));
        CHECK(inside(view, layout.sections[1]));
    });
}

TEST_CASE("two series each get their own view in their own section") {
    ui::EndScreen end = full_screen();
    std::get<ui::EndSeries>(end.sections[1]).view = ui::EndView{"A", 0.5f, 16.f / 9.f};
    end.sections.emplace_back(
        ui::EndSeries{"SPEED", {0.f, 1.f}, 0.f, 1.f, 0.5f, ui::EndView{"B", 0.4f, 2.f}});
    Screen screen;
    const ui::Rect area{{0, 0}, {1280, 1400}};
    check_fits(screen, area, end);
    screen.frame([&](ui::Frame &frame) {
        const ui::EndScreenLayout layout = ui::end_screen_layout(frame, area, end);
        REQUIRE(layout.views.size() == 4);
        CHECK(inside(layout.views[1], layout.sections[1]));
        CHECK(inside(layout.views[3], layout.sections[3]));
        CHECK(layout.views[3].size.x / layout.views[3].size.y == doctest::Approx(2.f).epsilon(0.05));
        CHECK(layout.views[2].size.x == 0);
    });
}

TEST_CASE("an end screen without a row keeps its action centred and lays out no row") {
    const ui::EndScreen end = full_screen();
    Screen screen;
    screen.frame([&](ui::Frame &frame) {
        const ui::EndScreenLayout layout = ui::end_screen_layout(frame, {{0, 0}, {1280, 720}}, end);
        CHECK(layout.action.center().x == doctest::Approx(layout.card.center().x));
        CHECK(layout.row.empty());
    });
}

TEST_CASE("a row lays out the action and the extra buttons as one group centred on the card") {
    ui::EndScreen end = full_screen();
    end.row = ui::EndRow{{74, 60, 53}, 1};
    Screen screen;
    struct Case {
        const char *name;
        ui::Rect area;
        float scale;
    };
    for (const Case c : {Case{"phone upright, 360x640 at scale 1.2", {{0, 0}, {360, 640}}, 1.2f},
                         Case{"desktop, 1280x720 at scale 1", {{0, 0}, {1280, 720}}, 1.f}}) {
        CAPTURE(c.name);
        screen.scale = c.scale;
        ui::EndScreen plain = end;
        plain.row.reset();
        screen.frame([&](ui::Frame &frame) {
            const ui::EndScreenLayout layout = ui::end_screen_layout(frame, c.area, end);
            const ui::EndScreenLayout before = ui::end_screen_layout(frame, c.area, plain);
            const float gap = theme.metrics.gap * c.scale;
            REQUIRE(layout.row.size() == 3);
            CHECK(layout.action.size.x == doctest::Approx(before.action.size.x));
            CHECK(layout.action.top() == doctest::Approx(before.action.top()));
            CHECK(layout.row[0].size.x == doctest::Approx(74));
            CHECK(layout.row[1].size.x == doctest::Approx(60));
            CHECK(layout.row[2].size.x == doctest::Approx(53));
            CHECK(layout.action.left() == doctest::Approx(layout.row[0].right() + gap));
            CHECK(layout.row[1].left() == doctest::Approx(layout.action.right() + gap));
            CHECK(layout.row[2].left() == doctest::Approx(layout.row[1].right() + gap));
            for (const ui::Rect rect : layout.row) {
                CHECK(rect.top() == doctest::Approx(layout.action.top()));
                CHECK(rect.size.y == doctest::Approx(layout.action.size.y));
                CHECK(inside(rect, layout.card));
            }
            CHECK(inside(layout.action, layout.card));
            const float middle = (layout.row[0].left() + layout.row[2].right()) / 2;
            CHECK(middle == doctest::Approx(layout.card.center().x));
            CHECK(layout.card.size.x == doctest::Approx(before.card.size.x));
            CHECK(layout.card.size.y == doctest::Approx(before.card.size.y));
            CHECK(layout.hint.top() == doctest::Approx(before.hint.top()));
            REQUIRE(layout.sections.size() == before.sections.size());
            for (std::size_t i = 0; i < layout.sections.size(); ++i)
                CHECK(layout.sections[i].size.y == doctest::Approx(before.sections[i].size.y));
        });
    }
}

TEST_CASE("a row puts the action at its index, past the end after the last button") {
    ui::EndScreen end = full_screen();
    Screen screen;
    SUBCASE("first") {
        end.row = ui::EndRow{{80, 80}, 0};
        screen.frame([&](ui::Frame &frame) {
            const ui::EndScreenLayout layout = ui::end_screen_layout(frame, {{0, 0}, {1280, 720}}, end);
            REQUIRE(layout.row.size() == 2);
            CHECK(layout.action.right() < layout.row[0].left());
        });
    }
    SUBCASE("an index past the end") {
        end.row = ui::EndRow{{80, 80}, 9};
        screen.frame([&](ui::Frame &frame) {
            const ui::EndScreenLayout layout = ui::end_screen_layout(frame, {{0, 0}, {1280, 720}}, end);
            REQUIRE(layout.row.size() == 2);
            CHECK(layout.action.left() > layout.row[1].right());
        });
    }
    SUBCASE("no extra buttons: the action alone, centred") {
        end.row = ui::EndRow{};
        screen.frame([&](ui::Frame &frame) {
            const ui::EndScreenLayout layout = ui::end_screen_layout(frame, {{0, 0}, {1280, 720}}, end);
            CHECK(layout.row.empty());
            CHECK(layout.action.center().x == doctest::Approx(layout.card.center().x));
        });
    }
}

TEST_CASE("a row wider than the card starts at its left edge, and a negative width counts as none") {
    ui::EndScreen end = full_screen();
    end.row = ui::EndRow{{400, -20}, 1};
    Screen screen;
    screen.frame([&](ui::Frame &frame) {
        const ui::EndScreenLayout layout = ui::end_screen_layout(frame, {{0, 0}, {360, 640}}, end);
        REQUIRE(layout.row.size() == 2);
        CHECK(layout.row[0].left() == doctest::Approx(layout.card.left()));
        CHECK(layout.row[1].size.x == doctest::Approx(0));
    });
}

TEST_CASE(
    "a row with the action's index equal to the number of buttons puts the action last, the group centred") {
    ui::EndScreen end = full_screen();
    end.row = ui::EndRow{{74, 60, 53}, 3};
    Screen screen;
    screen.scale = 1.2f;
    screen.frame([&](ui::Frame &frame) {
        const ui::EndScreenLayout layout = ui::end_screen_layout(frame, {{0, 0}, {360, 640}}, end);
        const float gap = theme.metrics.gap * 1.2f;
        REQUIRE(layout.row.size() == 3);
        CHECK(layout.row[1].left() == doctest::Approx(layout.row[0].right() + gap));
        CHECK(layout.row[2].left() == doctest::Approx(layout.row[1].right() + gap));
        CHECK(layout.action.left() == doctest::Approx(layout.row[2].right() + gap));
        CHECK((layout.row[0].left() + layout.action.right()) / 2 == doctest::Approx(layout.card.center().x));
    });
}

TEST_CASE("an empty row lays out every part exactly as an end screen without a row") {
    ui::EndScreen end = full_screen();
    ui::EndScreen plain = end;
    end.row = ui::EndRow{{}, 4};
    Screen screen;
    screen.scale = 1.2f;
    screen.frame([&](ui::Frame &frame) {
        const ui::Rect area{{0, 0}, {360, 640}};
        const ui::EndScreenLayout layout = ui::end_screen_layout(frame, area, end);
        const ui::EndScreenLayout before = ui::end_screen_layout(frame, area, plain);
        CHECK(layout.card == before.card);
        CHECK(layout.title == before.title);
        CHECK(layout.badge == before.badge);
        CHECK(layout.subtitle == before.subtitle);
        CHECK(layout.sections == before.sections);
        CHECK(layout.action == before.action);
        CHECK(layout.hint == before.hint);
        CHECK(layout.row.empty());
    });
}

TEST_CASE(
    "a row is centred on the card of an area away from the origin, and clamped to that card's left edge") {
    ui::EndScreen end = full_screen();
    const ui::Rect area{{300, 50}, {360, 640}};
    Screen screen;
    SUBCASE("it fits") {
        end.row = ui::EndRow{{40, 40}, 1};
        screen.frame([&](ui::Frame &frame) {
            const ui::EndScreenLayout layout = ui::end_screen_layout(frame, area, end);
            REQUIRE(layout.row.size() == 2);
            CHECK((layout.row[0].left() + layout.row[1].right()) / 2 ==
                  doctest::Approx(layout.card.center().x));
            CHECK(inside(layout.row[0], layout.card));
            CHECK(layout.row[0].top() == doctest::Approx(layout.action.top()));
            CHECK(layout.row[0].top() > area.top());
        });
    }
    SUBCASE("it is wider than the card") {
        end.row = ui::EndRow{{500}, 1};
        screen.frame([&](ui::Frame &frame) {
            const ui::EndScreenLayout layout = ui::end_screen_layout(frame, area, end);
            REQUIRE(layout.row.size() == 1);
            CHECK(layout.row[0].left() == doctest::Approx(layout.card.left()));
            CHECK(layout.row[0].left() >= area.left());
        });
    }
}

TEST_CASE("a row in a tiny area takes the action's clamped height and stays in the card from top to bottom") {
    ui::EndScreen end = full_screen();
    end.row = ui::EndRow{{10, 10}, 1};
    Screen screen;
    screen.frame([&](ui::Frame &frame) {
        const ui::EndScreenLayout layout = ui::end_screen_layout(frame, {{0, 0}, {200, 12}}, end);
        REQUIRE(layout.row.size() == 2);
        CHECK(layout.action.size.y == doctest::Approx(12));
        for (const ui::Rect rect : layout.row) {
            CHECK(rect.top() == doctest::Approx(layout.action.top()));
            CHECK(rect.size.y == doctest::Approx(layout.action.size.y));
            CHECK(rect.top() >= layout.card.top() - 0.01f);
            CHECK(rect.bottom() <= layout.card.bottom() + 0.01f);
        }
    });
}

TEST_CASE("an application's button in the row takes a click on it, and a click on the moved action takes the "
          "end screen") {
    Unlocked s;
    s.end.row = ui::EndRow{{90, 90}, 1};
    ui::EndScreenLayout layout;
    s.screen.frame([&](ui::Frame &frame) { layout = ui::end_screen_layout(frame, s.area, s.end); });
    REQUIRE(layout.row.size() == 2);
    int extras = 0;
    const auto run = [&](ui::Frame &frame) {
        extras += ui::button(frame, layout.row[0], "LAUNCHER", "test.launcher") ? 1 : 0;
        extras += ui::button(frame, layout.row[1], "REPLAYS", "test.replays") ? 1 : 0;
        s.taken += ui::end_screen(frame, s.area, s.end, s.state) ? 1 : 0;
    };
    s.screen.device.move_to(layout.row[0].center()).click();
    s.screen.frame(run);
    CHECK(extras == 1);
    CHECK(s.taken == 0);
    s.screen.device.move_to(layout.action.center()).click();
    s.screen.frame(run);
    CHECK(extras == 1);
    CHECK(s.taken == 1);
    s.screen.device.move_to(layout.row[1].center()).click();
    s.screen.frame(run);
    CHECK(extras == 2);
    CHECK(s.taken == 1);
}

namespace {
ui::EndTable ladder(std::size_t reached = 8) {
    ui::EndTable table{"THE LADDER", {}, ui::EndView{"FAMILY TREE", 0.5f, 1.f}};
    const char *const names[]{"CHILD", "CAMP", "FIRE", "HUT", "FIELD", "ACROSS", "CART", "MINE"};
    for (std::size_t i = 0; i < std::size(names); ++i)
        table.rows.push_back(i < reached ? ui::EndTableRow{{names[i], "38:12", "GEN 22"}, false}
                                         : ui::EndTableRow{{names[i], "-", ""}, true});
    return table;
}

ui::EndScreen table_screen(ui::EndTable table = ladder()) {
    ui::EndScreen screen;
    screen.title = "THE MINE STANDS";
    screen.subtitle = "Sami's line built the mine in 38:12, at generation 22.";
    screen.badge = "BEST TIME";
    screen.sections.emplace_back(ui::EndFigures{{{"TIME", "38:12", "", ui::Trend::none},
                                                 {"GENERATIONS", "22", "", ui::Trend::none},
                                                 {"MOST ALIVE", "41", "", ui::Trend::none},
                                                 {"SEED", "42", "", ui::Trend::none}}});
    screen.sections.emplace_back(std::move(table));
    screen.action = "AGAIN";
    screen.hint = "Space, Enter, click or tap";
    screen.card = "test.end_screen";
    screen.row = ui::EndRow{{70, 60}, 0};
    return screen;
}

ui::EndScreenLayout laid_out(const ui::EndScreen &end, ui::Rect area, float scale) {
    Screen screen;
    screen.scale = scale;
    ui::EndScreenLayout layout;
    screen.frame([&](ui::Frame &frame) { layout = ui::end_screen_layout(frame, area, end); });
    return layout;
}

bool apart(ui::Rect a, ui::Rect b) {
    constexpr float slack = 0.01f;
    return a.right() <= b.left() + slack || b.right() <= a.left() + slack || a.bottom() <= b.top() + slack ||
           b.bottom() <= a.top() + slack;
}

void check_table(const ui::EndScreenLayout &layout, const ui::EndTable &table, std::size_t index) {
    const ui::EndTableLayout &parts = layout.tables[index];
    REQUIRE(parts.rows.size() == table.rows.size());
    CHECK(inside(parts.table, layout.sections[index]));
    CHECK(inside(parts.view_frame, layout.sections[index]));
    CHECK(inside(layout.views[index], parts.view_frame));
    if (parts.view_frame.size.y > 0)
        CHECK(apart(parts.table, parts.view_frame));
    for (std::size_t i = 0; i < parts.rows.size(); ++i) {
        CHECK(inside(parts.rows[i], parts.table));
        CHECK(parts.rows[i].size.y == doctest::Approx(parts.rows[0].size.y));
        if (i > 0)
            CHECK(parts.rows[i].top() >= parts.rows[i - 1].bottom());
    }
    for (std::size_t i = 0; i < parts.columns.size(); ++i) {
        CHECK(inside(parts.columns[i], parts.table));
        if (i > 0)
            CHECK(parts.columns[i].left() >= parts.columns[i - 1].right());
    }
}
}

TEST_CASE("an end screen without a table is laid out as before tables existed") {
    ui::EndScreen end = full_screen();
    end.sections.emplace_back(
        ui::EndSeries{"SPEED", {0.f, 1.f}, 0.f, 1.f, 0.5f, ui::EndView{"B", 0.4f, 2.f}});
    end.row = ui::EndRow{{74, 60}, 1};
    struct Case {
        ui::Rect area;
        float scale;
        std::vector<ui::Rect> parts;
    };
    const std::vector<Case> cases{Case{{{0, 0}, {360, 640}},
                                       1.2f,
                                       {{{0, 0.259979f}, {360, 639.48f}},
                                        {{16.8f, 17.06f}, {230.869f, 16.8f}},
                                        {{257.269f, 17.69f}, {85.9314f, 15.54f}},
                                        {{16.8f, 43.46f}, {326.4f, 26.4f}},
                                        {{133, 579.8f}, {108, 26.4f}},
                                        {{16.8f, 611}, {326.4f, 11.94f}},
                                        {{16.8f, 79.46f}, {326.4f, 85.44f}},
                                        {{16.8f, 174.5f}, {326.4f, 83.94f}},
                                        {{16.8f, 268.04f}, {326.4f, 23.88f}},
                                        {{16.8f, 301.52f}, {326.4f, 268.68f}},
                                        {{16.8f, 79.46f}, {0, 0}},
                                        {{16.8f, 174.5f}, {0, 0}},
                                        {{16.8f, 268.04f}, {0, 0}},
                                        {{18, 314.66f}, {324, 160.8f}},
                                        {{54.2f, 579.8f}, {74, 26.4f}},
                                        {{245.8f, 579.8f}, {60, 26.4f}}}},
                                  Case{{{0, 0}, {844, 390}},
                                       1.2f,
                                       {{{86, 0}, {672, 390}},
                                        {{102.8f, 16.8f}, {542.869f, 16.8f}},
                                        {{655.269f, 17.43f}, {85.9314f, 15.54f}},
                                        {{102.8f, 43.2f}, {638.4f, 13.2f}},
                                        {{375, 330.06f}, {108, 26.4f}},
                                        {{102.8f, 361.26f}, {638.4f, 11.94f}},
                                        {{102.8f, 66}, {638.4f, 37.92f}},
                                        {{102.8f, 113.52f}, {638.4f, 83.94f}},
                                        {{102.8f, 207.06f}, {638.4f, 23.88f}},
                                        {{102.8f, 230.94f}, {638.4f, 0}},
                                        {{102.8f, 66}, {0, 0}},
                                        {{102.8f, 113.52f}, {0, 0}},
                                        {{102.8f, 207.06f}, {0, 0}},
                                        {{102.8f, 230.94f}, {0, 0}},
                                        {{296.2f, 330.06f}, {74, 26.4f}},
                                        {{487.8f, 330.06f}, {60, 26.4f}}}},
                                  Case{{{0, 0}, {1280, 720}},
                                       1,
                                       {{{360, 173.425f}, {560, 373.15f}},
                                        {{374, 187.425f}, {452.391f, 14}},
                                        {{834.391f, 187.95f}, {71.6095f, 12.95f}},
                                        {{374, 209.425f}, {532, 11}},
                                        {{602, 496.625f}, {90, 22}},
                                        {{374, 522.625f}, {532, 9.95f}},
                                        {{374, 228.425f}, {532, 31.6f}},
                                        {{374, 268.025f}, {532, 69.95f}},
                                        {{374, 345.975f}, {532, 19.9f}},
                                        {{374, 373.875f}, {532, 114.75f}},
                                        {{374, 228.425f}, {0, 0}},
                                        {{374, 268.025f}, {0, 0}},
                                        {{374, 345.975f}, {0, 0}},
                                        {{375, 384.825f}, {207.6f, 102.8f}},
                                        {{524, 496.625f}, {74, 22}},
                                        {{696, 496.625f}, {60, 22}}}}};
    for (const Case &c : cases) {
        CAPTURE(c.area.size.x);
        const ui::EndScreenLayout layout = laid_out(end, c.area, c.scale);
        std::vector<ui::Rect> parts{layout.card,     layout.title,  layout.badge,
                                    layout.subtitle, layout.action, layout.hint};
        for (const auto &more : {layout.sections, layout.views, layout.row})
            parts.insert(parts.end(), more.begin(), more.end());
        REQUIRE(parts.size() == c.parts.size());
        for (std::size_t i = 0; i < parts.size(); ++i) {
            CAPTURE(i);
            CHECK(parts[i].left() == doctest::Approx(c.parts[i].left()));
            CHECK(parts[i].top() == doctest::Approx(c.parts[i].top()));
            CHECK(parts[i].size.x == doctest::Approx(c.parts[i].size.x));
            CHECK(parts[i].size.y == doctest::Approx(c.parts[i].size.y));
        }
        for (const ui::EndTableLayout &table : layout.tables)
            CHECK(table.rows.empty());
    }
}

TEST_CASE(
    "a table and its view fit the card at phone and desktop widths, the view beside or below the table") {
    const ui::EndScreen end = table_screen();
    struct Case {
        ui::Rect area;
        float scale;
        bool narrow;
    };
    for (const Case c : {Case{{{0, 0}, {360, 760}}, 1.2f, true}, Case{{{0, 0}, {390, 844}}, 1.2f, true},
                         Case{{{0, 0}, {412, 915}}, 1.4f, true}, Case{{{0, 0}, {1280, 720}}, 1.f, false},
                         Case{{{0, 0}, {844, 390}}, 1.f, false}, Case{{{30, 20}, {844, 390}}, 1.2f, false}}) {
        CAPTURE(c.area.size.x);
        CAPTURE(c.scale);
        const ui::EndScreenLayout layout = laid_out(end, c.area, c.scale);
        CHECK(inside(layout.card, c.area));
        check_table(layout, std::get<ui::EndTable>(end.sections[1]), 1);
        const ui::EndTableLayout &parts = layout.tables[1];
        REQUIRE(parts.view_frame.size.y > 0);
        if (c.narrow) {
            CHECK(parts.view_frame.top() > parts.table.bottom());
            CHECK(parts.view_frame.size.x == doctest::Approx(parts.table.size.x));
        } else {
            CHECK(parts.view_frame.left() > parts.table.right());
            CHECK(parts.view_frame.top() == doctest::Approx(parts.rows[0].top()));
        }
        std::vector<ui::Rect> all{layout.title, layout.subtitle};
        all.insert(all.end(), layout.sections.begin(), layout.sections.end());
        for (const ui::Rect button : {layout.action, layout.row[0], layout.row[1]}) {
            CHECK(button.size.y ==
                  doctest::Approx((theme.metrics.row_height + theme.metrics.padding) * c.scale));
            all.push_back(button);
        }
        all.push_back(layout.hint);
        for (std::size_t i = 0; i < all.size(); ++i) {
            CHECK(inside(all[i], layout.card));
            CHECK(all[i].size.y > 0);
            for (std::size_t j = i + 1; j < all.size(); ++j)
                CHECK(apart(all[i], all[j]));
        }
    }
}

TEST_CASE(
    "a table keeps its rows when height is short: its view shrinks, then goes, and only then the table") {
    const ui::EndScreen end = table_screen();
    const auto &table = std::get<ui::EndTable>(end.sections[1]);
    const float plot = 4 * theme.metrics.row_height;
    for (const float width : {400.f, 700.f}) {
        CAPTURE(width);
        const ui::EndScreenLayout full = laid_out(end, {{0, 0}, {width, 1200}}, 1);
        const Vec2 whole = full.tables[1].view_frame.size;
        const Vec2 rows = full.tables[1].table.size;
        CHECK(whole.x / whole.y == doctest::Approx(1.f));
        bool shrunk = false, alone = false, gone = false;
        float last = whole.y;
        for (float height = 700; height > 60; height -= 3) {
            CAPTURE(height);
            const ui::EndScreenLayout layout = laid_out(end, {{0, 0}, {width, height}}, 1);
            const ui::EndTableLayout &parts = layout.tables[1];
            CHECK(inside(layout.action, layout.card));
            CHECK(layout.action.size.y > 0);
            CHECK(layout.sections[1].bottom() <= layout.action.top() + 0.01f);
            CHECK(parts.view_frame.size.y <= last);
            last = parts.view_frame.size.y;
            if (layout.sections[1].size.y <= 0) {
                gone = true;
                CHECK(parts.rows.empty());
                CHECK(layout.views[1].size.y == 0);
                continue;
            }
            CHECK_FALSE(gone);
            check_table(layout, table, 1);
            CHECK(parts.table.size.y == doctest::Approx(rows.y));
            if (last > 0) {
                CHECK_FALSE(alone);
                CHECK(last >= plot - 0.5f);
                shrunk = shrunk || last < whole.y - 1;
            } else {
                alone = true;
                CHECK(parts.table.size.x == doctest::Approx(layout.sections[1].size.x));
                CHECK(layout.views[1].size.x == 0);
            }
        }
        CHECK(gone);
        CHECK(shrunk);
        CHECK(alone == (width < end.narrow_width));
    }
}

TEST_CASE("a section after a table whose view does not fit keeps its place, and one before it is not moved") {
    ui::EndTable table = ladder(3);
    ui::EndScreen end = table_screen(table);
    end.sections.emplace_back(ui::EndNotes{{"Not counted: a slower speed."}});
    const ui::EndScreenLayout full = laid_out(end, {{0, 0}, {400, 1200}}, 1);
    const float without = full.card.size.y - full.tables[1].view_frame.size.y;
    const ui::EndScreenLayout layout = laid_out(end, {{0, 0}, {400, without}}, 1);
    CHECK(layout.tables[1].view_frame.size.y == 0);
    CHECK(layout.sections[0].size == full.sections[0].size);
    CHECK(layout.sections[2].size.y > 0);
    CHECK(layout.sections[2].top() >= layout.tables[1].table.bottom());
    CHECK(layout.sections[2].bottom() <= layout.action.top());
}

TEST_CASE("a table's later columns are as wide as their widest cell, and the first takes what is left") {
    ui::EndTable table{"T", {{{"A", "1"}, false}, {{"A long name of a step", "100:00", "GEN 7"}, true}, {}}};
    const ui::EndScreenLayout layout = laid_out(table_screen(table), {{0, 0}, {1280, 720}}, 1);
    const ui::EndTableLayout &parts = layout.tables[1];
    check_table(layout, table, 1);
    REQUIRE(parts.columns.size() == 3);
    const auto wide = [](const char *text) { return ui::text_width(theme, ui::TextRole::body, text); };
    CHECK(parts.columns[1].size.x == doctest::Approx(wide("100:00")));
    CHECK(parts.columns[2].size.x == doctest::Approx(wide("GEN 7")));
    CHECK(parts.columns[0].size.x > wide("A long name of a step"));
    CHECK(parts.columns[2].right() == doctest::Approx(parts.table.right() - theme.metrics.padding));

    table.rows.push_back({{std::string(200, 'W'), std::string(60, '9'), "GEN 7"}, false});
    const ui::EndScreenLayout tight = laid_out(table_screen(table), {{0, 0}, {360, 720}}, 1);
    check_table(tight, table, 1);
    CHECK(tight.tables[1].columns[0].size.x == 0);
}

TEST_CASE("a table without rows, cells or a drawable view takes no room for what it lacks") {
    const ui::Rect area{{0, 0}, {1280, 900}};
    SUBCASE("no rows and no view") {
        const ui::EndScreenLayout layout = laid_out(table_screen({"T", {}, {}}), area, 1);
        CHECK(layout.sections[1].size.y == 0);
        CHECK(layout.tables[1].rows.empty());
    }
    SUBCASE("a view alone") {
        for (const float width : {400.f, 1280.f}) {
            const ui::EndScreenLayout layout =
                laid_out(table_screen({"T", {}, ui::EndView{"V", 0.5f, 1}}), {{0, 0}, {width, 900}}, 1);
            CHECK(layout.views[1].size.y > 0);
            CHECK(inside(layout.views[1], layout.sections[1]));
            CHECK(layout.tables[1].rows.empty());
        }
    }
    SUBCASE("rows without cells") {
        const ui::EndTable table{"T", {{}, {}}, {}};
        const ui::EndScreenLayout layout = laid_out(table_screen(table), area, 1);
        check_table(layout, table, 1);
        CHECK(layout.tables[1].columns.empty());
    }
    SUBCASE("a view without a size leaves the table the full width") {
        for (const ui::EndView &view : {ui::EndView{"", 0.f}, ui::EndView{"", std::nanf(""), 1.f},
                                        ui::EndView{"", 0.5f, 0.f}, ui::EndView{"", 0.5f, std::nanf("")}}) {
            ui::EndTable table = ladder();
            table.view = view;
            const ui::EndScreenLayout layout = laid_out(table_screen(table), area, 1);
            CHECK(layout.views[1].size.y == 0);
            CHECK(layout.tables[1].table.size.x == doctest::Approx(layout.sections[1].size.x));
        }
    }
}

TEST_CASE("the end screen with a table takes its action and its row's buttons by a press") {
    Unlocked s;
    s.end = table_screen();
    s.area = {{0, 0}, {844, 390}};
    ui::EndScreenLayout layout;
    s.screen.frame([&](ui::Frame &frame) { layout = ui::end_screen_layout(frame, s.area, s.end); });
    int extras = 0;
    const auto run = [&](ui::Frame &frame) {
        extras += ui::button(frame, layout.row[0], "LOOK IN LAB", "test.lab") ? 1 : 0;
        extras += ui::button(frame, layout.row[1], "LAUNCHER", "test.launcher") ? 1 : 0;
        s.taken += ui::end_screen(frame, s.area, s.end, s.state) ? 1 : 0;
    };
    for (const ui::Rect button : layout.row) {
        s.screen.device.move_to(button.center()).click();
        s.screen.frame(run);
    }
    CHECK(extras == 2);
    CHECK(s.taken == 0);
    s.screen.device.move_to(layout.action.center()).click();
    s.screen.frame(run);
    CHECK(extras == 2);
    CHECK(s.taken == 1);
}

TEST_CASE("a card at exactly the narrow width has the view beside its table, one just below it beneath") {
    const ui::EndScreen end = table_screen();
    const ui::EndScreenLayout at = laid_out(end, {{0, 0}, {end.narrow_width, 1200}}, 1);
    CHECK(at.tables[1].view_frame.left() > at.tables[1].table.right());
    const ui::EndScreenLayout below = laid_out(end, {{0, 0}, {end.narrow_width - 1, 1200}}, 1);
    CHECK(below.tables[1].view_frame.top() > below.tables[1].table.bottom());
}

TEST_CASE("a table's numbers stay whole at every card width from a small phone up, its view beside or not") {
    const ui::EndTable table = ladder();
    const ui::EndScreen end = table_screen(table);
    const float scale = 1.2f;
    for (float width = 320; width <= 700; width += 20) {
        CAPTURE(width);
        const ui::EndScreenLayout layout = laid_out(end, {{0, 0}, {width, 1400}}, scale);
        const ui::EndTableLayout &parts = layout.tables[1];
        REQUIRE(parts.columns.size() == 3);
        CHECK(parts.view_frame.size.y > 0);
        for (const ui::EndTableRow &row : table.rows)
            for (std::size_t i = 1; i < row.cells.size(); ++i)
                CHECK(parts.columns[i].size.x >=
                      ui::text_width(theme, ui::TextRole::body, row.cells[i]) * scale - 0.01f);
        CHECK(parts.columns[0].size.x > 0);
    }
}

TEST_CASE("sections of every kind keep their own table and view at their own index") {
    ui::EndScreen end = table_screen(ladder(3));
    end.sections.insert(end.sections.begin(),
                        ui::EndSeries{"SPEED", {0.f, 1.f}, 0.f, 1.f, {}, ui::EndView{"B", 0.4f, 2.f}});
    end.sections.emplace_back(ui::EndNotes{{"Not counted: a slower speed."}});
    end.sections.emplace_back(ui::EndTable{"SECOND", {{{"A", "1"}, false}}, {}});
    end.sections.emplace_back(ui::EndTable{"THIRD", {{{"B"}, false}, {{"C"}, true}}, ui::EndView{"V"}});
    for (const float width : {400.f, 700.f}) {
        CAPTURE(width);
        const ui::EndScreenLayout layout = laid_out(end, {{0, 0}, {width, 3000}}, 1);
        REQUIRE(layout.sections.size() == 6);
        REQUIRE(layout.views.size() == 6);
        REQUIRE(layout.tables.size() == 6);
        const std::vector<std::size_t> rows{0, 0, 8, 0, 1, 2};
        const std::vector<bool> viewed{true, false, true, false, false, true};
        for (std::size_t i = 0; i < 6; ++i) {
            CAPTURE(i);
            CHECK(layout.tables[i].rows.size() == rows[i]);
            CHECK((layout.views[i].size.y > 0) == viewed[i]);
            CHECK(inside(layout.views[i], layout.sections[i]));
            if (i > 0)
                CHECK(layout.sections[i].top() > layout.sections[i - 1].bottom());
        }
        for (const std::size_t i : {2u, 4u, 5u})
            check_table(layout, std::get<ui::EndTable>(end.sections[i]), i);
    }
}

TEST_CASE("a lower card never shows a section that a higher one left out: a table's view gives way first") {
    const auto lowers = [](const ui::EndScreen &end) {
        for (const float width : {400.f, 700.f}) {
            CAPTURE(width);
            for (std::size_t i = 0; i < end.sections.size(); ++i) {
                CAPTURE(i);
                float left_out_at = 0, back_at = 0;
                for (float height = 1400; height > 60; height -= 4) {
                    const ui::EndScreenLayout layout = laid_out(end, {{0, 0}, {width, height}}, 1);
                    if (layout.sections[i].size.y <= 0)
                        left_out_at = std::max(left_out_at, height);
                    else if (left_out_at > 0)
                        back_at = std::max(back_at, height);
                }
                CAPTURE(left_out_at);
                CHECK(left_out_at > 0);
                CHECK(back_at == 0);
            }
        }
    };
    SUBCASE("notes after the table") {
        ui::EndScreen end = table_screen(ladder(3));
        end.sections.emplace_back(ui::EndNotes{{"Not counted: a slower speed."}});
        lowers(end);
    }
    SUBCASE("a second table") {
        ui::EndScreen end = table_screen(ladder(3));
        end.sections.emplace_back(ui::EndTable{"SECOND", {{{"A", "1"}, false}}, {}});
        lowers(end);
    }
}

TEST_CASE("a higher card never takes away a section, a table's view or a series' view, whatever stands "
          "around them") {
    const ui::EndSeries series{"SPEED", {0.f, 1.f}, 0.f, 1.f, {}, ui::EndView{"B", 0.4f, 2.f}};
    ui::EndScreen end = table_screen(ladder(3));
    SUBCASE("a series with a view after the table") {
        end.sections.emplace_back(series);
    }
    SUBCASE("a series with a view before the table and notes after it") {
        end.sections.insert(end.sections.begin(), series);
        end.sections.emplace_back(ui::EndNotes{{"Not counted: a slower speed."}});
    }
    SUBCASE("a second table with a flat view") {
        end.sections.emplace_back(
            ui::EndTable{"SECOND", {{{"A", "1"}, false}}, ui::EndView{"FLAT", 0.5f, 12.f}});
    }
    SUBCASE("a second table that is a flat view alone") {
        end.sections.emplace_back(ui::EndTable{"SECOND", {}, ui::EndView{"FLAT", 0.5f, 12.f}});
        end.sections.emplace_back(ui::EndNotes{{"Not counted: a slower speed."}});
    }
    for (const float width : {400.f, 700.f}) {
        CAPTURE(width);
        const ui::EndScreenLayout full = laid_out(end, {{0, 0}, {width, 1400}}, 1);
        std::vector<Vec2> sections(end.sections.size()), views(end.sections.size());
        for (float height = 90; height <= 1400; height += 2) {
            CAPTURE(height);
            const ui::EndScreenLayout layout = laid_out(end, {{0, 0}, {width, height}}, 1);
            for (std::size_t i = 0; i < end.sections.size(); ++i) {
                CAPTURE(i);
                CHECK(layout.sections[i].size.y >= sections[i].y - 0.51f);
                CHECK(layout.views[i].size.y >= views[i].y - 0.51f);
                CHECK((layout.sections[i].size.y > 0 || sections[i].y <= 0));
                CHECK((layout.views[i].size.y > 0 || views[i].y <= 0));
                CHECK(layout.sections[i].bottom() <= layout.action.top() + 0.51f);
                sections[i] = layout.sections[i].size;
                views[i] = layout.views[i].size;
            }
        }
        for (std::size_t i = 0; i < end.sections.size(); ++i) {
            CHECK(sections[i].y == doctest::Approx(full.sections[i].size.y));
            CHECK(sections[i].y > 0);
        }
    }
}

namespace {
struct Window {
    ui::Rect area;
    float scale;
};

const std::array<Window, 15> card_windows{
    Window{{{0, 0}, {1280, 720}}, 1},   Window{{{0, 0}, {1280, 1400}}, 1},
    Window{{{0, 0}, {1280, 900}}, 1},   Window{{{0, 0}, {390, 844}}, 2},
    Window{{{0, 0}, {390, 1000}}, 2},   Window{{{100, 50}, {800, 600}}, 1},
    Window{{{0, 0}, {640, 300}}, 1},    Window{{{0, 0}, {360, 640}}, 1.2f},
    Window{{{300, 50}, {360, 640}}, 1}, Window{{{0, 0}, {844, 390}}, 1.2f},
    Window{{{0, 0}, {200, 120}}, 1},    Window{{{30, 40}, {300, 60}}, 1},
    Window{{{0, 0}, {300, 120}}, 2},    Window{{{0, 0}, {1280, 800}}, 1.5f},
    Window{{{0, 0}, {320, 568}}, 1}};

std::uint64_t layout_bits(const ui::EndScreen &end) {
    std::uint64_t hash = 14695981039346656037ull;
    const auto mix = [&](ui::Rect rect) {
        for (const float value : {rect.corner.x, rect.corner.y, rect.size.x, rect.size.y})
            hash = (hash ^ std::bit_cast<std::uint32_t>(value)) * 1099511628211ull;
    };
    for (const Window &window : card_windows) {
        const ui::EndScreenLayout layout = laid_out(end, window.area, window.scale);
        for (const ui::Rect part :
             {layout.card, layout.title, layout.badge, layout.subtitle, layout.action, layout.hint})
            mix(part);
        for (const auto &parts : {layout.sections, layout.views, layout.row})
            for (const ui::Rect part : parts)
                mix(part);
        for (const ui::EndTableLayout &table : layout.tables) {
            mix(table.table);
            mix(table.view_frame);
            for (const auto &parts : {table.rows, table.columns})
                for (const ui::Rect part : parts)
                    mix(part);
        }
    }
    return hash;
}
}

TEST_CASE("an end screen without a title control keeps every bit of its layout") {
    CHECK(layout_bits(full_screen()) == 16587280145591404882ull);
    CHECK(layout_bits(table_screen()) == 9640951548123565552ull);
}

namespace {
const Window desktop{{{0, 0}, {1280, 800}}, 1.5f};
const Window tablet{{{0, 0}, {800, 480}}, 8.f / 7};
const Window phone{{{0, 0}, {320, 568}}, 1};

ui::EndScreen controlled(Vec2 size, bool refusal = false) {
    ui::EndScreen end = full_screen();
    end.title_control = ui::EndTitleControl{size, refusal};
    return end;
}

ui::EndScreenLayout laid_out(const ui::EndScreen &end, const Window &window) {
    return laid_out(end, window.area, window.scale);
}

void check_heading(const ui::EndScreenLayout &layout) {
    std::vector<ui::Rect> parts{layout.title, layout.badge, layout.title_control, layout.refusal,
                                layout.subtitle};
    parts.insert(parts.end(), layout.sections.begin(), layout.sections.end());
    parts.push_back(layout.action);
    for (std::size_t i = 0; i < parts.size(); ++i) {
        CAPTURE(i);
        if (parts[i].size.y <= 0)
            continue;
        CHECK(inside(parts[i], layout.card));
        for (std::size_t j = 0; j < i; ++j)
            if (parts[j].size.y > 0)
                CHECK(apart(parts[i], parts[j]));
    }
}
}

TEST_CASE("a title control beside the title makes the title row as high as it asks") {
    for (const Window &window : {desktop, tablet})
        for (const float height : {22.f, 33.f, 44.f}) {
            CAPTURE(window.area.size.x);
            CAPTURE(height);
            const Vec2 size{115 * window.scale, height * window.scale};
            const ui::EndScreenLayout plain = laid_out(full_screen(), window);
            const ui::EndScreenLayout layout = laid_out(controlled(size), window);
            check_heading(layout);
            CHECK(layout.title_control.size.x == size.x);
            CHECK(layout.title_control.size.y == size.y);
            CHECK(layout.title.size.y == size.y);
            CHECK(layout.title_control.left() > layout.title.right());
            CHECK(layout.title_control.right() < layout.badge.left());
            CHECK(layout.title_control.center().y == doctest::Approx(layout.title.center().y));
            CHECK(layout.badge.center().y == doctest::Approx(layout.title.center().y));
            CHECK(layout.subtitle.top() - layout.title.bottom() ==
                  doctest::Approx(plain.subtitle.top() - plain.title.bottom()));
            CHECK(layout.card.size.y - plain.card.size.y ==
                  doctest::Approx(size.y - plain.title.size.y).epsilon(0.001));
        }
}

TEST_CASE("a title control lower than the title is centred on a row that keeps the title's height") {
    const ui::EndScreenLayout plain = laid_out(full_screen(), desktop);
    const ui::EndScreenLayout layout = laid_out(controlled({100, 10}), desktop);
    CHECK(layout.title.size.y == plain.title.size.y);
    CHECK(layout.card.size.y == plain.card.size.y);
    CHECK(layout.title_control.size.y == 10);
    CHECK(layout.title_control.center().y == doctest::Approx(layout.title.center().y));
}

TEST_CASE("a title control that does not fit beside the title stands on its own row under it") {
    const ui::EndScreenLayout plain = laid_out(full_screen(), phone);
    const ui::EndScreenLayout layout = laid_out(controlled({123, 44}), phone);
    check_heading(layout);
    CHECK(layout.title.size.x == plain.title.size.x);
    CHECK(layout.title.size.y == plain.title.size.y);
    CHECK(layout.title_control.left() == layout.title.left());
    CHECK(layout.title_control.top() > layout.title.bottom());
    CHECK(layout.title_control.size.x == 123);
    CHECK(layout.title_control.size.y == 44);
    CHECK(layout.subtitle.top() > layout.title_control.bottom());

    const ui::EndScreenLayout wide = laid_out(controlled({5000, 44}), phone);
    CHECK(wide.title_control.size.x == wide.subtitle.size.x);
}

TEST_CASE("a title control moves under the title at the width where it no longer fits beside it") {
    const ui::EndScreenLayout plain = laid_out(controlled({10, 30}), desktop);
    const float room =
        plain.badge.left() - 2 * theme.metrics.gap * desktop.scale - plain.title_control.left();
    const ui::EndScreenLayout beside = laid_out(controlled({room - 0.1f, 30}), desktop);
    const ui::EndScreenLayout under = laid_out(controlled({room + 0.1f, 30}), desktop);
    check_heading(beside);
    check_heading(under);
    CHECK(beside.title_control.top() < beside.title.bottom());
    CHECK(under.title_control.top() > under.title.bottom());
}

TEST_CASE("the refusal of a title control takes one line under the title row only while it is shown") {
    for (const Window &window : {desktop, tablet, phone}) {
        CAPTURE(window.area.size.x);
        const Vec2 size{115 * window.scale, 24 * window.scale};
        ui::EndScreen quiet = controlled(size), refused = controlled(size, true);
        for (ui::EndScreen *end : {&quiet, &refused})
            end->sections.pop_back();
        const ui::EndScreenLayout before = laid_out(quiet, window);
        const ui::EndScreenLayout layout = laid_out(refused, window);
        check_heading(layout);
        CHECK(before.refusal.size.y == 0);
        const float line = (ui::text_height(theme, ui::TextRole::small) + theme.metrics.gap) * window.scale;
        const float gap = 2 * theme.metrics.gap * window.scale;
        CHECK(layout.refusal.size.y == doctest::Approx(line));
        CHECK(layout.refusal.left() == layout.title.left());
        CHECK(layout.refusal.size.x == layout.subtitle.size.x);
        CHECK(layout.refusal.top() ==
              doctest::Approx(std::max(layout.title.bottom(), layout.title_control.bottom()) + gap));
        CHECK(layout.card.size.y - before.card.size.y == doctest::Approx(line + gap).epsilon(0.001));
    }
}

TEST_CASE("a title control of no size counts as none, and its refusal takes no room") {
    const std::uint64_t plain = layout_bits(full_screen());
    for (const Vec2 size :
         {Vec2{0, 30}, Vec2{30, 0}, Vec2{-5, 30}, Vec2{std::nanf(""), 30}, Vec2{30, HUGE_VALF}}) {
        CHECK(layout_bits(controlled(size, true)) == plain);
        const ui::EndScreenLayout layout = laid_out(controlled(size, true), desktop);
        CHECK(layout.title_control.size.y == 0);
        CHECK(layout.refusal.size.y == 0);
    }
}

TEST_CASE("a higher card never takes away its title control, refusal, subtitle or a section") {
    for (const float width : {320.f, 700.f})
        for (const float control : {24.f, 60.f}) {
            std::size_t before = 0;
            for (float height = 60; height <= 700; height += 2) {
                CAPTURE(width);
                CAPTURE(height);
                const ui::EndScreenLayout layout =
                    laid_out(controlled({120, control}, true), Window{{{0, 0}, {width, height}}, 1});
                std::vector<ui::Rect> parts{layout.title_control, layout.refusal, layout.subtitle};
                parts.insert(parts.end(), layout.sections.begin(), layout.sections.end());
                std::size_t shown = 0;
                while (shown < parts.size() && parts[shown].size.y > 0)
                    ++shown;
                CHECK(std::none_of(parts.begin() + static_cast<std::ptrdiff_t>(shown), parts.end(),
                                   [](ui::Rect part) { return part.size.y > 0; }));
                CHECK(shown >= before);
                before = shown;
                if (layout.title_control.size.y > 0)
                    check_heading(layout);
            }
            CHECK(before == 6);
        }
}

TEST_CASE("a press on a title control stays with it and does not take the end screen's action") {
    Unlocked s;
    s.end.title_control = ui::EndTitleControl{{100, 30}, false};
    ui::EndScreenLayout layout;
    s.screen.frame([&](ui::Frame &frame) { layout = ui::end_screen_layout(frame, s.area, s.end); });
    int pressed = 0;
    s.screen.device.move_to(layout.title_control.center()).click();
    s.screen.frame([&](ui::Frame &frame) {
        const std::array<ui::Rect, 1> above{layout.title_control};
        s.taken += ui::end_screen(frame, s.area, s.end, s.state, above) ? 1 : 0;
        pressed += ui::button(frame, layout.title_control, "42", "test.control") ? 1 : 0;
    });
    CHECK(pressed == 1);
    CHECK(s.taken == 0);
}

TEST_CASE("a refusal that appears never takes the title control away or moves it from the title") {
    for (const Window &window : {desktop, phone}) {
        std::size_t left_out = 0, shown = 0;
        for (float height = 60; height <= window.area.size.y; height += 3) {
            CAPTURE(window.area.size.x);
            CAPTURE(height);
            const Window low{{{0, 0}, {window.area.size.x, height}}, window.scale};
            const Vec2 size{100 * window.scale, 30 * window.scale};
            const ui::EndScreenLayout quiet = laid_out(controlled(size), low);
            const ui::EndScreenLayout refused = laid_out(controlled(size, true), low);
            CHECK(refused.title_control.size.x == quiet.title_control.size.x);
            CHECK(refused.title_control.size.y == quiet.title_control.size.y);
            const Vec2 before = quiet.title_control.corner - quiet.title.corner;
            const Vec2 after = refused.title_control.corner - refused.title.corner;
            CHECK(after.x == doctest::Approx(before.x));
            CHECK(after.y == doctest::Approx(before.y));
            if (quiet.title_control.size.y > 0)
                ++(refused.refusal.size.y > 0 ? shown : left_out);
        }
        CHECK(left_out > 0);
        CHECK(shown > 0);
    }
}

TEST_CASE("a title control costs the action, the hint and the row's buttons nothing in a low window") {
    for (const float width : {320.f, 700.f}) {
        std::size_t left_out = 0, shown = 0;
        for (float height = 20; height <= 500; height += 1.5f) {
            CAPTURE(width);
            CAPTURE(height);
            ui::EndScreen end = table_screen();
            const Window low{{{0, 0}, {width, height}}, 1};
            const ui::EndScreenLayout plain = laid_out(end, low);
            end.title_control = ui::EndTitleControl{{90, 44}, true};
            const ui::EndScreenLayout layout = laid_out(end, low);
            CHECK(layout.action.size.x == plain.action.size.x);
            CHECK(layout.action.size.y == plain.action.size.y);
            CHECK(layout.hint.size.y == plain.hint.size.y);
            REQUIRE(layout.row.size() == plain.row.size());
            for (std::size_t i = 0; i < layout.row.size(); ++i) {
                CHECK(layout.row[i].size.x == plain.row[i].size.x);
                CHECK(layout.row[i].size.y == plain.row[i].size.y);
                CHECK(inside(layout.row[i], layout.card));
            }
            if (layout.title_control.size.y > 0) {
                ++shown;
                CHECK(layout.title_control.bottom() <= layout.action.top());
                CHECK(layout.refusal.bottom() <= layout.action.top());
            } else {
                ++left_out;
                CHECK(layout.title.size.x == plain.title.size.x);
                CHECK(layout.title.size.y == plain.title.size.y);
            }
        }
        CHECK(left_out > 0);
        CHECK(shown > 0);
    }
}

TEST_CASE("nothing smaller takes the place of a title control or a refusal that does not fit") {
    ui::EndScreen end = controlled({100, 60}, true);
    end.subtitle.clear();
    end.sections.assign(2, ui::EndNotes{{"One line"}});
    ui::EndScreen without = end;
    without.title_control.reset();
    std::size_t no_control = 0, no_refusal = 0;
    for (float height = 60; height <= 400; height += 1) {
        CAPTURE(height);
        const Window low{{{0, 0}, {700, height}}, 1};
        const ui::EndScreenLayout layout = laid_out(end, low);
        if (layout.refusal.size.y > 0)
            continue;
        for (const ui::Rect section : layout.sections)
            CHECK(section.size.y == 0);
        if (laid_out(without, low).sections.front().size.y > 0)
            ++(layout.title_control.size.y > 0 ? no_refusal : no_control);
    }
    CHECK(no_control > 0);
    CHECK(no_refusal > 0);
}

TEST_CASE("without a badge a title control stands beside the title up to the content's right edge") {
    ui::EndScreen end = controlled({10, 30});
    end.badge.clear();
    const ui::EndScreenLayout plain = laid_out(end, desktop);
    const float room = plain.subtitle.right() - plain.title_control.left();
    end.title_control->size.x = room - 0.1f;
    const ui::EndScreenLayout beside = laid_out(end, desktop);
    check_heading(beside);
    CHECK(beside.title_control.center().y == doctest::Approx(beside.title.center().y));
    CHECK(beside.title_control.right() == doctest::Approx(beside.subtitle.right() - 0.1f));
    end.title_control->size.x = room + 0.1f;
    const ui::EndScreenLayout under = laid_out(end, desktop);
    check_heading(under);
    CHECK(under.title_control.top() > under.title.bottom());
    CHECK(under.title_control.size.x == doctest::Approx(room + 0.1f));
}

TEST_CASE("a title control and its refusal move with the area of the card") {
    const Vec2 offset{300, 50};
    for (const Window &window : {desktop, tablet, phone}) {
        CAPTURE(window.area.size.x);
        const ui::EndScreen end = controlled({100 * window.scale, 30 * window.scale}, true);
        const ui::EndScreenLayout origin = laid_out(end, window);
        const ui::EndScreenLayout moved = laid_out(end, {{offset, window.area.size}, window.scale});
        REQUIRE(origin.refusal.size.y > 0);
        for (const auto &[from, to] : {std::pair{origin.title_control, moved.title_control},
                                       std::pair{origin.refusal, moved.refusal}}) {
            CHECK(to.left() == doctest::Approx(from.left() + offset.x));
            CHECK(to.top() == doctest::Approx(from.top() + offset.y));
            CHECK(to.size.x == from.size.x);
            CHECK(to.size.y == from.size.y);
        }
    }
}
