#pragma once
// A long press: one finger held still on the screen for a while (SMB-M87/Kinetra-Lab#1053).
// Gestures (gestures.h) read one frame; a long press needs the time a finger has been down,
// so LongPress keeps it from frame to frame. Headless: a SyntheticInput and the frames'
// elapsed seconds drive every test without a window.
//
// With a tap and a one-finger drag (read_actions()), one finger then means three things that
// never mix: up before the hold time and still, a tap; moved past the slop, a drag; still for
// the hold time, a long press, whose lift is no tap (lifted()).

#include <kinetra/view/gestures.h>
#include <kinetra/view/input.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <optional>

namespace kinetra {

/// When a finger's touch is a long press.
struct LongPressThresholds {
    /// Seconds a finger stays down and still before it presses long.
    double seconds{0.4};
    /// A finger that ever moves farther than this from where it went down, in logical pixels,
    /// is no long press: the tap slop of GestureThresholds, so a drag never presses long.
    float slop{GestureThresholds{}.tap_slop};
};

/// A finger pressing toward a long press, for drawing its progress.
struct Pressing {
    /// The finger (Finger::id) and where it is, in logical window pixels (Y down).
    std::int64_t finger{};
    Vec2 at{};
    /// The share of LongPressThresholds::seconds it has been down, in [0, 1).
    float share{};
};

/// A long press that fired this frame.
struct LongPressed {
    /// The finger (Finger::id) and where it pressed, in logical window pixels (Y down).
    std::int64_t finger{};
    Vec2 at{};
};

/// Follows one finger from frame to frame toward a long press. Call update() once a frame with
/// that frame's Input and the seconds since the frame before.
class LongPress {
  public:
    explicit LongPress(LongPressThresholds thresholds = {}) : thresholds_(thresholds) {}

    /// Reads the frame `input`, `elapsed` seconds after the previous frame (a negative or
    /// non-finite `elapsed` counts as zero). Returns the long press that fires this frame: once
    /// per touch, in the frame a finger alone on the screen (Finger::company is zero) has been
    /// down for LongPressThresholds::seconds without ever moving past the slop. The frame a
    /// finger goes down counts no time. A second finger, a move past the slop or the window
    /// losing focus (no finger left) ends the press for that touch.
    std::optional<LongPressed> update(const Input &input, double elapsed) {
        const double step = std::isfinite(elapsed) && elapsed > 0 ? elapsed : 0;
        lifted_ = false;
        if (fired_finger_) {
            // The finger that pressed long: its lift is no tap. A finger with its id that went
            // down this frame is a new touch (the old one was lost unseen), not the long press.
            const auto finger = std::find_if(input.fingers.begin(), input.fingers.end(),
                                             [&](const Finger &each) { return each.id == *fired_finger_; });
            const bool found = finger != input.fingers.end();
            if (!found || finger->started || finger->ended) {
                lifted_ = found && finger->ended && !finger->started;
                fired_finger_.reset();
            }
        }
        const Finger *alone = input.fingers.size() == 1 ? &input.fingers.front() : nullptr;
        if (!alone || !alone->down || alone->ended || alone->company > 0 ||
            alone->farthest > thresholds_.slop || pressed(alone->id)) {
            pressing_.reset();
            return std::nullopt;
        }
        if (!pressing_ || pressing_->finger != alone->id || alone->started) {
            pressing_ = Pressing{alone->id, alone->position, 0};
            held_ = 0;
            if (alone->started)
                return std::nullopt;
        }
        held_ += step;
        pressing_->at = alone->position;
        if (held_ >= thresholds_.seconds) {
            fired_finger_ = alone->id;
            pressing_.reset();
            return LongPressed{alone->id, alone->position};
        }
        pressing_->share = static_cast<float>(held_ / thresholds_.seconds);
        return std::nullopt;
    }

    /// The finger pressing toward a long press after the last update(); none without one.
    const std::optional<Pressing> &pressing() const { return pressing_; }
    /// Whether the finger of a long press went up in the last update(): its lift reads as a
    /// tap in read_gestures() when it stayed still, and so as Actions::point.started in
    /// read_actions(), so a caller drops that tap (or that finger) from the frame.
    bool lifted() const { return lifted_; }
    /// Whether the finger `id` pressed long and is still down.
    bool pressed(std::int64_t id) const { return fired_finger_ && *fired_finger_ == id; }

  private:
    LongPressThresholds thresholds_;
    std::optional<Pressing> pressing_;
    double held_{};
    std::optional<std::int64_t> fired_finger_;
    bool lifted_{};
};

} // namespace kinetra
