// Tests for the on-screen controls (include/kinetra/runtime/ui/touch_controls.h): a stick's
// direction and dead zone, two sticks held by two fingers at once, a button's start and hold,
// a finger that keeps its control until it lifts, and controls shown only while touch is the
// last device. Every frame comes from a SyntheticInput; no window.
#include <kinetra/runtime/ui/touch_controls.h>
#include <kinetra/view/long_press.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <cmath>

using kinetra::Actions;
using kinetra::Bindings;
using kinetra::Device;
using kinetra::Key;
using kinetra::SyntheticInput;
using kinetra::Vec2;
using kinetra::ui::action_button;
using kinetra::ui::action_stick;
using kinetra::ui::move_stick;
using kinetra::ui::TouchControls;
using kinetra::ui::TouchCorner;

namespace {
enum class Play { fire, jump, count };

/// A window 400 logical pixels square: touch_scale() is 1, so a stick's radius is 48 and its
/// middle 72 pixels from its corner's edges; a button above the bottom-right stick sits at
/// (350, 240).
constexpr Vec2 viewport{400, 400};
constexpr Vec2 left_stick{72, 328}, right_stick{328, 328}, button{350, 240};

/// Frames of one device read through one set of controls, each with the frame before.
struct Reader {
    SyntheticInput device;
    TouchControls<Play> controls{{move_stick<Play>(TouchCorner::bottom_left),
                                  action_stick(Play::fire, TouchCorner::bottom_right, "FIRE"),
                                  action_button(Play::jump, "JUMP", TouchCorner::bottom_right)}};
    Bindings<Play> bindings{};
    Actions<Play> previous{};

    Actions<Play> frame() {
        return previous = controls.read(device.next_frame(), bindings, previous, viewport);
    }
    /// A tap in the middle of the window: touch becomes the last device, so the controls show.
    void show() {
        device.touch_tap(99, {200, 100});
        frame();
        REQUIRE(controls.shown());
    }
};

bool near(float a, float b) {
    return std::abs(a - b) < 1e-4f;
}
} // namespace

TEST_CASE("the controls sit in their corners, stacked upward") {
    Reader reader;
    reader.frame();
    const auto states = reader.controls.states();
    REQUIRE(states.size() == 3);
    CHECK(states[0].center == left_stick);
    CHECK(states[0].radius == 48);
    CHECK(states[1].center == right_stick);
    CHECK(states[2].center == button);
    CHECK(states[2].radius == 26);
}

TEST_CASE("controls show only while touch is the last device, and a key hides them") {
    Reader reader;
    reader.frame();
    CHECK_FALSE(reader.controls.shown());
    // Hidden, a finger on a stick does not take it: the user cannot see it.
    reader.device.touch_down(1, left_stick);
    reader.frame();
    CHECK_FALSE(reader.controls.holds(1));
    CHECK(reader.controls.shown()); // touch is now the last device
    reader.device.touch_up(1);
    reader.frame();
    reader.device.press(Key::d);
    const auto keys = reader.frame();
    CHECK_FALSE(reader.controls.shown());
    CHECK(keys.move == Vec2{1, 0}); // the keyboard works as without controls
    CHECK(keys.device == Device::keyboard);
}

TEST_CASE("a stick reads its finger's deflection, with a dead zone around its middle") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, left_stick);
    auto actions = reader.frame();
    CHECK(reader.controls.holds(1));
    CHECK(actions.move == Vec2{});
    CHECK_FALSE(reader.controls.states()[0].held);
    reader.device.touch_move(1, left_stick + Vec2{5, 0}); // within the dead zone (7.2 pixels)
    actions = reader.frame();
    CHECK(actions.move == Vec2{});
    CHECK(reader.controls.states()[0].knob == Vec2{5, 0});
    reader.device.touch_move(1, left_stick + Vec2{0, -24}); // half way up
    actions = reader.frame();
    CHECK(near(actions.move.y, (0.5f - 0.15f) / 0.85f));
    CHECK(near(actions.move.x, 0));
    reader.device.touch_move(1, left_stick + Vec2{100, 0}); // past the ring: full right
    actions = reader.frame();
    CHECK(near(actions.move.x, 1));
    CHECK(reader.controls.states()[0].knob == Vec2{48, 0});
    // The finger never pans, taps or moves the pointer.
    CHECK(actions.pan == Vec2{});
    CHECK_FALSE(actions.panning);
    CHECK_FALSE(actions.point.started);
    CHECK(actions.device == Device::touch);
    reader.device.touch_up(1);
    actions = reader.frame();
    CHECK(actions.move == Vec2{});
    CHECK_FALSE(actions.point.started); // its lift is no tap
    CHECK_FALSE(reader.controls.holds(1));
}

