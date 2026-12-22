#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>

using kinetra::FileOutcome;
using kinetra::Finger;
using kinetra::Input;
using kinetra::Key;
using kinetra::MouseButton;
using kinetra::SyntheticInput;
using kinetra::Vec2;

namespace {
bool no_events(const Input &input) {
    return std::none_of(input.pressed.begin(), input.pressed.end(), [](bool pressed) { return pressed; }) &&
           !input.clicked && !input.right_clicked && input.wheel == 0 && input.text.empty() &&
           input.dropped.empty() && !input.file && !input.focus_lost && !input.other_pressed;
}

bool nothing_down(const Input &input) {
    return std::none_of(input.held.begin(), input.held.end(), [](bool held) { return held; }) &&
           !input.mouse_down && !input.right_mouse_down;
}
}

TEST_CASE("a new device reports nothing") {
    SyntheticInput device;
    const Input frame = device.next_frame();
    CHECK(no_events(frame));
    CHECK(nothing_down(frame));
    CHECK(frame.mouse == Vec2{});
}

TEST_CASE("a pressed key is pressed in one frame and held until it is released") {
    SyntheticInput device;
    const Input first = device.press(Key::w).next_frame();
    CHECK(first.hit(Key::w));
    CHECK(first.down(Key::w));
    for (int frame = 0; frame < 3; ++frame) {
        const Input later = device.next_frame();
        CHECK_MESSAGE(!later.hit(Key::w), "the edge is reported once");
        CHECK(later.down(Key::w));
    }
    const Input released = device.release(Key::w).next_frame();
    CHECK_FALSE(released.hit(Key::w));
    CHECK_FALSE(released.down(Key::w));
    INFO("the next press is a new edge");
    CHECK(device.press(Key::w).next_frame().hit(Key::w));
}

TEST_CASE("a key that is down cannot go down again, and the device is unchanged") {
    SyntheticInput device;
    device.press(Key::space).next_frame();
    CHECK_THROWS_AS(device.press(Key::space), std::logic_error);
    CHECK_THROWS_AS(device.tap(Key::space), std::logic_error);
    const Input after = device.next_frame();
    CHECK_MESSAGE(!after.hit(Key::space), "the refused press left no edge");
    CHECK_MESSAGE(after.down(Key::space), "the refused tap did not release the key");
    INFO("nor twice before one frame: the first press stands");
    SyntheticInput twice;
    CHECK_THROWS_AS(twice.press(Key::w).press(Key::w), std::logic_error);
    const Input once = twice.next_frame();
    CHECK((once.hit(Key::w) && once.down(Key::w)));
}

TEST_CASE("a key that is up cannot go up, and the device is unchanged") {
    SyntheticInput device;
    CHECK_THROWS_AS(device.release(Key::space), std::logic_error);
    device.press(Key::w).press(Key::space).release(Key::space);
    CHECK_THROWS_AS(device.release(Key::space), std::logic_error);
    const Input frame = device.next_frame();
    CHECK_MESSAGE((frame.hit(Key::space) && !frame.down(Key::space)),
                  "the tap before the refused release stands");
    CHECK_MESSAGE(frame.down(Key::w), "another key stays down");
    INFO("a lost focus released everything, so a release after it is refused too");
    device.lose_focus();
    CHECK_THROWS_AS(device.release(Key::w), std::logic_error);
    CHECK_THROWS_AS(device.release_button(MouseButton::left), std::logic_error);
    CHECK_NOTHROW(device.press(Key::w));
}

TEST_CASE("a tapped key is pressed and not held") {
    SyntheticInput device;
    const Input tapped = device.tap(Key::enter).next_frame();
    CHECK(tapped.hit(Key::enter));
    CHECK_FALSE(tapped.down(Key::enter));
    CHECK(no_events(device.next_frame()));
    INFO("a press and a release before one frame are a tap");
    const Input quick = device.press(Key::m).release(Key::m).next_frame();
    CHECK(quick.hit(Key::m));
    CHECK_FALSE(quick.down(Key::m));
    INFO("a key that was released can be tapped in the same frame");
    device.press(Key::a).next_frame();
    const Input again = device.release(Key::a).tap(Key::a).next_frame();
    CHECK(again.hit(Key::a));
    CHECK_FALSE(again.down(Key::a));
}

