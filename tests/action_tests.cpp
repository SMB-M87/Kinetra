#include <kinetra/view/actions.h>
#include <kinetra/view/long_press.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <array>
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
enum class Play { fire, jump, count };
enum class Edit { undo, redo, erase, count };

Bindings<Edit> edit_bindings() {
    Bindings<Edit> bindings;
    bindings[Edit::undo] = {{{Key::control, Key::z}}, {}};
    bindings[Edit::redo] = {{{Key::control, Key::y}}, {}};
    bindings[Edit::erase] = {{{Key::del}}, {}};
    return bindings;
}

Bindings<Play> play_bindings() {
    Bindings<Play> bindings;
    bindings[Play::fire] = {{{Key::f}}, {MouseButton::left}};
    bindings[Play::jump] = {{{Key::space}}, {}};
    return bindings;
}

template <typename A = kinetra::NoAction> struct Reader {
    Bindings<A> bindings{};
    SyntheticInput device{};
    Actions<A> last{};
    const Actions<A> &frame() {
        last = kinetra::read_actions(device.next_frame(), bindings, last);
        return last;
    }
};
}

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

TEST_CASE("an editor's Ctrl+Z, Ctrl+Y and Delete each start their own action, once per press") {
    Reader<Edit> reader{edit_bindings()};
    const auto started = [&reader] {
        const auto &actions = reader.frame();
        return std::array{actions[Edit::undo].started, actions[Edit::redo].started,
                          actions[Edit::erase].started};
    };
    const std::array none{false, false, false};
    reader.device.tap(Key::z);
    reader.device.tap(Key::y);
    CHECK_MESSAGE(started() == none, "the letters alone are no undo or redo");
    reader.device.press(Key::control);
    CHECK(started() == none);
    for (int press = 0; press < 2; ++press) {
        reader.device.press(Key::z);
        CHECK(started() == std::array{true, false, false});
        CHECK_MESSAGE(started() == none, "a held Z undoes one step");
        reader.device.release(Key::z);
        CHECK(started() == none);
    }
    reader.device.tap(Key::y);
    CHECK(started() == std::array{false, true, false});
    reader.device.release(Key::control);
    CHECK(started() == none);
    reader.device.tap(Key::backspace);
    CHECK_MESSAGE(started() == none, "Backspace is not Delete");
    reader.device.tap(Key::del);
    CHECK(started() == std::array{false, false, true});
    CHECK(reader.last.device == Device::keyboard);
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
    CHECK(start.pan.x == 0);
    CHECK(start.pan.y == 0);
    reader.device.move_to({125, 90});
    const auto drag = reader.frame();
    CHECK(drag.pan.x == 15);
    CHECK(drag.pan.y == -5);
    CHECK(reader.frame().pan.x == 0);
    reader.device.release_button(MouseButton::right).move_to({200, 200});
    const auto released = reader.frame();
    CHECK_FALSE(released.panning);
    CHECK(released.pan.x == 0);
}

namespace {
Reader<> left_drag_reader() {
    Reader<> reader;
    reader.bindings.point = {};
    reader.bindings.drag = {{}, {MouseButton::left}};
    reader.device.move_to({100, 100});
    reader.frame();
    return reader;
}
}

TEST_CASE("a drag button that stays within the tap slop points once, on its release") {
    auto reader = left_drag_reader();
    reader.device.press_button(MouseButton::left).move_to({104, 103});
    const auto down = reader.frame();
    CHECK_FALSE(down.point.started);
    CHECK_FALSE(down.panning);
    CHECK(down.drag_from == Vec2{104, 103});
    reader.device.move_to({108, 106});
    const auto held = reader.frame();
    CHECK_FALSE(held.point.started);
    CHECK_FALSE(held.dragging);
    CHECK(held.pan == Vec2{});
    reader.device.release_button(MouseButton::left);
    const auto up = reader.frame();
    CHECK(up.point.started);
    CHECK(up.point.position == Vec2{108, 106});
    CHECK_FALSE(up.drag_from);
    CHECK_FALSE(reader.frame().point.started);
}

TEST_CASE("a drag button pressed and released within one frame points in that frame") {
    auto reader = left_drag_reader();
    reader.device.click();
    const auto click = reader.frame();
    CHECK(click.point.started);
    CHECK(click.point.position == Vec2{100, 100});
    CHECK_FALSE(click.drag_from);
}

