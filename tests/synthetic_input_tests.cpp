// Tests for kinetra::SyntheticInput (include/kinetra/view/synthetic_input.h): which frame
// reports each event, what stays between frames, and that the result is the Input the
// runtime fills for the same events. Header-only, so headless.
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cstddef>
#include <stdexcept>

using kinetra::Input;
using kinetra::Key;
using kinetra::MouseButton;
using kinetra::SyntheticInput;
using kinetra::Vec2;

namespace {
/// Whether `input` reports no event: no pressed key, no click, no wheel, no text, no lost focus.
bool no_events(const Input &input) {
    return std::none_of(input.pressed.begin(), input.pressed.end(), [](bool pressed) { return pressed; }) &&
           !input.clicked && !input.right_clicked && input.wheel == 0 && input.text.empty() &&
           !input.focus_lost;
}

/// Whether `input` has no key and no button down.
bool nothing_down(const Input &input) {
    return std::none_of(input.held.begin(), input.held.end(), [](bool held) { return held; }) &&
           !input.mouse_down && !input.right_mouse_down;
}
} // namespace

TEST_CASE("a new device reports nothing") {
    SyntheticInput device;
    const Input frame = device.frame();
    CHECK(no_events(frame));
    CHECK(nothing_down(frame));
    CHECK(frame.mouse == Vec2{});
}

TEST_CASE("a pressed key is pressed in one frame and held until it is released") {
    SyntheticInput device;
    const Input first = device.press(Key::w).frame();
    CHECK(first.hit(Key::w));
    CHECK(first.down(Key::w));
    for (int frame = 0; frame < 3; ++frame) {
        const Input later = device.frame();
        CHECK_MESSAGE(!later.hit(Key::w), "the edge is reported once");
        CHECK(later.down(Key::w));
    }
    const Input released = device.release(Key::w).frame();
    CHECK_FALSE(released.hit(Key::w));
    CHECK_FALSE(released.down(Key::w));
    INFO("the next press is a new edge");
    CHECK(device.press(Key::w).frame().hit(Key::w));
}

TEST_CASE("pressing a key that is down gives no second edge") {
    SyntheticInput device;
    device.press(Key::space).frame();
    const Input again = device.press(Key::space).frame();
    CHECK_FALSE(again.hit(Key::space));
    CHECK(again.down(Key::space));
    INFO("nor does pressing twice before one frame change anything");
    const Input twice = SyntheticInput{}.press(Key::space).press(Key::space).frame();
    CHECK(twice.hit(Key::space));
    CHECK(twice.down(Key::space));
}

TEST_CASE("a tapped key is pressed and not held") {
    SyntheticInput device;
    const Input tapped = device.tap(Key::enter).frame();
    CHECK(tapped.hit(Key::enter));
    CHECK_FALSE(tapped.down(Key::enter));
    CHECK(no_events(device.frame()));
    INFO("a press and a release before one frame are a tap");
    const Input quick = device.press(Key::m).release(Key::m).frame();
    CHECK(quick.hit(Key::m));
    CHECK_FALSE(quick.down(Key::m));
    INFO("tapping a key that is down only lets it go");
    device.press(Key::a).frame();
    const Input let_go = device.tap(Key::a).frame();
    CHECK_FALSE(let_go.hit(Key::a));
    CHECK_FALSE(let_go.down(Key::a));
}

TEST_CASE("keys are independent of each other") {
    SyntheticInput device;
    device.press(Key::shift).frame();
    const Input chord = device.press(Key::control).frame();
    CHECK(chord.down(Key::shift));
    CHECK_FALSE(chord.hit(Key::shift));
    CHECK(chord.hit(Key::control));
    const Input one_left = device.release(Key::shift).frame();
    CHECK_FALSE(one_left.down(Key::shift));
    CHECK(one_left.down(Key::control));
    for (std::size_t index = 0; index < one_left.held.size(); ++index)
        CHECK(one_left.held[index] == (index == static_cast<std::size_t>(Key::control)));
}

TEST_CASE("each mouse button clicks in one frame and stays down until it is released") {
    SyntheticInput device;
    const Input left = device.press(MouseButton::left).frame();
    CHECK((left.clicked && left.mouse_down));
    CHECK_FALSE((left.right_clicked || left.right_mouse_down));
    const Input both = device.press(MouseButton::right).frame();
    CHECK_MESSAGE((!both.clicked && both.mouse_down), "the left click is reported once");
    CHECK((both.right_clicked && both.right_mouse_down));
    const Input pressed_again = device.press(MouseButton::left).frame();
    CHECK_MESSAGE(!pressed_again.clicked, "a button that is down does not click again");
    const Input right_only = device.release(MouseButton::left).frame();
    CHECK_FALSE(right_only.mouse_down);
    CHECK((right_only.right_mouse_down && !right_only.right_clicked));
    CHECK(nothing_down(device.release(MouseButton::right).frame()));
}

