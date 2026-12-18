#pragma once
// Actions: what the user wants this frame, read from the frame's Input through bindings. The
// device layer (input.h) says which keys, buttons and fingers are down; this layer says
// "confirm", "back" or "move", so a view reads an action and a later device (a gamepad) only
// adds bindings. Touch comes in through the gestures of gestures.h: a tap is the pointer
// pressed, a one-finger drag pans and a pinch zooms. Headless: read_actions() is a pure
// function of one frame's Input, so a SyntheticInput drives every test without a window.

#include <kinetra/simulation/math.h>
#include <kinetra/view/gestures.h>
#include <kinetra/view/input.h>

#include <array>
#include <cstddef>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

namespace kinetra {

/// The actions Kinetra's own overlays read (the launcher, the UI widgets, the settings panel,
/// the debug menu and the help panel). Their bindings are default_ui_bindings(); an
/// application cannot rebind them. `count` is the number of actions, not an action.
enum class UiAction {
    confirm,    ///< Enter, Space or a controller's A: choose the selected item, accept a typed value
    back,       ///< Escape or a controller's B: close, cancel, leave
    up,         ///< Up arrow, or a controller's pad or stick up: the item above
    down,       ///< Down arrow, or a controller's pad or stick down: the item below
    left,       ///< Left arrow, or a controller's pad or stick left: the caret or value to the left
    right,      ///< Right arrow, or a controller's pad or stick right: the caret or value to the right
    menu,       ///< M: back to the launcher's menu
    help,       ///< H: the help panel
    settings,   ///< Ctrl: the settings panel opens on a tap of it, alone
    debug_menu, ///< Ctrl+Shift, in either order: the debug menu
    erase,      ///< Backspace: erase the character before the caret
    count
};

/// The device kind an action came from. `none` until the first event.
enum class Device { none, keyboard, mouse, touch };

/// An application's own actions: an enum whose last enumerator `count` is the number of
/// actions. An application without actions of its own uses NoAction.
template <typename A>
concept ActionEnum = std::is_enum_v<A> && requires { A::count; } && !std::is_same_v<A, UiAction>;

/// No application actions: Runtime::actions() and an application with only Kinetra's actions.
enum class NoAction { count };

/// The number of actions of `A`.
template <typename A> inline constexpr std::size_t action_count = static_cast<std::size_t>(A::count);

/// What triggers one button action: any of its key chords or mouse buttons.
///
/// A chord is one or more keys held together: it starts in the frame its last key goes down
/// while the others are down or go down too, and it is held while all of them are. A chord
/// of one key is that key. An empty chord never triggers. A chord that names Key::count
/// makes read_button() throw std::out_of_range, as Input::down() does.
struct ButtonBinding {
    std::vector<std::vector<Key>> chords;
    std::vector<MouseButton> buttons;
};

/// Four buttons that make a direction: x is right minus left, y is up minus down (world
/// axes, Y up).
struct DirectionBinding {
    ButtonBinding up, down, left, right;
};

/// A button action in one frame, with the edge rules of Input: `started` in the frame one of
/// its chords or buttons goes down (a tap within the frame included), `held` while one stays
/// down. Each binding starts it on its own, so a second binding going down while the first is
/// held starts it again: Space while Enter is held starts `confirm` twice, as today's readers
/// of `hit(enter) || hit(space)` do. Losing window focus releases it, as it releases the keys
/// and buttons.
struct ButtonState {
    bool held{}, started{};
};

/// The pointer: its position in logical window pixels (Y down), and its button as a
/// ButtonState. A tap of a finger is the button started and not held, at the tap.
struct PointState {
    Vec2 position{};
    bool held{}, started{};
};

/// Today's keys of Kinetra's overlays, one binding per UiAction, indexed by it.
inline std::array<ButtonBinding, action_count<UiAction>> default_ui_bindings() {
    std::array<ButtonBinding, action_count<UiAction>> ui{};
    auto bind = [&ui](UiAction action, std::vector<std::vector<Key>> chords) {
        ui[static_cast<std::size_t>(action)].chords = std::move(chords);
    };
    bind(UiAction::confirm, {{Key::enter}, {Key::space}, {Key::pad_a}});
    bind(UiAction::back, {{Key::escape}, {Key::pad_b}});
    bind(UiAction::up, {{Key::up}, {Key::pad_up}});
    bind(UiAction::down, {{Key::down}, {Key::pad_down}});
    bind(UiAction::left, {{Key::left}, {Key::pad_left}});
    bind(UiAction::right, {{Key::right}, {Key::pad_right}});
    bind(UiAction::menu, {{Key::m}});
    bind(UiAction::help, {{Key::h}});
    bind(UiAction::settings, {{Key::control}});
    bind(UiAction::debug_menu, {{Key::control, Key::shift}});
    bind(UiAction::erase, {{Key::backspace}});
    return ui;
}

/// The bindings an application chooses: its own actions, and those Kinetra defines for every
/// application. Kinetra's overlay actions are not here: they always use
/// default_ui_bindings().
template <typename A = NoAction>
    requires ActionEnum<A>
struct Bindings {
    /// The application's actions, indexed by `A`; empty bindings until it sets them.
    std::array<ButtonBinding, action_count<A>> actions{};
    /// Movement: WASD or the arrow keys.
    DirectionBinding move{{{{Key::w}, {Key::up}}, {}},
                          {{{Key::s}, {Key::down}}, {}},
                          {{{Key::a}, {Key::left}}, {}},
                          {{{Key::d}, {Key::right}}, {}}};
    /// The pointer's button: the left mouse button.
    ButtonBinding point{{}, {MouseButton::left}};
    /// Dragging pans: the right mouse button.
    ButtonBinding pan{{}, {MouseButton::right}};