TEST_CASE("two sticks held by two fingers at once: move with one, aim and fire with the other") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, left_stick).touch_down(2, right_stick);
    reader.frame();
    reader.device.touch_move(1, left_stick + Vec2{-48, 0}).touch_move(2, right_stick + Vec2{0, 48});
    auto actions = reader.frame();
    CHECK(near(actions.move.x, -1));
    CHECK(near(actions.stick[0].y, -1)); // aims down (Y up)
    CHECK(actions[Play::fire].held);
    CHECK(actions[Play::fire].started);
    CHECK(actions.zoom == 0); // two fingers, no pinch
    reader.device.touch_move(2, right_stick + Vec2{48, 0});
    actions = reader.frame();
    CHECK(actions[Play::fire].held); // fires while held
    CHECK_FALSE(actions[Play::fire].started);
    CHECK(near(actions.stick[0].x, 1));
    CHECK(near(actions.move.x, -1));
    reader.device.touch_up(2);
    actions = reader.frame();
    CHECK_FALSE(actions[Play::fire].held);
    CHECK(actions.stick[0] == Vec2{});
    CHECK(near(actions.move.x, -1)); // the other stick holds on
}

TEST_CASE("a button starts when its finger goes down and holds until it lifts") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, button + Vec2{20, 0}); // within its reach
    auto actions = reader.frame();
    CHECK(actions[Play::jump].started);
    CHECK(actions[Play::jump].held);
    reader.device.touch_move(1, {200, 200}); // sliding off keeps it
    actions = reader.frame();
    CHECK_FALSE(actions[Play::jump].started);
    CHECK(actions[Play::jump].held);
    CHECK(actions.pan == Vec2{});
    reader.device.touch_up(1);
    actions = reader.frame();
    CHECK_FALSE(actions[Play::jump].held);
    reader.device.touch_tap(2, button);
    actions = reader.frame();
    CHECK(actions[Play::jump].started);
    CHECK_FALSE(actions[Play::jump].held);
}

TEST_CASE("two fingers on neighbouring controls each take their own: the nearest one still free") {
    // Within reach of both the button (31 of its 32.5) and the fire stick (59.7 of its 60),
    // nearer the button.
    constexpr Vec2 between{342.5f, 270};
    Reader alone;
    alone.show();
    alone.device.touch_down(1, between);
    auto actions = alone.frame();
    CHECK(actions[Play::jump].held);
    CHECK_FALSE(actions[Play::fire].held);

    Reader reader;
    reader.show();
    reader.device.touch_down(1, button);
    reader.frame();
    reader.device.touch_down(2, between); // the button is taken: the stick is the nearest free
    actions = reader.frame();
    CHECK(actions[Play::jump].held);
    CHECK(actions[Play::fire].held);
    CHECK(actions[Play::fire].started);
    CHECK(reader.controls.holds(1));
    CHECK(reader.controls.holds(2));
}

TEST_CASE("a free finger still pans while a stick is held") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, left_stick).touch_down(2, {200, 100});
    reader.frame();
    reader.device.touch_move(1, left_stick + Vec2{48, 0}).touch_move(2, {240, 100});
    const auto actions = reader.frame();
    CHECK(near(actions.move.x, 1));
    CHECK(actions.pan == Vec2{40, 0});
}

TEST_CASE("a tap beside a held stick or button is a tap, in the frame it ends") {
    for (const Vec2 held : {left_stick + Vec2{40, 0}, button}) {
        Reader reader;
        reader.show();
        reader.device.touch_down(1, held);
        reader.frame();
        reader.device.touch_down(2, {200, 100});
        auto actions = reader.frame();
        CHECK_FALSE(actions.point.started);
        reader.device.touch_up(2);
        actions = reader.frame();
        CHECK(actions.point.started);
        CHECK_FALSE(actions.point.held);
        CHECK(actions.point.position == Vec2{200, 100});
        CHECK((actions.move.x > 0 || actions[Play::jump].held)); // the control still holds
        reader.device.touch_tap(3, {150, 60});                   // within one frame too
        actions = reader.frame();
        CHECK(actions.point.started);
        CHECK(actions.point.position == Vec2{150, 60});
    }
}

TEST_CASE("a finger held still beside a held stick points where it is, and lifting it taps") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, left_stick + Vec2{48, 0});
    reader.frame();
    reader.device.touch_down(2, {200, 100}).touch_move(1, left_stick + Vec2{0, -48});
    for (int frame = 0; frame < 30; ++frame) { // half a second at 60 frames a second
        const auto actions = reader.frame();
        CHECK_FALSE(actions.point.started);
        CHECK_FALSE(actions.panning);
        CHECK(actions.point.position == Vec2{200, 100});
        REQUIRE(actions.press); // what a long press beside the stick is timed from
        CHECK(actions.press->position == Vec2{200, 100});
        CHECK(near(actions.move.y, 1));
        CHECK(actions.device == Device::touch);
    }
    reader.device.touch_up(2);
    CHECK(reader.frame().point.started);
}

