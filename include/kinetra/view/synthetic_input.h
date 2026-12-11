#pragma once
// An input device without a window: a test or a capture tool says which keys and buttons go
// down and up, and gets the Input of each frame as Runtime::poll() would have filled it.

#include <kinetra/simulation/math.h>
#include <kinetra/view/input.h>

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string_view>

namespace kinetra {

/// A scripted keyboard, mouse, wheel and touch screen that produces one Input per frame.
///
/// The device keeps what is down. Between two frames the caller changes it (press, release,
/// tap, press_button, release_button, click, move_to, scroll, type, touch_down, touch_move,
/// touch_up, touch_tap, lose_focus);
/// next_frame() then returns that frame's Input. What describes an event, a key or button
/// going down, the wheel, typed text and a lost focus, is in exactly one frame's Input: the
/// first next_frame() after it. What describes a state, the held keys and buttons and the
/// pointer position, stays until the caller changes it. So an edge is never reported twice
/// and never forgotten on a later frame, the two mistakes of an Input filled by hand and
/// reused.
///
/// A script says only what a keyboard, a mouse and fingers can do: a key, button or finger
/// that is down cannot go down again, and one that is up cannot go up or move. Such a call throws
/// std::logic_error and changes nothing, so a forgotten release or a release of the wrong
/// key shows where it is written. lose_focus() releases everything, so a release after it
/// throws too. Every function that takes a key throws std::out_of_range for Key::count and
/// changes nothing then.
///
/// A new device has nothing down, the pointer at the origin and no pending events. A plain
/// value: copying it copies the state and the pending events. A sequence of frames uses one
/// device; a new device for every frame knows nothing of the frame before it.
class SyntheticInput {
  public:
    /// `key` goes down and stays down: pressed in the next frame, held from then on. Throws
    /// std::logic_error if it is down.
    SyntheticInput &press(Key key) {
        bool &held = input_.held.at(index(key));
        if (held)
            throw std::logic_error("SyntheticInput::press: the key is already down; release it first");
        held = input_.pressed[index(key)] = true;
        return *this;
    }

    /// `key` goes up. An edge of a press since the previous frame stays in the next frame.
    /// Throws std::logic_error if it is up.
    SyntheticInput &release(Key key) {
        bool &held = input_.held.at(index(key));
        if (!held)
            throw std::logic_error("SyntheticInput::release: the key is not down");
        held = false;
        return *this;
    }

    /// `key` goes down and up within one frame: pressed in the next frame and not held, what
    /// a quick tap or a scripted key gives. Throws std::logic_error if it is down.
    SyntheticInput &tap(Key key) { return press(key).release(key); }

    /// `button` goes down and stays down: clicked in the next frame, down from then on.
    /// Throws std::logic_error if it is down.
    SyntheticInput &press_button(MouseButton button) {
        bool &down = this->down(button);
        if (down)
            throw std::logic_error(
                "SyntheticInput::press_button: the button is already down; release it first");
        down = clicked(button) = true;
        return *this;
    }

    /// `button` goes up. A click since the previous frame stays in the next frame. Throws
    /// std::logic_error if it is up.
    SyntheticInput &release_button(MouseButton button) {
        bool &down = this->down(button);
        if (!down)
            throw std::logic_error("SyntheticInput::release_button: the button is not down");
        down = false;
        return *this;
    }

    /// `button` goes down and up within one frame: clicked in the next frame and not down.
    /// Throws std::logic_error if it is down.
    SyntheticInput &click(MouseButton button = MouseButton::left) {
        return press_button(button).release_button(button);
    }

    /// Moves the pointer to `position`, in logical window pixels with Y down. It stays there.
    SyntheticInput &move_to(Vec2 position) {
        input_.mouse = position;
        return *this;
    }

    /// Turns the wheel by `notches`, positive away from the user; several calls before one
    /// frame add up, as several wheel events in one poll do.
    SyntheticInput &scroll(float notches) {
        input_.wheel += notches;
        return *this;
    }

    /// Types `text`, UTF-8, appended to what was typed since the previous frame. It sets no
    /// key: a test of a key that also produces text presses the key as well.
    SyntheticInput &type(std::string_view text) {
        input_.text += text;
        return *this;
    }

    /// Finger `id` touches the screen at `position`, in logical window pixels with Y down:
    /// started in the next frame, down from then on. Throws std::logic_error if it is down.
    SyntheticInput &touch_down(std::int64_t id, Vec2 position) {
        if (!kinetra::touch_down(input_, id, position))
            throw std::logic_error("SyntheticInput::touch_down: the finger is already down; lift it first");
        return *this;
    }
    /// Finger `id` slides to `position`. Throws std::logic_error if it is not down.
    SyntheticInput &touch_move(std::int64_t id, Vec2 position) {
        if (!kinetra::touch_move(input_, id, position))
            throw std::logic_error("SyntheticInput::touch_move: the finger is not down");
        return *this;
    }
    /// Finger `id` leaves the screen where it is: ended in the next frame. Throws
    /// std::logic_error if it is not down.
    SyntheticInput &touch_up(std::int64_t id) {
        const Finger *finger = finger_down(input_, id);
        if (!finger)
            throw std::logic_error("SyntheticInput::touch_up: the finger is not down");
        kinetra::touch_up(input_, id, finger->position);
        return *this;
    }
    /// Finger `id` touches `position` and leaves within one frame: a tap. Throws
    /// std::logic_error if it is down.
    SyntheticInput &touch_tap(std::int64_t id, Vec2 position) {
        return touch_down(id, position).touch_up(id);
    }
    /// The window loses focus: every key, button and finger goes up and the next frame reports
    /// Input::focus_lost. Edges of presses since the previous frame stay, as in the runtime;
    /// fingers are cancelled, so they leave without an `ended` frame. Never throws: nothing
    /// needs to be down.
    SyntheticInput &lose_focus() {
        input_.fingers.clear();
        input_.held.fill(false);
        input_.mouse_down = input_.right_mouse_down = false;
        input_.focus_lost = true;
        return *this;
    }

    /// The Input of the next frame: the current state with the events since the previous
    /// next_frame(). The events are consumed, so a second call without changes in between
    /// returns the same state with no edge, no wheel, no text and no lost focus.
    Input next_frame() {
        Input frame = input_;
        next_touch_frame(input_);
        input_.pressed.fill(false);
        input_.clicked = input_.right_clicked = false;
        input_.wheel = 0;
        input_.text.clear();
        input_.focus_lost = false;
        return frame;
    }

  private:
    static std::size_t index(Key key) { return static_cast<std::size_t>(key); }
    bool &down(MouseButton button) {
        return button == MouseButton::left ? input_.mouse_down : input_.right_mouse_down;
    }
    bool &clicked(MouseButton button) {
        return button == MouseButton::left ? input_.clicked : input_.right_clicked;
    }

    /// The state, plus the events not yet handed out by next_frame().
    Input input_;
};

} // namespace kinetra
