// Tests for the action layer (include/kinetra/view/actions.h): buttons with their edges over
// frames, chords, directions, the pointer, pan and zoom, the last device, the overlay
// actions on today's keys, and touch: taps, drags and pinches (view/gestures.h) and long
// presses (view/long_press.h). Every frame comes from a SyntheticInput. Header-only, so headless.
#include <kinetra/view/actions.h>
#include <kinetra/view/long_press.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

using kinetra::Actions;
using kinetra::Bindings;
using kinetra::Device;
using kinetra::Key;
using kinetra::MouseButton;
using kinetra::SyntheticInput;
using kinetra::UiAction;
using kinetra::Vec2;

namespace {
/// An application's own actions, as an application declares them.
enum class Play { fire, jump, count };

/// The bindings of Play: fire on F or the left button, jump on Space.
Bindings<Play> play_bindings() {
    Bindings<Play> bindings;
    bindings[Play::fire] = {{{Key::f}}, {MouseButton::left}};
    bindings[Play::jump] = {{{Key::space}}, {}};
    return bindings;
}

/// Reads one frame after another from one device, keeping the previous frame's actions.
template <typename A = kinetra::NoAction> struct Reader {
    Bindings<A> bindings{};
    SyntheticInput device{};
    Actions<A> last{};
    const Actions<A> &frame() {
        last = kinetra::read_actions(device.next_frame(), bindings, last);
        return last;
    }
};
} // namespace

TEST_CASE("a button starts in its first frame and is held until released") {
    Reader<Play> reader{play_bindings()};
    reader.device.press(Key::f);
    const auto first = reader.frame()[Play::fire];
    CHECK(first.started);
    CHECK(first.held);
    const auto second = reader.frame()[Play::fire];
    CHECK_FALSE(second.started);
    CHECK(second.held);
    reader.device.release(Key::f);
    const auto third = reader.frame()[Play::fire];
    CHECK_FALSE(third.started);
    CHECK_FALSE(third.held);
    CHECK_FALSE(reader.last[Play::jump].held);
}

TEST_CASE("a tap starts a button for one frame without holding it") {
    Reader<Play> reader{play_bindings()};
    reader.device.tap(Key::space);
    CHECK(reader.frame()[Play::jump].started);
    CHECK_FALSE(reader.last[Play::jump].held);
    CHECK_FALSE(reader.frame()[Play::jump].started);
}

TEST_CASE("a mouse button triggers a button action as a key does") {
    Reader<Play> reader{play_bindings()};
    reader.device.press_button(MouseButton::left);
    CHECK(reader.frame()[Play::fire].started);
    CHECK(reader.frame()[Play::fire].held);
    CHECK_FALSE(reader.last[Play::fire].started);
    reader.device.release_button(MouseButton::left);
    CHECK_FALSE(reader.frame()[Play::fire].held);
}

TEST_CASE("losing focus releases a held button") {
    Reader<Play> reader{play_bindings()};
    reader.device.press(Key::f);
    reader.frame();
    reader.device.lose_focus();
    const auto state = reader.frame()[Play::fire];
    CHECK_FALSE(state.held);
    CHECK_FALSE(state.started);
}

TEST_CASE("a chord starts when its last key goes down, in either order") {
    for (const auto &[first, second] :
         {std::pair{Key::control, Key::shift}, std::pair{Key::shift, Key::control}}) {
        Reader<> reader;
        reader.device.press(first);
        CHECK_FALSE(reader.frame()[UiAction::debug_menu].started);
        CHECK_FALSE(reader.last[UiAction::debug_menu].held);
        reader.device.press(second);
        CHECK(reader.frame()[UiAction::debug_menu].started);
        CHECK(reader.last[UiAction::debug_menu].held);
        CHECK_FALSE(reader.frame()[UiAction::debug_menu].started);
        CHECK(reader.last[UiAction::debug_menu].held);
    }
    Reader<> both;
    both.device.press(Key::control).press(Key::shift);
    CHECK(both.frame()[UiAction::debug_menu].started);
}

