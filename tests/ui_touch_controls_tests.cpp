#include <kinetra/runtime/ui/touch_controls.h>
#include <kinetra/view/long_press.h>
#include <kinetra/view/synthetic_input.h>

#include <doctest/doctest.h>

#include <array>
#include <cmath>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

using kinetra::Actions;
using kinetra::Bindings;
using kinetra::Device;
using kinetra::Key;
using kinetra::SyntheticInput;
using kinetra::Vec2;
using kinetra::ui::action_button;
using kinetra::ui::action_stick;
using kinetra::ui::floating;
using kinetra::ui::move_stick;
using kinetra::ui::TouchControls;
using kinetra::ui::TouchCorner;
using kinetra::ui::TouchStyle;

namespace {
enum class Play { fire, jump, count };

constexpr Vec2 viewport{400, 400};
constexpr Vec2 left_stick{72, 328}, right_stick{328, 328}, button{350, 240};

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
    void show() {
        device.touch_tap(99, {200, 100});
        frame();
        REQUIRE(controls.shown());
    }
};

bool near(float a, float b) {
    return std::abs(a - b) < 1e-4f;
}

std::vector<kinetra::ui::ExplainEntry> explained(const TouchControls<Play> &controls,
                                                 std::span<const std::string_view> cards) {
    SyntheticInput device;
    const auto input = device.next_frame();
    const auto theme = kinetra::ui::default_theme();
    kinetra::ui::FrameState state{};
    kinetra::ui::Frame frame(input, theme, 1, state);
    controls.explain(frame, cards);
    return frame.explained().entries();
}

struct FloatingReader {
    SyntheticInput device;
    TouchControls<Play> controls;
    Bindings<Play> bindings{};
    Actions<Play> previous{};

    explicit FloatingReader(TouchStyle style = {})
        : controls({floating(move_stick<Play>(TouchCorner::bottom_left)),
                    floating(action_stick(Play::fire, TouchCorner::bottom_right, "FIRE")),
                    floating(action_button(Play::jump, "JUMP", TouchCorner::bottom_right))},
                   style) {}

    Actions<Play> frame() {
        return previous = controls.read(device.next_frame(), bindings, previous, viewport);
    }
    void show() {
        device.touch_tap(99, {200, 100});
        frame();
        REQUIRE(controls.shown());
    }
};
}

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
    reader.device.touch_down(1, left_stick);
    reader.frame();
    CHECK_FALSE(reader.controls.holds(1));
    CHECK(reader.controls.shown());
    reader.device.touch_up(1);
    reader.frame();
    reader.device.press(Key::d);
    const auto keys = reader.frame();
    CHECK_FALSE(reader.controls.shown());
    CHECK(keys.move == Vec2{1, 0});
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
    reader.device.touch_move(1, left_stick + Vec2{5, 0});
    actions = reader.frame();
    CHECK(actions.move == Vec2{});
    CHECK(reader.controls.states()[0].knob == Vec2{5, 0});
    reader.device.touch_move(1, left_stick + Vec2{0, -24});
    actions = reader.frame();
    CHECK(near(actions.move.y, (0.5f - 0.15f) / 0.85f));
    CHECK(near(actions.move.x, 0));
    reader.device.touch_move(1, left_stick + Vec2{100, 0});
    actions = reader.frame();
    CHECK(near(actions.move.x, 1));
    CHECK(reader.controls.states()[0].knob == Vec2{48, 0});
    CHECK(actions.pan == Vec2{});
    CHECK_FALSE(actions.panning);
    CHECK_FALSE(actions.point.started);
    CHECK(actions.device == Device::touch);
    reader.device.touch_up(1);
    actions = reader.frame();
    CHECK(actions.move == Vec2{});
    CHECK_FALSE(actions.point.started);
    CHECK_FALSE(reader.controls.holds(1));
}