TEST_CASE("a drag button past the tap slop pans by the pointer's movement and points nowhere") {
    auto reader = left_drag_reader();
    reader.device.press_button(MouseButton::left);
    reader.frame();
    reader.device.move_to({125, 90});
    const auto past = reader.frame();
    CHECK(past.dragging);
    CHECK(past.panning);
    CHECK(past.pan == Vec2{25, -10});
    CHECK(past.drag_from == Vec2{100, 100});
    reader.device.move_to({120, 95});
    const auto back = reader.frame();
    CHECK(back.dragging);
    CHECK(back.pan == Vec2{-5, 5});
    reader.device.release_button(MouseButton::left);
    const auto up = reader.frame();
    CHECK_FALSE(up.point.started);
    CHECK_FALSE(up.panning);
    CHECK_FALSE(up.dragging);
    CHECK(up.pan == Vec2{});
}

TEST_CASE("a drag button's press that the application lets go neither pans nor points") {
    auto reader = left_drag_reader();
    reader.device.press_button(MouseButton::left);
    REQUIRE(reader.frame().drag_from);
    reader.last.drag_from.reset();
    reader.device.move_to({160, 100});
    const auto moved = reader.frame();
    CHECK_FALSE(moved.drag_from);
    CHECK_FALSE(moved.panning);
    CHECK(moved.pan == Vec2{});
    reader.device.release_button(MouseButton::left);
    CHECK_FALSE(reader.frame().point.started);
}

TEST_CASE("a drag button already held when reading starts neither pans nor points") {
    Reader<> reader;
    reader.bindings.point = {};
    reader.bindings.drag = {{}, {MouseButton::left}};
    reader.device.press_button(MouseButton::left);
    reader.device.next_frame();
    reader.device.move_to({160, 100});
    const auto first = reader.frame();
    CHECK_FALSE(first.drag_from);
    CHECK_FALSE(first.panning);
    reader.device.release_button(MouseButton::left);
    CHECK_FALSE(reader.frame().point.started);
}

TEST_CASE("without a drag binding the left button points at its press, as before") {
    Reader<> reader;
    reader.device.press_button(MouseButton::left).move_to({140, 60});
    const auto down = reader.frame();
    CHECK(down.point.started);
    CHECK(down.point.held);
    CHECK_FALSE(down.drag_from);
    reader.device.move_to({200, 60});
    CHECK_FALSE(reader.frame().panning);
}

TEST_CASE("a drag button released past the tap slop points nowhere, as a finger lifted there taps nowhere") {
    auto reader = left_drag_reader();
    reader.device.press_button(MouseButton::left);
    reader.frame();
    reader.device.move_to({160, 100}).release_button(MouseButton::left);
    const auto flick = reader.frame();
    CHECK_FALSE(flick.point.started);

    reader.device.touch_down(1, {100, 100});
    reader.frame();
    reader.device.touch_move(1, {160, 100}).touch_up(1);
    CHECK_FALSE(reader.frame().point.started);
}

TEST_CASE("a drag button moved exactly the click slop still points, a hair past it pans") {
    auto reader = left_drag_reader();
    const float slop = kinetra::GestureThresholds{}.click_slop;
    reader.device.press_button(MouseButton::left);
    reader.frame();
    reader.device.move_to({100 + slop, 100});
    CHECK_FALSE(reader.frame().dragging);
    reader.device.release_button(MouseButton::left);
    CHECK(reader.frame().point.started);

    reader.device.move_to({100, 100}).press_button(MouseButton::left);
    reader.frame();
    reader.device.move_to({100 + slop + 0.5f, 100});
    CHECK(reader.frame().dragging);
    reader.device.release_button(MouseButton::left);
    CHECK_FALSE(reader.frame().point.started);

    reader.device.touch_down(1, {100, 100});
    reader.frame();
    reader.device.touch_move(1, {100 + slop, 100});
    CHECK_FALSE(reader.frame().panning);
    reader.device.touch_up(1);
    CHECK(reader.frame().point.started);
}

