// Window-free tests for the UI kit's widgets (include/kinetra/runtime/ui/frame.h and
// widgets.h): a Frame without a Runtime draws nothing but answers input and registers cards,
// so each case drives the widgets with a SyntheticInput, one Frame per frame.
#include <kinetra/runtime/ui/draw.h>
#include <kinetra/runtime/ui/minimap.h>
#include <kinetra/runtime/ui/time_controls.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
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
    // Five rows of the theme's row height, and part of a sixth that is not shown.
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
    screen.device.touch_move(1, start - Vec2{0, 1.5f * row}); // up by a row and a half
    screen.frame(draw);
    CHECK(state.scroll == 1);
    CHECK(state.selected == 0);                              // a drag selects nothing
    screen.device.touch_move(1, start - Vec2{0, 2.f * row}); // the rest of the second row
    screen.frame(draw);
    CHECK(state.scroll == 2);
    screen.device.touch_move(1, {50, 3.9f * row}); // down by 2.4 rows: stops at the first item
    screen.frame(draw);
    CHECK(state.scroll == 0);
    screen.device.touch_up(1);
    screen.frame(draw);
    CHECK(state.selected == 0);
    screen.device.touch_tap(2, {50, 2.5f * row}); // the third row shown
    screen.frame(draw);
    CHECK(state.selected == 2);
    CHECK(state.focused);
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

namespace {
/// Whether `text` is whole, well-formed UTF-8: no code point split or broken.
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
} // namespace

TEST_CASE("a text field takes keys after a press on it and edits by whole code points") {
    Screen screen;
    ui::TextFieldState state;
    ui::TextFieldEvent event{};
    const auto draw = [&](ui::Frame &frame) {
        event = ui::text_field(frame, field_rect, "name", state, "test.field");
    };

    // Without the keys, typing does nothing.
    screen.device.type("x");
    screen.frame(draw);
    CHECK(state.text.empty());
    CHECK(event == ui::TextFieldEvent::none);

    screen.device.move_to(field_rect.center()).click();
    screen.frame(draw);
    CHECK(state.focused);
    screen.device.type("h\xc3\xa9\xe2\x82\xac\xf0\x9f\x98\x80"); // h, é, €, 😀
    screen.frame(draw);
    CHECK(event == ui::TextFieldEvent::changed);
    CHECK(state.text == "h\xc3\xa9\xe2\x82\xac\xf0\x9f\x98\x80");
    CHECK(state.caret == state.text.size());

    // Backspace takes the four bytes of the emoji, then the three of the euro sign.
    screen.device.tap(Key::backspace);
    screen.frame(draw);
    CHECK(state.text == "h\xc3\xa9\xe2\x82\xac");
    screen.device.tap(Key::backspace);
    screen.frame(draw);
    CHECK(state.text == "h\xc3\xa9");

    // Left steps over the two bytes of é; typing goes in before it.
    screen.device.tap(Key::left);
    screen.frame(draw);
    CHECK(state.caret == 1);
    screen.device.type("a");
    screen.frame(draw);
    CHECK(state.text == "ha\xc3\xa9");
    screen.device.tap(Key::right);
    screen.frame(draw);
    CHECK(state.caret == state.text.size());

    // Broken bytes and control characters are dropped.
    screen.device.type("\xff\xc3\t!");
    screen.frame(draw);
    CHECK(state.text == "ha\xc3\xa9!");
    CHECK(whole_utf8(state.text));

    // A press elsewhere lets go of the keys.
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
    // A caret set inside a code point is moved onto its start.
    state.caret = 1;
    screen.device.type("x");
    screen.frame(draw);
    CHECK(state.text.size() == 14); // Full: nothing went in.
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

    // A word wider than a line is cut, at whole code points only.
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

    // Newlines keep their lines; an empty text has none.
    CHECK(ui::wrap_text(theme, ui::TextRole::body, "a\n\nb", 100) == std::vector<std::string>{"a", "", "b"});
    CHECK(ui::wrap_text(theme, ui::TextRole::body, "", 100).empty());

    // A line's leading spaces indent it and every line it wraps into.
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
    // A word cut into pieces keeps the indent on each piece.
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
    // A line of only spaces stays an empty line.
    CHECK(ui::wrap_text(theme, ui::TextRole::body, "a\n   \nb", 100) ==
          std::vector<std::string>{"a", "", "b"});
    // An indent that leaves no room for the first letter is dropped, also for a wide letter.
    CHECK(ui::wrap_text(theme, ui::TextRole::body, "            ab", 12).front().front() != ' ');
    ui::Theme pixel = theme;
    pixel.font = ui::FontStyle::pixel;
    const std::string wide_letter = "\xc3\xa9\xc3\xa9";
    for (const auto &line : ui::wrap_text(pixel, ui::TextRole::body, "  " + wide_letter, 20))
        CHECK(ui::text_width(pixel, ui::TextRole::body, line) <= 20);

    // A narrower card needs more height, and registers its rectangle.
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

    // A press on a row turns it over.
    screen.device.move_to(second.center()).click();
    screen.frame(draw);
    CHECK(changed);
    CHECK_FALSE(rows[1].on);
    CHECK(rows[0].on);

    // A press on the title folds it: no rows are shown or registered, and none can be pressed.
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
        // Readable: the small role's text at the frame's scale, with room around it.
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
/// A world twice as wide as high on a map twice as wide as high, less the map's edge.
constexpr kinetra::Aabb map_world{{-100, -20}, {100, 80}};
} // namespace