TEST_CASE(
    "a floating stick comes to where the thumb lands, does not act on the landing, and aims along the drag") {
    FloatingReader reader;
    reader.show();
    const Vec2 landing = right_stick + Vec2{-40, 30};
    reader.device.touch_down(1, landing);
    auto actions = reader.frame();
    CHECK(reader.controls.holds(1));
    const auto fire = [&reader] { return reader.controls.states()[1]; };
    CHECK(fire().origin == landing);
    CHECK(fire().center == right_stick);
    CHECK_FALSE(actions[Play::fire].held);
    CHECK_FALSE(actions[Play::fire].started);
    CHECK(actions.stick[0] == Vec2{});
    reader.device.touch_move(1, landing + Vec2{0, -48});
    actions = reader.frame();
    CHECK(actions[Play::fire].held);
    CHECK(actions[Play::fire].started);
    CHECK(near(actions.stick[0].x, 0));
    CHECK(near(actions.stick[0].y, 1));
    CHECK(fire().knob == Vec2{0, -48});
    CHECK(fire().origin == landing);
    reader.device.touch_move(1, landing + Vec2{-30, 30});
    actions = reader.frame();
    CHECK(near(actions.stick[0].x, actions.stick[0].y));
    CHECK(actions.stick[0].x < 0);
    CHECK(fire().center == right_stick);
    reader.device.touch_up(1);
    actions = reader.frame();
    CHECK_FALSE(actions[Play::fire].held);
    CHECK(fire().origin == right_stick);
}

TEST_CASE("a floating move stick reads the drag from its landing, beside a thumb on the other stick") {
    FloatingReader reader;
    reader.show();
    const Vec2 move_landing = left_stick + Vec2{50, -60}, fire_landing = right_stick + Vec2{-50, 20};
    reader.device.touch_down(1, move_landing).touch_down(2, fire_landing);
    auto actions = reader.frame();
    CHECK(reader.controls.holds(1));
    CHECK(reader.controls.holds(2));
    CHECK(actions.move == Vec2{});
    CHECK_FALSE(actions[Play::fire].held);
    reader.device.touch_move(1, move_landing + Vec2{-48, 0}).touch_move(2, fire_landing + Vec2{0, 48});
    actions = reader.frame();
    CHECK(near(actions.move.x, -1));
    CHECK(near(actions.move.y, 0));
    CHECK(near(actions.stick[0].y, -1));
    CHECK(actions[Play::fire].held);
    CHECK(reader.controls.states()[0].origin == move_landing);
}

TEST_CASE("a floating stick takes a thumb within its wider reach on its own half of the screen only") {
    FloatingReader reader(TouchStyle{.floating_reach = 3});
    reader.show();
    reader.device.touch_down(1, {210, 328});
    reader.frame();
    CHECK(reader.controls.states()[1].finger == 1);
    CHECK_FALSE(reader.controls.states()[0].finger);
    reader.device.touch_up(1);
    reader.frame();
    reader.device.touch_down(2, {190, 328});
    reader.frame();
    CHECK(reader.controls.states()[0].finger == 2);
    CHECK_FALSE(reader.controls.states()[1].finger);
    reader.device.touch_up(2);
    reader.frame();
    reader.device.touch_down(3, left_stick + Vec2{0, -145});
    reader.frame();
    CHECK_FALSE(reader.controls.holds(3));
}

TEST_CASE(
    "a floating stick leaves a thumb across the middle free, though no other stick is free to take it") {
    FloatingReader reader(TouchStyle{.floating_reach = 3});
    reader.show();
    reader.device.touch_down(1, left_stick);
    reader.frame();
    REQUIRE(reader.controls.states()[0].finger == 1);
    reader.device.touch_down(2, {190, 328});
    reader.frame();
    CHECK_FALSE(reader.controls.holds(2));
    CHECK_FALSE(reader.controls.states()[1].finger);
    reader.device.touch_up(2).touch_up(1);
    reader.frame();
    reader.device.touch_down(3, right_stick);
    reader.frame();
    REQUIRE(reader.controls.states()[1].finger == 3);
    reader.device.touch_down(4, {210, 328});
    reader.frame();
    CHECK_FALSE(reader.controls.holds(4));
    CHECK_FALSE(reader.controls.states()[0].finger);
}

TEST_CASE("a floating stick takes no thumb beyond its wider reach, and a button keeps its own") {
    FloatingReader reader;
    reader.show();
    reader.device.touch_down(1, right_stick + Vec2{0, -125});
    reader.frame();
    CHECK_FALSE(reader.controls.holds(1));
    reader.device.touch_down(2, button);
    auto actions = reader.frame();
    CHECK(reader.controls.states()[2].finger == 2);
    CHECK(actions[Play::jump].started);
    CHECK_FALSE(reader.controls.states()[1].finger);
    CHECK(reader.controls.states()[2].origin == button);
}