TEST_CASE("a finger that drifts up to a third of a touch target is still a tap, past it pans") {
    const float slop = kinetra::GestureThresholds{}.tap_slop;
    CHECK(slop == doctest::Approx(kinetra::min_touch_target / 3));
    CHECK(slop > kinetra::GestureThresholds{}.click_slop);
    CHECK(slop >= 14);
    for (const Vec2 drift : {Vec2{14, 0}, Vec2{0, -14}, Vec2{10, 10}}) {
        auto reader = left_drag_reader();
        reader.device.touch_down(1, {200, 400});
        reader.frame();
        reader.device.touch_move(1, Vec2{200, 400} + drift);
        CHECK_FALSE(reader.frame().panning);
        reader.device.touch_up(1);
        const auto lifted = reader.frame();
        CHECK(lifted.point.started);
        CHECK(lifted.point.position == Vec2{200, 400} + drift);
    }
    auto reader = left_drag_reader();
    reader.device.touch_down(1, {200, 400});
    reader.frame();
    reader.device.touch_move(1, {200 + slop + 1, 400});
    CHECK(reader.frame().panning);
    reader.device.touch_up(1);
    CHECK_FALSE(reader.frame().point.started);
}

TEST_CASE("a mouse drag pans as far as a finger dragged along the same path, and neither points") {
    const std::array<Vec2, 4> path{Vec2{104, 100}, Vec2{130, 100}, Vec2{105, 100}, Vec2{90, 100}};

    auto mouse = left_drag_reader();
    mouse.device.press_button(MouseButton::left);
    mouse.frame();
    Vec2 mouse_pan{};
    for (const Vec2 at : path) {
        mouse.device.move_to(at);
        mouse_pan = mouse_pan + mouse.frame().pan;
    }
    mouse.device.release_button(MouseButton::left);
    const auto mouse_up = mouse.frame();
    mouse_pan = mouse_pan + mouse_up.pan;

    auto finger = left_drag_reader();
    finger.device.touch_down(1, {100, 100});
    finger.frame();
    Vec2 finger_pan{};
    for (const Vec2 at : path) {
        finger.device.touch_move(1, at);
        finger_pan = finger_pan + finger.frame().pan;
    }
    finger.device.touch_up(1);
    const auto finger_up = finger.frame();
    finger_pan = finger_pan + finger_up.pan;

    CHECK(finger_pan == Vec2{-14, 0});
    CHECK(mouse_pan == finger_pan);
    CHECK_FALSE(mouse_up.point.started);
    CHECK_FALSE(finger_up.point.started);
}

TEST_CASE("a drag button let go by a lost focus points nowhere") {
    auto reader = left_drag_reader();
    reader.device.press_button(MouseButton::left);
    REQUIRE(reader.frame().drag_from);
    reader.device.lose_focus();
    const auto lost = reader.frame();
    CHECK_FALSE(lost.point.started);
    CHECK_FALSE(lost.panning);
}

TEST_CASE("without_keys clears only the keys named") {
    SyntheticInput device;
    device.press(Key::up).press(Key::pad_a).press(Key::space);
    const std::array<Key, 2> steering{Key::up, Key::pad_a};
    const auto input = kinetra::without_keys(device.next_frame(), steering);
    CHECK_FALSE(input.down(Key::up));
    CHECK_FALSE(input.hit(Key::up));
    CHECK_FALSE(input.down(Key::pad_a));
    CHECK(input.down(Key::space));
    CHECK(input.hit(Key::space));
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
    CHECK(reader.frame().device == Device::keyboard);
    reader.device.move_to({5, 5});
    CHECK(reader.frame().device == Device::mouse);
    reader.device.type("x");
    CHECK(reader.frame().device == Device::keyboard);
    reader.device.scroll(1);
    CHECK(reader.frame().device == Device::mouse);
    reader.device.tap(Key::m).click();
    CHECK(reader.frame().device == Device::keyboard);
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
        {UiAction::next_view, {Key::tab}},
    };
    REQUIRE(keys.size() + 1 == kinetra::action_count<UiAction>);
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
    CHECK_FALSE(down.point.started);
    CHECK_FALSE(down.point.held);
    CHECK(down.point.position.x == 100);
    CHECK(down.mouse.x == 5);
    CHECK(down.device == Device::touch);
    reader.device.touch_move(1, {104, 83}).touch_up(1);
    const auto tap = reader.frame();
    CHECK(tap.point.started);
    CHECK_FALSE(tap.point.held);
    CHECK(tap.point.position.x == 104);
    CHECK(tap.point.position.y == 83);
    CHECK(tap.pan.x == 0);
    const auto after = reader.frame();
    CHECK_FALSE(after.point.started);
    CHECK(after.point.position.x == 5);
    CHECK(after.device == Device::touch);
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
    CHECK_FALSE(within.panning);
    CHECK(within.pan.x == 0);
    reader.device.touch_move(1, {130, 90});
    const auto drag = reader.frame();
    CHECK(drag.panning);
    CHECK(drag.pan.x == 25);
    CHECK(drag.pan.y == -10);
    const auto still = reader.frame();
    CHECK(still.panning);
    CHECK(still.pan.x == 0);
    reader.device.touch_move(1, {101, 100}).touch_up(1);
    const auto up = reader.frame();
    CHECK_FALSE(up.point.started);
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
    reader.device.touch_move(2, {220, 100});
    const auto spread = reader.frame();
    CHECK(spread.zoom == doctest::Approx(2));
    CHECK_FALSE(spread.panning);
    reader.device.touch_move(1, {160, 100});
    CHECK(reader.frame().zoom == doctest::Approx(-1.5));
    CHECK(reader.frame().zoom == 0);
    reader.device.touch_up(1).touch_up(2);
    CHECK_FALSE(reader.frame().point.started);
}