TEST_CASE("opposite direction keys cancel, and the arrows and WASD give the same direction") {
    const std::vector<std::pair<Key, Key>> pairs{
        {Key::w, Key::up}, {Key::s, Key::down}, {Key::a, Key::left}, {Key::d, Key::right}};
    const std::vector<Vec2> expected{{0, 1}, {0, -1}, {-1, 0}, {1, 0}};
    for (std::size_t i = 0; i < pairs.size(); ++i) {
        Reader<> letters, arrows;
        letters.device.press(pairs[i].first);
        arrows.device.press(pairs[i].second);
        const Vec2 by_letter = letters.frame().move;
        const Vec2 by_arrow = arrows.frame().move;
        CHECK(by_letter.x == expected[i].x);
        CHECK(by_letter.y == expected[i].y);
        CHECK(by_arrow.x == by_letter.x);
        CHECK(by_arrow.y == by_letter.y);
    }
    Reader<> reader;
    reader.device.press(Key::a).press(Key::right).press(Key::w);
    const Vec2 move = reader.frame().move;
    CHECK(move.x == 0);
    CHECK(move.y == 1);
    reader.device.press(Key::d);
    CHECK(reader.frame().move.x == 0);
    reader.device.release(Key::a).release(Key::right).release(Key::d);
    reader.device.press(Key::left);
    const Vec2 diagonal = reader.frame().move;
    CHECK(diagonal.x == -1);
    CHECK(diagonal.y == 1);
}

TEST_CASE("the point follows the pointer, held by the left button") {
    Reader<> reader;
    reader.device.move_to({120, 45});
    const auto point = reader.frame().point;
    CHECK(point.position.x == 120);
    CHECK(point.position.y == 45);
    CHECK_FALSE(point.held);
    reader.device.press_button(MouseButton::left).move_to({130, 50});
    const auto pressed = reader.frame().point;
    CHECK(pressed.started);
    CHECK(pressed.held);
    CHECK(pressed.position.x == 130);
    reader.device.release_button(MouseButton::left);
    CHECK_FALSE(reader.frame().point.held);
}

TEST_CASE("dragging with the right button pans by the pointer's movement") {
    Reader<> reader;
    reader.device.move_to({100, 100});
    reader.frame();
    reader.device.press_button(MouseButton::right).move_to({110, 95});
    const auto start = reader.frame();
    CHECK(start.panning);
    CHECK(start.pan.x == 0); // the drag starts here: no movement before it counts
    CHECK(start.pan.y == 0);
    reader.device.move_to({125, 90});
    const auto drag = reader.frame();
    CHECK(drag.pan.x == 15);
    CHECK(drag.pan.y == -5);
    CHECK(reader.frame().pan.x == 0); // held, not moved
    reader.device.release_button(MouseButton::right).move_to({200, 200});
    const auto released = reader.frame();
    CHECK_FALSE(released.panning);
    CHECK(released.pan.x == 0);
}

TEST_CASE("wheel notches are zoom steps for one frame") {
    Reader<> reader;
    reader.device.scroll(2).scroll(-0.5f);
    CHECK(reader.frame().zoom == doctest::Approx(1.5));
    CHECK(reader.frame().zoom == 0);
}

TEST_CASE("the device is the one of the latest event") {
    Reader<> reader;
    CHECK(reader.frame().device == Device::none);
    reader.device.tap(Key::h);
    CHECK(reader.frame().device == Device::keyboard);
    CHECK(reader.frame().device == Device::keyboard); // no event: kept
    reader.device.move_to({5, 5});
    CHECK(reader.frame().device == Device::mouse);
    reader.device.type("x");
    CHECK(reader.frame().device == Device::keyboard);
    reader.device.scroll(1);
    CHECK(reader.frame().device == Device::mouse);
    reader.device.tap(Key::m).click();
    CHECK(reader.frame().device == Device::keyboard); // both: the keyboard
}

TEST_CASE("the first frame's pointer position is no move") {
    Reader<> reader;
    reader.device.move_to({300, 200});
    CHECK(reader.frame().device == Device::none);
    CHECK(reader.frame().device == Device::none);
    reader.device.move_to({301, 200});
    CHECK(reader.frame().device == Device::mouse);
}