TEST_CASE("a fixed stick held off its middle keeps reading from its centre and acts on the landing") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, left_stick + Vec2{40, 0});
    const auto actions = reader.frame();
    CHECK(reader.controls.holds(1));
    CHECK(reader.controls.states()[0].origin == left_stick);
    CHECK(near(actions.move.x, (40.f / 48 - 0.15f) / 0.85f));
    CHECK(near(actions.move.y, 0));
}

TEST_CASE("a held floating stick keeps its landing when the window resizes, while its rest place moves") {
    FloatingReader reader;
    reader.show();
    const Vec2 landing = right_stick + Vec2{-40, 30};
    reader.device.touch_down(1, landing);
    reader.frame();
    constexpr Vec2 wider{600, 400};
    const auto read_wider = [&reader, wider] {
        return reader.previous =
                   reader.controls.read(reader.device.next_frame(), reader.bindings, reader.previous, wider);
    };
    read_wider();
    CHECK(reader.controls.states()[1].center == Vec2{528, 328});
    CHECK(reader.controls.states()[1].origin == landing);
    reader.device.touch_move(1, landing + Vec2{48, 0});
    const auto actions = read_wider();
    CHECK(actions[Play::fire].held);
    CHECK(near(actions.stick[0].x, 1));
    CHECK(near(actions.stick[0].y, 0));
}

TEST_CASE("a floating stick whose thumb is lost with the window's focus returns to its rest place") {
    FloatingReader reader;
    reader.show();
    reader.device.touch_down(1, right_stick + Vec2{-40, 30});
    reader.frame();
    reader.device.lose_focus();
    const auto actions = reader.frame();
    CHECK_FALSE(reader.controls.holds(1));
    CHECK(reader.controls.states()[1].origin == right_stick);
    CHECK_FALSE(actions[Play::fire].held);
}

TEST_CASE(
    "a second thumb within a held floating stick's reach stays free and taps, and the stick keeps its own") {
    FloatingReader reader;
    reader.show();
    const Vec2 landing = right_stick + Vec2{-40, 30};
    reader.device.touch_down(1, landing);
    reader.frame();
    const Vec2 second = right_stick + Vec2{0, -60};
    reader.device.touch_down(2, second);
    reader.frame();
    CHECK(reader.controls.states()[1].finger == 1);
    CHECK(reader.controls.states()[1].origin == landing);
    CHECK_FALSE(reader.controls.holds(2));
    reader.device.touch_up(2);
    const auto actions = reader.frame();
    CHECK(actions.point.started);
    CHECK(actions.point.position == second);
}

TEST_CASE("a button made floating keeps a button's reach") {
    FloatingReader reader;
    reader.show();
    reader.device.touch_down(1, button + Vec2{0, -45});
    const auto actions = reader.frame();
    CHECK_FALSE(reader.controls.holds(1));
    CHECK_FALSE(actions[Play::jump].held);
}

TEST_CASE("two sticks held by two fingers at once: move with one, aim and fire with the other") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, left_stick).touch_down(2, right_stick);
    reader.frame();
    reader.device.touch_move(1, left_stick + Vec2{-48, 0}).touch_move(2, right_stick + Vec2{0, 48});
    auto actions = reader.frame();
    CHECK(near(actions.move.x, -1));
    CHECK(near(actions.stick[0].y, -1));
    CHECK(actions[Play::fire].held);
    CHECK(actions[Play::fire].started);
    CHECK(actions.zoom == 0);
    reader.device.touch_move(2, right_stick + Vec2{48, 0});
    actions = reader.frame();
    CHECK(actions[Play::fire].held);
    CHECK_FALSE(actions[Play::fire].started);
    CHECK(near(actions.stick[0].x, 1));
    CHECK(near(actions.move.x, -1));
    reader.device.touch_up(2);
    actions = reader.frame();
    CHECK_FALSE(actions[Play::fire].held);
    CHECK(actions.stick[0] == Vec2{});
    CHECK(near(actions.move.x, -1));
}

