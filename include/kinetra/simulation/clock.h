#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <stdexcept>

namespace kinetra {

class StateWriter;
class StateReader;

/// Fixed update clock with a bounded backlog. Long stalls are deliberately dropped
/// to keep input responsive; interpolation() is the remaining fraction of a tick.
class FixedClock {
  public:
    /// `step`: seconds per tick. `max_steps`: the largest number of ticks one advance() may
    /// return; a longer backlog is dropped. Throws std::invalid_argument unless both are
    /// positive and finite.
    explicit FixedClock(double step = 1.0 / 120, int max_steps = 16) : step_(step), max_steps_(max_steps) {
        if (!std::isfinite(step) || step <= 0 || max_steps <= 0 || !std::isfinite(step * max_steps))
            throw std::invalid_argument("Invalid fixed clock settings");
    }
    /// Adds `elapsed` seconds and returns how many whole ticks to run now, at most
    /// `max_steps`. Throws std::invalid_argument for negative or nonfinite time.
    int advance(double elapsed) {
        if (!std::isfinite(elapsed) || elapsed < 0)
            throw std::invalid_argument("Elapsed time must be finite and nonnegative");
        accumulator_ = std::min(accumulator_ + elapsed, step_ * max_steps_);
        const int steps = std::min(int((accumulator_ + step_ * 1e-9) / step_), max_steps_);
        accumulator_ = std::max(0.0, accumulator_ - steps * step_);
        return steps;
    }
    /// Seconds per tick.
    double step() const { return step_; }
    /// Fraction of the next tick already accumulated, in [0, 1).
    double interpolation() const { return accumulator_ / step_; }

    /// Writes the state that changes while running to `out` (state_text.h); the rules it was
    /// built with are not part of it.
    void store_state(StateWriter &out) const;
    /// Reads what store_state() wrote into an object built with the same rules, after which it
    /// behaves as the stored one did. Throws std::runtime_error for text it did not write.
    void restore_state(StateReader &in);

  private:
    double step_, accumulator_{};
    int max_steps_;
};

/// A tick rate in ticks per wall-clock second, for a simulation whose tick has a fixed length
/// in simulated time: the rate changes how fast the simulation runs, not what it computes.
///
/// advance() turns elapsed wall-clock seconds into the whole ticks now due, at most a limit
/// the caller chooses, typically from a TickBudget; ticks owed beyond the limit are dropped,
/// so a rate that the processor cannot reach slows the simulation down instead of freezing
/// the window. The time is kept in ticks, not seconds, so a million ticks per second loses
/// no precision to a tiny step. Headless and deterministic: it reads no clock of its own.
class TickClock {
  public:
    /// `rate`: ticks per second. Throws std::invalid_argument unless it is finite and
    /// positive.
    explicit TickClock(double rate) { this->rate(rate); }
    /// Ticks per second.
    double rate() const { return rate_; }
    /// Sets the ticks per second and drops the fraction of a tick accumulated so far, so
    /// interpolation() starts from the last tick again. Throws std::invalid_argument unless
    /// `rate` is finite and positive.
    void rate(double rate) {
        if (!std::isfinite(rate) || rate <= 0)
            throw std::invalid_argument("A tick rate must be finite and positive");
        rate_ = rate;
        owed_ = 0;
    }
    /// Adds `elapsed` seconds and returns how many whole ticks to run now, at most `limit`;
    /// the rest of a longer backlog is dropped, except the fraction of the next tick. Throws
    /// std::invalid_argument for negative or non-finite time.
    std::uint64_t advance(double elapsed, std::uint64_t limit) {
        if (!std::isfinite(elapsed) || elapsed < 0)
            throw std::invalid_argument("Elapsed time must be finite and nonnegative");
        owed_ += elapsed * rate_;
        // A sum of exact frame times, such as 1/120 s at 120 ticks per second, can land a hair
        // below a whole tick; the tolerance runs that tick now, as FixedClock does.
        const double whole = std::floor(owed_ + 1e-9);
        // Whatever the limit cuts off is dropped: only the fraction of the next tick stays.
        owed_ = std::max(0.0, owed_ - whole);
        return static_cast<std::uint64_t>(std::min(whole, double(limit)));
    }
    /// Fraction of the next tick already accumulated, in [0, 1).
    double interpolation() const { return std::min(owed_, 1.0 - 1e-12); }

    /// Writes the state that changes while running to `out` (state_text.h); the rules it was
    /// built with are not part of it.
    void store_state(StateWriter &out) const;
    /// Reads what store_state() wrote into an object built with the same rules, after which it
    /// behaves as the stored one did. Throws std::runtime_error for text it did not write.
    void restore_state(StateReader &in);

