#include <kinetra/runtime/ui/draw.h>
#include <kinetra/runtime/ui/minimap.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <cstddef>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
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

constexpr ui::Rect run_rect{{20, 20}, {80, 16}};

struct GameTheme : ui::Theme {
    int lives = 3;
};

struct ThemeMaker {
    operator ui::Theme() const { return ui::default_theme(); }
};

template <typename Frame, typename Given>
concept FrameTakes = requires(const Input &input, Given &&given, ui::FrameState &state) {
    Frame(input, std::forward<Given>(given), 1.0f, state);
};

template <typename Frame>
concept FrameTakesEmptyBraces =
    requires(const Input &input, ui::FrameState &state) { Frame(input, {}, 1.0f, state); };

template <typename Frame>
concept FrameTakesFallback =
    requires(const Input &input, ui::FrameState &state, const std::optional<ui::Theme> &chosen,
             const ui::Theme &fallback) { Frame(input, chosen.value_or(fallback), 1.0f, state); };

template <typename Frame>
concept FrameTakesChoiceWithTemporary =
    requires(const Input &input, ui::FrameState &state, const ui::Theme &own, bool plain) {
        Frame(input, plain ? ui::default_theme() : own, 1.0f, state);
    };
}

TEST_CASE("a click on a button returns true on that frame only, a click beside it never") {
    Screen screen;
    int presses = 0;
    const auto run = [&](ui::Frame &frame) {
        presses += ui::button(frame, run_rect, "RUN", "test.run") ? 1 : 0;
    };

    screen.device.move_to(run_rect.center()).press_button(MouseButton::left);
    screen.frame(run);
    CHECK(presses == 1);
    screen.frame(run);
    screen.device.release_button(MouseButton::left);
    screen.frame(run);
    CHECK(presses == 1);
    screen.device.click();
    screen.frame(run);
    CHECK(presses == 2);

    for (const Vec2 beside :
         {Vec2{run_rect.right(), run_rect.center().y}, Vec2{run_rect.center().x, run_rect.bottom()},
          Vec2{run_rect.left() - 1, run_rect.top()}}) {
        screen.device.move_to(beside).click();
        screen.frame(run);
    }
    CHECK(presses == 2);
}

TEST_CASE("a finger tap presses the button under it once, and in the gap between two buttons none") {
    Screen screen;
    constexpr ui::Rect left{{10, 10}, {18, 18}}, right{{32, 10}, {18, 18}};
    int left_presses = 0, right_presses = 0;
    const auto run = [&](ui::Frame &frame) {
        left_presses += ui::button(frame, left, "A", "test.a") ? 1 : 0;
        right_presses += ui::button(frame, right, "B", "test.b") ? 1 : 0;
    };
    const auto tap = [&](int finger, Vec2 point) {
        screen.device.touch_tap(finger, point);
        for (int i = 0; i < 3; ++i)
            screen.frame(run);
    };

    tap(1, right.center());
    CHECK(left_presses == 0);
    CHECK(right_presses == 1);
    tap(2, {left.right() + 1, left.center().y});
    CHECK(left_presses == 0);
    CHECK(right_presses == 1);
    tap(3, left.center());
    CHECK(left_presses == 1);
    CHECK(right_presses == 1);
}

TEST_CASE("a press dragged onto a button does not press it") {
    Screen screen;
    bool pressed = false;
    const auto run = [&](ui::Frame &frame) {
        pressed |= ui::button(frame, {{0, 0}, {40, 16}}, "A", "test.a");
        pressed |= ui::button(frame, {{60, 0}, {40, 16}}, "B", "test.b");
    };
    screen.device.move_to({10, 8}).press_button(MouseButton::left);
    screen.frame(run);
    REQUIRE(pressed);
    pressed = false;
    screen.device.move_to({80, 8});
    screen.frame(run);
    screen.device.release_button(MouseButton::left);
    screen.frame(run);
    CHECK_FALSE(pressed);
}

TEST_CASE("a frame takes a theme that outlives it and refuses a temporary one") {
    using kinetra::Runtime;
    using ui::Frame;
    using ui::FrameState;
    using ui::Theme;
    static_assert(std::is_constructible_v<Frame, const Input &, const Theme &, float, FrameState &>);
    static_assert(std::is_constructible_v<Frame, const Input &, Theme &, float, FrameState &, Runtime *>);
    static_assert(!std::is_constructible_v<Frame, const Input &, Theme, float, FrameState &>);
    static_assert(!std::is_constructible_v<Frame, const Input &, const Theme, float, FrameState &>);
    static_assert(!std::is_constructible_v<Frame, const Input &, Theme, float, FrameState &, Runtime *>);
}

TEST_CASE("a frame refuses a theme that an expression makes on the spot") {
    static_assert(!FrameTakesEmptyBraces<ui::Frame>);
    static_assert(!FrameTakesFallback<ui::Frame>);
    static_assert(!FrameTakesChoiceWithTemporary<ui::Frame>);
    static_assert(!FrameTakes<ui::Frame, GameTheme>);
    static_assert(!FrameTakes<ui::Frame, const ThemeMaker &>);
}

TEST_CASE("a frame takes a lasting theme however the caller holds it") {
    static_assert(FrameTakes<ui::Frame, GameTheme &>);
    static_assert(FrameTakes<ui::Frame, const GameTheme &>);
    static_assert(FrameTakes<ui::Frame, std::reference_wrapper<const ui::Theme>>);
}

TEST_CASE("a frame reads the caller's own theme, also when it is made from another frame's") {
    SyntheticInput device;
    const Input input = device.next_frame();
    ui::FrameState state;
    ui::Theme own = ui::default_theme();
    const ui::Frame frame(input, own, 1, state);
    const ui::Frame nested(input, frame.theme(), 2, state);
    CHECK(&frame.theme() == &own);
    CHECK(&nested.theme() == &own);
}

TEST_CASE("two buttons with the same label and card keep apart ids") {
    SyntheticInput device;
    const Input input = device.next_frame();
    ui::FrameState state;
    ui::Frame frame(input, theme, 1, state);
    const auto first = frame.id("OK", "test.ok");
    const auto second = frame.id("OK", "test.ok");
    CHECK(first != second);
    CHECK(first != frame.id("OKtest.ok", ""));
    ui::Frame next(input, theme, 1, state);
    CHECK(next.id("OK", "test.ok") == first);
    CHECK(next.id("OK", "test.ok") == second);
}

TEST_CASE("a slider follows a drag, clamps to its range and stays on its steps") {
    Screen screen;
    constexpr ui::Rect rect{{100, 50}, {200, 16}};
    const ui::SliderRange range{0, 10, 0.5f};
    float value = 2;
    bool changed = false;
    const auto draw = [&](ui::Frame &frame) {
        changed = ui::slider(frame, rect, "SPEED", value, range, "test.speed");
    };

    screen.device.move_to({rect.left() + rect.size.x / 3, rect.center().y}).press_button(MouseButton::left);
    screen.frame(draw);
    CHECK(changed);
    CHECK(value == 3.5f);
    screen.device.move_to({rect.right() + 150, rect.bottom() + 40});
    screen.frame(draw);
    CHECK(value == 10);
    screen.device.move_to({rect.left() - 80, rect.top() - 30});
    screen.frame(draw);
    CHECK(value == 0);
    screen.frame(draw);
    CHECK_FALSE(changed);
    screen.device.release_button(MouseButton::left);
    screen.frame(draw);
    screen.device.move_to(rect.center());
    screen.frame(draw);
    CHECK(value == 0);
    CHECK_FALSE(changed);

    screen.device.scroll(3);
    screen.frame(draw);
    CHECK(value == 1.5f);
    screen.device.scroll(-10);
    screen.frame(draw);
    CHECK(value == 0);
    value = 7.3f;
    screen.device.move_to({0, 0});
    screen.frame(draw);
    CHECK(changed);
    CHECK(value == 7.5f);
}