TEST_CASE("a button starts when its finger goes down and holds until it lifts") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, button + Vec2{20, 0});
    auto actions = reader.frame();
    CHECK(actions[Play::jump].started);
    CHECK(actions[Play::jump].held);
    reader.device.touch_move(1, {200, 200});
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
    reader.device.touch_down(2, between);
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
        CHECK((actions.move.x > 0 || actions[Play::jump].held));
        reader.device.touch_tap(3, {150, 60});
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
    for (int frame = 0; frame < 30; ++frame) {
        const auto actions = reader.frame();
        CHECK_FALSE(actions.point.started);
        CHECK_FALSE(actions.panning);
        CHECK(actions.point.position == Vec2{200, 100});
        REQUIRE(actions.press);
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
    for (int frame = 0; frame < 30; ++frame) {
        const auto actions = reader.frame();
        fired += hold.update(actions.press, 1.0 / 60) ? 1 : 0;
        CHECK(near(actions.move.y, 1));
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
    reader.device.touch_down(1, left_stick + Vec2{0, -48});
    CHECK_FALSE(hold.update(reader.frame().press, 0.1));
    CHECK_FALSE(hold.update(reader.frame().press, 0.1));
    reader.device.touch_up(1);
    CHECK_FALSE(hold.update(reader.frame().press, 0.1));
    CHECK(hold.update(reader.frame().press, 0.1));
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
    reader.device.touch_tap(3, {300, 100});
    CHECK_FALSE(hold.update(reader.frame().press, 0.1));
    CHECK(hold.released());
    int fired = 0;
    for (int frame = 0; frame < 120; ++frame)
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
    reader.device.touch_up(2);
    CHECK_FALSE(reader.frame().point.started);
    reader.device.touch_tap(3, {150, 100});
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
    reader.device.touch_down(1, left_stick + Vec2{48, 0});
    auto actions = reader.frame();
    REQUIRE(reader.controls.holds(1));
    reader.device.touch_up(2);
    actions = reader.frame();
    CHECK(actions.point.started);
    CHECK(actions.point.position == Vec2{200, 100});
    CHECK(near(actions.move.x, 1));
}

TEST_CASE("fingers away from every control read as read_actions() reads them") {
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
    both([](SyntheticInput &d) { d.touch_up(2); });
    both([](SyntheticInput &d) { d.touch_down(3, {200, 150}); });
    both([](SyntheticInput &d) { d.touch_up(3).touch_down(4, {220, 150}); });
    both([](SyntheticInput &d) { d.touch_move(4, {260, 150}); });
    both([](SyntheticInput &d) { d.touch_up(4); });
    both([](SyntheticInput &d) { d.touch_down(5, {200, 100}); });
    both([](SyntheticInput &d) { d.touch_down(6, {210, 100}).touch_up(5); });
    both([](SyntheticInput &d) { d.touch_up(6); });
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
    reader.device.touch_up(2).touch_down(2, {200, 60});
    CHECK_FALSE(reader.frame().point.started);
    reader.device.touch_up(2);
    const auto actions = reader.frame();
    CHECK(actions.point.started);
    CHECK(actions.point.position == Vec2{200, 60});
}

TEST_CASE("fingers that shared the screen before the controls first read them are no tap") {
    Reader reader;
    reader.device.touch_down(1, {150, 100}).touch_down(2, {250, 100});
    reader.device.next_frame();
    reader.device.touch_up(2);
    reader.device.next_frame();
    reader.device.touch_up(1);
    CHECK_FALSE(reader.frame().point.started);
}

TEST_CASE("a key the application took for its menu still hides the controls, and a touch shows them again") {
    Reader reader;
    reader.show();
    reader.device.press(Key::a).type("a");
    const kinetra::Input frame = reader.device.next_frame();
    const auto typed =
        reader.controls.read(kinetra::without_keys(frame), reader.bindings, reader.previous, viewport, frame);
    CHECK_FALSE(reader.controls.shown());
    CHECK(typed.device == Device::keyboard);
    CHECK(typed.move == Vec2{});
    reader.previous = typed;
    reader.device.release(Key::a);
    const kinetra::Input quiet = reader.device.next_frame();
    reader.previous = reader.controls.read(quiet, reader.bindings, reader.previous, viewport, quiet);
    CHECK_FALSE(reader.controls.shown());
    reader.device.touch_tap(7, {200, 100});
    const kinetra::Input touched = reader.device.next_frame();
    reader.previous = reader.controls.read(SyntheticInput{}.next_frame(), reader.bindings, reader.previous,
                                           viewport, touched);
    CHECK_FALSE(reader.controls.shown());
    reader.previous = reader.controls.read(touched, reader.bindings, reader.previous, viewport, touched);
    CHECK(reader.controls.shown());
}

TEST_CASE("a key in a frame where a thumb moves the stick keeps the controls, as in the read input") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, left_stick);
    reader.frame();
    reader.device.touch_move(1, left_stick + Vec2{20, 0}).press(Key::a);
    const kinetra::Input frame = reader.device.next_frame();
    Reader whole;
    whole.controls = reader.controls;
    whole.previous = reader.previous;
    const auto apart =
        reader.controls.read(kinetra::without_keys(frame), reader.bindings, reader.previous, viewport, frame);
    const auto together = whole.controls.read(frame, whole.bindings, whole.previous, viewport);
    CHECK(reader.controls.shown());
    CHECK(whole.controls.shown());
    CHECK(apart.device == Device::touch);
    CHECK(together.device == Device::touch);
    CHECK(apart.move.x > 0);
}