TEST_CASE("two fingers at once are no tap, not even the one that stays last") {
    Reader<> reader;
    reader.device.touch_down(1, {50, 50}).touch_down(2, {200, 50});
    reader.frame();
    reader.device.touch_up(1);
    CHECK_FALSE(reader.frame().point.started);
    reader.device.touch_up(2);
    CHECK_FALSE(reader.frame().point.started);
    reader.device.touch_tap(3, {10, 10});
    CHECK(reader.frame().point.started);
}

TEST_CASE("a second finger taps while the first drags: the tap counts once and the drag goes on (#856)") {
    Reader<> reader;
    reader.device.touch_down(1, {50, 300});
    reader.frame();
    reader.device.touch_move(1, {90, 300});
    CHECK(reader.frame().pan == Vec2{40, 0});
    reader.device.touch_down(2, {400, 60});
    const auto joined = reader.frame();
    CHECK_FALSE(joined.point.started);
    CHECK_FALSE(joined.panning);
    reader.device.touch_move(1, {100, 310}).touch_move(2, {403, 62}).touch_up(2);
    const auto tap = reader.frame();
    CHECK(tap.point.started);
    CHECK(tap.point.position == Vec2{403, 62});
    CHECK(tap.panning);
    CHECK(tap.pan == Vec2{10, 10});
    reader.device.touch_move(1, {120, 310});
    const auto after = reader.frame();
    CHECK_FALSE(after.point.started);
    CHECK(after.panning);
    CHECK(after.pan == Vec2{20, 0});
    reader.device.touch_tap(3, {400, 200});
    const auto within = reader.frame();
    CHECK(within.point.started);
    CHECK(within.point.position == Vec2{400, 200});
    CHECK(within.panning);
    reader.device.touch_up(1);
    CHECK_FALSE(reader.frame().point.started);
}

TEST_CASE("a second finger taps while the first rests: the tap counts once, the first never taps (#856)") {
    Reader<> reader;
    reader.device.touch_down(1, {50, 300});
    REQUIRE(reader.frame().press);
    reader.device.touch_tap(2, {400, 60});
    const auto tap = reader.frame();
    CHECK(tap.point.started);
    CHECK(tap.point.position == Vec2{400, 60});
    CHECK_FALSE(tap.panning);
    CHECK(tap.zoom == 0);
    CHECK_FALSE(tap.press);
    const auto after = reader.frame();
    CHECK_FALSE(after.point.started);
    CHECK_FALSE(after.press);
    reader.device.touch_up(1);
    CHECK_FALSE(reader.frame().point.started);
}

TEST_CASE("a second finger that moves past the slop, or outlives the first, is no tap (#856)") {
    Reader<> reader;
    reader.device.touch_down(1, {50, 300});
    reader.frame();
    reader.device.touch_down(2, {400, 60}).touch_move(2, {440, 60}).touch_move(2, {400, 60}).touch_up(2);
    CHECK_FALSE(reader.frame().point.started);
    reader.device.touch_down(3, {400, 60});
    reader.frame();
    reader.device.touch_up(1);
    CHECK_FALSE(reader.frame().point.started);
    reader.device.touch_up(3);
    CHECK_FALSE(reader.frame().point.started);
}

TEST_CASE("of three fingers only the last one down taps, and only while both others stay (#856)") {
    Reader<> reader;
    reader.device.touch_down(1, {50, 300});
    reader.frame();
    reader.device.touch_down(2, {400, 60});
    reader.frame();
    reader.device.touch_tap(3, {200, 200});
    const auto tap = reader.frame();
    CHECK(tap.point.started);
    CHECK(tap.point.position == Vec2{200, 200});
    reader.device.touch_up(2);
    CHECK_FALSE(reader.frame().point.started);
    reader.device.touch_up(1);
    CHECK_FALSE(reader.frame().point.started);
}