TEST_CASE("a click is clicked and not down, and the left button is the default") {
    SyntheticInput device;
    const Input left = device.click().frame();
    CHECK((left.clicked && !left.mouse_down));
    CHECK_FALSE(left.right_clicked);
    const Input right = device.click(MouseButton::right).frame();
    CHECK((right.right_clicked && !right.right_mouse_down));
    CHECK_FALSE(right.clicked);
    CHECK(no_events(device.frame()));
    INFO("a click in every frame is an edge in every frame");
    for (int frame = 0; frame < 3; ++frame)
        CHECK(device.click().frame().clicked);
}

TEST_CASE("the pointer stays where it was moved") {
    SyntheticInput device;
    CHECK(device.move_to({12.5f, -3}).frame().mouse == Vec2{12.5f, -3});
    CHECK(device.frame().mouse == Vec2{12.5f, -3});
    CHECK(device.click().frame().mouse == Vec2{12.5f, -3});
    CHECK(device.move_to({1, 2}).move_to({640, 480}).frame().mouse == Vec2{640, 480});
}

TEST_CASE("the wheel adds up within a frame and is reported once") {
    SyntheticInput device;
    CHECK(device.scroll(1).scroll(-0.25f).frame().wheel == 0.75f);
    CHECK(device.frame().wheel == 0);
    CHECK(device.scroll(-2).frame().wheel == -2);
}

TEST_CASE("typed text is appended in order, reported once and sets no key") {
    SyntheticInput device;
    const Input typed = device.type("75").type("0").frame();
    CHECK(typed.text == "750");
    CHECK(std::none_of(typed.pressed.begin(), typed.pressed.end(), [](bool pressed) { return pressed; }));
    CHECK(nothing_down(typed));
    CHECK(device.frame().text.empty());
}

TEST_CASE("losing focus releases everything, is reported once and keeps the frame's edges") {
    SyntheticInput device;
    device.press(Key::control).press(MouseButton::left).press(MouseButton::right).move_to({5, 6}).frame();
    const Input unfocused = device.lose_focus().frame();
    CHECK(unfocused.focus_lost);
    CHECK(nothing_down(unfocused));
    CHECK(unfocused.mouse == Vec2{5, 6});
    CHECK(no_events(device.frame()));
    INFO("a key pressed before the focus went is still pressed in that frame, as in the runtime");
    const Input pressed_then_lost = device.press(Key::w).lose_focus().frame();
    CHECK(pressed_then_lost.hit(Key::w));
    CHECK_FALSE(pressed_then_lost.down(Key::w));
    INFO("a key pressed after it is down again");
    const Input lost_then_pressed = device.lose_focus().press(Key::w).frame();
    CHECK(lost_then_pressed.focus_lost);
    CHECK(lost_then_pressed.down(Key::w));
}

TEST_CASE("every kind of event of one frame is in the same Input") {
    SyntheticInput device;
    const Input frame =
        device.press(Key::shift).tap(Key::one).type("!").move_to({3, 4}).click().scroll(1).frame();
    CHECK((frame.down(Key::shift) && frame.hit(Key::shift)));
    CHECK((frame.hit(Key::one) && !frame.down(Key::one)));
    CHECK(frame.text == "!");
    CHECK(frame.mouse == Vec2{3, 4});
    CHECK(frame.clicked);
    CHECK(frame.wheel == 1);
    const Input next = device.frame();
    CHECK(no_events(next));
    CHECK_MESSAGE((next.down(Key::shift) && next.mouse == Vec2{3, 4}), "the state stays");
}

TEST_CASE("a copy of a device carries the state and the pending events") {
    SyntheticInput device;
    device.press(Key::q).click();
    SyntheticInput copy = device;
    CHECK(device.frame().hit(Key::q));
    const Input from_copy = copy.frame();
    CHECK_MESSAGE((from_copy.hit(Key::q) && from_copy.clicked), "the copy hands out its own events");
    CHECK(from_copy.down(Key::q));
}

TEST_CASE("Key::count is no key and changes nothing") {
    SyntheticInput device;
    device.press(Key::w);
    CHECK_THROWS_AS(device.press(Key::count), std::out_of_range);
    CHECK_THROWS_AS(device.release(Key::count), std::out_of_range);
    CHECK_THROWS_AS(device.tap(Key::count), std::out_of_range);
    const Input frame = device.frame();
    for (std::size_t index = 0; index < frame.held.size(); ++index) {
        CHECK(frame.held[index] == (index == static_cast<std::size_t>(Key::w)));
        CHECK(frame.pressed[index] == (index == static_cast<std::size_t>(Key::w)));
    }
}