TEST_CASE("an empty frame of the application's keeps the controls while the whole frame has no key") {
    Reader reader;
    reader.show();
    const kinetra::Input frame = reader.device.next_frame();
    reader.previous = reader.controls.read(SyntheticInput{}.next_frame(), reader.bindings, reader.previous,
                                           viewport, frame);
    CHECK(reader.controls.shown());
}

TEST_CASE(
    "the controls' areas are the squares around their circles while shown, a stick's label included, and "
    "none while hidden") {
    const kinetra::ui::Theme theme = kinetra::ui::default_theme();
    Reader reader;
    reader.frame();
    CHECK(reader.controls.areas(theme).empty());
    reader.show();
    const auto areas = reader.controls.areas(theme);
    const auto states = reader.controls.states();
    REQUIRE(areas.size() == states.size());
    const float scale = kinetra::ui::touch_scale(viewport);
    for (std::size_t i = 0; i < areas.size(); ++i) {
        const auto &state = states[i];
        CAPTURE(i);
        CHECK(areas[i].left() <= state.center.x - state.radius + 1e-4f);
        CHECK(near(areas[i].center().x, state.center.x));
        CHECK(near(areas[i].bottom(), state.center.y + state.radius));
        CHECK(areas[i].size.x >= 2 * state.radius - 1e-4f);
        const float label =
            state.label.empty() || state.kind != kinetra::ui::TouchControlKind::stick
                ? 0
                : (theme.metrics.gap + kinetra::ui::text_height(theme, kinetra::ui::TextRole::small)) * scale;
        CHECK(near(areas[i].top(), state.center.y - state.radius - label));
    }
    CHECK(areas[1].top() < states[1].center.y - states[1].radius - theme.metrics.gap * scale);
    reader.device.press(Key::d);
    reader.frame();
    CHECK(reader.controls.areas(theme).empty());
}

TEST_CASE("a floating stick held away from its spot has its area where it is drawn") {
    const kinetra::ui::Theme theme = kinetra::ui::default_theme();
    FloatingReader reader;
    reader.show();
    const Vec2 spot = reader.controls.states()[0].center;
    const Vec2 held = spot + Vec2{60, -40};
    reader.device.touch_down(1, held);
    reader.frame();
    const auto state = reader.controls.states()[0];
    REQUIRE(state.finger.has_value());
    REQUIRE(near(state.origin.x, held.x));
    const auto areas = reader.controls.areas(theme);
    CHECK(areas[0].contains(held));
    CHECK(near(areas[0].center().x, held.x));
    CHECK(near(areas[0].center().y, held.y));
    CHECK_FALSE(areas[0].contains(spot - Vec2{state.radius - 1, 0}));
}

TEST_CASE("typed text alone in the whole frame hides the controls") {
    Reader reader;
    reader.show();
    reader.device.type("é");
    const kinetra::Input frame = reader.device.next_frame();
    const auto typed =
        reader.controls.read(kinetra::without_keys(frame), reader.bindings, reader.previous, viewport, frame);
    CHECK_FALSE(reader.controls.shown());
    CHECK(typed.device == Device::keyboard);
}