TEST_CASE("a slider being dragged keeps the pointer from the button it passes") {
    Screen screen;
    constexpr ui::Rect bar{{0, 0}, {100, 16}}, below{{0, 40}, {100, 16}};
    float value = 0;
    bool pressed = false;
    const auto draw = [&](ui::Frame &frame) {
        ui::slider(frame, bar, "S", value, {0, 1, 0}, "test.s");
        pressed |= ui::button(frame, below, "B", "test.b");
    };
    screen.device.move_to(bar.center()).press_button(MouseButton::left);
    screen.frame(draw);
    screen.device.move_to(below.center() + Vec2{20, 0});
    screen.frame(draw);
    CHECK_FALSE(pressed);
    CHECK(value == doctest::Approx(0.7f));
}

TEST_CASE("a press in the poll that released a slider goes to the widget under it") {
    Screen screen;
    constexpr ui::Rect bar{{0, 0}, {100, 16}}, below{{0, 40}, {100, 16}};
    float value = 0;
    bool pressed = false;
    const auto draw = [&](ui::Frame &frame) {
        ui::slider(frame, bar, "S", value, {0, 1, 0}, "test.s");
        pressed |= ui::button(frame, below, "B", "test.b");
    };
    screen.device.move_to(bar.center()).press_button(MouseButton::left);
    screen.frame(draw);
    screen.device.release_button(MouseButton::left).move_to(below.center()).press_button(MouseButton::left);
    screen.frame(draw);
    CHECK(pressed);
    CHECK(value == doctest::Approx(0.5f));
}

TEST_CASE("a slider follows a finger from touch down, through the move, to the lift") {
    Screen screen;
    constexpr ui::Rect rect{{100, 50}, {200, 16}};
    float value = 2;
    bool changed = false;
    const auto draw = [&](ui::Frame &frame) {
        changed = ui::slider(frame, rect, "SPEED", value, {0, 10, 0.5f}, "test.speed");
    };

    screen.device.touch_down(1, {rect.left() + 50, rect.center().y});
    screen.frame(draw);
    CHECK(changed);
    CHECK(value == 2.5f);
    screen.device.touch_move(1, {rect.left() + 150, rect.bottom() + 60});
    screen.frame(draw);
    CHECK(changed);
    CHECK(value == 7.5f);
    screen.frame(draw);
    CHECK_FALSE(changed);
    CHECK(value == 7.5f);
    screen.device.touch_move(1, {rect.right() + 80, rect.top() - 30});
    screen.frame(draw);
    CHECK(value == 10);
    screen.device.touch_move(1, {rect.left() + 100, rect.center().y}).touch_up(1);
    screen.frame(draw);
    CHECK(changed);
    CHECK(value == 5);
    screen.frame(draw);
    CHECK_FALSE(changed);
    CHECK(value == 5);
}

TEST_CASE("a slider leaves a finger that went down beside it alone, and a tap still sets it") {
    Screen screen;
    constexpr ui::Rect rect{{100, 50}, {200, 16}};
    float value = 2;
    const auto draw = [&](ui::Frame &frame) {
        ui::slider(frame, rect, "SPEED", value, {0, 10, 0.5f}, "test.speed");
    };

    screen.device.touch_down(1, {rect.left() + 50, rect.bottom() + 40});
    screen.frame(draw);
    screen.device.touch_move(1, {rect.left() + 150, rect.center().y});
    screen.frame(draw);
    screen.device.touch_up(1);
    screen.frame(draw);
    CHECK(value == 2);

    screen.device.touch_tap(2, {rect.left() + 180, rect.center().y});
    screen.frame(draw);
    CHECK(value == 9);
}

TEST_CASE("a slider held by a finger keeps the list drawn after it from scrolling under that finger") {
    Screen screen;
    const std::vector<std::string> items(12, "ROW");
    const float row = theme.metrics.row_height;
    const ui::Rect rows{{0, 0}, {100, 4 * row}}, bar{{0, 5 * row}, {100, row}};
    float value = 0;
    ui::ListState state{.selected = 0};
    const auto draw = [&](ui::Frame &frame) {
        ui::slider(frame, bar, "S", value, {0, 1, 0}, "test.s");
        ui::list(frame, rows, items, state, "test.list");
    };
    screen.device.touch_down(1, bar.center());
    screen.frame(draw);
    screen.device.touch_move(1, {70, 3.5f * row});
    screen.frame(draw);
    screen.device.touch_move(1, {70, 1.5f * row});
    screen.frame(draw);
    CHECK(state.scroll == 0);
    CHECK(value == doctest::Approx(0.7f));
    screen.device.touch_up(1);
    screen.frame(draw);
    CHECK(state.scroll == 0);
    CHECK(state.selected == 0);
}

TEST_CASE("a slider held by a finger keeps the list drawn before it from scrolling under that finger") {
    Screen screen;
    const std::vector<std::string> items(12, "ROW");
    const float row = theme.metrics.row_height;
    const ui::Rect rows{{0, 0}, {100, 4 * row}}, bar{{0, 5 * row}, {100, row}};
    float value = 0;
    ui::ListState state{.selected = 0};
    const auto draw = [&](ui::Frame &frame) {
        ui::list(frame, rows, items, state, "test.list");
        ui::slider(frame, bar, "S", value, {0, 1, 0}, "test.s");
    };
    screen.device.touch_down(1, bar.center());
    screen.frame(draw);
    screen.device.touch_move(1, {70, 3.5f * row});
    screen.frame(draw);
    screen.device.touch_move(1, {70, 1.5f * row});
    screen.frame(draw);
    CHECK(state.scroll == 0);
    CHECK(value == doctest::Approx(0.7f));
    screen.device.touch_up(1);
    screen.frame(draw);
    screen.device.touch_down(2, {50, 3.5f * row});
    screen.frame(draw);
    screen.device.touch_move(2, {50, 1.5f * row});
    screen.frame(draw);
    CHECK(state.scroll == 2);
    CHECK(value == doctest::Approx(0.7f));
}

TEST_CASE("a slider that appears under a finger already down is not taken by that finger") {
    Screen screen;
    constexpr ui::Rect rect{{100, 50}, {200, 16}};
    float value = 2;
    bool shown = false;
    const auto draw = [&](ui::Frame &frame) {
        if (shown)
            ui::slider(frame, rect, "SPEED", value, {0, 10, 0.5f}, "test.speed");
    };

    screen.device.touch_down(1, {rect.left() + 50, rect.center().y});
    screen.frame(draw);
    shown = true;
    screen.frame(draw);
    CHECK(value == 2);
    screen.device.touch_move(1, {rect.left() + 150, rect.center().y});
    screen.frame(draw);
    CHECK(value == 2);
    screen.device.touch_up(1);
    screen.frame(draw);
    CHECK(value == 2);
}

