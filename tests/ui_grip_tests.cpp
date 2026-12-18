// Window-free tests for the UI kit's grip and title-row buttons
// (include/kinetra/runtime/ui/grip.h): a Frame without a Runtime draws nothing but answers
// input, so each case drives a grip with a SyntheticInput, one Frame per frame, as a player
// moving a HUD element in play would (SMB-M87/Kinetra-Lab#943, T8).
#include <kinetra/runtime/ui/grip.h>
#include <kinetra/runtime/ui/widgets.h>
#include <kinetra/view/synthetic_input.h>
#include <kinetra/view/ui/placement.h>

#include <doctest/doctest.h>

#include <vector>

using kinetra::Input;
using kinetra::MouseButton;
using kinetra::SyntheticInput;
using kinetra::Vec2;
namespace ui = kinetra::ui;

namespace {
const ui::Theme theme = ui::default_theme();

constexpr ui::Rect window{{0, 0}, {800, 600}};
constexpr ui::Rect element{{200, 200}, {100, 80}};
constexpr ui::GripArea grip_area{window, window, 8, 12};

/// A device, the frame state and one grip's state: what an application keeps.
struct Screen {
    SyntheticInput device;
    ui::FrameState frame_state;
    ui::GripState grip_state;
    float scale = 1;
    ui::Rect place = element;
    ui::GripArea area = grip_area;
    std::vector<ui::GripDrag> drags;

    /// One frame: the grip of the element at `place`, which follows the drag as a caller's would.
    ui::GripDrag frame() {
        const Input input = device.next_frame();
        ui::Frame frame(input, theme, scale, frame_state);
        const ui::GripDrag drag = ui::grip(frame, grip_state, place, area, "test.grip");
        place = drag.element;
        drags.push_back(drag);
        return drag;
    }
    /// The grip's rectangle for the element where it is now.
    ui::Rect grip() const {
        SyntheticInput still;
        const Input input = still.next_frame();
        ui::FrameState state;
        const ui::Frame frame(input, theme, scale, state);
        return ui::grip_rect(frame, place, area.area);
    }
};

void check_rect(ui::Rect actual, ui::Rect expected) {
    CHECK(actual.corner.x == doctest::Approx(expected.corner.x));
    CHECK(actual.corner.y == doctest::Approx(expected.corner.y));
    CHECK(actual.size.x == doctest::Approx(expected.size.x));
    CHECK(actual.size.y == doctest::Approx(expected.size.y));
}
} // namespace

TEST_CASE("a grip sits left of its element at the row height, or inside it at the window's edge") {
    Screen screen;
    const float side = theme.metrics.row_height;
    check_rect(screen.grip(), {{200 - side, 200}, {side, side}});
    screen.scale = 2;
    check_rect(screen.grip(), {{200 - 2 * side, 200}, {2 * side, 2 * side}});
    screen.scale = 1;
    screen.place = {{4, 50}, {100, 80}};
    check_rect(screen.grip(), {{4, 50}, {side, side}});
}

TEST_CASE("a press and drag on the grip move the element, and the release gives its place") {
    Screen screen;
    const Vec2 press = screen.grip().center();
    const Vec2 grab = press - element.corner;

    screen.device.move_to(press).press_button(MouseButton::left);
    ui::GripDrag drag = screen.frame();
    CHECK(drag.held);
    CHECK_FALSE(drag.released);
    check_rect(drag.element, element); // the press itself moves nothing

    screen.device.move_to(Vec2{400, 300} + grab);
    drag = screen.frame();
    CHECK(drag.held);
    check_rect(drag.element, {{400, 300}, element.size});
    check_rect(drag.grip, ui::Rect{{400 - theme.metrics.row_height, 300}, drag.grip.size});

    screen.device.release_button(MouseButton::left);
    drag = screen.frame();
    CHECK_FALSE(drag.held);
    CHECK(drag.released);
    check_rect(drag.element, {{400, 300}, element.size});
    const ui::Placement placement = ui::placement_of(drag.element, window, screen.scale);
    check_rect(ui::placed(placement, element.size, window, screen.scale), drag.element);

    INFO("the frame after the release holds and releases nothing");
    drag = screen.frame();
    CHECK_FALSE(drag.held);
    CHECK_FALSE(drag.released);
    check_rect(drag.element, {{400, 300}, element.size});
}