TEST_CASE("a key held down since an earlier frame does not hide the controls a touch shows") {
    Reader reader;
    reader.device.press(Key::d);
    const kinetra::Input pressed = reader.device.next_frame();
    reader.previous = reader.controls.read(kinetra::without_keys(pressed), reader.bindings, reader.previous,
                                           viewport, pressed);
    REQUIRE_FALSE(reader.controls.shown());
    reader.device.touch_tap(7, {200, 100});
    const kinetra::Input touched = reader.device.next_frame();
    REQUIRE(touched.down(Key::d));
    reader.previous = reader.controls.read(kinetra::without_keys(touched), reader.bindings, reader.previous,
                                           viewport, touched);
    CHECK(reader.controls.shown());
}

TEST_CASE("a stick held still after a key hid the controls steers no more until its thumb moves (#619)") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, left_stick);
    reader.frame();
    reader.device.touch_move(1, left_stick + Vec2{40, 0});
    REQUIRE(reader.frame().move.x > 0);
    reader.device.press(Key::a).type("a");
    const kinetra::Input frame = reader.device.next_frame();
    reader.previous =
        reader.controls.read(kinetra::without_keys(frame), reader.bindings, reader.previous, viewport, frame);
    CHECK_FALSE(reader.controls.shown());
    CHECK(reader.previous.move == Vec2{});
    reader.device.release(Key::a);
    auto actions = reader.frame();
    CHECK_FALSE(reader.controls.shown());
    CHECK(reader.controls.holds(1));
    CHECK(actions.move == Vec2{});
    CHECK_FALSE(actions.app.at(static_cast<std::size_t>(Play::fire)).held);
    reader.device.touch_move(1, left_stick + Vec2{44, 0});
    actions = reader.frame();
    CHECK(reader.controls.shown());
    CHECK(actions.move.x > 0);
}

TEST_CASE("a key read with the controls hides a held stick and its button at once (#619)") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, left_stick).touch_down(2, button);
    reader.frame();
    reader.device.touch_move(1, left_stick + Vec2{40, 0});
    REQUIRE(reader.frame().move.x > 0);
    reader.device.press(Key::w);
    const auto keys = reader.frame();
    CHECK_FALSE(reader.controls.shown());
    CHECK(keys.device == Device::keyboard);
    CHECK(keys.move == Vec2{0, 1});
    CHECK_FALSE(keys.app.at(static_cast<std::size_t>(Play::jump)).held);
}

TEST_CASE("an action stick held still after a key the application took neither aims nor fires (#619)") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, right_stick);
    reader.frame();
    reader.device.touch_move(1, right_stick + Vec2{40, 0});
    auto actions = reader.frame();
    REQUIRE(actions[Play::fire].held);
    REQUIRE(actions.stick[0].x > 0);
    reader.device.press(Key::a).type("a");
    const kinetra::Input frame = reader.device.next_frame();
    actions =
        reader.controls.read(kinetra::without_keys(frame), reader.bindings, reader.previous, viewport, frame);
    reader.previous = actions;
    CHECK_FALSE(reader.controls.shown());
    CHECK_FALSE(actions[Play::fire].held);
    CHECK_FALSE(actions[Play::fire].started);
    CHECK(actions.stick[0] == Vec2{});
    reader.device.release(Key::a);
    const kinetra::Input quiet = reader.device.next_frame();
    actions = reader.controls.read(quiet, reader.bindings, reader.previous, viewport, quiet);
    reader.previous = actions;
    CHECK_FALSE(reader.controls.shown());
    CHECK_FALSE(actions[Play::fire].held);
    CHECK(actions.stick[0] == Vec2{});
}

TEST_CASE("a mouse that moves hides a held stick and a held button: neither adds an action (#619)") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, left_stick).touch_down(2, button);
    reader.frame();
    reader.device.touch_move(1, left_stick + Vec2{40, 0});
    auto actions = reader.frame();
    REQUIRE(actions.move.x > 0);
    REQUIRE(actions[Play::jump].held);
    reader.device.move_to({10, 10});
    reader.frame();
    reader.device.move_to({30, 30});
    actions = reader.frame();
    CHECK_FALSE(reader.controls.shown());
    CHECK(actions.device == Device::mouse);
    CHECK(actions.move == Vec2{});
    CHECK_FALSE(actions[Play::jump].held);
}