TEST_CASE("a finger that lifts beside its slider leaves the lift's value, and the pointer after it nothing") {
    Screen screen;
    constexpr ui::Rect rect{{100, 50}, {200, 16}};
    float value = 2;
    bool changed = false;
    const auto draw = [&](ui::Frame &frame) {
        changed = ui::slider(frame, rect, "SPEED", value, {0, 10, 0.5f}, "test.speed");
    };

    screen.device.touch_down(1, {rect.left() + 50, rect.center().y});
    screen.frame(draw);
    screen.device.touch_move(1, {rect.left() - 80, rect.bottom() + 20});
    screen.frame(draw);
    CHECK(value == 0);
    screen.device.touch_move(1, {rect.left() + 120, rect.bottom() + 100}).touch_up(1);
    screen.frame(draw);
    CHECK(changed);
    CHECK(value == 6);

    screen.frame(draw);
    screen.device.move_to({rect.left() + 20, rect.center().y});
    screen.frame(draw);
    CHECK_FALSE(changed);
    CHECK(value == 6);
}

TEST_CASE(
    "a slider does not take a finger that went down on its covered part, and follows one under the cover") {
    Screen screen;
    constexpr ui::Rect rect{{0, 0}, {200, 16}}, panel{{100, 0}, {100, 16}};
    float value = 2;
    const auto draw = [&](ui::Frame &frame) {
        const ui::Rect before = frame.cover(panel);
        ui::slider(frame, rect, "SPEED", value, {0, 10, 0.5f}, "test.speed");
        frame.cover(before);
    };

    screen.device.touch_down(1, {150, rect.center().y});
    screen.frame(draw);
    screen.device.touch_move(1, {180, rect.center().y});
    screen.frame(draw);
    screen.device.touch_up(1);
    screen.frame(draw);
    CHECK(value == 2);

    screen.device.touch_down(2, {50, rect.center().y});
    screen.frame(draw);
    CHECK(value == 2.5f);
    screen.device.touch_move(2, {150, rect.center().y});
    screen.frame(draw);
    CHECK(value == 7.5f);
}

TEST_CASE(
    "a finger dragged from one slider over another and lifted there moves only the first, in either order") {
    for (const bool first_drawn : {true, false}) {
        CAPTURE(first_drawn);
        Screen screen;
        constexpr ui::Rect held{{0, 0}, {100, 16}}, passed{{0, 60}, {100, 16}};
        float value = 0, other = 0.25f;
        const auto draw = [&](ui::Frame &frame) {
            if (first_drawn)
                ui::slider(frame, held, "HELD", value, {0, 1, 0}, "test.held");
            ui::slider(frame, passed, "PASSED", other, {0, 1, 0}, "test.passed");
            if (!first_drawn)
                ui::slider(frame, held, "HELD", value, {0, 1, 0}, "test.held");
        };

        screen.device.touch_down(1, held.center());
        screen.frame(draw);
        CHECK(value == doctest::Approx(0.5f));
        screen.device.touch_move(1, {80, passed.center().y});
        screen.frame(draw);
        CHECK(value == doctest::Approx(0.8f));
        CHECK(other == 0.25f);
        screen.device.touch_move(1, {30, passed.center().y}).touch_up(1);
        screen.frame(draw);
        CHECK(value == doctest::Approx(0.3f));
        CHECK(other == 0.25f);
        screen.frame(draw);
        CHECK(other == 0.25f);
    }
}

TEST_CASE("a slider follows the finger that went down on it, not an older finger beside it") {
    Screen screen;
    constexpr ui::Rect rect{{100, 50}, {200, 16}};
    float value = 2;
    const auto draw = [&](ui::Frame &frame) {
        ui::slider(frame, rect, "SPEED", value, {0, 10, 0.5f}, "test.speed");
    };

    screen.device.touch_down(1, {rect.left() + 20, rect.bottom() + 80});
    screen.frame(draw);
    CHECK(value == 2);
    screen.device.touch_down(2, {rect.left() + 100, rect.center().y});
    screen.frame(draw);
    CHECK(value == 5);
    screen.device.touch_move(1, {rect.left() + 20, rect.center().y}).touch_move(2, {rect.left() + 160, 0});
    screen.frame(draw);
    CHECK(value == 8);
    screen.device.touch_up(2);
    screen.frame(draw);
    screen.frame(draw);
    CHECK(value == 8);
}

TEST_CASE("a second finger's tap on a button drawn after a slider that a finger holds is not taken") {
    Screen screen;
    constexpr ui::Rect bar{{0, 0}, {100, 16}}, below{{0, 60}, {100, 16}};
    float value = 0;
    bool pressed = false;
    const auto draw = [&](ui::Frame &frame) {
        ui::slider(frame, bar, "S", value, {0, 1, 0}, "test.s");
        pressed |= ui::button(frame, below, "B", "test.b");
    };

    screen.device.touch_down(1, bar.center());
    screen.frame(draw);
    screen.device.touch_tap(2, below.center());
    screen.frame(draw);
    CHECK_FALSE(pressed);
    screen.device.touch_move(1, {70, bar.center().y});
    screen.frame(draw);
    CHECK(value == doctest::Approx(0.7f));
    screen.device.touch_up(1);
    screen.frame(draw);
    screen.device.touch_tap(3, below.center());
    screen.frame(draw);
    CHECK(pressed);
}

TEST_CASE("a slider that a finger holds keeps following it when a second finger goes down on a slider drawn "
          "before it") {
    Screen screen;
    constexpr ui::Rect upper{{0, 0}, {100, 16}}, lower{{0, 60}, {100, 16}};
    float first = 0, second = 0;
    const auto draw = [&](ui::Frame &frame) {
        ui::slider(frame, upper, "UPPER", first, {0, 1, 0}, "test.upper");
        ui::slider(frame, lower, "LOWER", second, {0, 1, 0}, "test.lower");
    };

    screen.device.touch_down(1, {20, lower.center().y});
    screen.frame(draw);
    CHECK(second == doctest::Approx(0.2f));
    screen.device.touch_down(2, {70, upper.center().y});
    screen.frame(draw);
    screen.device.touch_move(1, {90, lower.center().y});
    screen.frame(draw);
    CHECK(second == doctest::Approx(0.9f));
    screen.device.touch_move(1, {40, lower.center().y}).touch_up(1);
    screen.frame(draw);
    CHECK(second == doctest::Approx(0.4f));
}

TEST_CASE("a slider shows as many decimals as its step needs") {
    CHECK(ui::slider_text(0.25f, {0, 1, 0.25f}) == "0.25");
    CHECK(ui::slider_text(0.125f, {0, 1, 0.125f}) == "0.125");
    CHECK(ui::slider_text(2.5f, {0, 10, 2.5f}) == "2.5");
    CHECK(ui::slider_text(0.3f, {0, 1, 0.1f}) == "0.3");
    CHECK(ui::slider_text(15, {0, 100, 5}) == "15");
    CHECK(ui::slider_text(0.5f, {0, 1, 0}) == "0.50");
}

TEST_CASE("slider_value clamps to the range and snaps to the steps counted from its minimum") {
    INFO("steps of 0.25 from 0.1: 0.1, 0.35, 0.6, 0.85");
    CHECK(ui::slider_value(0.3f, {0.1f, 1, 0.25f}) == doctest::Approx(0.35f));
    CHECK(ui::slider_value(0.7f, {0.1f, 1, 0.25f}) == doctest::Approx(0.6f));
    CHECK(ui::slider_value(-3, {0.1f, 1, 0.25f}) == doctest::Approx(0.1f));
    CHECK(ui::slider_value(5, {0, 1, 0.05f}) == 1.0f);
    INFO("without steps only the clamp applies");
    CHECK(ui::slider_value(0.123f, {0, 1, 0}) == doctest::Approx(0.123f));
    CHECK(ui::slider_value(-0.5f, {0, 1, 0}) == 0.0f);
}