TEST_CASE("a second finger that lifts just before the first within one frame taps once, there (#856)") {
    Reader<> reader;
    reader.device.touch_down(1, {50, 300});
    reader.frame();
    reader.device.touch_down(2, {400, 60});
    reader.frame();
    reader.device.touch_up(2).touch_up(1);
    const auto tap = reader.frame();
    CHECK(tap.point.started);
    CHECK(tap.point.position == Vec2{400, 60});
    CHECK_FALSE(tap.panning);
    CHECK_FALSE(reader.frame().point.started);
}

TEST_CASE("a second finger that lifts just after the first within one frame is no tap (#856)") {
    Reader<> reader;
    reader.device.touch_down(1, {50, 300});
    reader.frame();
    reader.device.touch_down(2, {400, 60});
    reader.frame();
    reader.device.touch_up(1).touch_up(2);
    CHECK_FALSE(reader.frame().point.started);
    CHECK_FALSE(reader.frame().point.started);
}

TEST_CASE("two taps of one finger beside a dragging finger within one frame: the last one points (#856)") {
    Reader<> reader;
    reader.device.touch_down(1, {50, 300});
    reader.frame();
    reader.device.touch_move(1, {90, 300});
    reader.frame();
    reader.device.touch_tap(2, {400, 60}).touch_move(1, {95, 320}).touch_tap(2, {300, 80});
    const auto taps = reader.frame();
    CHECK(taps.point.started);
    CHECK(taps.point.position == Vec2{300, 80});
    CHECK(taps.panning);
    CHECK(taps.pan == Vec2{5, 20});
    const auto after = reader.frame();
    CHECK_FALSE(after.point.started);
    CHECK(after.panning);
    CHECK(after.pan == Vec2{});
}

TEST_CASE("the last of three fingers is no tap once the finger between them has lifted (#856)") {
    Reader<> reader;
    reader.device.touch_down(1, {50, 300});
    reader.frame();
    reader.device.touch_down(2, {400, 60});
    reader.frame();
    reader.device.touch_down(3, {200, 200});
    reader.frame();
    reader.device.touch_up(2);
    CHECK_FALSE(reader.frame().point.started);
    reader.device.touch_up(3);
    CHECK_FALSE(reader.frame().point.started);
    reader.device.touch_up(1);
    CHECK_FALSE(reader.frame().point.started);
}

TEST_CASE("a pinch whose second finger rests and lifts first ends with a tap there: the known edge (#984)") {
    Reader<> reader;
    reader.device.touch_down(1, {100, 100}).touch_down(2, {140, 100});
    reader.frame();
    reader.device.touch_move(1, {20, 100});
    const auto spread = reader.frame();
    CHECK(spread.zoom == doctest::Approx(2));
    CHECK_FALSE(spread.point.started);
    reader.device.touch_up(2);
    const auto lifted = reader.frame();
    CHECK(lifted.point.started);
    CHECK(lifted.point.position == Vec2{140, 100});
    reader.device.touch_up(1);
    CHECK_FALSE(reader.frame().point.started);
}

TEST_CASE("thumbs that take turns within one frame each tap: one up, then the other down") {
    Reader<> reader;
    reader.device.touch_down(1, {50, 50});
    reader.frame();
    reader.device.touch_up(1).touch_down(2, {200, 50});
    auto actions = reader.frame();
    CHECK(actions.point.started);
    CHECK(actions.point.position == Vec2{50, 50});
    CHECK_FALSE(actions.panning);
    reader.device.touch_up(2);
    actions = reader.frame();
    CHECK(actions.point.started);
    CHECK(actions.point.position == Vec2{200, 50});
    reader.device.touch_down(3, {50, 50});
    reader.frame();
    reader.device.touch_down(4, {200, 50}).touch_up(3);
    CHECK_FALSE(reader.frame().point.started);
    reader.device.touch_up(4);
    CHECK_FALSE(reader.frame().point.started);
}