TEST_CASE("a thumb that lifts from a stick the controls hid shows them but steers and fires nothing (#619)") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, left_stick).touch_down(2, right_stick);
    reader.frame();
    reader.device.touch_move(1, left_stick + Vec2{40, 0}).touch_move(2, right_stick + Vec2{0, 40});
    REQUIRE(reader.frame()[Play::fire].held);
    reader.device.press(Key::a);
    reader.frame();
    REQUIRE_FALSE(reader.controls.shown());
    reader.device.release(Key::a);
    reader.frame();
    reader.device.touch_up(1).touch_up(2);
    const auto actions = reader.frame();
    CHECK(reader.controls.shown());
    CHECK(actions.move == Vec2{});
    CHECK(actions.stick[0] == Vec2{});
    CHECK_FALSE(actions[Play::fire].held);
    CHECK_FALSE(actions[Play::fire].started);
    CHECK_FALSE(reader.controls.holds(1));
    CHECK_FALSE(reader.controls.holds(2));
}

TEST_CASE("an action stick shown again by its moving thumb starts its action again (#619)") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, right_stick);
    reader.frame();
    reader.device.touch_move(1, right_stick + Vec2{40, 0});
    REQUIRE(reader.frame()[Play::fire].started);
    reader.device.press(Key::a);
    REQUIRE_FALSE(reader.frame()[Play::fire].held);
    reader.device.release(Key::a);
    reader.frame();
    reader.device.touch_move(1, right_stick + Vec2{44, 0});
    const auto actions = reader.frame();
    CHECK(reader.controls.shown());
    CHECK(actions[Play::fire].held);
    CHECK(actions[Play::fire].started);
    CHECK(actions.stick[0].x > 0);
}

TEST_CASE("a held button shown again by the other thumb's move starts its action again (#619)") {
    Reader reader;
    reader.show();
    reader.device.touch_down(1, left_stick).touch_down(2, button);
    REQUIRE(reader.frame()[Play::jump].started);
    REQUIRE_FALSE(reader.frame()[Play::jump].started);
    reader.device.press(Key::a);
    REQUIRE_FALSE(reader.frame()[Play::jump].held);
    CHECK(reader.controls.states()[2].knob == Vec2{});
    reader.device.release(Key::a);
    reader.frame();
    reader.device.touch_move(1, left_stick + Vec2{40, 0});
    auto actions = reader.frame();
    CHECK(reader.controls.shown());
    CHECK(actions[Play::jump].held);
    CHECK(actions[Play::jump].started);
    actions = reader.frame();
    CHECK(actions[Play::jump].held);
    CHECK_FALSE(actions[Play::jump].started);
}

TEST_CASE("each shown control's square gets its card, in the order of the controls") {
    constexpr std::array<std::string_view, 3> cards{"move", "fire", "jump"};
    Reader reader;
    reader.frame();
    CHECK_MESSAGE(explained(reader.controls, cards).empty(), "hidden controls have no card");
    reader.show();
    const auto entries = explained(reader.controls, cards);
    REQUIRE(entries.size() == 3);
    CHECK(entries[0].card == "move");
    CHECK(entries[0].rect == kinetra::ui::Rect{{24, 280}, {96, 96}});
    CHECK(entries[1].card == "fire");
    CHECK(entries[1].rect == kinetra::ui::Rect{{280, 280}, {96, 96}});
    CHECK(entries[2].card == "jump");
    CHECK(entries[2].rect == kinetra::ui::Rect{{324, 214}, {52, 52}});
    CHECK_MESSAGE(explained(reader.controls, std::span(cards).first(1)).size() == 1,
                  "a control without a card is left out");
}

TEST_CASE("a floating stick keeps its card and its free span in its corner while a thumb holds it") {
    constexpr std::array<std::string_view, 1> cards{"move"};
    FloatingReader reader;
    reader.show();
    reader.device.touch_down(1, left_stick + Vec2{40, -60});
    reader.frame();
    REQUIRE(reader.controls.states()[0].origin == left_stick + Vec2{40, -60});
    const auto entries = explained(reader.controls, cards);
    REQUIRE(entries.size() == 1);
    CHECK(entries[0].rect == kinetra::ui::Rect{{24, 280}, {96, 96}});
    CHECK(reader.controls.free_span(viewport).left == 120);
}