    /// The binding of `action`, to set or read.
    ButtonBinding &operator[](A action) { return actions.at(static_cast<std::size_t>(action)); }
    const ButtonBinding &operator[](A action) const { return actions.at(static_cast<std::size_t>(action)); }
};

/// The actions of one frame: Kinetra's overlay actions, the application's, and those Kinetra
/// defines for every application.
template <typename A = NoAction>
    requires ActionEnum<A>
struct Actions {
    /// Kinetra's overlay actions, indexed by UiAction; prefer operator[].
    std::array<ButtonState, action_count<UiAction>> ui{};
    /// The application's actions, indexed by `A`; prefer operator[].
    std::array<ButtonState, action_count<A>> app{};
    /// Movement from Bindings::move, each axis in [-1, 1]; opposite buttons cancel, diagonals
    /// are not normalized.
    Vec2 move{};
    /// The direction of the on-screen stick that holds each application action, indexed by `A`
    /// (ui::TouchControls, runtime/ui/touch_controls.h): each axis in [-1, 1], Y up; zero
    /// without such a stick and while it does not point. read_actions() leaves it zero.
    std::array<Vec2, action_count<A>> stick{};
    /// The pointer, and whether Bindings::point holds it down: the mouse, or where a finger
    /// touches (Gestures::at), started by a tap.
    PointState point{};
    /// A finger at rest that would tap if it lifted now (Gestures::press): what a long press is
    /// timed from. Beside a held on-screen control too (ui::TouchControls). None without one.
    std::optional<Press> press{};
    /// The mouse's position, also while a finger moves the pointer: the previous frame's is
    /// what a mouse move and a mouse pan are measured from.
    Vec2 mouse{};
    /// Whether Bindings::pan is held this frame, or one finger drags.
    bool panning{};
    /// How far the view is dragged in logical window pixels since the previous frame: the
    /// mouse's movement while Bindings::pan was held in both frames, plus a one-finger drag's
    /// movement (Gestures::drag); zero otherwise.
    Vec2 pan{};
    /// Zoom steps this frame: the wheel's notches, positive away from the user, plus a pinch's
    /// steps (Gestures::pinch), positive as the fingers spread.
    float zoom{};
    /// The device of the latest event: a key, typed text, a finger, a click, the wheel or a
    /// mouse move. When several act in one frame, the keyboard first, then touch. A mouse move
    /// is a position that differs from the previous frame's, so the first frame has none, and
    /// a window moved under a still pointer counts as one. A finger acts when it goes down,
    /// goes up or moves; touch never moves the mouse, so a touch is never read as a mouse move.
    Device device{Device::none};
    /// Whether these are the actions of a frame: set by read_actions(), not set in a default
    /// value, which stands for "no frame before".
    bool read{};