TEST_CASE("a second binding going down starts a held action again") {
    Reader<> reader;
    reader.device.press(Key::enter);
    CHECK(reader.frame()[UiAction::confirm].started);
    CHECK_FALSE(reader.frame()[UiAction::confirm].started);
    reader.device.press(Key::space);
    CHECK(reader.frame()[UiAction::confirm].started);
    CHECK(reader.last[UiAction::confirm].held);
}

TEST_CASE("the overlay actions are today's keys, one for one") {
    const std::vector<std::pair<UiAction, std::vector<Key>>> keys{
        {UiAction::confirm, {Key::enter, Key::space, Key::pad_a}},
        {UiAction::back, {Key::escape, Key::pad_b}},
        {UiAction::up, {Key::up, Key::pad_up}},
        {UiAction::down, {Key::down, Key::pad_down}},
        {UiAction::left, {Key::left, Key::pad_left}},
        {UiAction::right, {Key::right, Key::pad_right}},
        {UiAction::menu, {Key::m}},
        {UiAction::help, {Key::h}},
        {UiAction::settings, {Key::control}},
        {UiAction::erase, {Key::backspace}},
    };
    REQUIRE(keys.size() + 1 == kinetra::action_count<UiAction>); // debug_menu is the chord above
    for (std::size_t k = 0; k < static_cast<std::size_t>(Key::count); ++k) {
        const auto key = static_cast<Key>(k);
        Reader<> reader;
        reader.device.tap(key);
        const auto &actions = reader.frame();
        for (const auto &[action, bound] : keys) {
            bool expected = false;
            for (Key b : bound)
                expected = expected || b == key;
            CHECK_MESSAGE(actions[action].started == expected, "key ", k, " action ",
                          static_cast<int>(action));
        }
        CHECK_FALSE(actions[UiAction::debug_menu].started);
    }
}

TEST_CASE("an application without bindings of its own gets only Kinetra's actions") {
    Reader<Play> reader;
    reader.device.press(Key::f).press_button(MouseButton::left);
    const auto &actions = reader.frame();
    CHECK_FALSE(actions[Play::fire].started);
    CHECK(actions.point.started);
}

TEST_CASE("the overlays' actions are a frame read through the default bindings") {
    SyntheticInput device;
    device.move_to({30, 40}).press(Key::down).click().scroll(2);
    const kinetra::Input input = device.next_frame();
    const Actions<> ui = kinetra::ui_actions(input);
    const Actions<> read = kinetra::read_actions(input, Bindings<>{});
    for (std::size_t a = 0; a < kinetra::action_count<UiAction>; ++a) {
        CHECK(ui.ui[a].held == read.ui[a].held);
        CHECK(ui.ui[a].started == read.ui[a].started);
    }
    CHECK(ui[UiAction::down].started);
    CHECK(ui.point.position == Vec2{30, 40});
    CHECK(ui.point.started);
    CHECK(ui.zoom == 2);
    CHECK_MESSAGE(ui.pan == Vec2{}, "no frame before, so no pan");
}

TEST_CASE("a finger that goes up where it went down is a tap: the pointer pressed there") {
    Reader<> reader;
    reader.device.move_to({5, 5});
    reader.frame();
    reader.device.touch_down(1, {100, 80});
    const auto down = reader.frame();
    CHECK_FALSE(down.point.started); // a press waits: the finger may still drag
    CHECK_FALSE(down.point.held);
    CHECK(down.point.position.x == 100); // where the finger is
    CHECK(down.mouse.x == 5);            // the mouse stays
    CHECK(down.device == Device::touch);
    reader.device.touch_move(1, {104, 83}).touch_up(1); // within the slop
    const auto tap = reader.frame();
    CHECK(tap.point.started);
    CHECK_FALSE(tap.point.held);
    CHECK(tap.point.position.x == 104);
    CHECK(tap.point.position.y == 83);
    CHECK(tap.pan.x == 0); // no drag
    const auto after = reader.frame();
    CHECK_FALSE(after.point.started);
    CHECK(after.point.position.x == 5);   // back to the mouse
    CHECK(after.device == Device::touch); // no event: kept
}

