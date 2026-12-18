#pragma once

#include <kinetra/simulation/clock.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace kinetra {

/// The user's hold on a run's time: whether it is paused, which ticks are queued while it is
/// paused, and how fast it runs as a fraction of the application's base rate.
///
/// Each frame asks mode() what it does and rate() how many ticks per second it runs, and
/// passes both to a RunClock (`clock.follow_rate(time.rate(base)); clock.advance(elapsed,
/// limit, time.mode())`). The speed is a factor on the rate, so the length of a tick stays and
/// a run at ¼ shows in four times the frames exactly the ticks a run at 1 shows. It never goes
/// above the base rate: a faster run is the application's own base rate. A ModalPause writes
/// the same paused state through set_paused(). Headless and deterministic: it reads no clock
/// and no input of its own.
///
/// A program steers it as a person does, and further (kinetra/control/interpreter.h): it
/// queues N single ticks (request_steps), or runs to a tick at the run's rate and pauses there
/// (run_to); every frame passes limit() to the clock and ran() what it ran, or a run_to() never
/// ends, because mode() says `running` until ran() counts its ticks off:
/// `const auto ticks = clock.advance(elapsed, time.limit(budget), time.mode()); time.ran(ticks);`.
class TimeControl {
  public:
    /// The speeds, fastest first: halvings of the base rate.
    static constexpr std::array<double, 4> speeds{1.0, 0.5, 0.25, 0.125};

    /// Whether the run is paused. A queued tick still runs while paused.
    bool paused() const { return paused_; }
    /// Pauses or resumes. Resuming drops the queued ticks, also those of run_to(): the running
    /// frames take over. Pausing keeps them, so a ModalPause that writes its state each frame
    /// lets them run.
    void set_paused(bool paused) {
        paused_ = paused;
        if (!paused_) {
            queued_ = 0;
            to_tick_ = false;
        }
    }
    /// Resumes a paused run and pauses a running one, as set_paused() does.
    void toggle_pause() { set_paused(!paused_); }
    /// Pauses and queues exactly one tick for the next mode(). A second request before that
    /// frame still queues one tick.
    void request_step() { request_steps(1); }
    /// Pauses and queues `count` ticks, one for each of the next `count` mode() calls, in
    /// place of what was queued; 0 empties the queue. So a person's step during an agent's
    /// `step 5` leaves one tick queued: the agent's answer still says 5, its `tick` the truth.
    void request_steps(std::uint64_t count) {
        paused_ = true;
        queued_ = count;
        to_tick_ = false;
    }
    /// From a run at tick `current`, runs the ticks up to `target` at the run's rate and pauses
    /// there: mode() says `running` while any are left, limit() keeps a frame from running
    /// past `target`, and ran() counts them off. Replaces what was queued; a `target` at or
    /// before `current` only pauses.
    void run_to(std::uint64_t current, std::uint64_t target) {
        paused_ = true;
        queued_ = target > current ? target - current : 0;
        to_tick_ = queued_ > 0;
    }
    /// Whether a tick is queued, by request_step(), request_steps() or run_to().
    bool step_pending() const { return queued_ > 0; }
    /// How many ticks are queued.
    std::uint64_t steps_pending() const { return queued_; }
    /// Whether run_to() has ticks left: the run counts as paused, yet runs at the rate. A
    /// simulation that keeps a running state of its own runs while this is true.
    bool running_to() const { return to_tick_; }

    /// What this frame does: `single_tick` for a tick queued by request_steps(), which it
    /// consumes; `running` while run_to() has ticks left; otherwise `paused` or `running`.
    /// Call it once per frame.
    RunMode mode() {
        if (queued_ > 0 && !to_tick_) {
            --queued_;
            return RunMode::single_tick;
        }
        if (queued_ > 0)
            return RunMode::running;
        return paused_ ? RunMode::paused : RunMode::running;
    }
    /// The most ticks this frame may run, given the application's own `budget`: fewer while
    /// run_to() has fewer left, else `budget`.
    std::uint64_t limit(std::uint64_t budget) const { return to_tick_ ? std::min(budget, queued_) : budget; }
    /// Counts off `ticks` that a frame ran toward run_to()'s target; once none are left the run
    /// stays paused. Does nothing otherwise.
    void ran(std::uint64_t ticks) {
        if (!to_tick_)
            return;
        queued_ -= std::min(ticks, queued_);
        to_tick_ = queued_ > 0;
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
    std::uint64_t queued_{};
    bool paused_{}, to_tick_{};
};

} // namespace kinetra
