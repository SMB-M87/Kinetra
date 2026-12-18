#pragma once

#include <kinetra/simulation/math.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

// Plain input and color types shared by the runtime and headless application logic. They
// need no window: Runtime::poll() fills an Input from the window's events, and a test or a
// capture tool gets one per frame from a SyntheticInput (synthetic_input.h).
namespace kinetra {

/// Keyboard keys the runtime reports; other keys are ignored. Both Shift and both Ctrl keys
/// map to `shift` and `control`. `count` is the number of keys, not a key.
///
/// The `pad_` keys are a game controller's: its A and B buttons, and its directional pad, which
/// the left stick also presses while it leans more than half way in a direction. Any connected
/// controller presses them; they follow the keys' rules for held and pressed.
enum class Key {
    w,
    a,
    s,
    d,
    q,
    e,
    up,
    down,
    left,
    right,
    space,
    r,
    g,
    tab,
    f,
    p,
    t,
    c,
    escape,
    h,
    enter,
    m,
    shift,
    v,
    backquote,
    one,
    two,
    three,
    four,
    five,
    six,
    control,
    backspace,
    pad_a,
    pad_b,
    pad_up,
    pad_down,
    pad_left,
    pad_right,
    count
};
/// A mouse button: what a SyntheticInput presses and an action binding names.
enum class MouseButton { left, right };

/// One finger on a touch screen in one frame. Positions are logical window pixels, Y down,
/// as the mouse's.
///
/// A finger is in Input::fingers from the frame it goes down (`started`) to the frame it goes
/// up (`ended`, no longer `down`), both included; a touch within one frame is both. Losing
/// window focus cancels every finger: it leaves without an `ended` frame, so a cancelled touch
/// is never a tap.
struct Finger {
    /// Names the finger while it touches; another finger may reuse it later.
    std::int64_t id{};
    /// Where it is now, where it went down, and where it was in the previous frame (where it
    /// went down, in its first frame).
    Vec2 position{}, start{}, previous{};
    /// The largest distance from `start` it reached so far, in logical pixels: a finger that
    /// moved away and came back is not a tap.
    float farthest{};
    /// The most other fingers that were down together with it so far: a finger that shared the
    /// screen is not a tap.
    std::size_t company{};
    /// Touching now; went down this frame; went up this frame.
    bool down{}, started{}, ended{};
    /// The numbers of the touch events it went down and up at (Input::touch_events), 0 while it
    /// is down: the order of fingers within one frame. Two fingers shared the screen when each
    /// went down before the other went up.
    std::uint64_t went_down{}, went_up{};
};

/// Whether fingers `a` and `b`, both of one frame, were ever down together.
inline bool overlapped(const Finger &a, const Finger &b) {
    return (b.went_up == 0 || a.went_down < b.went_up) && (a.went_up == 0 || b.went_down < a.went_up);
}

/// Input state of one frame, filled by Runtime::poll().
///
/// "Pressed" and "clicked" flags and the wheel describe events since the previous poll;
/// "held" and "down" flags describe the current state. Losing window focus releases every
/// held key and button. Mouse positions are logical window pixels, Y down.
struct Input {
    /// `held`: keys currently down. `pressed`: keys that went down this frame (key repeat
    /// excluded). Indexed by Key; prefer down() and hit().
    std::array<bool, static_cast<std::size_t>(Key::count)> held{}, pressed{};
    /// Pointer position in logical window pixels.
    Vec2 mouse{};
    /// Left button: pressed this frame, and currently held.
    bool clicked{}, mouse_down{};
    /// Right button: pressed this frame, and currently held.
    bool right_clicked{}, right_mouse_down{};
    /// Wheel notches this frame; positive scrolls away from the user. Can be fractional.
    float wheel{};
    /// Text typed since the previous poll, in order, as UTF-8: what the keys produce with the
    /// keyboard layout and Shift applied, keypad digits included. Keys that produce no text,
    /// such as Enter and Backspace, are reported only through `pressed`.
    std::string text;
    /// The window lost focus since the previous poll. The keys and buttons that are no longer
    /// held were released by that, not by the user.
    bool focus_lost{};
    /// The fingers on a touch screen, in the order they went down (Finger). Touch does not move
    /// the mouse or press its buttons.
    std::vector<Finger> fingers{};
    /// How many touch events went down or up so far: numbers Finger::went_down and went_up.
    std::uint64_t touch_events{};
    /// Whether `key` is held. Throws std::out_of_range for Key::count.
    bool down(Key key) const { return held.at(static_cast<std::size_t>(key)); }
    /// Whether `key` went down this frame. Throws std::out_of_range for Key::count.
    bool hit(Key key) const { return pressed.at(static_cast<std::size_t>(key)); }
};
/// The finger of `input` with `id` that is down; null if none is.
inline Finger *finger_down(Input &input, std::int64_t id) {
    for (Finger &finger : input.fingers)
        if (finger.down && finger.id == id)
            return &finger;
    return nullptr;
}

/// Touch events into `input`, as Runtime::poll() and SyntheticInput record them. A finger goes
/// down at `position`; false, and no change, if the finger with `id` is down already.
inline bool touch_down(Input &input, std::int64_t id, Vec2 position) {
    if (finger_down(input, id))
        return false;
    input.fingers.push_back(
        {id, position, position, position, 0, 0, true, true, false, ++input.touch_events, 0});
    std::size_t down = 0;
    for (const Finger &finger : input.fingers)
        down += finger.down ? 1 : 0;
    for (Finger &finger : input.fingers)
        if (finger.down)
            finger.company = std::max(finger.company, down - 1);
    return true;
}
/// The finger with `id` moves to `position`; false, and no change, if it is not down.
inline bool touch_move(Input &input, std::int64_t id, Vec2 position) {
    Finger *finger = finger_down(input, id);
    if (!finger)
        return false;
    finger->position = position;
    finger->farthest = std::max(finger->farthest, length(position - finger->start));
    return true;
}
/// The finger with `id` goes up at `position`; false, and no change, if it is not down.
inline bool touch_up(Input &input, std::int64_t id, Vec2 position) {
    if (!touch_move(input, id, position))
        return false;
    Finger *finger = finger_down(input, id);
    finger->down = false;
    finger->ended = true;
    finger->went_up = ++input.touch_events;
    return true;
}
/// Starts a new frame of `input`'s fingers: those that went up leave, the others are no
/// longer `started` and remember where they are as `previous`.
inline void next_touch_frame(Input &input) {
    std::erase_if(input.fingers, [](const Finger &finger) { return !finger.down; });
    for (Finger &finger : input.fingers) {
        finger.started = false;
        finger.previous = finger.position;
    }
}

/// `input` without its keys and typed text, the pointer kept: what an application gets on a
/// frame whose keys an overlay took, such as a debug menu taking a typed number
/// (DebugMenu::keys_captured), so a digit, Enter or Escape typed there does not also act in
/// the application. Held keys count as released for that frame.
inline Input without_keys(Input input) {
    input.held.fill(false);
    input.pressed.fill(false);
    input.text.clear();
    return input;
}

/// RGBA color, each channel in [0, 1]; alpha 1 is opaque.
struct Color {
    float r{}, g{}, b{}, a{1};
};

} // namespace kinetra
