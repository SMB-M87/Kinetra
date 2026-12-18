// Window-free tests for the end screen (include/kinetra/runtime/ui/end_screen.h,
// SMB-M87/Kinetra-Lab#476, T8): its layout fits the area at a desktop and a phone size, and its
// action is taken by a fresh press once the lock is over, never during it.
#include <kinetra/runtime/ui/end_screen.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <string>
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

/// A screen with every kind of section, as a game's round over or a simulation's report fills it.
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
        CHECK(inside(layout.badge, layout.title));
        CHECK(layout.action.size.x > 0);
        CHECK(layout.action.size.y > 0);
        // Centered.
        CHECK(layout.card.center().x == doctest::Approx(area.center().x));
        CHECK(layout.card.center().y == doctest::Approx(area.center().y));
    });
}
} // namespace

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

    // During the lock: neither a click on the button nor a key takes it.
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
    screen.frame(run); // Nothing pressed: nothing taken.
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

    // Keys and the button held from before the screen, through the lock: never taken.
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
    screen.frame(run); // Still held: not again.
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