TEST_CASE("a dragged element snaps to the margin and the middle within the snap distance") {
    Screen screen;
    const Vec2 press = screen.grip().center();
    const Vec2 grab = press - element.corner;
    screen.device.move_to(press).press_button(MouseButton::left);
    screen.frame();

    SUBCASE("near the left margin and the bottom margin") {
        screen.device.move_to(Vec2{17, 600 - 80 - 8 - 10} + grab);
        check_rect(screen.frame().element, {{8, 600 - 80 - 8}, element.size});
    }
    SUBCASE("near the middle of the window") {
        screen.device.move_to(Vec2{400 - 50 + 11, 300 - 40 - 9} + grab);
        check_rect(screen.frame().element, {{350, 260}, element.size});
    }
    SUBCASE("beyond the snap distance it keeps its place") {
        screen.device.move_to(Vec2{8 + 13, 120} + grab);
        check_rect(screen.frame().element, {{21, 120}, element.size});
    }
    SUBCASE("the snap distance is in panel pixels") {
        screen.scale = 2;
        screen.device.move_to(Vec2{16 + 20, 120} + grab);
        CHECK(screen.frame().element.corner.x == doctest::Approx(16));
    }
}

TEST_CASE("a drag that leaves the window keeps the element inside its bounds") {
    Screen screen;
    screen.area.bounds = {{0, 40}, {800, 560}}; // below a toolbar
    const Vec2 press = screen.grip().center();
    screen.device.move_to(press).press_button(MouseButton::left);
    screen.frame();

    screen.device.move_to({-500, 2000});
    check_rect(screen.frame().element, {{0, 520}, element.size});
    screen.device.move_to({5000, -300});
    check_rect(screen.frame().element, {{700, 40}, element.size});
    screen.device.release_button(MouseButton::left);
    const ui::GripDrag drag = screen.frame();
    CHECK(drag.released);
    check_rect(drag.element, {{700, 40}, element.size});
}

TEST_CASE("a press beside the grip moves nothing and is not taken") {
    Screen screen;
    const Vec2 press = element.center();
    screen.device.move_to(press).press_button(MouseButton::left);
    ui::GripDrag drag = screen.frame();
    CHECK_FALSE(drag.held);
    CHECK(screen.frame_state.active == 0);
    screen.device.move_to(press + Vec2{150, 90});
    drag = screen.frame();
    CHECK_FALSE(drag.held);
    check_rect(drag.element, element);
    screen.device.release_button(MouseButton::left);
    drag = screen.frame();
    CHECK_FALSE(drag.released);

    INFO("a press dragged onto the grip does not take it either");
    screen.device.move_to(element.center()).press_button(MouseButton::left);
    screen.frame();
    screen.device.move_to(screen.grip().center());
    CHECK_FALSE(screen.frame().held);
    screen.device.release_button(MouseButton::left);
    screen.frame();
}

TEST_CASE("a grip holds the pointer, so a widget under the drag does not take it") {
    Screen screen;
    const ui::Rect other{{380, 280}, {60, 30}};
    const Vec2 press = screen.grip().center();
    screen.device.move_to(press).press_button(MouseButton::left);
    screen.frame();
    screen.device.move_to(other.center());
    const Input input = screen.device.next_frame();
    ui::Frame frame(input, theme, 1, screen.frame_state);
    CHECK(ui::grip(frame, screen.grip_state, screen.place, screen.area, "test.grip").held);
    CHECK_FALSE(frame.hovered(other, frame.id("OTHER", "test.other")));
}

TEST_CASE("a finger drags the grip as the mouse does") {
    Screen screen;
    const Vec2 press = screen.grip().center();
    const Vec2 grab = press - element.corner;
    screen.device.touch_down(1, press);
    CHECK(screen.frame().held);
    screen.device.touch_move(1, Vec2{500, 120} + grab);
    ui::GripDrag drag = screen.frame();
    CHECK(drag.held);
    check_rect(drag.element, {{500, 120}, element.size});
    screen.device.touch_move(1, Vec2{520, 130} + grab).touch_up(1); // moved in its last frame
    drag = screen.frame();
    CHECK(drag.released);
    check_rect(drag.element, {{520, 130}, element.size});

    INFO("a tap on the grip is taken for its frame and moves nothing");
    screen.device.touch_tap(2, screen.grip().center());
    drag = screen.frame();
    CHECK(drag.held);
    CHECK_FALSE(drag.released);
    drag = screen.frame();
    CHECK_FALSE(drag.held);
    CHECK_FALSE(drag.released);
    check_rect(drag.element, {{520, 130}, element.size});

    INFO("a finger beside the grip moves nothing");
    screen.device.touch_down(3, screen.place.center());
    CHECK_FALSE(screen.frame().held);
    screen.device.touch_move(3, {100, 100});
    CHECK_FALSE(screen.frame().held);
    screen.device.touch_up(3);
    drag = screen.frame();
    CHECK_FALSE(drag.released);
    check_rect(drag.element, {{520, 130}, element.size});
}

