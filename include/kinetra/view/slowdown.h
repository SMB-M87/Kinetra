#pragma once
// A run that slows to a stop (SMB-M87/Kinetra-Lab#476): the rate of a run falls from full to
// zero over a length of real time, then the picture holds still for a while before whatever
// comes next, such as an end screen. An engine mechanism without a game rule, next to
// TimeControl: the application decides when it starts and how long it lasts.

#include <cmath>
#include <stdexcept>

namespace kinetra {

/// A slow-down to a stop: over `length` seconds of real time the factor on a run's rate falls
/// from 1 to 0 as `(1 - t / length)²`, so `length / 3` seconds of the run pass in all; then the
/// run stands still for `hold` seconds more, after which done() is true. A `length` of zero
/// stops the run at once, as a calm mode (reduced motion) wants.
///
/// Each frame the application advances it by the frame's real seconds and multiplies the run's
/// rate by rate_factor(); while frozen() it runs no ticks at all, since a RunClock takes no rate
/// of zero (`if (slow.frozen()) mode = RunMode::paused; else clock.follow_rate(base *
/// slow.rate_factor());`). The functions that take `elapsed` answer for any real time since
/// start() without the slow-down's own clock, for tests and for callers that keep their own.
/// Headless and deterministic: it reads no clock of its own.
class Slowdown {
  public:
    /// A slow-down of `length` seconds followed by a hold of `hold` seconds, not yet started.
    /// Throws std::invalid_argument for a negative or non-finite `length` or `hold`.
    Slowdown(double length, double hold) : length_(length), hold_(hold) {
        if (!std::isfinite(length) || !std::isfinite(hold) || length < 0 || hold < 0)
            throw std::invalid_argument("Slowdown: length and hold must be finite and zero or more");
    }

    double length() const { return length_; }
    double hold() const { return hold_; }

    /// Starts the slow-down now: elapsed() goes back to zero. Starting again restarts it.
    void start() {
        started_ = true;
        elapsed_ = 0;
    }
    /// Whether start() was called.
    bool started() const { return started_; }
    /// Adds `real_seconds` of real time once started; before start() and for a negative or
    /// non-finite amount it does nothing.
    void advance(double real_seconds) {
        if (started_ && std::isfinite(real_seconds) && real_seconds > 0)
            elapsed_ += real_seconds;
    }
    /// Real seconds since start(); zero before it.
    double elapsed() const { return elapsed_; }

    /// The factor on the run's rate `elapsed` real seconds after the start: 1 at the start and
    /// before it, `(1 - elapsed / length)²` while slowing, and 0 from `length` on (at once for a
    /// length of zero).
    double rate_factor(double elapsed) const {
        if (elapsed >= length_)
            return 0;
        if (elapsed <= 0)
            return 1;
        const double left = 1 - elapsed / length_;
        return left * left;
    }
    /// rate_factor() at elapsed(); 1 before start().
    double rate_factor() const { return started_ ? rate_factor(elapsed_) : 1; }

    /// Seconds of the run that pass in the first `elapsed` real seconds: the integral of
    /// rate_factor(), `length / 3 × (1 - (1 - elapsed / length)³)`, at most `length / 3`.
    double run_seconds(double elapsed) const {
        if (elapsed <= 0)
            return 0;
        if (elapsed >= length_)
            return length_ / 3;
        const double left = 1 - elapsed / length_;
        return length_ / 3 * (1 - left * left * left);
    }

    /// Whether the run stands still `elapsed` real seconds after the start: from `length` on.
    bool frozen(double elapsed) const { return elapsed >= length_; }
    /// frozen() at elapsed(); false before start().
    bool frozen() const { return started_ && frozen(elapsed_); }

    /// Whether the slow-down and its hold are over `elapsed` real seconds after the start: from
    /// `length + hold` on.
    bool done(double elapsed) const { return elapsed >= length_ + hold_; }
    /// done() at elapsed(); false before start().
    bool done() const { return started_ && done(elapsed_); }

  private:
    double length_, hold_;
    double elapsed_{};
    bool started_{};
};

} // namespace kinetra