TEST_CASE(
    "a finger held still beside a held stick presses long once, and its lift is no tap to keep (#1053)") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, left_stick + Vec2{48, 0});
    reader.frame();
    kinetra::LongPress hold;
    reader.device.touch_down(2, {200, 100}).touch_move(1, left_stick + Vec2{0, -48});
    int fired = 0;
    for (int frame = 0; frame < 30; ++frame) { // half a second at 60 frames a second
        const auto actions = reader.frame();
        fired += hold.update(actions.press, 1.0 / 60) ? 1 : 0;
        CHECK(near(actions.move.y, 1)); // the stick goes on moving
    }
    CHECK(fired == 1);
    reader.device.touch_up(2);
    const auto lift = reader.frame();
    CHECK_FALSE(hold.update(lift.press, 1.0 / 60));
    CHECK(hold.released());
    CHECK(lift.point.started);
}

TEST_CASE("a hold beside the stick goes on timing while a thumb takes and leaves the stick (#1053)") {
    Reader reader;
    reader.show();
    kinetra::LongPress hold;
    reader.device.touch_down(2, {200, 100});
    CHECK_FALSE(hold.update(reader.frame().press, 0.1));
    reader.device.touch_down(1, left_stick + Vec2{0, -48}); // the thumb lands mid-hold
    CHECK_FALSE(hold.update(reader.frame().press, 0.1));
    CHECK_FALSE(hold.update(reader.frame().press, 0.1));
    reader.device.touch_up(1); // and lifts
    CHECK_FALSE(hold.update(reader.frame().press, 0.1));
    CHECK(hold.update(reader.frame().press, 0.1)); // 0.4 s at rest
}

TEST_CASE("a long press beside the stick that a second free finger joined presses long no more (#1053)") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, left_stick + Vec2{48, 0});
    reader.frame();
    kinetra::LongPress hold;
    reader.device.touch_down(2, {200, 100});
    CHECK_FALSE(hold.update(reader.frame().press, 0.1));
    REQUIRE(hold.update(reader.frame().press, 0.4));
    reader.device.touch_tap(3, {300, 100}); // a second free finger, there and gone in a frame
    CHECK_FALSE(hold.update(reader.frame().press, 0.1));
    CHECK(hold.released());
    int fired = 0;
    for (int frame = 0; frame < 120; ++frame) // two more seconds at rest
        fired += hold.update(reader.frame().press, 1.0 / 60) ? 1 : 0;
    CHECK(fired == 0);
    CHECK_FALSE(hold.pressing());
}

TEST_CASE(
    "a drag that leaves a button keeps it, moves no view and taps nothing, and a free finger still taps") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, button);
    reader.frame();
    for (const Vec2 step : {Vec2{300, 220}, Vec2{250, 200}, Vec2{200, 180}}) {
        reader.device.touch_move(1, step);
        const auto actions = reader.frame();
        CHECK(actions[Play::jump].held);
        CHECK_FALSE(actions.panning);
        CHECK_FALSE(actions.point.started);
    }
    reader.device.touch_tap(2, {100, 100});
    auto actions = reader.frame();
    CHECK(actions.point.started);
    CHECK(actions[Play::jump].held);
    reader.device.touch_up(1);
    actions = reader.frame();
    CHECK_FALSE(actions[Play::jump].held);
    CHECK_FALSE(actions.point.started);
    CHECK_FALSE(reader.controls.holds(1));
}

TEST_CASE("two free fingers beside a held stick pinch, and neither is a tap") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, left_stick + Vec2{48, 0});
    reader.frame();
    reader.device.touch_down(2, {150, 100}).touch_down(3, {190, 100});
    reader.frame();
    reader.device.touch_move(3, {230, 100});
    auto actions = reader.frame();
    CHECK(actions.zoom == doctest::Approx(1));
    CHECK(near(actions.move.x, 1));
    reader.device.touch_up(3);
    CHECK_FALSE(reader.frame().point.started);
    reader.device.touch_up(2); // alone since, but it shared the screen with 3
    CHECK_FALSE(reader.frame().point.started);
    reader.device.touch_tap(3, {150, 100}); // the same id again, alone: a tap
    CHECK(reader.frame().point.started);
}