    /// The state of a Kinetra overlay action.
    const ButtonState &operator[](UiAction action) const { return ui.at(static_cast<std::size_t>(action)); }
    /// The state of an application action.
    const ButtonState &operator[](A action) const { return app.at(static_cast<std::size_t>(action)); }
};

namespace detail {
inline bool mouse_held(const Input &input, MouseButton button) {
    return button == MouseButton::left ? input.mouse_down : input.right_mouse_down;
}
inline bool mouse_started(const Input &input, MouseButton button) {
    return button == MouseButton::left ? input.clicked : input.right_clicked;
}
} // namespace detail

/// The state of `binding` in `input`: held if any chord is held or any button is down,
/// started if any chord starts or any button is clicked.
inline ButtonState read_button(const Input &input, const ButtonBinding &binding) {
    ButtonState state;
    for (const std::vector<Key> &chord : binding.chords) {
        if (chord.empty())
            continue;
        bool all_held = true, all_down = true, any_pressed = false;
        for (Key key : chord) {
            all_held = all_held && input.down(key);
            all_down = all_down && (input.down(key) || input.hit(key));
            any_pressed = any_pressed || input.hit(key);
        }
        state.held = state.held || all_held;
        state.started = state.started || (all_down && any_pressed);
    }
    for (MouseButton button : binding.buttons) {
        state.held = state.held || detail::mouse_held(input, button);
        state.started = state.started || detail::mouse_started(input, button);
    }
    return state;
}

/// The direction of `binding` in `input`, from the held buttons: x right minus left, y up
/// minus down.
inline Vec2 read_direction(const Input &input, const DirectionBinding &binding) {
    auto axis = [&input](const ButtonBinding &positive, const ButtonBinding &negative) {
        return static_cast<float>(read_button(input, positive).held) -
               static_cast<float>(read_button(input, negative).held);
    };
    return {axis(binding.right, binding.left), axis(binding.up, binding.down)};
}

/// The actions of the frame `input`, through `bindings`. `previous` is the result of the
/// frame before, for the mouse's pan and the last device; the first frame passes nothing.
/// Touch needs no frame before: its gestures are read from `input` alone (read_gestures()).
template <typename A = NoAction>
    requires ActionEnum<A>
Actions<A> read_actions(const Input &input, const Bindings<A> &bindings, const Actions<A> &previous = {}) {
    Actions<A> actions;
    static const std::array<ButtonBinding, action_count<UiAction>> ui = default_ui_bindings();
    for (std::size_t i = 0; i < ui.size(); ++i)
        actions.ui[i] = read_button(input, ui[i]);
    for (std::size_t i = 0; i < bindings.actions.size(); ++i)
        actions.app[i] = read_button(input, bindings.actions[i]);
    actions.move = read_direction(input, bindings.move);

    const Gestures touch = read_gestures(input);
    const ButtonState point = read_button(input, bindings.point);
    actions.point = {touch.at.value_or(input.mouse), point.held, point.started || touch.tap.has_value()};
    actions.press = touch.press;
    actions.mouse = input.mouse;
    const bool mouse_panning = read_button(input, bindings.pan).held;
    actions.panning = mouse_panning || touch.dragging;
    if (mouse_panning && previous.panning)
        actions.pan = input.mouse - previous.mouse;
    actions.pan = actions.pan + touch.drag;
    actions.zoom = input.wheel + touch.pinch;

    bool key_event = !input.text.empty();
    for (bool pressed : input.pressed)
        key_event = key_event || pressed;
    const bool moved =
        previous.read && (input.mouse.x != previous.mouse.x || input.mouse.y != previous.mouse.y);
    const bool mouse_event = input.clicked || input.right_clicked || input.wheel != 0 || moved;
    actions.device = key_event       ? Device::keyboard
                     : touch.touched ? Device::touch
                     : mouse_event   ? Device::mouse
                                     : previous.device;
    actions.read = true;
    return actions;
}

/// Kinetra's overlay actions of the frame `input`: read_actions() through the default
/// Bindings, without the frame before, so `pan` is only a finger's drag and `device` is the
/// frame's own. The overlays (launcher, widgets, settings, debug menu, help, error and
/// inspector panels and explain mode) read their keys, pointer and wheel through it.
inline Actions<> ui_actions(const Input &input) {
    static const Bindings<> bindings{};
    return read_actions(input, bindings);
}

} // namespace kinetra