TEST_CASE("keys are independent of each other") {
    SyntheticInput device;
    device.press(Key::shift).next_frame();
    const Input chord = device.press(Key::control).next_frame();
    CHECK(chord.down(Key::shift));
    CHECK_FALSE(chord.hit(Key::shift));
    CHECK(chord.hit(Key::control));
    const Input one_left = device.release(Key::shift).next_frame();
    CHECK_FALSE(one_left.down(Key::shift));
    CHECK(one_left.down(Key::control));
    for (std::size_t index = 0; index < one_left.held.size(); ++index)
        CHECK(one_left.held[index] == (index == static_cast<std::size_t>(Key::control)));
}

TEST_CASE("each mouse button clicks in one frame and stays down until it is released") {
    SyntheticInput device;
    const Input left = device.press_button(MouseButton::left).next_frame();
    CHECK((left.clicked && left.mouse_down));
    CHECK_FALSE((left.right_clicked || left.right_mouse_down));
    const Input both = device.press_button(MouseButton::right).next_frame();
    CHECK_MESSAGE((!both.clicked && both.mouse_down), "the left click is reported once");
    CHECK((both.right_clicked && both.right_mouse_down));
    const Input right_only = device.release_button(MouseButton::left).next_frame();
    CHECK_FALSE(right_only.mouse_down);
    CHECK((right_only.right_mouse_down && !right_only.right_clicked));
    CHECK(nothing_down(device.release_button(MouseButton::right).next_frame()));
}

TEST_CASE("a click is clicked and not down, and the left button is the default") {
    SyntheticInput device;
    const Input left = device.click().next_frame();
    CHECK((left.clicked && !left.mouse_down));
    CHECK_FALSE(left.right_clicked);
    const Input right = device.click(MouseButton::right).next_frame();
    CHECK((right.right_clicked && !right.right_mouse_down));
    CHECK_FALSE(right.clicked);
    CHECK(no_events(device.next_frame()));
    INFO("a click in every frame is an edge in every frame");
    for (int frame = 0; frame < 3; ++frame)
        CHECK(device.click().next_frame().clicked);
}

TEST_CASE("a button that is down cannot go down again and one that is up cannot go up") {
    SyntheticInput device;
    CHECK_THROWS_AS(device.release_button(MouseButton::left), std::logic_error);
    CHECK_THROWS_AS(device.release_button(MouseButton::right), std::logic_error);
    device.press_button(MouseButton::left).next_frame();
    CHECK_THROWS_AS(device.press_button(MouseButton::left), std::logic_error);
    CHECK_THROWS_AS(device.click(), std::logic_error);
    INFO("the other button is not involved");
    CHECK_NOTHROW(device.click(MouseButton::right));
    const Input after = device.next_frame();
    CHECK_MESSAGE((!after.clicked && after.mouse_down), "the refused calls changed nothing");
    CHECK((after.right_clicked && !after.right_mouse_down));
    device.press_button(MouseButton::right).next_frame();
    CHECK_THROWS_AS(device.press_button(MouseButton::right), std::logic_error);
    CHECK_THROWS_AS(device.click(MouseButton::right), std::logic_error);
    const Input both = device.next_frame();
    CHECK((both.mouse_down && both.right_mouse_down && !both.clicked && !both.right_clicked));
}

TEST_CASE("the pointer stays where it was moved") {
    SyntheticInput device;
    CHECK(device.move_to({12.5f, -3}).next_frame().mouse == Vec2{12.5f, -3});
    CHECK(device.next_frame().mouse == Vec2{12.5f, -3});
    CHECK(device.click().next_frame().mouse == Vec2{12.5f, -3});
    CHECK(device.move_to({1, 2}).move_to({640, 480}).next_frame().mouse == Vec2{640, 480});
}

TEST_CASE("the wheel adds up within a frame and is reported once") {
    SyntheticInput device;
    CHECK(device.scroll(1).scroll(-0.25f).next_frame().wheel == 0.75f);
    CHECK(device.next_frame().wheel == 0);
    CHECK(device.scroll(-2).next_frame().wheel == -2);
}

TEST_CASE("typed text is appended in order, reported once and sets no key") {
    SyntheticInput device;
    const Input typed = device.type("75").type("0").next_frame();
    CHECK(typed.text == "750");
    CHECK(std::none_of(typed.pressed.begin(), typed.pressed.end(), [](bool pressed) { return pressed; }));
    CHECK(nothing_down(typed));
    CHECK(device.next_frame().text.empty());
}