TEST_CASE("a list selects by click and by keys, and keeps the selection in view") {
    Screen screen;
    std::vector<std::string> items;
    for (int i = 0; i < 20; ++i)
        items.push_back("ITEM " + std::to_string(i));
    const ui::Rect rect{{10, 10}, {120, 5 * theme.metrics.row_height + 9}};
    ui::ListState state;
    bool changed = false;
    std::size_t shown = 0;
    ui::Rect row_rect{};
    std::size_t row_to_find = 0;
    const auto draw = [&](ui::Frame &frame) {
        changed = ui::list(frame, rect, items, state, "test.list");
        shown = ui::visible_rows(frame, rect);
        row_rect = ui::list_row(frame, rect, state, row_to_find);
    };
    screen.frame(draw);
    CHECK(shown == 5);
    CHECK_FALSE(state.focused);

    screen.device.tap(Key::down);
    screen.frame(draw);
    CHECK(state.selected == 0);
    row_to_find = 3;
    screen.frame(draw);
    screen.device.move_to(row_rect.center()).click();
    screen.frame(draw);
    CHECK(changed);
    CHECK(state.selected == 3);
    CHECK(state.focused);

    for (int i = 0; i < 4; ++i) {
        screen.device.tap(Key::down);
        screen.frame(draw);
    }
    CHECK(state.selected == 7);
    CHECK(state.scroll == 3);
    row_to_find = 7;
    screen.frame(draw);
    CHECK(row_rect.size.y > 0);
    CHECK(row_rect.bottom() <= rect.bottom());
    for (int i = 0; i < 5; ++i) {
        screen.device.tap(Key::up);
        screen.frame(draw);
    }
    CHECK(state.selected == 2);
    CHECK(state.scroll == 2);
    for (int i = 0; i < 30; ++i) {
        screen.device.tap(Key::down);
        screen.frame(draw);
    }
    CHECK(state.selected == 19);
    CHECK(state.scroll == 15);

    screen.device.move_to({300, 300}).click();
    screen.frame(draw);
    screen.device.tap(Key::up);
    screen.frame(draw);
    CHECK_FALSE(state.focused);
    CHECK(state.selected == 19);
}

TEST_CASE("the wheel scrolls a list within its items and leaves the selection") {
    Screen screen;
    const std::vector<std::string> items(12, "ROW");
    const ui::Rect rect{{0, 0}, {100, 4 * theme.metrics.row_height}};
    ui::ListState state{.selected = 1};
    const auto draw = [&](ui::Frame &frame) { ui::list(frame, rect, items, state, "test.list"); };
    screen.device.move_to(rect.center()).scroll(-3);
    screen.frame(draw);
    CHECK(state.scroll == 3);
    screen.device.scroll(-100);
    screen.frame(draw);
    CHECK(state.scroll == 8);
    screen.device.scroll(2.4f);
    screen.frame(draw);
    CHECK(state.scroll == 6);
    screen.device.scroll(100);
    screen.frame(draw);
    CHECK(state.scroll == 0);
    CHECK(state.selected == 1);
    screen.device.move_to({200, 10}).scroll(-3);
    screen.frame(draw);
    CHECK(state.scroll == 0);

    const std::vector<std::string> few(3, "ROW");
    state = {.selected = 9, .scroll = 6};
    screen.frame([&](ui::Frame &frame) { CHECK(ui::list(frame, rect, few, state, "test.list")); });
    CHECK(state.selected == 2);
    CHECK(state.scroll == 0);
}

TEST_CASE("a finger dragged over a list scrolls it by whole rows, and a tap selects a row") {
    Screen screen;
    const std::vector<std::string> items(12, "ROW");
    const float row = theme.metrics.row_height;
    const ui::Rect rect{{0, 0}, {100, 4 * row}};
    ui::ListState state{.selected = 0};
    const auto draw = [&](ui::Frame &frame) { ui::list(frame, rect, items, state, "test.list"); };
    const Vec2 start{50, 3.5f * row};
    screen.device.touch_down(1, start);
    screen.frame(draw);
    CHECK(state.scroll == 0);
    screen.device.touch_move(1, start - Vec2{0, 1.5f * row});
    screen.frame(draw);
    CHECK(state.scroll == 1);
    CHECK(state.selected == 0);
    screen.device.touch_move(1, start - Vec2{0, 2.f * row});
    screen.frame(draw);
    CHECK(state.scroll == 2);
    screen.device.touch_move(1, {50, 3.9f * row});
    screen.frame(draw);
    CHECK(state.scroll == 0);
    screen.device.touch_up(1);
    screen.frame(draw);
    CHECK(state.selected == 0);
    screen.device.touch_tap(2, {50, 2.5f * row});
    screen.frame(draw);
    CHECK(state.selected == 2);
    CHECK(state.focused);
}

TEST_CASE("a list with two lines per row selects, scrolls and drags by whole items") {
    Screen screen;
    const std::vector<std::string> items(12, "RUN\nSEED");
    const float row =
        theme.metrics.row_height + ui::text_height(theme, ui::TextRole::body) + theme.metrics.gap;
    const ui::Rect rect{{0, 0}, {100, 4 * row}};
    ui::ListState state;
    const auto draw = [&](ui::Frame &frame) {
        ui::list(frame, rect, items, state, "test.list", 2);
        CHECK(ui::visible_rows(frame, rect, 2) == 4);
        CHECK(ui::visible_rows(frame, rect) > 4);
        const auto first = static_cast<std::size_t>(state.scroll);
        CHECK(ui::list_row(frame, rect, state, first + 1, 2) == ui::Rect{{0, row}, {100, row}});
        CHECK(ui::list_row(frame, rect, state, first + 4, 2).size.y == 0);
        CHECK(ui::list_row(frame, rect, state, first, 0) == ui::list_row(frame, rect, state, first));
    };
    for (const float line : {0.25f, 0.75f}) {
        CAPTURE(line);
        state = {};
        screen.device.move_to({50, (2 + line) * row}).click();
        screen.frame(draw);
        CHECK(state.selected == 2);
    }
    for (int press = 0; press < 20; ++press) {
        screen.device.tap(Key::down);
        screen.frame(draw);
    }
    CHECK(state.selected == 11);
    CHECK(state.scroll == 8);
    screen.device.scroll(100);
    screen.frame(draw);
    CHECK(state.scroll == 0);
    screen.device.touch_down(1, {50, 3.5f * row});
    screen.frame(draw);
    screen.device.touch_move(1, {50, 1.5f * row});
    screen.frame(draw);
    CHECK(state.scroll == 2);
}

TEST_CASE("the wheel does not scroll a list while another control is held") {
    for (const std::size_t lines : {std::size_t{1}, std::size_t{2}}) {
        CAPTURE(lines);
        Screen screen;
        const std::vector<std::string> items(12, "RUN\nSEED");
        const ui::Rect rect{{0, 0}, {100, 60}}, run{{0, 80}, {100, 20}};
        ui::ListState state;
        const auto draw = [&](ui::Frame &frame) {
            ui::list(frame, rect, items, state, "test.list", lines);
            ui::button(frame, run, "RUN", "test.run");
        };
        screen.device.move_to(run.center()).press_button(MouseButton::left);
        screen.frame(draw);
        screen.device.move_to(rect.center()).scroll(-3);
        screen.frame(draw);
        CHECK(state.scroll == 0);
        screen.device.release_button(MouseButton::left);
        screen.frame(draw);
        screen.device.scroll(-3);
        screen.frame(draw);
        CHECK(state.scroll == 3);
    }
}