TEST_CASE("a finger at rest presses, the same touch from frame to frame, until it drags, shares or lifts") {
    Reader<> reader;
    reader.device.touch_down(1, {50, 50});
    const auto first = reader.frame();
    REQUIRE(first.press);
    CHECK(first.press->position == Vec2{50, 50});
    reader.device.touch_move(1, {55, 50});
    const auto still = reader.frame();
    REQUIRE(still.press);
    CHECK(still.press->position == Vec2{55, 50});
    CHECK(still.press->touch == first.press->touch);
    reader.device.touch_move(1, {70, 50});
    CHECK_FALSE(reader.frame().press);
    reader.device.touch_move(1, {50, 50});
    CHECK_FALSE(reader.frame().press);
    reader.device.touch_up(1);
    CHECK_FALSE(reader.frame().press);

    reader.device.touch_down(2, {50, 50});
    const auto again = reader.frame();
    REQUIRE(again.press);
    CHECK(again.press->touch != first.press->touch);
    reader.device.touch_down(3, {200, 50});
    CHECK_FALSE(reader.frame().press);
    reader.device.touch_up(3);
    CHECK_FALSE(reader.frame().press);
    reader.device.touch_up(2);
    reader.frame();
    reader.device.touch_tap(4, {10, 10});
    CHECK_FALSE(reader.frame().press);
}

TEST_CASE("the finger left down after another lifted drags in that same frame") {
    Reader<> reader;
    reader.device.touch_down(1, {50, 50}).touch_down(2, {200, 50});
    reader.frame();
    reader.device.touch_up(1).touch_move(2, {240, 50});
    const auto actions = reader.frame();
    CHECK(actions.panning);
    CHECK(actions.pan == Vec2{40, 0});
    CHECK_FALSE(actions.point.started);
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
    CHECK(reader.frame().device == Device::touch);
    reader.device.press_button(MouseButton::right);
    reader.frame();
    reader.device.move_to({20, 15});
    const auto pan = reader.frame();
    CHECK(pan.pan.x == 10);
    CHECK(pan.pan.y == 5);
    CHECK(pan.device == Device::mouse);
}

TEST_CASE(
    "a mouse click while a finger rests points at the mouse, and the resting finger still points between") {
    Reader<> reader;
    reader.device.move_to({40, 30});
    reader.frame();
    reader.device.touch_down(1, {300, 200});
    const auto resting = reader.frame().point;
    CHECK(resting.position.x == 300);
    CHECK_FALSE(resting.started);
    reader.device.press_button(MouseButton::left);
    const auto clicked = reader.frame().point;
    CHECK(clicked.started);
    CHECK(clicked.position.x == 40);
    CHECK(clicked.position.y == 30);
    reader.device.move_to({60, 35});
    const auto held = reader.frame().point;
    CHECK(held.held);
    CHECK(held.position.x == 60);
    reader.device.release_button(MouseButton::left);
    CHECK(reader.frame().point.position.x == 300);
    reader.device.touch_up(1);
    const auto lifted = reader.frame().point;
    CHECK(lifted.started);
    CHECK(lifted.position.x == 300);
}

TEST_CASE("a tap while the mouse button is held points where the finger tapped") {
    Reader<> reader;
    reader.device.move_to({40, 30}).press_button(MouseButton::left);
    REQUIRE(reader.frame().point.held);
    reader.device.touch_tap(1, {300, 200});
    const auto tapped = reader.frame().point;
    CHECK(tapped.started);
    CHECK(tapped.position.x == 300);
    CHECK(tapped.position.y == 200);
}

TEST_CASE("two whole taps within one frame: the pointer taps where the last one went down") {
    Reader<> reader;
    reader.device.touch_tap(1, {50, 50}).touch_tap(2, {200, 60});
    const auto actions = reader.frame();
    CHECK(actions.point.started);
    CHECK(actions.point.position == Vec2{200, 60});
    CHECK_FALSE(actions.panning);
}

TEST_CASE("a press names its finger: the same number while it rests, a new one for a new finger") {
    Reader<> reader;
    reader.device.touch_down(1, {50, 50});
    const auto first = reader.frame().press;
    REQUIRE(first);
    CHECK(first->position == Vec2{50, 50});
    const auto later = reader.frame().press;
    REQUIRE(later);
    CHECK(later->touch == first->touch);
    reader.device.touch_up(1);
    CHECK_FALSE(reader.frame().press);
    reader.device.touch_down(1, {50, 50});
    const auto again = reader.frame().press;
    REQUIRE(again);
    CHECK(again->touch != first->touch);
}

