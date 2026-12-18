#pragma once
// A long press: one finger held at rest for a while (SMB-M87/Kinetra-Lab#1053). The gestures
// (gestures.h) say which finger rests, frame by frame, as Gestures::press and Actions::press:
// one free finger, alone among the free fingers and within the tap slop, beside held on-screen
// controls too. LongPress adds only the clock: it times one press by its Press::touch and fires
// once when it has rested long enough. Headless: a SyntheticInput and the frames' elapsed
// seconds drive every test without a window.
//
// With a tap and a one-finger drag, one finger then means three things: up before the hold time,
// a tap; moved past the slop, a drag; at rest for the hold time, a long press, whose lift is no
// tap (released()). LongPress keeps only that tap away. The finger that pressed long can still
// drag or pinch afterwards, and pressed() is cleared in the frame released() turns true. So a
// caller that wants nothing more from that finger keeps LongPressed::touch itself and drops the
// finger whose Finger::went_down matches it, as Evo does. "Once per touch" relies on
// Actions::press never coming back for a touch that has ended, which a new touch number per
// touch guarantees.

#include <kinetra/simulation/math.h>
#include <kinetra/view/gestures.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <optional>

namespace kinetra {

/// A press on its way to a long press, for drawing its progress.
struct Pressing {
    /// The press (Press::touch) and where its finger is, in logical window pixels (Y down).
    std::uint64_t touch{};
    Vec2 at{};
    /// The share of the hold time it has rested, in [0, 1).
    float share{};
};

/// A long press that fired this frame.
struct LongPressed {
    /// The press (Press::touch) and where its finger rested, in logical window pixels (Y down).
    std::uint64_t touch{};
    Vec2 at{};
};

/// Times the presses of Actions::press (or Gestures::press) from frame to frame. Call update()
/// once a frame with that frame's press and the seconds since the frame before.
class LongPress {
  public:
    /// Seconds a press rests before it presses long: 0.4 by default; a value that is not
    /// positive and finite is 0.4 too.
    explicit LongPress(double seconds = 0.4)
        : seconds_(seconds > 0 && std::isfinite(seconds) ? seconds : 0.4) {}

    /// Reads the frame's `press`, `elapsed` seconds after the previous frame (a negative or
    /// non-finite `elapsed` counts as zero). Returns the long press that fires this frame: once
    /// per touch, in the frame its press has rested `seconds` in all. The frame a press first
    /// shows counts no time, and a press that ends (its finger lifts, drags or gets company)
    /// starts from zero when another begins.
    std::optional<LongPressed> update(const std::optional<Press> &press, double elapsed) {
        const double step = std::isfinite(elapsed) && elapsed > 0 ? elapsed : 0;
        released_ = fired_ && (!press || press->touch != *fired_);
        if (released_)
            fired_.reset();
        if (!press || (fired_ && press->touch == *fired_)) {
            pressing_.reset();
            return std::nullopt;
        }
        if (!pressing_ || pressing_->touch != press->touch) {
            pressing_ = Pressing{press->touch, press->position, 0};
            held_ = 0;
            return std::nullopt;
        }
        held_ += step;
        pressing_->at = press->position;
        if (held_ >= seconds_) {
            fired_ = press->touch;
            pressing_.reset();
            return LongPressed{press->touch, press->position};
        }
        // A double just below 1 can round up to 1.0f; the share stays below 1.
        pressing_->share = std::min(static_cast<float>(held_ / seconds_), std::nextafter(1.0f, 0.0f));
        return std::nullopt;
    }

    /// The press on its way to a long press after the last update(); none without one.
    const std::optional<Pressing> &pressing() const { return pressing_; }
    /// The touch that pressed long, while its press lasts.
    const std::optional<std::uint64_t> &pressed() const { return fired_; }
    /// Whether the press of a long press ended in the last update(): its finger lifted, dragged
    /// or got company. When it lifted, read_gestures() reads a tap there, and so
    /// Actions::point.started, in this same frame; a caller drops that tap.
    bool released() const { return released_; }

  private:
    double seconds_;
    std::optional<Pressing> pressing_;
    double held_{};
    std::optional<std::uint64_t> fired_;
    bool released_{};
};

} // namespace kinetra