TEST_CASE("each further line of a list row adds one line of text and a gap, at every scale") {
    for (const float scale : {1.f, 1.5f, 2.f}) {
        CAPTURE(scale);
        Screen screen;
        screen.scale = scale;
        screen.frame([&](ui::Frame &frame) {
            const ui::ListState state{.scroll = 5};
            const float line = (ui::text_height(theme, ui::TextRole::body) + theme.metrics.gap) * scale;
            for (const auto lines : std::vector<std::size_t>{1, 2, 3, 5}) {
                CAPTURE(lines);
                const float row = theme.metrics.row_height * scale + static_cast<float>(lines - 1) * line;
                const ui::Rect rect{{10, 30}, {100, 3 * row}};
                CHECK(ui::visible_rows(frame, rect, lines) == 3);
                CHECK(ui::visible_rows(frame, {rect.corner, {100, 3 * row - 1}}, lines) == 2);
                CHECK(ui::visible_rows(frame, {rect.corner, {100, row / 2}}, lines) == 1);
                for (const auto shown : std::vector<std::size_t>{0, 1, 2}) {
                    const ui::Rect at = ui::list_row(frame, rect, state, 5 + shown, lines);
                    CHECK(at.left() == 10);
                    CHECK(at.size.x == 100);
                    CHECK(at.top() == doctest::Approx(30 + static_cast<float>(shown) * row));
                    CHECK(at.size.y == doctest::Approx(row));
                }
                CHECK(ui::list_row(frame, rect, state, 4, lines).size.y == 0);
                CHECK(ui::list_row(frame, rect, state, 8, lines).size.y == 0);
            }
            const ui::Rect rect{{10, 30}, {100, 200}};
            CHECK(ui::visible_rows(frame, rect, 0) == ui::visible_rows(frame, rect));
        });
    }
}

TEST_CASE("a two-line list with room for part of a row selects only the whole rows it shows") {
    Screen screen;
    const std::vector<std::string> items{"ONE", "TWO\nSEED", "", "FOUR\nSEED\nCUT", "FIVE"};
    const float row =
        theme.metrics.row_height + ui::text_height(theme, ui::TextRole::body) + theme.metrics.gap;
    const ui::Rect rect{{0, 0}, {100, 2.5f * row}};
    ui::ListState state{.selected = 1};
    bool changed = false;
    const auto draw = [&](ui::Frame &frame) {
        changed = ui::list(frame, rect, items, state, "test.list", 2);
    };

    screen.device.move_to({50, 2.25f * row}).click();
    screen.frame(draw);
    CHECK_FALSE(changed);
    CHECK(state.selected == 1);

    screen.device.move_to({50, 0.9f * row}).click();
    screen.frame(draw);
    CHECK(changed);
    CHECK(state.selected == 0);

    screen.device.scroll(-100);
    screen.frame(draw);
    CHECK(state.scroll == 3);
    CHECK(state.selected == 0);
    screen.device.touch_tap(1, {50, 1.9f * row});
    screen.frame(draw);
    CHECK(changed);
    CHECK(state.selected == 4);
}

TEST_CASE("a finger scrolls a two-line list only once it has moved a whole two-line row") {
    Screen screen;
    const std::vector<std::string> items(12, "RUN\nSEED");
    const float row =
        theme.metrics.row_height + ui::text_height(theme, ui::TextRole::body) + theme.metrics.gap;
    const ui::Rect rect{{0, 0}, {100, 4 * row}};
    const Vec2 start{50, 3.5f * row};
    ui::ListState state;
    const auto draw = [&](ui::Frame &frame) { ui::list(frame, rect, items, state, "test.list", 2); };
    screen.device.touch_down(1, start);
    screen.frame(draw);
    screen.device.touch_move(1, start - Vec2{0, 0.9f * row});
    screen.frame(draw);
    CHECK(state.scroll == 0);
    screen.device.touch_move(1, start - Vec2{0, 1.1f * row});
    screen.frame(draw);
    CHECK(state.scroll == 1);
    screen.device.touch_move(1, start - Vec2{0, 2.9f * row});
    screen.frame(draw);
    CHECK(state.scroll == 2);
}

TEST_CASE("every widget registers its rectangle and card in drawing order") {
    SyntheticInput device;
    const Input input = device.next_frame();
    ui::FrameState state;
    ui::Frame frame(input, theme, 2, state);
    const ui::Rect outer{{0, 0}, {300, 200}};
    const ui::Rect inside = ui::panel(frame, outer, "LAYERS", "test.panel");
    const auto parts = ui::rows(inside, std::vector<float>{20, 20, ui::fill}, 4);
    ui::button(frame, parts[0], "RUN", "test.run");
    float value = 0;
    ui::slider(frame, parts[1], "SPEED", value, {}, "");
    ui::ListState list_state;
    const std::vector<std::string> items{"A", "B"};
    ui::list(frame, parts[2], items, list_state, "test.list");

    const std::vector<ui::ExplainEntry> expected{
        {outer, "test.panel"}, {parts[0], "test.run"}, {parts[1], ""}, {parts[2], "test.list"}};
    CHECK(frame.explained().entries() == expected);
    const float padding = theme.metrics.padding * 2, title = theme.metrics.row_height * 2;
    CHECK(inside == ui::Rect{{padding, title + padding}, {300 - 2 * padding, 200 - title - 2 * padding}});
    CHECK(ui::panel(frame, outer, "", "test.panel") == ui::inset(outer, padding));
}

namespace {
bool whole_utf8(std::string_view text) {
    std::size_t at = 0;
    while (at < text.size()) {
        const auto lead = static_cast<unsigned char>(text[at]);
        const std::size_t length = lead < 0x80u              ? 1
                                   : (lead & 0xe0u) == 0xc0u ? 2
                                   : (lead & 0xf0u) == 0xe0u ? 3
                                   : (lead & 0xf8u) == 0xf0u ? 4
                                                             : 0;
        if (length == 0 || at + length > text.size())
            return false;
        for (std::size_t i = 1; i < length; ++i)
            if ((static_cast<unsigned char>(text[at + i]) & 0xc0u) != 0x80u)
                return false;
        at += length;
    }
    return true;
}

constexpr ui::Rect field_rect{{20, 60}, {200, 16}};
}

TEST_CASE("a text field takes keys after a press on it and edits by whole code points") {
    Screen screen;
    ui::TextFieldState state;
    ui::TextFieldEvent event{};
    const auto draw = [&](ui::Frame &frame) {
        event = ui::text_field(frame, field_rect, "name", state, "test.field");
    };

    screen.device.type("x");
    screen.frame(draw);
    CHECK(state.text.empty());
    CHECK(event == ui::TextFieldEvent::none);

    screen.device.move_to(field_rect.center()).click();
    screen.frame(draw);
    CHECK(state.focused);
    screen.device.type("h\xc3\xa9\xe2\x82\xac\xf0\x9f\x98\x80");
    screen.frame(draw);
    CHECK(event == ui::TextFieldEvent::changed);
    CHECK(state.text == "h\xc3\xa9\xe2\x82\xac\xf0\x9f\x98\x80");
    CHECK(state.caret == state.text.size());

    screen.device.tap(Key::backspace);
    screen.frame(draw);
    CHECK(state.text == "h\xc3\xa9\xe2\x82\xac");
    screen.device.tap(Key::backspace);
    screen.frame(draw);
    CHECK(state.text == "h\xc3\xa9");

    screen.device.tap(Key::left);
    screen.frame(draw);
    CHECK(state.caret == 1);
    screen.device.type("a");
    screen.frame(draw);
    CHECK(state.text == "ha\xc3\xa9");
    screen.device.tap(Key::right);
    screen.frame(draw);
    CHECK(state.caret == state.text.size());

    screen.device.type("\xff\xc3\t!");
    screen.frame(draw);
    CHECK(state.text == "ha\xc3\xa9!");
    CHECK(whole_utf8(state.text));

    screen.device.move_to({5, 5}).click();
    screen.frame(draw);
    CHECK_FALSE(state.focused);
    screen.device.type("z");
    screen.frame(draw);
    CHECK(state.text == "ha\xc3\xa9!");
}