TEST_CASE("a long press times Actions::press: a tap, a drag or a long press, never two of them (#1053)") {
    constexpr double frame = 0.1;
    Reader<> reader;
    kinetra::LongPress hold;
    const auto step = [&](double elapsed = 0.1) { return hold.update(reader.frame().press, elapsed); };

    SUBCASE("at rest for 0.4 s: a long press, once, and its lift is released with the tap it reads") {
        reader.device.touch_down(1, {100, 100});
        CHECK_FALSE(step());
        CHECK(hold.pressing()->share == 0.f);
        CHECK_FALSE(step());
        CHECK(hold.pressing()->share == doctest::Approx(0.25));
        reader.device.touch_move(1, {104, 103});
        CHECK_FALSE(step());
        CHECK_FALSE(step());
        const auto fired = step();
        REQUIRE(fired);
        CHECK(fired->at == Vec2{104, 103});
        CHECK(hold.pressed() == fired->touch);
        CHECK_FALSE(hold.pressing());
        for (int more = 0; more < 10; ++more)
            CHECK_FALSE(step());
        reader.device.touch_up(1);
        CHECK_FALSE(step());
        CHECK(hold.released());
        CHECK(reader.last.point.started);
        CHECK_FALSE(hold.pressed());
        CHECK_FALSE(step());
        CHECK_FALSE(hold.released());
    }
    SUBCASE("up before the hold time: a tap, and no long press") {
        reader.device.touch_down(1, {100, 100});
        CHECK_FALSE(step());
        CHECK_FALSE(step());
        reader.device.touch_up(1);
        CHECK_FALSE(step());
        CHECK_FALSE(hold.released());
        CHECK(reader.last.point.started);
    }
    SUBCASE("past the slop: a drag, and no long press however long it then rests") {
        reader.device.touch_down(1, {100, 100});
        CHECK_FALSE(step());
        reader.device.touch_move(1, {120, 100});
        CHECK_FALSE(step());
        CHECK(reader.last.panning);
        reader.device.touch_move(1, {100, 100});
        for (int more = 0; more < 10; ++more)
            CHECK_FALSE(step());
        CHECK_FALSE(hold.pressing());
    }
    SUBCASE("a long press that then drags is released, and its finger presses no more") {
        reader.device.touch_down(1, {100, 100});
        for (int more = 0; more < 5; ++more)
            step();
        REQUIRE(hold.pressed());
        reader.device.touch_move(1, {130, 100});
        CHECK_FALSE(step());
        CHECK(hold.released());
        for (int more = 0; more < 10; ++more)
            CHECK_FALSE(step());
    }
    SUBCASE("a second free finger ends it: a pinch is no long press") {
        reader.device.touch_down(1, {100, 100});
        CHECK_FALSE(step());
        reader.device.touch_down(2, {300, 100});
        for (int more = 0; more < 10; ++more)
            CHECK_FALSE(step());
        CHECK_FALSE(hold.pressing());
    }
    SUBCASE("a new finger starts from zero") {
        reader.device.touch_down(1, {100, 100});
        CHECK_FALSE(step());
        CHECK_FALSE(step(0.3));
        reader.device.touch_up(1);
        CHECK_FALSE(step());
        reader.device.touch_down(1, {100, 100});
        CHECK_FALSE(step());
        CHECK_FALSE(step(0.3));
        CHECK(step(0.1));
    }
    SUBCASE("the frame a press first shows counts no time, nor does a bad elapsed") {
        reader.device.touch_down(1, {100, 100});
        CHECK_FALSE(step(10.0));
        CHECK_FALSE(step(-1.0));
        CHECK_FALSE(step(std::numeric_limits<double>::quiet_NaN()));
        CHECK_FALSE(step(std::numeric_limits<double>::infinity()));
        CHECK(hold.pressing()->share == 0.f);
        CHECK(step(0.4));
    }
    SUBCASE("losing the focus ends the press and releases a long press") {
        reader.device.touch_down(1, {100, 100});
        CHECK_FALSE(step());
        CHECK(step(1.0));
        reader.device.lose_focus();
        CHECK_FALSE(step());
        CHECK(hold.released());
        CHECK_FALSE(reader.last.point.started);
    }
    SUBCASE("a longer hold time waits longer, and a bad one is 0.4 s") {
        kinetra::LongPress slow(1.0);
        reader.device.touch_down(1, {100, 100});
        CHECK_FALSE(slow.update(reader.frame().press, frame));
        CHECK_FALSE(slow.update(reader.frame().press, 0.5));
        CHECK(slow.pressing()->share == doctest::Approx(0.5));
        CHECK(slow.update(reader.frame().press, 0.5));
        kinetra::LongPress bad(-1.0);
        reader.device.touch_up(1);
        reader.frame();
        reader.device.touch_down(2, {100, 100});
        CHECK_FALSE(bad.update(reader.frame().press, frame));
        CHECK(bad.update(reader.frame().press, 0.4));
    }
}