TEST_CASE("a grip registers its rectangle with its card") {
    Screen screen;
    const Input input = screen.device.next_frame();
    ui::Frame frame(input, theme, 1, screen.frame_state);
    const ui::GripDrag drag = ui::grip(frame, screen.grip_state, element, grip_area, "test.grip");
    const auto &entries = frame.explained().entries();
    REQUIRE(entries.size() == 1);
    CHECK(entries[0].card == "test.grip");
    check_rect(entries[0].rect, drag.grip);
}

TEST_CASE("a title-row button is picked by a press on it and takes the press from the panel under it") {
    SyntheticInput device;
    ui::FrameState state;
    const ui::Rect panel{{500, 100}, {200, 150}};
    const float side = theme.metrics.row_height;
    struct Pressed {
        bool minimize = false, opacity = false, map = false;
    };
    const auto step = [&] {
        const Input input = device.next_frame();
        ui::Frame frame(input, theme, 1, state);
        check_rect(ui::title_button_rect(frame, panel, 0), {{700 - side, 100}, {side, side}});
        check_rect(ui::title_button_rect(frame, panel, 1), {{700 - 2 * side, 100}, {side, side}});
        Pressed pressed;
        pressed.minimize = ui::title_button(frame, panel, 0, "-", "test.minimize");
        pressed.opacity = ui::title_button(frame, panel, 1, "70", "test.opacity");
        // The panel's map under the buttons, called after them.
        pressed.map = ui::button(frame, panel, "", "test.map");
        return pressed;
    };

    device.move_to({700 - side / 2, 100 + side / 2}).press_button(MouseButton::left);
    Pressed pressed = step();
    CHECK(pressed.minimize);
    CHECK_FALSE(pressed.opacity);
    CHECK_FALSE(pressed.map);
    device.release_button(MouseButton::left);
    step();

    device.move_to({700 - 1.5f * side, 100 + side / 2}).press_button(MouseButton::left);
    pressed = step();
    CHECK_FALSE(pressed.minimize);
    CHECK(pressed.opacity);
    CHECK_FALSE(pressed.map);
    device.release_button(MouseButton::left);
    step();

    INFO("a press on the panel beside the buttons goes to the panel");
    device.move_to(panel.center()).press_button(MouseButton::left);
    pressed = step();
    CHECK_FALSE(pressed.minimize);
    CHECK_FALSE(pressed.opacity);
    CHECK(pressed.map);
}

// Cases from the tester session (SMB-M87/Kinetra#419): edges of the contract in grip.h.

TEST_CASE("a grip goes inside its element exactly when the area leaves less than its side on the left") {
    Screen screen;
    const float side = theme.metrics.row_height;
    screen.area.area = {{100, 0}, {700, 600}};
    screen.place = {{100 + side, 50}, {100, 80}};
    check_rect(screen.grip(), {{100, 50}, {side, side}}); // just room: left of the element
    screen.place = {{100 + side - 1, 50}, {100, 80}};
    check_rect(screen.grip(), {{100 + side - 1, 50}, {side, side}}); // one pixel short: inside
}

TEST_CASE("a mouse drag dropped while moving lands where the button went up, as a finger's does") {
    Screen screen;
    const Vec2 press = screen.grip().center();
    const Vec2 grab = press - element.corner;
    screen.device.move_to(press).press_button(MouseButton::left);
    screen.frame();
    screen.device.move_to(Vec2{400, 300} + grab);
    screen.frame();
    screen.device.move_to(Vec2{420, 310} + grab).release_button(MouseButton::left);
    const ui::GripDrag drag = screen.frame();
    CHECK(drag.released);
    check_rect(drag.element, {{420, 310}, element.size});
}

TEST_CASE("a second drag starts from the dropped place by its own grab point, without a jump") {
    Screen screen;
    screen.device.move_to(screen.grip().center()).press_button(MouseButton::left);
    screen.frame();
    screen.device.move_to({300, 150});
    screen.frame();
    screen.device.release_button(MouseButton::left);
    const ui::Rect dropped = screen.frame().element;

    const Vec2 press = screen.grip().corner + Vec2{1, 1};
    screen.device.move_to(press).press_button(MouseButton::left);
    ui::GripDrag drag = screen.frame();
    CHECK(drag.held);
    check_rect(drag.element, dropped);
    screen.device.move_to(press + Vec2{87, -23});
    drag = screen.frame();
    check_rect(drag.element, {dropped.corner + Vec2{87, -23}, element.size});
}

