#pragma once

#include <kinetra/simulation/math.h>
#include <kinetra/view/gestures.h>
#include <kinetra/view/input.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

namespace kinetra {

enum class UiAction {
    confirm,
    back,
    up,
    down,
    left,
    right,
    menu,
    help,
    settings,
    debug_menu,
    erase,
    next_view,
    count
};

enum class Device { none, keyboard, mouse, touch };

template <typename A>
concept ActionEnum = std::is_enum_v<A> && requires { A::count; } && !std::is_same_v<A, UiAction>;

enum class NoAction { count };

template <typename A> inline constexpr std::size_t action_count = static_cast<std::size_t>(A::count);

struct ButtonBinding {
    std::vector<std::vector<Key>> chords;
    std::vector<MouseButton> buttons;
};

struct DirectionBinding {
    ButtonBinding up, down, left, right;
};

struct ButtonState {
    bool held{}, started{};
};

struct PointState {
    Vec2 position{};
    bool held{}, started{};
};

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
    bind(UiAction::next_view, {{Key::tab}});
    return ui;
}

template <typename A = NoAction>
    requires ActionEnum<A>
struct Bindings {
    std::array<ButtonBinding, action_count<A>> actions{};
    DirectionBinding move{{{{Key::w}, {Key::up}}, {}},
                          {{{Key::s}, {Key::down}}, {}},
                          {{{Key::a}, {Key::left}}, {}},
                          {{{Key::d}, {Key::right}}, {}}};
    ButtonBinding point{{}, {MouseButton::left}};
    ButtonBinding pan{{}, {MouseButton::right}};
    ButtonBinding drag{};

    ButtonBinding &operator[](A action) { return actions.at(static_cast<std::size_t>(action)); }
    const ButtonBinding &operator[](A action) const { return actions.at(static_cast<std::size_t>(action)); }
};

template <typename A = NoAction>
    requires ActionEnum<A>
struct Actions {
    std::array<ButtonState, action_count<UiAction>> ui{};
    std::array<ButtonState, action_count<A>> app{};
    Vec2 move{};
    std::array<Vec2, action_count<A>> stick{};
    PointState point{};
    std::optional<Press> press{};
    Vec2 mouse{};
    bool panning{};
    Vec2 pan{};
    std::optional<Vec2> drag_from{};
    bool dragging{};
    float zoom{};
    Device device{Device::none};
    bool read{};

    const ButtonState &operator[](UiAction action) const { return ui.at(static_cast<std::size_t>(action)); }
    const ButtonState &operator[](A action) const { return app.at(static_cast<std::size_t>(action)); }
};

namespace detail {
inline bool mouse_held(const Input &input, MouseButton button) {
    return button == MouseButton::left ? input.mouse_down : input.right_mouse_down;
}
inline bool mouse_started(const Input &input, MouseButton button) {
    return button == MouseButton::left ? input.clicked : input.right_clicked;
}
}

inline bool typed(const Input &input) {
    return !input.text.empty() ||
           std::find(input.pressed.begin(), input.pressed.end(), true) != input.pressed.end();
}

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

inline Vec2 read_direction(const Input &input, const DirectionBinding &binding) {
    auto axis = [&input](const ButtonBinding &positive, const ButtonBinding &negative) {
        return static_cast<float>(read_button(input, positive).held) -
               static_cast<float>(read_button(input, negative).held);
    };
    return {axis(binding.right, binding.left), axis(binding.up, binding.down)};
}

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
    const Vec2 pointed = touch.tap                     ? *touch.tap
                         : point.started || point.held ? input.mouse
                                                       : touch.at.value_or(input.mouse);
    actions.point = {pointed, point.held, point.started || touch.tap.has_value()};
    actions.press = touch.press;
    actions.mouse = input.mouse;
    const ButtonState grab = read_button(input, bindings.drag);
    if (grab.held)
        actions.drag_from = grab.started ? std::optional{input.mouse} : previous.drag_from;
    const float slop = GestureThresholds{}.click_slop;
    actions.dragging =
        actions.drag_from && (previous.dragging || distance(input.mouse, *actions.drag_from) > slop);
    const bool released_still = !grab.held && previous.drag_from && !previous.dragging &&
                                distance(input.mouse, *previous.drag_from) <= slop;
    if (!input.focus_lost && ((grab.started && !grab.held) || released_still))
        actions.point = {input.mouse, false, true};
    const bool mouse_panning = read_button(input, bindings.pan).held || actions.dragging;
    actions.panning = mouse_panning || touch.dragging;
    if (mouse_panning && previous.read && (previous.panning || actions.dragging))
        actions.pan = input.mouse - previous.mouse;
    actions.pan = actions.pan + touch.drag;
    actions.zoom = input.wheel + touch.pinch;

    const bool key_event = typed(input);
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

inline Actions<> ui_actions(const Input &input) {
    static const Bindings<> bindings{};
    return read_actions(input, bindings);
}

}