TEST_CASE("a minimap fits its world with the aspect kept, centered, and maps back") {
    Screen screen;
    screen.frame([&](ui::Frame &frame) {
        // A wide world on a square map: the width sets the scale, the height is centered.
        constexpr ui::Rect square{{0, 0}, {120, 120}};
        const auto fit = ui::minimap_fit(frame, square, map_world);
        CHECK(fit.inner.size.x < square.size.x);
        CHECK(fit.pixels_per_unit == doctest::Approx(fit.inner.size.x / 200));
        CHECK(fit.to_screen(map_world.center()).x == doctest::Approx(square.center().x));
        CHECK(fit.to_screen(map_world.center()).y == doctest::Approx(square.center().y));
        // Y up in the world is up on the map: the world's top edge has the smaller screen y.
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
        // A world of one point, or of a line, still maps, and onto the map's center.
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
        // The world's height fills the map: its top and bottom edges land on the map's own.
        const auto fit = ui::minimap_fit(frame, map_rect, map_world);
        for (const Vec2 edge : {Vec2{-100, 30}, Vec2{100, 30}, Vec2{0, -20}, Vec2{0, 80}, Vec2{100, -20}}) {
            CAPTURE(edge.x);
            CAPTURE(edge.y);
            CHECK(fit.shows(fit.to_screen(edge)));
        }
        CHECK(fit.to_screen(Vec2{0, -20}).y == doctest::Approx(fit.inner.bottom()));
        CHECK_FALSE(fit.shows(fit.to_screen(Vec2{0, 81})));
        CHECK_FALSE(fit.shows(fit.to_screen(Vec2{0, -21})));
        // A map with no room left on an axis the world spans still maps at a positive scale.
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
    // Dragged beyond the map: the world's edge.
    screen.device.move_to({map_rect.right() + 300, map_rect.top() - 200});
    screen.frame(draw);
    REQUIRE(target);
    CHECK(target->x == doctest::Approx(100));
    CHECK(target->y == doctest::Approx(80));
    // Released: nothing more.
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

TEST_CASE("time controls lay out two squares and the speed button, a gap apart") {
    const ui::Rect rect{{10, 20}, {100, 18}};
    const auto rects = ui::time_button_rects(rect, 4);
    CHECK(rects[0] == ui::Rect{{10, 20}, {18, 18}});
    CHECK(rects[1] == ui::Rect{{32, 20}, {18, 18}});
    CHECK(rects[2] == ui::Rect{{54, 20}, {56, 18}});

    INFO("a narrow rectangle cuts the buttons from the right, down to zero width");
    const auto narrow = ui::time_button_rects({{0, 0}, {30, 18}}, 4);
    CHECK(narrow[0].size.x == 18);
    CHECK(narrow[1] == ui::Rect{{22, 0}, {8, 18}});
    CHECK(narrow[2].size.x == 0);
    CHECK(narrow[2].right() <= 30);
}

TEST_CASE("time controls apply a click or a tap to the TimeControl, once per press") {
    Screen screen;
    kinetra::TimeControl time;
    const ui::Rect rect{{10, 10}, {100, 18}};
    const auto rects = ui::time_button_rects(rect, theme.metrics.gap);
    const ui::TimeControlCards cards{.pause = "test.pause", .step = "test.step", .speed = "test.speed"};
    ui::TimeButton pressed = ui::TimeButton::none;
    std::vector<std::string> explained;
    const auto controls = [&](ui::Frame &frame) {
        pressed = ui::time_controls(frame, rect, time, cards);
        explained.clear();
        for (const auto &entry : frame.explained().entries())
            explained.emplace_back(entry.card);
    };

    screen.device.move_to(rects[0].center()).press_button(MouseButton::left);
    screen.frame(controls);
    CHECK(pressed == ui::TimeButton::pause);
    CHECK(time.paused());
    CHECK(explained == std::vector<std::string>{"test.pause", "test.step", "test.speed"});
    // Held down: no second press.
    screen.frame(controls);
    CHECK(pressed == ui::TimeButton::none);
    CHECK(time.paused());
    screen.device.release_button(MouseButton::left);

    screen.device.move_to(rects[1].center()).click();
    screen.frame(controls);
    CHECK(pressed == ui::TimeButton::step);
    CHECK(time.mode() == kinetra::RunMode::single_tick);

    screen.device.move_to(rects[2].center()).click();
    screen.frame(controls);
    CHECK(pressed == ui::TimeButton::speed);
    CHECK(time.speed() == 0.5);

    INFO("a finger tap presses as a click does");
    screen.device.touch_tap(1, rects[0].center());
    screen.frame(controls);
    CHECK(pressed == ui::TimeButton::pause);
    CHECK_FALSE(time.paused());

    INFO("a click in the gap between buttons presses none");
    screen.device.move_to({rects[0].right() + 1, rects[0].center().y}).click();
    screen.frame(controls);
    CHECK(pressed == ui::TimeButton::none);
    CHECK_FALSE(time.paused());
    CHECK(time.speed() == 0.5);
}

TEST_CASE("apply() turns each time button into its TimeControl call") {
    kinetra::TimeControl time;
    ui::apply(ui::TimeButton::none, time);
    CHECK_FALSE(time.paused());
    ui::apply(ui::TimeButton::step, time);
    CHECK(time.step_pending());
    ui::apply(ui::TimeButton::pause, time);
    CHECK_FALSE(time.paused());
    CHECK_FALSE(time.step_pending());
    ui::apply(ui::TimeButton::speed, time);
    CHECK(time.speed_index() == 1);
}