TEST_CASE("a tap within one frame is a tap, and the overlay actions see it without a frame before") {
    SyntheticInput device;
    device.touch_tap(7, {30, 40});
    const auto ui = kinetra::ui_actions(device.next_frame());
    CHECK(ui.point.started);
    CHECK(ui.point.position.x == 30);
    CHECK(ui.device == Device::touch);
}

TEST_CASE("one finger past the slop drags: the view pans and no tap follows") {
    Reader<> reader;
    reader.device.touch_down(1, {100, 100});
    reader.frame();
    reader.device.touch_move(1, {105, 100});
    const auto within = reader.frame();
    CHECK_FALSE(within.panning); // within the slop: not yet a drag
    CHECK(within.pan.x == 0);
    reader.device.touch_move(1, {130, 90});
    const auto drag = reader.frame();
    CHECK(drag.panning);
    CHECK(drag.pan.x == 25);
    CHECK(drag.pan.y == -10);
    const auto still = reader.frame();
    CHECK(still.panning); // held, not moved
    CHECK(still.pan.x == 0);
    reader.device.touch_move(1, {101, 100}).touch_up(1); // back near the start
    const auto up = reader.frame();
    CHECK_FALSE(up.point.started); // it dragged: no tap
    CHECK_FALSE(up.panning);
    CHECK(kinetra::ui_actions(SyntheticInput{}.touch_down(2, {0, 0}).touch_move(2, {0, 50}).next_frame())
              .pan.y == 50);
}

TEST_CASE("two fingers spreading zoom in, closing zoom out, and neither is a tap or a drag") {
    Reader<> reader;
    reader.device.touch_down(1, {100, 100}).touch_down(2, {140, 100});
    const auto start = reader.frame();
    CHECK(start.zoom == 0);
    CHECK_FALSE(start.panning);
    reader.device.touch_move(2, {220, 100}); // 40 apart to 120 apart: two steps of 40
    const auto spread = reader.frame();
    CHECK(spread.zoom == doctest::Approx(2));
    CHECK_FALSE(spread.panning);
    reader.device.touch_move(1, {160, 100}); // 120 to 60 apart
    CHECK(reader.frame().zoom == doctest::Approx(-1.5));
    CHECK(reader.frame().zoom == 0);
    reader.device.touch_up(1).touch_up(2);
    CHECK_FALSE(reader.frame().point.started); // both up at once: no tap
}

TEST_CASE("two fingers at once are no tap, not even the one that stays last") {
    Reader<> reader;
    reader.device.touch_down(1, {50, 50}).touch_down(2, {200, 50});
    reader.frame();
    reader.device.touch_up(1);
    CHECK_FALSE(reader.frame().point.started);
    reader.device.touch_up(2);
    CHECK_FALSE(reader.frame().point.started);
    reader.device.touch_tap(3, {10, 10}); // a new finger alone taps again
    CHECK(reader.frame().point.started);
}

TEST_CASE("a finger lost with the focus is no tap, and the fingers are gone") {
    Reader<> reader;
    reader.device.touch_down(1, {50, 50});
    reader.frame();
    reader.device.lose_focus();
    const auto lost = reader.frame();
    CHECK_FALSE(lost.point.started);
    CHECK_FALSE(lost.panning);
    CHECK(reader.device.next_frame().fingers.empty());
    CHECK_THROWS_AS(reader.device.touch_up(1), std::logic_error);
}

TEST_CASE("touch never reads as a mouse move: the mouse's pan and device keep their own frame before") {
    Reader<> reader;
    reader.device.move_to({10, 10});
    reader.frame();
    reader.device.touch_tap(1, {300, 300});
    CHECK(reader.frame().device == Device::touch);
    // The pointer left the mouse's position for the tap and came back: no mouse move.
    CHECK(reader.frame().device == Device::touch);
    reader.device.press_button(MouseButton::right);
    reader.frame();
    reader.device.move_to({20, 15});
    const auto pan = reader.frame();
    CHECK(pan.pan.x == 10);
    CHECK(pan.pan.y == 5);
    CHECK(pan.device == Device::mouse);
}

