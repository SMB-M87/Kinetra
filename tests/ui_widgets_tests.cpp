// Window-free tests for the UI kit's widgets (include/kinetra/runtime/ui/frame.h and
// widgets.h): a Frame without a Runtime draws nothing but answers input and registers cards,
// so each case drives the widgets with a SyntheticInput, one Frame per frame.
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <cstddef>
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

/// A device and the state that lasts between frames: what an application keeps.
struct Screen {
    SyntheticInput device;
    ui::FrameState state;
    float scale = 1;

    /// One frame with what the device holds: `draw` calls the widgets on the frame.
    template <typename Draw> void frame(Draw draw) {
        const Input input = device.next_frame();
        ui::Frame frame(input, theme, scale, state);
        draw(frame);
    }
};

constexpr ui::Rect run_rect{{20, 20}, {80, 16}};
} // namespace

TEST_CASE("a click on a button returns true on that frame only, a click beside it never") {
    Screen screen;
    int presses = 0;
    const auto run = [&](ui::Frame &frame) {
        presses += ui::button(frame, run_rect, "RUN", "test.run") ? 1 : 0;
    };

    screen.device.move_to(run_rect.center()).press_button(MouseButton::left);
    screen.frame(run);
    CHECK(presses == 1);
    // Held down for more frames, and then released: no second press.
    screen.frame(run);
    screen.device.release_button(MouseButton::left);
    screen.frame(run);
    CHECK(presses == 1);
    // A quick click within one frame counts too.
    screen.device.click();
    screen.frame(run);
    CHECK(presses == 2);

    // Just past the right edge and the bottom edge: the neighbor's pixels.
    for (const Vec2 beside :
         {Vec2{run_rect.right(), run_rect.center().y}, Vec2{run_rect.center().x, run_rect.bottom()},
          Vec2{run_rect.left() - 1, run_rect.top()}}) {
        screen.device.move_to(beside).click();
        screen.frame(run);
    }
    CHECK(presses == 2);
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

    // A press a third of the way across: 3.33 lands on the step 3.5.
    screen.device.move_to({rect.left() + rect.size.x / 3, rect.center().y}).press_button(MouseButton::left);
    screen.frame(draw);
    CHECK(changed);
    CHECK(value == 3.5f);
    // Dragged beyond either end, also off the bar's rows: clamped.
    screen.device.move_to({rect.right() + 150, rect.bottom() + 40});
    screen.frame(draw);
    CHECK(value == 10);
    screen.device.move_to({rect.left() - 80, rect.top() - 30});
    screen.frame(draw);
    CHECK(value == 0);
    // No change, no report.
    screen.frame(draw);
    CHECK_FALSE(changed);
    // Released: moving the pointer no longer moves it.
    screen.device.release_button(MouseButton::left);
    screen.frame(draw);
    screen.device.move_to(rect.center());
    screen.frame(draw);
    CHECK(value == 0);
    CHECK_FALSE(changed);

    // The wheel: one step per notch, clamped.
    screen.device.scroll(3);
    screen.frame(draw);
    CHECK(value == 1.5f);
    screen.device.scroll(-10);
    screen.frame(draw);
    CHECK(value == 0);
    // A value off its steps is put on one even without input.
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
    // Release and the next press over the button reach one frame: clicked and still down.
    screen.device.release_button(MouseButton::left).move_to(below.center()).press_button(MouseButton::left);
    screen.frame(draw);
    CHECK(pressed);
    CHECK(value == doctest::Approx(0.5f));
}

TEST_CASE("a slider shows as many decimals as its step needs") {
    CHECK(ui::slider_text(0.25f, {0, 1, 0.25f}) == "0.25");
    CHECK(ui::slider_text(0.125f, {0, 1, 0.125f}) == "0.125");
    CHECK(ui::slider_text(2.5f, {0, 10, 2.5f}) == "2.5");
    CHECK(ui::slider_text(0.3f, {0, 1, 0.1f}) == "0.3");
    CHECK(ui::slider_text(15, {0, 100, 5}) == "15");
    CHECK(ui::slider_text(0.5f, {0, 1, 0}) == "0.50");
}

TEST_CASE("a list selects by click and by keys, and keeps the selection in view") {
    Screen screen;
    std::vector<std::string> items;
    for (int i = 0; i < 20; ++i)
        items.push_back("ITEM " + std::to_string(i));
    // Five rows of the theme's 14 pixels, and part of a sixth that is not shown.
    constexpr ui::Rect rect{{10, 10}, {120, 5 * 14 + 9}};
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

    // Keys do nothing until the list is clicked.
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

    // Down past the last row shown scrolls one row at a time.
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
    // Up past the first row shown scrolls back.
    for (int i = 0; i < 5; ++i) {
        screen.device.tap(Key::up);
        screen.frame(draw);
    }
    CHECK(state.selected == 2);
    CHECK(state.scroll == 2);
    // Up at the first item and Down at the last stay there.
    for (int i = 0; i < 30; ++i) {
        screen.device.tap(Key::down);
        screen.frame(draw);
    }
    CHECK(state.selected == 19);
    CHECK(state.scroll == 15);

    // A click elsewhere takes the keys away.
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
    constexpr ui::Rect rect{{0, 0}, {100, 4 * 14}};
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
    // Beside the list the wheel is someone else's.
    screen.device.move_to({200, 10}).scroll(-3);
    screen.frame(draw);
    CHECK(state.scroll == 0);

    // A shorter list moves a selection and a scroll past its end back onto it.
    const std::vector<std::string> few(3, "ROW");
    state = {.selected = 9, .scroll = 6};
    screen.frame([&](ui::Frame &frame) { CHECK(ui::list(frame, rect, few, state, "test.list")); });
    CHECK(state.selected == 2);
    CHECK(state.scroll == 0);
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
    // The panel's content lies below its title row and inside its padding, at scale 2.
    const float padding = theme.metrics.padding * 2, title = theme.metrics.row_height * 2;
    CHECK(inside == ui::Rect{{padding, title + padding}, {300 - 2 * padding, 200 - title - 2 * padding}});
    // Without a title there is no title row.
    CHECK(ui::panel(frame, outer, "", "test.panel") == ui::inset(outer, padding));
}