TEST_CASE("the free span is the width between the shown controls, and the whole width without them") {
    Reader reader;
    reader.frame();
    CHECK(reader.controls.free_span(viewport).left == 0);
    CHECK(reader.controls.free_span(viewport).right == 400);
    reader.show();
    const auto free = reader.controls.free_span(viewport);
    CHECK(free.left == 120);
    CHECK(free.right == 280);
    CHECK(free.width() == 160);
    const kinetra::ui::FreeSpan overlapped{120, 100};
    CHECK_MESSAGE(overlapped.width() == 0, "controls that overlap leave no width");
}

namespace {
kinetra::ui::FreeSpan free_span_of(std::vector<kinetra::ui::TouchControl<Play>> list, Vec2 window) {
    TouchControls<Play> controls(std::move(list));
    SyntheticInput device;
    device.touch_tap(99, window / 2);
    controls.read(device.next_frame(), {}, {}, window);
    REQUIRE(controls.shown());
    return controls.free_span(window);
}
}

TEST_CASE("the widest control of each corner bounds the free span, wherever it stands in the list") {
    const auto stick = [](TouchCorner corner) { return action_stick(Play::fire, corner); };
    const auto small = [](TouchCorner corner) { return action_button(Play::jump, "JUMP", corner); };
    constexpr auto left = TouchCorner::bottom_left, right = TouchCorner::bottom_right;
    const auto widest_last = free_span_of({small(left), small(right), stick(right), stick(left)}, viewport);
    CHECK(widest_last.left == 120);
    CHECK(widest_last.right == 280);
    const auto widest_first = free_span_of({stick(left), stick(right), small(right), small(left)}, viewport);
    CHECK(widest_first.left == 120);
    CHECK(widest_first.right == 280);
}

TEST_CASE("a corner without controls leaves the free span open to the window's edge") {
    const auto left_only = free_span_of({move_stick<Play>(TouchCorner::bottom_left)}, viewport);
    CHECK(left_only.left == 120);
    CHECK(left_only.right == 400);
    const auto right_only = free_span_of({action_button(Play::jump, "JUMP")}, viewport);
    CHECK(right_only.left == 0);
    CHECK(right_only.right == 324);
    const auto none = free_span_of({}, viewport);
    CHECK(none.left == 0);
    CHECK(none.right == 400);
}

TEST_CASE("the free span and the cards follow the size the controls have in the window") {
    constexpr Vec2 large{1280, 800};
    constexpr std::array<std::string_view, 1> cards{"move"};
    const std::vector pair{move_stick<Play>(TouchCorner::bottom_left),
                           action_stick(Play::fire, TouchCorner::bottom_right)};
    const auto free = free_span_of(pair, large);
    CHECK(free.left == 180);
    CHECK(free.right == 1100);
    CHECK_MESSAGE(free_span_of(pair, {100, 100}).width() == 0, "the sticks overlap in a tiny window");

    TouchControls<Play> controls(pair);
    SyntheticInput device;
    device.touch_tap(99, large / 2);
    controls.read(device.next_frame(), {}, {}, large);
    const auto entries = explained(controls, cards);
    REQUIRE(entries.size() == 1);
    CHECK(entries[0].rect == kinetra::ui::Rect{{36, 620}, {144, 144}});
}

TEST_CASE("controls a key hides again have no card and free the whole width") {
    constexpr std::array<std::string_view, 3> cards{"move", "fire", "jump"};
    Reader reader;
    reader.show();
    REQUIRE(explained(reader.controls, cards).size() == 3);
    reader.device.press(Key::w);
    reader.frame();
    REQUIRE_FALSE(reader.controls.shown());
    CHECK(explained(reader.controls, cards).empty());
    CHECK(reader.controls.free_span(viewport).left == 0);
    CHECK(reader.controls.free_span(viewport).right == 400);
}

TEST_CASE("more cards than controls leaves the spare cards unused") {
    constexpr std::array<std::string_view, 5> cards{"move", "fire", "jump", "spare", "spare"};
    Reader reader;
    reader.show();
    const auto entries = explained(reader.controls, cards);
    REQUIRE(entries.size() == 3);
    CHECK(entries.back().card == "jump");
    CHECK(explained(reader.controls, {}).empty());
}