TEST_CASE("one finger means three things: a tap, a drag or a long press, never two of them (#1053)") {
    constexpr double frame = 0.1;
    SyntheticInput input;
    kinetra::LongPress press;

    SUBCASE("still for the hold time: a long press, once, and its lift is no tap") {
        input.touch_down(1, {100, 100});
        CHECK_FALSE(press.update(input.next_frame(), frame));
        CHECK(press.pressing()->share == 0.f);
        CHECK_FALSE(press.update(input.next_frame(), frame));
        CHECK(press.pressing()->share == doctest::Approx(0.25));
        CHECK_FALSE(press.update(input.touch_move(1, {104, 103}).next_frame(), frame));
        CHECK_FALSE(press.update(input.next_frame(), frame));
        const auto fired = press.update(input.next_frame(), frame);
        REQUIRE(fired);
        CHECK(fired->finger == 1);
        CHECK(fired->at == kinetra::Vec2{104, 103});
        CHECK_FALSE(press.pressing());
        CHECK(press.pressed(1));
        // Held on, it fires no second time.
        for (int more = 0; more < 10; ++more)
            CHECK_FALSE(press.update(input.next_frame(), frame));
        const auto lift = input.touch_up(1).next_frame();
        CHECK_FALSE(press.update(lift, frame));
        CHECK(press.lifted());
        CHECK(kinetra::read_gestures(lift).tap); // the tap a caller drops
        CHECK_FALSE(press.pressed(1));
        CHECK_FALSE(press.update(input.next_frame(), frame));
        CHECK_FALSE(press.lifted());
    }

    SUBCASE("up before the hold time: a tap, and no long press") {
        input.touch_down(1, {100, 100});
        CHECK_FALSE(press.update(input.next_frame(), frame));
        CHECK_FALSE(press.update(input.next_frame(), frame));
        const auto lift = input.touch_up(1).next_frame();
        CHECK_FALSE(press.update(lift, frame));
        CHECK_FALSE(press.lifted());
        CHECK(kinetra::read_gestures(lift).tap);
    }

    SUBCASE("moved past the slop: a drag, and no long press however long it stays") {
        input.touch_down(1, {100, 100});
        CHECK_FALSE(press.update(input.next_frame(), frame));
        const auto moved = input.touch_move(1, {120, 100}).next_frame();
        CHECK_FALSE(press.update(moved, frame));
        CHECK(kinetra::read_gestures(moved).dragging);
        CHECK_FALSE(press.pressing());
        // Back where it went down and still: a drag stays a drag.
        input.touch_move(1, {100, 100});
        for (int more = 0; more < 10; ++more)
            CHECK_FALSE(press.update(input.next_frame(), frame));
        CHECK_FALSE(press.update(input.touch_up(1).next_frame(), frame));
        CHECK_FALSE(press.lifted());
    }

    SUBCASE("a second finger ends it: a pinch or a thumb on a button is no long press") {
        input.touch_down(1, {100, 100});
        CHECK_FALSE(press.update(input.next_frame(), frame));
        input.touch_down(2, {300, 100});
        for (int more = 0; more < 10; ++more)
            CHECK_FALSE(press.update(input.next_frame(), frame));
        CHECK_FALSE(press.pressing());
        // The second lifts; the first, once in company, presses no more.
        input.touch_up(2);
        for (int more = 0; more < 10; ++more)
            CHECK_FALSE(press.update(input.next_frame(), frame));
    }

    SUBCASE("the frame a finger goes down counts no time, nor does a bad elapsed") {
        input.touch_down(1, {100, 100});
        CHECK_FALSE(press.update(input.next_frame(), 10.0));
        CHECK_FALSE(press.update(input.next_frame(), -1.0));
        CHECK_FALSE(press.update(input.next_frame(), std::numeric_limits<double>::quiet_NaN()));
        CHECK_FALSE(press.update(input.next_frame(), std::numeric_limits<double>::infinity()));
        CHECK(press.pressing()->share == 0.f);
        CHECK(press.update(input.next_frame(), 0.4));
    }

    SUBCASE("losing the focus lifts no finger: nothing fires and no lift is reported") {
        input.touch_down(1, {100, 100});
        CHECK_FALSE(press.update(input.next_frame(), frame));
        CHECK(press.update(input.next_frame(), 1.0));
        CHECK_FALSE(press.update(input.lose_focus().next_frame(), frame));
        CHECK_FALSE(press.lifted());
        CHECK_FALSE(press.pressed(1));
    }

    SUBCASE("a longer hold time waits longer") {
        kinetra::LongPress slow({.seconds = 1.0});
        input.touch_down(1, {100, 100});
        CHECK_FALSE(slow.update(input.next_frame(), frame));
        CHECK_FALSE(slow.update(input.next_frame(), 0.5));
        CHECK(slow.pressing()->share == doctest::Approx(0.5));
        CHECK(slow.update(input.next_frame(), 0.5));
    }
}