TEST_CASE("the grip of an element dropped against the window's left edge moves inside the element") {
    Screen screen;
    const float side = theme.metrics.row_height;
    screen.device.move_to(screen.grip().center()).press_button(MouseButton::left);
    screen.frame();
    screen.device.move_to({-400, 300});
    const ui::GripDrag drag = screen.frame();
    CHECK(drag.element.corner.x == doctest::Approx(0));
    check_rect(drag.grip, {{0, drag.element.corner.y}, {side, side}});
    screen.device.release_button(MouseButton::left);
    screen.frame();
}

TEST_CASE("a second finger elsewhere neither moves nor ends the first finger's drag") {
    Screen screen;
    const Vec2 press = screen.grip().center();
    const Vec2 grab = press - element.corner;
    screen.device.touch_down(1, press);
    screen.frame();
    screen.device.touch_move(1, Vec2{500, 120} + grab).touch_down(2, {700, 500});
    ui::GripDrag drag = screen.frame();
    CHECK(drag.held);
    check_rect(drag.element, {{500, 120}, element.size});
    screen.device.touch_move(2, {50, 50});
    drag = screen.frame();
    CHECK(drag.held);
    check_rect(drag.element, {{500, 120}, element.size});
    screen.device.touch_up(2);
    drag = screen.frame();
    CHECK(drag.held);
    CHECK_FALSE(drag.released);
    screen.device.touch_up(1);
    drag = screen.frame();
    CHECK(drag.released);
    check_rect(drag.element, {{500, 120}, element.size});
}

TEST_CASE("dragging one element's grip leaves another element's grip and place alone") {
    SyntheticInput device;
    ui::FrameState frame_state;
    ui::GripState map_state, bars_state;
    ui::Rect map = element;
    const ui::Rect bars_start{{500, 400}, {150, 40}};
    ui::Rect bars = bars_start;
    struct Drags {
        ui::GripDrag map, bars;
    };
    const auto step = [&] {
        const Input input = device.next_frame();
        ui::Frame frame(input, theme, 1, frame_state);
        Drags drags{ui::grip(frame, map_state, map, grip_area, "test.map"),
                    ui::grip(frame, bars_state, bars, grip_area, "test.bars")};
        map = drags.map.element;
        bars = drags.bars.element;
        return drags;
    };
    const float side = theme.metrics.row_height;
    const Vec2 press{200 - side / 2, 200 + side / 2};
    device.move_to(press).press_button(MouseButton::left);
    step();
    // Drag the map's grip right over the bars' grip and beyond.
    device.move_to({500 - side / 2, 400 + side / 2});
    Drags drags = step();
    CHECK(drags.map.held);
    CHECK_FALSE(drags.bars.held);
    device.move_to({100, 100});
    drags = step();
    CHECK(drags.map.held);
    CHECK_FALSE(drags.bars.held);
    check_rect(drags.bars.element, bars_start);
    device.release_button(MouseButton::left);
    drags = step();
    CHECK(drags.map.released);
    CHECK_FALSE(drags.bars.released);
    check_rect(drags.bars.element, bars_start);
}

TEST_CASE("a finger on a grip under a covered rectangle starts no drag, as the mouse does not") {
    SyntheticInput device;
    ui::FrameState frame_state;
    ui::GripState grip_state;
    ui::Rect place = element;
    const auto step = [&] {
        const Input input = device.next_frame();
        ui::Frame frame(input, theme, 1, frame_state);
        frame.cover({{0, 0}, {400, 400}}); // an overlay's place of last frame, over the grip
        const ui::GripDrag drag = ui::grip(frame, grip_state, place, grip_area, "test.grip");
        place = drag.element;
        return drag;
    };
    const ui::Rect grip = [] {
        SyntheticInput still;
        const Input input = still.next_frame();
        ui::FrameState state;
        const ui::Frame frame(input, theme, 1, state);
        return ui::grip_rect(frame, element, window);
    }();

    device.touch_down(1, grip.center());
    CHECK_FALSE(step().held);
    device.touch_move(1, {600, 500});
    const ui::GripDrag drag = step();
    CHECK_FALSE(drag.held);
    check_rect(drag.element, element);
    device.touch_up(1);
    CHECK_FALSE(step().released);

    device.move_to(grip.center()).press_button(MouseButton::left);
    CHECK_FALSE(step().held);
    device.release_button(MouseButton::left);
    step();
}
