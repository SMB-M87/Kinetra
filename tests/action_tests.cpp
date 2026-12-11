// Tests for the action layer (include/kinetra/view/actions.h): buttons with their edges over
// frames, chords, directions, the pointer, pan and zoom, the last device, and the overlay
// actions on today's keys. Every frame comes from a SyntheticInput. Header-only, so headless.
#include <kinetra/view/actions.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <cstddef>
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
        {UiAction::confirm, {Key::enter, Key::space}},
        {UiAction::back, {Key::escape}},
        {UiAction::up, {Key::up}},
        {UiAction::down, {Key::down}},
        {UiAction::left, {Key::left}},
        {UiAction::right, {Key::right}},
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