TEST_CASE("a long press holds exactly the hold time, counted from the frame after the down (#1053)") {
    // Quarter seconds are exact in binary, so the boundary is exact too.
    SyntheticInput input;
    kinetra::LongPress press({.seconds = 0.5});
    input.touch_down(1, {100, 100});
    CHECK_FALSE(press.update(input.next_frame(), 0.25));
    CHECK_FALSE(press.update(input.next_frame(), 0.25));
    REQUIRE(press.pressing());
    CHECK(press.pressing()->finger == 1);
    CHECK(press.pressing()->share == 0.5f);
    const auto fired = press.update(input.next_frame(), 0.25);
    REQUIRE(fired);
    CHECK(fired->finger == 1);
}

TEST_CASE("a long press allows the slop and not a hair more, as a tap does (#1053)") {
    SyntheticInput input;
    kinetra::LongPress press;
    SUBCASE("exactly the slop away, a 6-8-10 triangle: still a long press") {
        input.touch_down(1, {100, 100});
        CHECK_FALSE(press.update(input.next_frame(), 0.1));
        CHECK_FALSE(press.update(input.touch_move(1, {106, 108}).next_frame(), 0.1));
        REQUIRE(press.pressing());
        CHECK(press.pressing()->at == kinetra::Vec2{106, 108});
        const auto fired = press.update(input.next_frame(), 1.0);
        REQUIRE(fired);
        CHECK(fired->at == kinetra::Vec2{106, 108});
    }
    SUBCASE("just past the slop, then back: no long press") {
        input.touch_down(1, {100, 100});
        CHECK_FALSE(press.update(input.next_frame(), 0.1));
        CHECK_FALSE(press.update(input.touch_move(1, {110.5f, 100}).next_frame(), 0.1));
        CHECK_FALSE(press.update(input.touch_move(1, {100, 100}).next_frame(), 1.0));
        CHECK_FALSE(press.pressing());
    }
}

TEST_CASE("each touch presses long once: the next touch presses long again, from zero (#1053)") {
    SyntheticInput input;
    kinetra::LongPress press;
    for (int touch = 0; touch < 2; ++touch) {
        CAPTURE(touch);
        input.touch_down(1, {100, 100});
        CHECK_FALSE(press.update(input.next_frame(), 1.0));
        CHECK_FALSE(press.update(input.next_frame(), 0.2));
        CHECK(press.pressing()->share == doctest::Approx(0.5));
        CHECK(press.update(input.next_frame(), 0.2));
        CHECK_FALSE(press.update(input.touch_up(1).next_frame(), 0.1));
        CHECK(press.lifted());
    }
}