TEST_CASE("thumbs beside a held stick that take turns within one frame each tap") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, left_stick + Vec2{48, 0});
    reader.frame();
    reader.device.touch_down(2, {150, 100});
    reader.frame();
    reader.device.touch_up(2).touch_down(3, {250, 100});
    auto actions = reader.frame();
    CHECK(actions.point.started);
    CHECK(actions.point.position == Vec2{150, 100});
    reader.device.touch_up(3);
    actions = reader.frame();
    CHECK(actions.point.started);
    CHECK(actions.point.position == Vec2{250, 100});
    CHECK(near(actions.move.x, 1));
}

TEST_CASE("a finger that loses the window's focus frees its control") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, left_stick);
    reader.frame();
    reader.device.lose_focus();
    const auto actions = reader.frame();
    CHECK_FALSE(reader.controls.holds(1));
    CHECK(actions.move == Vec2{});
}

TEST_CASE("a free finger that went down before a control's finger still taps when it lifts") {
    Reader reader;
    reader.show();
    reader.device.touch_down(2, {200, 100});
    reader.frame();
    reader.device.touch_down(1, left_stick + Vec2{48, 0}); // the stick, after the free finger
    auto actions = reader.frame();
    REQUIRE(reader.controls.holds(1));
    reader.device.touch_up(2);
    actions = reader.frame();
    CHECK(actions.point.started);
    CHECK(actions.point.position == Vec2{200, 100});
    CHECK(near(actions.move.x, 1));
}

TEST_CASE("fingers away from every control read as read_actions() reads them") {
    // A script of one and two fingers in the middle of the window, where no control is: taps,
    // a drag, a pinch, thumbs taking turns. The controls add nothing and take nothing.
    Reader reader;
    SyntheticInput raw;
    Actions<Play> raw_previous{};
    const auto both = [&](auto &&events) {
        events(reader.device);
        events(raw);
        const auto with_controls = reader.frame();
        raw_previous = kinetra::read_actions(raw.next_frame(), reader.bindings, raw_previous);
        CHECK(with_controls.point.started == raw_previous.point.started);
        CHECK(with_controls.point.position == raw_previous.point.position);
        CHECK(with_controls.panning == raw_previous.panning);
        CHECK(with_controls.pan == raw_previous.pan);
        CHECK(with_controls.zoom == doctest::Approx(raw_previous.zoom));
    };
    both([](SyntheticInput &d) { d.touch_tap(1, {200, 100}); });
    both([](SyntheticInput &d) { d.touch_down(1, {150, 100}).touch_down(2, {250, 100}); });
    both([](SyntheticInput &d) { d.touch_move(2, {280, 100}); });
    both([](SyntheticInput &d) { d.touch_up(1); });
    both([](SyntheticInput &d) { d.touch_up(2); }); // shared the screen: no tap
    both([](SyntheticInput &d) { d.touch_down(3, {200, 150}); });
    both([](SyntheticInput &d) { d.touch_up(3).touch_down(4, {220, 150}); });
    both([](SyntheticInput &d) { d.touch_move(4, {260, 150}); });
    both([](SyntheticInput &d) { d.touch_up(4); });
    both([](SyntheticInput &d) { d.touch_down(5, {200, 100}); });
    both([](SyntheticInput &d) { d.touch_down(6, {210, 100}).touch_up(5); });
    both([](SyntheticInput &d) { d.touch_up(6); }); // met 5: no tap
    CHECK(reader.controls.shown());
}

TEST_CASE("a finger put down again under the same id within one frame is a new finger: alone, it taps") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, left_stick + Vec2{48, 0});
    reader.frame();
    reader.device.touch_down(2, {150, 100}).touch_down(3, {250, 100});
    reader.frame();
    reader.device.touch_up(3);
    reader.frame();
    // 2, which shared the screen with 3, lifts, and the same id goes down again in that frame.
    reader.device.touch_up(2).touch_down(2, {200, 60});
    CHECK_FALSE(reader.frame().point.started);
    reader.device.touch_up(2);
    const auto actions = reader.frame();
    CHECK(actions.point.started);
    CHECK(actions.point.position == Vec2{200, 60});
}

TEST_CASE("fingers that shared the screen before the controls first read them are no tap") {
    // Frames the application did not hand to the controls (a menu over the game, or controls
    // made while fingers rest on the screen): two fingers down together, one lifts. No
    // control holds either finger, so the one left read as read_actions() reads it: no tap.
    Reader reader;
    reader.device.touch_down(1, {150, 100}).touch_down(2, {250, 100});
    reader.device.next_frame();
    reader.device.touch_up(2);
    reader.device.next_frame();
    reader.device.touch_up(1);
    CHECK_FALSE(reader.frame().point.started);
}