TEST_CASE("a text field caps its length in code points and never splits one") {
    Screen screen;
    ui::TextFieldState state;
    state.max_length = 5;
    state.focused = true;
    const auto draw = [&](ui::Frame &frame) { ui::text_field(frame, field_rect, "", state, "test.field"); };
    for (int i = 0; i < 4; ++i) {
        screen.device.type("\xc3\xa9\xf0\x9f\x98\x80");
        screen.frame(draw);
        CHECK(whole_utf8(state.text));
    }
    CHECK(state.text == "\xc3\xa9\xf0\x9f\x98\x80\xc3\xa9\xf0\x9f\x98\x80\xc3\xa9");
    state.caret = 1;
    screen.device.type("x");
    screen.frame(draw);
    CHECK(state.text.size() == 14);
    CHECK(state.caret == 0);
    screen.device.tap(Key::backspace);
    screen.frame(draw);
    CHECK(whole_utf8(state.text));
    CHECK(state.text.size() == 14);
}

TEST_CASE("Enter submits a text field and Escape cancels it, both letting go of the keys") {
    Screen screen;
    ui::TextFieldState state{.text = "seed", .caret = 4, .max_length = 64, .focused = true};
    ui::TextFieldEvent event{};
    const auto draw = [&](ui::Frame &frame) {
        event = ui::text_field(frame, field_rect, "", state, "test.field");
    };
    screen.device.tap(Key::enter);
    screen.frame(draw);
    CHECK(event == ui::TextFieldEvent::submitted);
    CHECK_FALSE(state.focused);
    state.focused = true;
    screen.device.tap(Key::escape);
    screen.frame(draw);
    CHECK(event == ui::TextFieldEvent::cancelled);
    CHECK_FALSE(state.focused);
    CHECK(state.text == "seed");
}

TEST_CASE("a press on a text field puts the caret at the nearest boundary") {
    Screen screen;
    ui::TextFieldState state{.text = "abcdef", .caret = 0, .max_length = 64, .focused = false};
    const auto draw = [&](ui::Frame &frame) { ui::text_field(frame, field_rect, "", state, "test.field"); };
    const float padding = theme.metrics.padding;
    screen.device.move_to({field_rect.left() + padding + 1, field_rect.center().y}).click();
    screen.frame(draw);
    CHECK(state.caret == 0);
    screen.device.move_to({field_rect.right() - 2, field_rect.center().y}).click();
    screen.frame(draw);
    CHECK(state.caret == 6);
}

TEST_CASE("a card wraps its text by width at spaces, and inside a word only when it must") {
    const std::string text = "Where each agent goes, and how fast it gets there.";
    const auto wide = ui::wrap_text(theme, ui::TextRole::body, text, 1000);
    CHECK(wide == std::vector<std::string>{text});
    const float width = 80;
    const auto lines = ui::wrap_text(theme, ui::TextRole::body, text, width);
    CHECK(lines.size() > 1);
    std::string joined;
    for (const auto &line : lines) {
        CHECK(ui::text_width(theme, ui::TextRole::body, line) <= width);
        joined += (joined.empty() ? "" : " ") + line;
    }
    CHECK(joined == text);

    const std::string word = "\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9";
    const auto pieces = ui::wrap_text(theme, ui::TextRole::body, word, 12);
    CHECK(pieces.size() > 1);
    std::string rejoined;
    for (const auto &piece : pieces) {
        CHECK(whole_utf8(piece));
        CHECK_FALSE(piece.empty());
        rejoined += piece;
    }
    CHECK(rejoined == word);

    CHECK(ui::wrap_text(theme, ui::TextRole::body, "a\n\nb", 100) == std::vector<std::string>{"a", "", "b"});
    CHECK(ui::wrap_text(theme, ui::TextRole::body, "", 100).empty());

    const auto indented = ui::wrap_text(theme, ui::TextRole::body, "Keys:\n  " + text, width);
    REQUIRE(indented.size() > 2);
    CHECK(indented[0] == "Keys:");
    std::string unindented;
    for (std::size_t i = 1; i < indented.size(); ++i) {
        CHECK(indented[i].starts_with("  "));
        CHECK(indented[i][2] != ' ');
        CHECK(ui::text_width(theme, ui::TextRole::body, indented[i]) <= width);
        unindented += (unindented.empty() ? "" : " ") + indented[i].substr(2);
    }
    CHECK(unindented == text);
    const auto cut = ui::wrap_text(theme, ui::TextRole::body, "  " + word, 24);
    REQUIRE(cut.size() > 1);
    std::string recut;
    for (const auto &piece : cut) {
        REQUIRE(piece.starts_with("  "));
        CHECK(piece.size() > 2);
        CHECK(whole_utf8(piece.substr(2)));
        CHECK(ui::text_width(theme, ui::TextRole::body, piece) <= 24);
        recut += piece.substr(2);
    }
    CHECK(recut == word);
    CHECK(ui::wrap_text(theme, ui::TextRole::body, "a\n   \nb", 100) ==
          std::vector<std::string>{"a", "", "b"});
    CHECK(ui::wrap_text(theme, ui::TextRole::body, "            ab", 12).front().front() != ' ');
    ui::Theme pixel = theme;
    pixel.font = ui::FontStyle::pixel;
    const std::string wide_letter = "\xc3\xa9\xc3\xa9";
    for (const auto &line : ui::wrap_text(pixel, ui::TextRole::body, "  " + wide_letter, 20))
        CHECK(ui::text_width(pixel, ui::TextRole::body, line) <= 20);

    Screen screen;
    screen.frame([&](ui::Frame &frame) {
        CHECK(ui::card_height(frame, 100, "Velocity", text) > ui::card_height(frame, 400, "Velocity", text));
        const ui::Rect rect{{0, 0}, {100, ui::card_height(frame, 100, "Velocity", text)}};
        ui::card(frame, rect, "Velocity", text, "test.card");
        CHECK(frame.explained().entries() == std::vector<ui::ExplainEntry>{{rect, "test.card"}});
    });
}