TEST_CASE("another finger after a lift starts its own long press from zero (#1053)") {
    SyntheticInput input;
    kinetra::LongPress press;
    input.touch_down(1, {100, 100});
    CHECK_FALSE(press.update(input.next_frame(), 0.1));
    CHECK_FALSE(press.update(input.next_frame(), 0.3));
    CHECK_FALSE(press.update(input.touch_up(1).next_frame(), 0.1));
    input.touch_down(2, {200, 200});
    CHECK_FALSE(press.update(input.next_frame(), 0.1));
    CHECK_FALSE(press.update(input.next_frame(), 0.3));
    REQUIRE(press.pressing());
    CHECK(press.pressing()->finger == 2);
    CHECK(press.pressing()->at == kinetra::Vec2{200, 200});
    CHECK(press.update(input.next_frame(), 0.1));
}

TEST_CASE("a tap within one frame is a tap and never a long press (#1053)") {
    SyntheticInput input;
    kinetra::LongPress press;
    const auto tap = input.touch_tap(1, {100, 100}).next_frame();
    CHECK_FALSE(press.update(tap, 1.0));
    CHECK_FALSE(press.pressing());
    CHECK_FALSE(press.lifted());
    CHECK(kinetra::read_gestures(tap).tap);
}

TEST_CASE("a second finger after a long press: the first finger's lift is still reported (#1053)") {
    SyntheticInput input;
    kinetra::LongPress press;
    input.touch_down(1, {100, 100});
    CHECK_FALSE(press.update(input.next_frame(), 0.1));
    CHECK(press.update(input.next_frame(), 0.4));
    CHECK_FALSE(press.update(input.touch_down(2, {300, 100}).next_frame(), 0.1));
    CHECK(press.pressed(1));
    CHECK_FALSE(press.update(input.touch_up(1).next_frame(), 0.1));
    CHECK(press.lifted());
    // The second finger was never alone from its start: no long press of its own.
    for (int more = 0; more < 10; ++more)
        CHECK_FALSE(press.update(input.next_frame(), 0.1));
}

// Runtime::poll() clears the fingers on a lost focus and then adds the finger events of the same
// poll, and platforms reuse finger ids (Android's first pointer is always 0), so a cancelled
// touch and a new one can share an id from one frame to the next.
TEST_CASE("a touch reusing the id of one the lost focus cancelled counts its own time (#1053)") {
    SyntheticInput input;
    kinetra::LongPress press;
    input.touch_down(1, {100, 100});
    CHECK_FALSE(press.update(input.next_frame(), 0.1));
    CHECK_FALSE(press.update(input.next_frame(), 0.3));
    const auto again = input.lose_focus().touch_down(1, {100, 100}).next_frame();
    CHECK_FALSE(press.update(again, 0.1));
    CHECK_FALSE(press.update(input.next_frame(), 0.2));
    REQUIRE(press.pressing());
    CHECK(press.pressing()->share == doctest::Approx(0.5));
}

TEST_CASE("a touch reusing the id of a cancelled long press is a tap, not a lift to drop (#1053)") {
    SyntheticInput input;
    kinetra::LongPress press;
    input.touch_down(1, {100, 100});
    CHECK_FALSE(press.update(input.next_frame(), 0.1));
    CHECK(press.update(input.next_frame(), 0.4));
    CHECK_FALSE(press.update(input.lose_focus().touch_down(1, {100, 100}).next_frame(), 0.1));
    CHECK_FALSE(press.pressed(1));
    const auto lift = input.touch_up(1).next_frame();
    CHECK_FALSE(press.update(lift, 0.1));
    CHECK_FALSE(press.lifted());
    CHECK(kinetra::read_gestures(lift).tap);
}

TEST_CASE("a tap within one frame reusing the id of a cancelled long press is a tap, not a lift (#1053)") {
    SyntheticInput input;
    kinetra::LongPress press;
    input.touch_down(1, {100, 100});
    CHECK_FALSE(press.update(input.next_frame(), 0.1));
    CHECK(press.update(input.next_frame(), 0.4));
    const auto tap = input.lose_focus().touch_tap(1, {100, 100}).next_frame();
    CHECK_FALSE(press.update(tap, 0.1));
    CHECK_FALSE(press.lifted());
    CHECK_FALSE(press.pressed(1));
    CHECK(kinetra::read_gestures(tap).tap);
}
