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
        // The badge sits on the title row, right of the title.
        CHECK(layout.badge.top() >= layout.title.top() - 0.01f);
        CHECK(layout.badge.bottom() <= layout.title.bottom() + 0.01f);
        CHECK(layout.badge.left() >= layout.title.right());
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

// Tester's cases (SMB-M87/Kinetra#418): the keys and pointers the end screen must leave alone,
// presses that began during the lock, and the card's width, columns and order of parts.

namespace {
/// A screen past its lock, and how often the action was taken.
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
} // namespace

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
    screen.frame(run); // Went down in the lock.
    state.advance(0.3);
    CHECK(state.unlocked());
    for (int i = 0; i < 5; ++i)
        screen.frame(run); // Still held after it.
    CHECK(taken == 0);
}

TEST_CASE("a finger put down during the lock and lifted after it does not take the action") {
    // D8: an input already down when the lock ends counts only when pressed again. A tap is read
    // when the finger lifts, so a finger that touched during the lock must not count as a tap
    // once the lock is over; a new tap after it does.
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
            // The action is centered in the card.
            CHECK(layout.action.center().x == doctest::Approx(layout.card.center().x));
        });
    }
}

TEST_CASE("an end screen in a tiny area keeps its card, action and hint inside the area") {
    // The header: the card is "never larger than area", parts that do not fit are clipped away,
    // "the action always kept". An area only a little taller than the action and its hint still
    // holds both, at a desktop's scale and at a phone's.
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
    // The contract for the caller's widgets under `area`: the end screen holds a press in its
    // area against the widgets called after it, so a dimmed HUD button does not act on the run.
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

    // During the lock as well: the press is the screen's, and does nothing.
    ui::EndScreenState locked;
    screen.device.click();
    screen.frame([&](ui::Frame &frame) {
        taken += ui::end_screen(frame, area, end, locked) ? 1 : 0;
        hud_presses += ui::button(frame, hud, "PAUSE", "test.pause") ? 1 : 0;
    });
    CHECK(taken == 1);
    CHECK(hud_presses == 0);
}