TEST_CASE("dropped files are listed in order, reported once and press nothing") {
    SyntheticInput device;
    const Input dropped = device.drop("a.txt").drop("b c.txt").next_frame();
    CHECK(dropped.dropped == std::vector<std::string>{"a.txt", "b c.txt"});
    CHECK(std::none_of(dropped.pressed.begin(), dropped.pressed.end(), [](bool pressed) { return pressed; }));
    CHECK_FALSE(dropped.clicked);
    CHECK(device.next_frame().dropped.empty());
}

TEST_CASE("losing focus releases everything, is reported once and keeps the frame's edges") {
    SyntheticInput device;
    device.press(Key::control).press_button(MouseButton::left).press_button(MouseButton::right);
    device.move_to({5, 6}).next_frame();
    const Input unfocused = device.lose_focus().next_frame();
    CHECK(unfocused.focus_lost);
    CHECK(nothing_down(unfocused));
    CHECK(unfocused.mouse == Vec2{5, 6});
    CHECK(no_events(device.next_frame()));
    INFO("a key pressed before the focus went is still pressed in that frame, as in the runtime");
    const Input pressed_then_lost = device.press(Key::w).lose_focus().next_frame();
    CHECK(pressed_then_lost.hit(Key::w));
    CHECK_FALSE(pressed_then_lost.down(Key::w));
    INFO("losing focus with nothing down is allowed, and a key pressed after it is down");
    const Input lost_then_pressed = device.lose_focus().press(Key::w).next_frame();
    CHECK(lost_then_pressed.focus_lost);
    CHECK(lost_then_pressed.down(Key::w));
}

TEST_CASE("a press the keys do not name is reported once, holds nothing and goes with the keys") {
    SyntheticInput device;
    const Input frame = device.press_other().next_frame();
    CHECK(frame.other_pressed);
    CHECK(nothing_down(frame));
    CHECK_FALSE(kinetra::without_keys(frame).other_pressed);
    CHECK(no_events(device.next_frame()));
}

TEST_CASE("every kind of event of one frame is in the same Input") {
    SyntheticInput device;
    const Input frame =
        device.press(Key::shift).tap(Key::one).type("!").move_to({3, 4}).click().scroll(1).next_frame();
    CHECK((frame.down(Key::shift) && frame.hit(Key::shift)));
    CHECK((frame.hit(Key::one) && !frame.down(Key::one)));
    CHECK(frame.text == "!");
    CHECK(frame.mouse == Vec2{3, 4});
    CHECK(frame.clicked);
    CHECK(frame.wheel == 1);
    const Input next = device.next_frame();
    CHECK(no_events(next));
    CHECK_MESSAGE((next.down(Key::shift) && next.mouse == Vec2{3, 4}), "the state stays");
}

TEST_CASE("a copy of a device carries the state and the pending events") {
    SyntheticInput device;
    device.press(Key::q).click();
    SyntheticInput copy = device;
    CHECK(device.next_frame().hit(Key::q));
    const Input from_copy = copy.next_frame();
    CHECK_MESSAGE((from_copy.hit(Key::q) && from_copy.clicked), "the copy hands out its own events");
    CHECK(from_copy.down(Key::q));
}

TEST_CASE("Key::count is no key and changes nothing") {
    SyntheticInput device;
    device.press(Key::w);
    CHECK_THROWS_AS(device.press(Key::count), std::out_of_range);
    INFO("out_of_range, not logic_error: Key::count is neither up nor down");
    CHECK_THROWS_AS(device.release(Key::count), std::out_of_range);
    CHECK_THROWS_AS(device.tap(Key::count), std::out_of_range);
    const Input frame = device.next_frame();
    for (std::size_t index = 0; index < frame.held.size(); ++index) {
        CHECK(frame.held[index] == (index == static_cast<std::size_t>(Key::w)));
        CHECK(frame.pressed[index] == (index == static_cast<std::size_t>(Key::w)));
    }
}

