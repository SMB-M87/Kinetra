#pragma once
// Gestures: what the fingers of one frame mean (a tap, a one-finger drag, a pinch). Headless:
// read_gestures() is a pure function of one frame's Input, because each Finger carries where
// it went down, where it was the frame before and how far it ever moved, so a SyntheticInput
// drives every test without a window. read_actions() (actions.h) turns the gestures into the
// pointer, pan and zoom.

#include <kinetra/simulation/math.h>
#include <kinetra/view/input.h>

#include <cstddef>
#include <cstdint>
#include <optional>

namespace kinetra {

/// Where a gesture starts, in logical window pixels.
struct GestureThresholds {
    /// A finger that never moves farther than this from where it went down is a tap when it
    /// goes up; one that does is a drag from then on.
    float tap_slop{10};
    /// How much two fingers spread apart, in logical pixels, for one zoom step: a wheel notch.
    float pinch_step{40};
};

/// A finger at rest that would tap if it lifted now (Gestures::press).
struct Press {
    /// Where it is, in logical window pixels.
    Vec2 position{};
    /// Its Finger::went_down: the same number from frame to frame while the same finger rests,
    /// so an application can time a press (a long press) by its own clock.
    std::uint64_t touch{};
};

/// The gestures of one frame.
struct Gestures {
    /// Where a tap ended this frame: one finger, alone the whole time it touched, that went up
    /// without moving past the tap slop. Fingers that took turns within the frame are each
    /// alone; of two such taps, the last one down.
    std::optional<Vec2> tap;
    /// The one finger down, alone the whole time it touched and not past the tap slop: a tap in
    /// the making, or a long press if it stays. None while it drags or shares the screen.
    std::optional<Press> press;
    /// Whether one finger, the only one down, is dragging: it moved past the tap slop.
    bool dragging{};
    /// How far that finger moved since the previous frame; zero without a drag.
    Vec2 drag{};
    /// Zoom steps from the first two fingers down spreading apart (positive, as a wheel turned
    /// away from the user) or closing (negative) since the previous frame.
    float pinch{};
    /// Where the touch is, for a pointer: the tap, or else the first finger of the frame; none
    /// without fingers.
    std::optional<Vec2> at;
    /// Whether a finger went down, went up or moved this frame.
    bool touched{};
};

/// The gestures of the frame `input`.
inline Gestures read_gestures(const Input &input, const GestureThresholds &thresholds = {}) {
    Gestures gestures;
    if (input.fingers.empty())
        return gestures;
    gestures.at = input.fingers.front().position;
    std::size_t down = 0;
    for (const Finger &finger : input.fingers) {
        down += finger.down ? 1 : 0;
        gestures.touched = gestures.touched || finger.started || finger.ended ||
                           finger.position.x != finger.previous.x || finger.position.y != finger.previous.y;
    }
    // Fingers that took turns within one frame (one up, then the next down) are each alone.
    const Finger *alone = nullptr;
    for (const Finger &finger : input.fingers) {
        const bool still = finger.farthest <= thresholds.tap_slop;
        if (finger.ended && still && finger.company == 0)
            gestures.at = gestures.tap = finger.position;
        if (finger.down)
            alone = down == 1 ? &finger : nullptr;
    }
    if (alone && alone->farthest > thresholds.tap_slop) {
        gestures.dragging = true;
        gestures.drag = alone->position - alone->previous;
    } else if (alone && alone->company == 0) {
        gestures.press = Press{alone->position, alone->went_down};
    }
    if (down >= 2 && thresholds.pinch_step > 0) {
        const Finger *first = nullptr, *second = nullptr;
        for (const Finger &finger : input.fingers) {
            if (!finger.down)
                continue;
            if (!first)
                first = &finger;
            else if (!second)
                second = &finger;
        }
        const float now = length(first->position - second->position);
        const float before = length(first->previous - second->previous);
        gestures.pinch = (now - before) / thresholds.pinch_step;
    }
    return gestures;
}

} // namespace kinetra
