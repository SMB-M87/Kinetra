#pragma once

#include <kinetra/simulation/clock.h>

#include <array>
#include <cstddef>
#include <string_view>

namespace kinetra {

/// The user's hold on a run's time: whether it is paused, whether one tick is queued while it
/// is paused, and how fast it runs as a fraction of the application's base rate.
///
/// Each frame asks mode() what it does and rate() how many ticks per second it runs, and
/// passes both to a RunClock (`clock.follow_rate(time.rate(base)); clock.advance(elapsed,
/// limit, time.mode())`). The speed is a factor on the rate, so the length of a tick stays and
/// a run at ¼ shows in four times the frames exactly the ticks a run at 1 shows. It never goes
/// above the base rate: a faster run is the application's own base rate. A ModalPause writes
/// the same paused state through set_paused(). Headless and deterministic: it reads no clock
/// and no input of its own.
class TimeControl {
  public:
    /// The speeds, fastest first: halvings of the base rate.
    static constexpr std::array<double, 4> speeds{1.0, 0.5, 0.25, 0.125};

    /// Whether the run is paused. A queued tick still runs while paused.
    bool paused() const { return paused_; }
    /// Pauses or resumes. Resuming drops a queued tick: the running frames take over.
    void set_paused(bool paused) {
        paused_ = paused;
        if (!paused_)
            step_pending_ = false;
    }
    /// Resumes a paused run and pauses a running one, as set_paused() does.
    void toggle_pause() { set_paused(!paused_); }
    /// Pauses and queues exactly one tick for the next mode(). A second request before that
    /// frame still queues one tick.
    void request_step() {
        paused_ = true;
        step_pending_ = true;
    }
    /// Whether a tick is queued for the next mode().
    bool step_pending() const { return step_pending_; }

    /// What this frame does: `single_tick` once for a queued tick, which it consumes, and
    /// otherwise `paused` or `running`. Call it once per frame.
    RunMode mode() {
        if (step_pending_) {
            step_pending_ = false;
            return RunMode::single_tick;
        }
        return paused_ ? RunMode::paused : RunMode::running;
    }
    /// The ticks per second this frame runs at: `base_rate × speed()`. Checks nothing; a
    /// RunClock throws for a rate that is not finite and positive.
    double rate(double base_rate) const { return base_rate * speed(); }

    /// The current factor on the base rate, one of `speeds`.
    double speed() const { return speeds[index_]; }
    /// Where speed() stands in `speeds`: 0 is the base rate.
    std::size_t speed_index() const { return index_; }
    /// The current speed as a short label for a button or a debug row: "1x", "1/2x", "1/4x"
    /// or "1/8x".
    std::string_view speed_label() const { return labels_[index_]; }
    /// Halves the speed; at the slowest it stays.
    void slower() {
        if (index_ + 1 < speeds.size())
            ++index_;
    }
    /// Doubles the speed; at the base rate it stays.
    void faster() {
        if (index_ > 0)
            --index_;
    }
    /// Halves the speed, and from the slowest goes back to the base rate: one key for all.
    void cycle_speed() { index_ = (index_ + 1) % speeds.size(); }

  private:
    static constexpr std::array<std::string_view, 4> labels_{"1x", "1/2x", "1/4x", "1/8x"};
    std::size_t index_{};
    bool paused_{}, step_pending_{};
};

} // namespace kinetra