TEST_CASE("a legend folds by its title, turns rows over and says why a row draws nothing") {
    Screen screen;
    std::vector<ui::LegendRow> rows{
        {theme.colors.categories[0], "VELOCITY", "test.velocity", true, ""},
        {theme.colors.categories[1], "ROUTES", "test.routes", true, "no agent has a route"}};
    ui::LegendState state;
    const ui::Rect rect{{10, 10}, {200, 100}};
    bool changed = false;
    std::vector<ui::ExplainEntry> registered;
    const auto draw = [&](ui::Frame &frame) {
        changed = ui::legend(frame, rect, "LAYERS", rows, state, "test.legend");
        registered = frame.explained().entries();
    };

    CHECK(ui::legend_note(rows[0]).empty());
    CHECK(ui::legend_note(rows[1]) == "nothing to draw: no agent has a route");

    screen.frame(draw);
    ui::Rect second{};
    screen.frame([&](ui::Frame &frame) {
        draw(frame);
        second = ui::legend_row(frame, rect, state, 1);
        CHECK(ui::legend_height(frame, rows.size(), state) == 3 * theme.metrics.row_height);
    });
    CHECK(registered == std::vector<ui::ExplainEntry>{
                            {rect, "test.legend"},
                            {ui::Rect{{10, 10 + theme.metrics.row_height}, {200, theme.metrics.row_height}},
                             "test.velocity"},
                            {second, "test.routes"}});

    screen.device.move_to(second.center()).click();
    screen.frame(draw);
    CHECK(changed);
    CHECK_FALSE(rows[1].on);
    CHECK(rows[0].on);

    screen.device.move_to({rect.left() + 50, rect.top() + 5}).click();
    screen.frame(draw);
    CHECK_FALSE(state.open);
    screen.device.move_to(second.center()).click();
    screen.frame([&](ui::Frame &frame) {
        draw(frame);
        CHECK(ui::legend_row(frame, rect, state, 1).size.y == 0);
        CHECK(ui::legend_height(frame, rows.size(), state) == theme.metrics.row_height);
    });
    CHECK_FALSE(changed);
    CHECK_FALSE(rows[1].on);
    CHECK(registered == std::vector<ui::ExplainEntry>{{rect, "test.legend"}});
}

TEST_CASE("a named bar shows its label, value and unit") {
    CHECK(ui::named_bar_text("ALIVE", 42, "agents") == "ALIVE 42 agents");
    CHECK(ui::named_bar_text("SPEED", 2.4f, "") == "SPEED 2.4");
    CHECK(ui::named_bar_text("", 3, "m") == "3 m");
    CHECK(ui::named_bar_text("ALIVE", 41.96f, "") == "ALIVE 42");
    CHECK(ui::named_bar_text("ALIVE", -0.00001f, "") == "ALIVE 0");
    Screen screen;
    screen.frame([&](ui::Frame &frame) {
        ui::named_bar(frame, run_rect, "ALIVE", 42, 100, "agents", theme.colors.accent, "test.bar");
        CHECK(frame.explained().entries() == std::vector<ui::ExplainEntry>{{run_rect, "test.bar"}});
    });
}

TEST_CASE("an object tag keeps its size at any camera zoom and stands above the object") {
    Screen screen;
    screen.scale = 2;
    screen.frame([&](ui::Frame &frame) {
        kinetra::Camera2D camera;
        const Vec2 point{3, 4};
        camera.pixels_per_unit = 0.5f;
        const ui::Rect far = ui::tag_rect(frame, camera, point, 1, "SEEKING");
        camera.pixels_per_unit = 500;
        const ui::Rect near = ui::tag(frame, camera, point, 1, "SEEKING", theme.colors.on, "test.tag");
        CHECK(near.size == far.size);
        CHECK(near.size.y > ui::text_height(theme, ui::TextRole::small) * 2);
        CHECK(near.size.x > ui::text_width(theme, ui::TextRole::small, "SEEKING") * 2);
        const Vec2 at = camera.world_to_screen(point);
        CHECK(near.center().x == doctest::Approx(at.x));
        CHECK(near.bottom() < at.y - 1 * camera.pixels_per_unit);
        CHECK(frame.explained().entries() == std::vector<ui::ExplainEntry>{{near, "test.tag"}});
    });
}

TEST_CASE("a focused list and text field answer their actions, and no other key") {
    const std::vector<std::string> items{"A", "B", "C", "D", "E"};
    const ui::Rect list_rect{{10, 10}, {120, 5 * theme.metrics.row_height}};
    for (std::size_t k = 0; k < static_cast<std::size_t>(Key::count); ++k) {
        const auto key = static_cast<Key>(k);
        Screen screen;
        screen.device.tap(key);
        const Input input = screen.device.next_frame();
        const kinetra::Actions<> actions = kinetra::ui_actions(input);
        const auto started = [&](kinetra::UiAction action) { return actions[action].started; };

        ui::ListState list;
        list.focused = true;
        list.selected = 2;
        ui::TextFieldState field{.text = "ab", .caret = 1, .focused = true};
        ui::TextFieldEvent event{};
        {
            ui::Frame frame(input, theme, 1, screen.state);
            ui::list(frame, list_rect, items, list, "test.list");
            event = ui::text_field(frame, field_rect, "name", field, "test.field");
        }
        const std::size_t selected = started(kinetra::UiAction::down) ? 3
                                     : started(kinetra::UiAction::up) ? 1
                                                                      : 2;
        CHECK_MESSAGE(list.selected == selected, "key ", k);
        CHECK_MESSAGE((field.text == "b") == started(kinetra::UiAction::erase), "key ", k);
        const std::size_t caret = started(kinetra::UiAction::erase) || started(kinetra::UiAction::left) ? 0
                                  : started(kinetra::UiAction::right)                                   ? 2
                                                                                                        : 1;
        CHECK_MESSAGE(field.caret == caret, "key ", k);
        CHECK_MESSAGE((event == ui::TextFieldEvent::cancelled) == started(kinetra::UiAction::back), "key ",
                      k);
    }
}

namespace {
constexpr ui::Rect map_rect{{400, 100}, {200, 100}};
constexpr kinetra::Aabb map_world{{-100, -20}, {100, 80}};
}

TEST_CASE("a minimap fits its world with the aspect kept, centered, and maps back") {
    Screen screen;
    screen.frame([&](ui::Frame &frame) {
        constexpr ui::Rect square{{0, 0}, {120, 120}};
        const auto fit = ui::minimap_fit(frame, square, map_world);
        CHECK(fit.inner.size.x < square.size.x);
        CHECK(fit.pixels_per_unit == doctest::Approx(fit.inner.size.x / 200));
        CHECK(fit.to_screen(map_world.center()).x == doctest::Approx(square.center().x));
        CHECK(fit.to_screen(map_world.center()).y == doctest::Approx(square.center().y));
        CHECK(fit.to_screen(Vec2{0, 80}).y < fit.to_screen(Vec2{0, -20}).y);
        CHECK(fit.to_screen(Vec2{-100, 0}).x == doctest::Approx(fit.inner.left()));
        for (const Vec2 point : {Vec2{-100, -20}, Vec2{37, 12.5f}, Vec2{100, 80}}) {
            const auto back = fit.to_world(fit.to_screen(point));
            CHECK(back.x == doctest::Approx(point.x));
            CHECK(back.y == doctest::Approx(point.y));
        }
        const auto box = fit.to_screen(kinetra::Aabb{{0, 0}, {10, 20}});
        CHECK(box.size.x == doctest::Approx(10 * fit.pixels_per_unit));
        CHECK(box.top() == doctest::Approx(fit.to_screen(Vec2{0, 20}).y));
        const auto point = ui::minimap_fit(frame, square, {{5, 5}, {5, 5}});
        CHECK(point.pixels_per_unit == 1);
        CHECK(point.to_screen(Vec2{5, 5}).x == doctest::Approx(square.center().x));
        const auto line = ui::minimap_fit(frame, square, {{0, 5}, {0, 25}});
        CHECK(line.pixels_per_unit == doctest::Approx(line.inner.size.y / 20));
    });
}

