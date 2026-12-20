#include <kinetra/runtime/ui/end_screen.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <cmath>
#include <string>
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