TEST_CASE("a press that ends as another begins in the same frame hands the next touch nothing (#1053)") {
    Reader<> reader;
    kinetra::LongPress hold;
    const auto step = [&](double elapsed) { return hold.update(reader.frame().press, elapsed); };

    SUBCASE("a long press lifts as a new finger lands: released, and the new touch starts from zero") {
        reader.device.touch_down(1, {100, 100});
        CHECK_FALSE(step(0.1));
        const auto fired = step(0.4);
        REQUIRE(fired);
        reader.device.touch_up(1).touch_down(2, {200, 100});
        CHECK_FALSE(step(0.1));
        CHECK(hold.released());
        CHECK(reader.last.point.started);
        CHECK_FALSE(hold.pressed());
        REQUIRE(hold.pressing());
        CHECK(hold.pressing()->touch != fired->touch);
        CHECK(hold.pressing()->share == 0.f);
        CHECK_FALSE(step(0.3));
        CHECK_FALSE(hold.released());
        CHECK(step(0.1));
    }
    SUBCASE("a press on its way lifts as a new finger lands: the new touch inherits no time") {
        reader.device.touch_down(1, {100, 100});
        CHECK_FALSE(step(0.1));
        CHECK_FALSE(step(0.3));
        reader.device.touch_up(1).touch_down(2, {200, 100});
        CHECK_FALSE(step(0.1));
        CHECK_FALSE(hold.released());
        REQUIRE(hold.pressing());
        CHECK(hold.pressing()->share == 0.f);
        CHECK_FALSE(step(0.3));
        CHECK(step(0.1));
    }
}

TEST_CASE("the finger tap slop grows with the display density, so a dense X11 screen keeps a finger's drift "
          "a tap") {
    const float slop = kinetra::GestureThresholds{}.tap_slop;
    const auto lifted_after = [](Vec2 drift, float density) {
        kinetra::SyntheticInput device;
        device.touch_down(1, {200, 400});
        device.next_frame();
        device.touch_move(1, Vec2{200, 400} + drift).touch_up(1);
        kinetra::Input input = device.next_frame();
        input.density = density;
        return kinetra::read_gestures(input);
    };
    const Vec2 drift{slop * 1.5f, 0};
    CHECK_FALSE(lifted_after(drift, 1).tap);
    CHECK(lifted_after(drift, 2).tap == Vec2{200, 400} + drift);
    CHECK_FALSE(lifted_after({slop * 2 + 1, 0}, 2).tap);
    CHECK(lifted_after({slop * 2 - 0.5f, 0}, 2).tap);
    CHECK(lifted_after({slop - 0.5f, 0}, 0.5f).tap);
    CHECK_FALSE(lifted_after({slop + 1, 0}, 0.5f).tap);
    kinetra::SyntheticInput device;
    device.touch_down(1, {200, 400});
    device.next_frame();
    device.touch_move(1, Vec2{200, 400} + drift);
    kinetra::Input held = device.next_frame();
    held.density = 2;
    CHECK_FALSE(kinetra::read_gestures(held).dragging);
    held.density = 1;
    CHECK(kinetra::read_gestures(held).dragging);
    CHECK(kinetra::GestureThresholds{}.tap_slop_at(2) == doctest::Approx(slop * 2));
    CHECK(kinetra::GestureThresholds{}.tap_slop_at(0.5f) == slop);
}

TEST_CASE("the finger tap slop stops growing at the largest display density") {
    const float slop = kinetra::GestureThresholds{}.tap_slop;
    const auto held_after = [](Vec2 drift, float density) {
        kinetra::SyntheticInput device;
        device.touch_down(1, {200, 400});
        device.next_frame();
        device.touch_move(1, Vec2{200, 400} + drift);
        kinetra::Input input = device.next_frame();
        input.density = density;
        return kinetra::read_gestures(input);
    };
    CHECK_FALSE(held_after({slop * 3.5f, 0}, 4).dragging);
    CHECK_MESSAGE(held_after({slop * 5, 0}, 8).dragging, "density 8 counts as 4, so 5 slops is a drag");
    CHECK_FALSE(held_after({slop * 1.2f, 0}, 1.5f).dragging);
    CHECK(held_after({slop * 1.6f, 0}, 1.5f).dragging);
}