TEST_CASE("a minimap shows a thing on every edge of its world, and nothing beyond") {
    Screen screen;
    screen.frame([&](ui::Frame &frame) {
        const auto fit = ui::minimap_fit(frame, map_rect, map_world);
        for (const Vec2 edge : {Vec2{-100, 30}, Vec2{100, 30}, Vec2{0, -20}, Vec2{0, 80}, Vec2{100, -20}}) {
            CAPTURE(edge.x);
            CAPTURE(edge.y);
            CHECK(fit.shows(fit.to_screen(edge)));
        }
        CHECK(fit.to_screen(Vec2{0, -20}).y == doctest::Approx(fit.inner.bottom()));
        CHECK_FALSE(fit.shows(fit.to_screen(Vec2{0, 81})));
        CHECK_FALSE(fit.shows(fit.to_screen(Vec2{0, -21})));
        const auto flat = ui::minimap_fit(frame, {{0, 0}, {4, 100}}, map_world);
        CHECK(flat.pixels_per_unit > 0);
        CHECK(flat.pixels_per_unit < 1e-3f);
    });
}

TEST_CASE("a minimap of an invalid world takes no press") {
    Screen screen;
    std::optional<Vec2> target;
    const kinetra::Aabb empty{{1, 1}, {-1, -1}};
    screen.device.move_to(map_rect.center()).press_button(MouseButton::left);
    screen.frame([&](ui::Frame &frame) {
        target = ui::minimap(frame, map_rect, {.world = empty}, "test.map");
        CHECK(ui::minimap_fit(frame, map_rect, empty).pixels_per_unit == 1);
    });
    CHECK_FALSE(target);
}

TEST_CASE("a press on a minimap returns its world point, a drag keeps returning it, clamped") {
    Screen screen;
    std::optional<Vec2> target;
    const auto draw = [&](ui::Frame &frame) {
        target = ui::minimap(frame, map_rect, {.world = map_world}, "test.map");
        CHECK(frame.explained().entries() == std::vector<ui::ExplainEntry>{{map_rect, "test.map"}});
    };
    std::optional<ui::MinimapFit> fit;
    screen.frame([&](ui::Frame &frame) { fit = ui::minimap_fit(frame, map_rect, map_world); });

    screen.frame(draw);
    CHECK_FALSE(target);
    screen.device.move_to(fit->to_screen(Vec2{50, 30})).press_button(MouseButton::left);
    screen.frame(draw);
    REQUIRE(target);
    CHECK(target->x == doctest::Approx(50));
    CHECK(target->y == doctest::Approx(30));
    screen.device.move_to({map_rect.right() + 300, map_rect.top() - 200});
    screen.frame(draw);
    REQUIRE(target);
    CHECK(target->x == doctest::Approx(100));
    CHECK(target->y == doctest::Approx(80));
    screen.device.release_button(MouseButton::left);
    screen.frame(draw);
    CHECK_FALSE(target);
}

TEST_CASE("a press beside a minimap, dragged onto it, moves nothing") {
    Screen screen;
    std::optional<Vec2> target;
    const auto draw = [&](ui::Frame &frame) {
        target = ui::minimap(frame, map_rect, {.world = map_world}, "test.map");
    };
    screen.device.move_to({map_rect.left() - 20, map_rect.center().y}).press_button(MouseButton::left);
    screen.frame(draw);
    CHECK_FALSE(target);
    screen.device.move_to(map_rect.center());
    screen.frame(draw);
    CHECK_FALSE(target);
}

namespace {
float followed(ui::FrameState &state, const ui::Theme &look, float target) {
    SyntheticInput device;
    const Input none = device.next_frame();
    ui::Frame frame(none, look, 1, state);
    return frame.follow(7, target, 0.1);
}
}

TEST_CASE("a followed value shows its target until the frame state is advanced, then moves toward it") {
    ui::FrameState state;
    CHECK(followed(state, theme, 0.2f) == 0.2f);
    CHECK(followed(state, theme, 0.9f) == 0.9f);
    CHECK_MESSAGE(state.followed.empty(), "an unadvanced state keeps no followers");
    state.advance(0.016);
    CHECK_MESSAGE(followed(state, theme, 0.2f) == 0.2f, "a new value starts at its target");
    float last = 0.2f;
    for (int frame = 0; frame < 4; ++frame) {
        state.advance(0.016);
        const float now = followed(state, theme, 0.9f);
        CHECK(now > last);
        CHECK(now < 0.9f);
        last = now;
    }
    for (int frame = 0; frame < 200; ++frame) {
        state.advance(0.016);
        last = followed(state, theme, 0.9f);
    }
    CHECK(last == doctest::Approx(0.9f));
}

TEST_CASE("a followed value moves alike at any frame rate, once per advance, and snaps in calm mode") {
    ui::FrameState fast, slow, twice;
    for (ui::FrameState *state : {&fast, &slow, &twice}) {
        state->advance(0.01);
        followed(*state, theme, 0);
    }
    for (int frame = 0; frame < 10; ++frame) {
        fast.advance(0.01);
        followed(fast, theme, 1);
    }
    slow.advance(0.1);
    CHECK(followed(slow, theme, 1) == doctest::Approx(followed(fast, theme, 1)).epsilon(1e-4));
    twice.advance(0.1);
    followed(twice, theme, 1);
    CHECK_MESSAGE(followed(twice, theme, 1) == followed(slow, theme, 1),
                  "a second frame in the same step does not step the follower again");

    ui::FrameState calm;
    const ui::Theme quiet = ui::theme_for({.calm = true}, theme);
    calm.advance(0.01);
    followed(calm, quiet, 0);
    calm.advance(0.01);
    CHECK(followed(calm, quiet, 1) == 1.f);
}

TEST_CASE("a followed value that skips a frame is forgotten and starts again at its target") {
    ui::FrameState state;
    state.advance(0.01);
    followed(state, theme, 0);
    state.advance(0.01);
    CHECK(followed(state, theme, 1) < 1.f);
    state.advance(0.01);
    state.advance(0.01);
    CHECK(state.followed.empty());
    CHECK(followed(state, theme, 1) == 1.f);
}

TEST_CASE("a named bar follows its share of the maximum, so a new maximum moves it too") {
    Screen screen;
    screen.state.advance(0.016);
    screen.frame([&](ui::Frame &frame) {
        ui::named_bar(frame, run_rect, "ALIVE", 42, 100, "agents", theme.colors.accent, "test.bar");
    });
    REQUIRE(screen.state.followed.size() == 1);
    CHECK(screen.state.followed[0].follower.target() == doctest::Approx(0.42f));
    screen.state.advance(0.016);
    screen.frame([&](ui::Frame &frame) {
        ui::named_bar(frame, run_rect, "ALIVE", 42, 200, "agents", theme.colors.accent, "test.bar");
    });
    CHECK(screen.state.followed[0].follower.target() == doctest::Approx(0.21f));
    CHECK(screen.state.followed[0].follower.value() > 0.21f);
}

TEST_CASE("two named bars follow their own values, so a jump of one leaves the other where it is") {
    Screen screen;
    const auto bars = [&](float alive, float food) {
        screen.state.advance(0.016);
        screen.frame([&](ui::Frame &frame) {
            ui::named_bar(frame, run_rect, "ALIVE", alive, 100, "", theme.colors.accent, "test.bar");
            ui::named_bar(frame, run_rect, "FOOD", food, 100, "", theme.colors.accent, "test.bar");
        });
    };
    bars(20, 60);
    REQUIRE(screen.state.followed.size() == 2);
    bars(90, 60);
    REQUIRE(screen.state.followed.size() == 2);
    const auto &alive = screen.state.followed[0].follower;
    const auto &food = screen.state.followed[1].follower;
    CHECK(alive.target() == doctest::Approx(0.9f));
    CHECK(alive.value() < 0.9f);
    CHECK(food.target() == doctest::Approx(0.6f));
    CHECK_MESSAGE(food.value() == doctest::Approx(0.6f), "a bar whose value held still moved");
}