  private:
    double rate_{}, owed_{};
};

/// What one frame does with a run that the user can pause.
enum class RunMode {
    running,     ///< The ticks now due at the rate run.
    paused,      ///< No tick runs and no time passes, so a resume does not replay the pause.
    single_tick, ///< Exactly one tick runs, whatever time passed; the run counts as paused.
};

/// A TickClock for a run that the user can pause, step by one tick and set to a rate: how
/// many ticks a frame runs, whether drawing may blend toward the next tick, and when the
/// poses that drawing remembers are from before a pause.
///
/// advance() takes what the frame does as a RunMode, so the caller keeps its own pause state,
/// be it a flag or a run state with more values. While the run does not run, no time passes:
/// the fraction of the next tick stays as the last running frame left it. Headless and
/// deterministic: it reads no clock of its own.
class RunClock {
  public:
    /// `rate`: ticks per second. Throws std::invalid_argument unless it is finite and
    /// positive.
    explicit RunClock(double rate) : clock_(rate) {}
    /// Ticks per second.
    double rate() const { return clock_.rate(); }
    /// Sets the ticks per second and starts from the last tick, also when `rate` is the rate
    /// in effect (TickClock::rate). Throws std::invalid_argument unless `rate` is finite and
    /// positive.
    void rate(double rate) { clock_.rate(rate); }
    /// Sets the ticks per second when `rate` differs from the rate in effect and changes
    /// nothing otherwise, for a caller that passes its setting in every frame. Throws as
    /// rate() does.
    void follow_rate(double rate) {
        if (clock_.rate() != rate)
            clock_.rate(rate);
    }
    /// The ticks to run in this frame. `running`: the ticks now due after `elapsed` more
    /// seconds, at most `limit`, as TickClock::advance() counts them. `paused`: none.
    /// `single_tick`: one, whatever `elapsed` and `limit` are. Throws std::invalid_argument
    /// for negative or non-finite time, in every mode and before anything changes.
    std::uint64_t advance(double elapsed, std::uint64_t limit, RunMode mode) {
        if (!std::isfinite(elapsed) || elapsed < 0)
            throw std::invalid_argument("Elapsed time must be finite and nonnegative");
        resumed_ = mode == RunMode::running && !ran_;
        ran_ = mode == RunMode::running;
        ticks_ = ran_ ? clock_.advance(elapsed, limit) : mode == RunMode::single_tick ? 1 : 0;
        return ticks_;
    }
    /// The ticks the last advance() returned; zero before the first.
    std::uint64_t ticks() const { return ticks_; }
    /// Whether the last advance() was the first that ran after one that did not, or the
    /// first of all. Poses remembered from before it belong to another moment: a caller that
    /// blends between two ticks starts again from the current state.
    bool resumed() const { return resumed_; }
    /// How far drawing blends from the state before the last tick to the state after it:
    /// the fraction of the next tick already accumulated, in [0, 1), when the last advance()
    /// ran, and one otherwise, so a paused or single-stepped frame shows the exact state.
    double interpolation() const { return ran_ ? clock_.interpolation() : 1.0; }

    /// Writes the state that changes while running to `out` (state_text.h); the rules it was
    /// built with are not part of it.
    void store_state(StateWriter &out) const;
    /// Reads what store_state() wrote into an object built with the same rules, after which it
    /// behaves as the stored one did. Throws std::runtime_error for text it did not write.
    void restore_state(StateReader &in);

  private:
    TickClock clock_;
    std::uint64_t ticks_{};
    bool ran_{}, resumed_{};
};

/// The whole ticks that `seconds` last at `ticks_per_second`: `round(seconds *
/// ticks_per_second)`, and at least one, so a rule given in seconds never shrinks to no
/// ticks at a low rate. A count too large for 64 bits, or not a number, gives the largest
/// count: a duration that never ends in a run. A negative duration or rate gives one tick.
/// Never throws.
[[nodiscard]] inline std::uint64_t ticks_in(double seconds, double ticks_per_second) {
    const double ticks = seconds * ticks_per_second;
    // llround is undefined past its range; the comparison is also false for NaN.
    if (!(ticks < 9e18))
        return std::numeric_limits<std::uint64_t>::max();
    return static_cast<std::uint64_t>(std::max<long long>(1, std::llround(ticks)));
}

/// How many ticks fit in a share of wall-clock time, from what earlier ticks cost.
///
/// The caller times its ticks and record()s them; ticks() divides a budget by the average
/// cost per tick. A dearer tick raises the average at once, so a simulation that grows busier
/// (a larger blueprint, a crowd) gets fewer ticks from the next frame on and the frame rate
/// holds; a cheaper one lowers it over a few frames, so one quick frame does not invite a
/// slow one. Before the first record it
/// allows `first` ticks, a guess that the first measurement corrects. Headless: the caller
/// supplies the time.
class TickBudget {
  public:
    /// `first`: ticks allowed before any measurement. Throws std::invalid_argument for zero.
    explicit TickBudget(std::uint64_t first = 64) : first_(first) {
        if (first == 0)
            throw std::invalid_argument("A first tick budget must be positive");
    }
    /// Remembers that `ticks` ticks took `seconds`. Ignores zero ticks. Throws
    /// std::invalid_argument for negative or non-finite time.
    void record(std::uint64_t ticks, double seconds) {
        if (!std::isfinite(seconds) || seconds < 0)
            throw std::invalid_argument("Tick time must be finite and nonnegative");
        if (ticks == 0)
            return;
        const double cost = seconds / double(ticks);
        // Up at once: following a dearer tick slowly would let the next frames run several
        // times their budget. Down by a quarter, so a frame of cheap ticks does not let the
        // next one overrun.
        cost_ = cost_ > 0 && cost < cost_ ? cost_ + (cost - cost_) * 0.25 : cost;
    }
    /// The ticks that fit in `seconds`, at least one, so the simulation never stops. Throws
    /// std::invalid_argument for negative or non-finite time.
    std::uint64_t ticks(double seconds) const {
        if (!std::isfinite(seconds) || seconds < 0)
            throw std::invalid_argument("A tick budget must be finite and nonnegative");
        if (cost_ <= 0)
            return first_;
        // Capped far above any rate a frame can run, so the conversion cannot overflow.
        return std::max<std::uint64_t>(1, static_cast<std::uint64_t>(std::min(seconds / cost_, 1e12)));
    }
    /// The average seconds per tick; zero before the first record.
    double cost() const { return cost_; }

  private:
    std::uint64_t first_;
    double cost_{};
};

} // namespace kinetra