TEST_CASE("a finger is down from its first frame to its last, and a script says only what fingers do") {
    SyntheticInput device;
    device.touch_down(4, {10, 20});
    const Input down = device.next_frame();
    REQUIRE(down.fingers.size() == 1);
    CHECK(down.fingers[0].started);
    CHECK(down.fingers[0].down);
    CHECK(down.fingers[0].previous.x == 10);
    device.touch_move(4, {40, 60});
    const Input moved = device.next_frame();
    REQUIRE(moved.fingers.size() == 1);
    CHECK_FALSE(moved.fingers[0].started);
    CHECK(moved.fingers[0].previous.x == 10);
    CHECK(moved.fingers[0].position.x == 40);
    CHECK(moved.fingers[0].farthest == doctest::Approx(50));
    CHECK_FALSE(moved.clicked);
    CHECK(moved.mouse.x == 0);
    CHECK_THROWS_AS(device.touch_down(4, {0, 0}), std::logic_error);
    device.touch_up(4);
    const Input up = device.next_frame();
    REQUIRE(up.fingers.size() == 1);
    CHECK(up.fingers[0].ended);
    CHECK_FALSE(up.fingers[0].down);
    CHECK(up.fingers[0].previous.x == 40);
    CHECK(device.next_frame().fingers.empty());
    CHECK_THROWS_AS(device.touch_up(4), std::logic_error);
    CHECK_THROWS_AS(device.touch_move(4, {0, 0}), std::logic_error);
    device.touch_tap(4, {1, 1});
    const Input tap = device.next_frame();
    REQUIRE(tap.fingers.size() == 1);
    CHECK(tap.fingers[0].started);
    CHECK(tap.fingers[0].ended);
}

TEST_CASE("touch events are numbered in order, so fingers that took turns within a frame never met") {
    SyntheticInput device;
    device.touch_down(1, {0, 0});
    device.next_frame();
    device.touch_up(1).touch_tap(2, {5, 5}).touch_down(3, {9, 9});
    const Input frame = device.next_frame();
    REQUIRE(frame.fingers.size() == 3);
    const Finger &first = frame.fingers[0], &second = frame.fingers[1], &third = frame.fingers[2];
    CHECK(first.went_down < first.went_up);
    CHECK(first.went_up < second.went_down);
    CHECK(second.went_down < second.went_up);
    CHECK(third.went_up == 0);
    CHECK_FALSE(overlapped(first, second));
    CHECK_FALSE(overlapped(second, third));
    CHECK_FALSE(overlapped(third, first));
    CHECK(frame.touch_events == third.went_down);
}

TEST_CASE("fingers down together overlap, whatever their order") {
    SyntheticInput device;
    device.touch_down(1, {0, 0}).touch_down(2, {5, 5}).touch_up(1).touch_up(2);
    const Input frame = device.next_frame();
    REQUIRE(frame.fingers.size() == 2);
    CHECK(overlapped(frame.fingers[0], frame.fingers[1]));
    CHECK(overlapped(frame.fingers[1], frame.fingers[0]));
}

TEST_CASE("a file dialog's answer lasts one frame, and a frame takes one") {
    SyntheticInput device;
    const Input chosen = device.choose_file("/tmp/my r\xc3\xa9play.txt").next_frame();
    REQUIRE(chosen.file);
    CHECK(chosen.file->outcome == FileOutcome::chosen);
    CHECK(chosen.file->path == "/tmp/my r\xc3\xa9play.txt");
    CHECK(chosen.dropped.empty());
    CHECK(no_events(device.next_frame()));
    const Input cancelled = device.cancel_file().next_frame();
    REQUIRE(cancelled.file);
    CHECK(cancelled.file->outcome == FileOutcome::cancelled);
    CHECK(cancelled.file->path.empty());
    CHECK(no_events(device.next_frame()));
    const Input failed = device.fail_file("no program").next_frame();
    REQUIRE(failed.file);
    CHECK(failed.file->outcome == FileOutcome::failed);
    CHECK(failed.file->reason == "no program");
    CHECK(no_events(device.next_frame()));
    CHECK_THROWS_AS(device.cancel_file().choose_file("/tmp/x"), std::logic_error);
    CHECK_MESSAGE(device.next_frame().file->outcome == FileOutcome::cancelled, "the first answer stands");
}

TEST_CASE("fingers that touch together keep count of each other") {
    SyntheticInput device;
    device.touch_down(1, {0, 0});
    device.next_frame();
    device.touch_down(2, {5, 5}).touch_up(1);
    const Input both = device.next_frame();
    REQUIRE(both.fingers.size() == 2);
    CHECK(both.fingers[0].company == 1);
    CHECK(both.fingers[1].company == 1);
}
