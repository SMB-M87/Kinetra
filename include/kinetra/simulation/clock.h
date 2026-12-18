#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <stdexcept>

namespace kinetra {

class StateWriter;
class StateReader;

class FixedClock {
  public:
    explicit FixedClock(double step = 1.0 / 120, int max_steps = 16) : step_(step), max_steps_(max_steps) {
        if (!std::isfinite(step) || step <= 0 || max_steps <= 0 || !std::isfinite(step * max_steps))
            throw std::invalid_argument("Invalid fixed clock settings");
    }
    int advance(double elapsed) {
        if (!std::isfinite(elapsed) || elapsed < 0)
            throw std::invalid_argument("Elapsed time must be finite and nonnegative");
        accumulator_ = std::min(accumulator_ + elapsed, step_ * max_steps_);
        const int steps = std::min(int((accumulator_ + step_ * 1e-9) / step_), max_steps_);
        accumulator_ = std::max(0.0, accumulator_ - steps * step_);
        return steps;
    }
    double step() const { return step_; }
    double interpolation() const { return accumulator_ / step_; }

    void store_state(StateWriter &out) const;
    void restore_state(StateReader &in);

  private:
    double step_, accumulator_{};
    int max_steps_;
};

class TickClock {
  public:
    explicit TickClock(double rate) { this->rate(rate); }
    double rate() const { return rate_; }
    void rate(double rate) {
        if (!std::isfinite(rate) || rate <= 0)
            throw std::invalid_argument("A tick rate must be finite and positive");
        rate_ = rate;
        owed_ = 0;
    }
    std::uint64_t advance(double elapsed, std::uint64_t limit) {
        if (!std::isfinite(elapsed) || elapsed < 0)
            throw std::invalid_argument("Elapsed time must be finite and nonnegative");
        owed_ += elapsed * rate_;
        const double whole = std::floor(owed_ + 1e-9);
        owed_ = std::max(0.0, owed_ - whole);
        return static_cast<std::uint64_t>(std::min(whole, double(limit)));
    }
    double interpolation() const { return std::min(owed_, 1.0 - 1e-12); }

    void store_state(StateWriter &out) const;
    void restore_state(StateReader &in);

  private:
    double rate_{}, owed_{};
};

enum class RunMode {
    running,
    paused,
    single_tick,
};

class RunClock {
  public:
    explicit RunClock(double rate) : clock_(rate) {}
    double rate() const { return clock_.rate(); }
    void rate(double rate) { clock_.rate(rate); }
    void follow_rate(double rate) {
        if (clock_.rate() != rate)
            clock_.rate(rate);
    }
    std::uint64_t advance(double elapsed, std::uint64_t limit, RunMode mode) {
        if (!std::isfinite(elapsed) || elapsed < 0)
            throw std::invalid_argument("Elapsed time must be finite and nonnegative");
        resumed_ = mode == RunMode::running && !ran_;
        ran_ = mode == RunMode::running;
        ticks_ = ran_ ? clock_.advance(elapsed, limit) : mode == RunMode::single_tick ? 1 : 0;
        return ticks_;
    }
    std::uint64_t ticks() const { return ticks_; }
    bool resumed() const { return resumed_; }
    double interpolation() const { return ran_ ? clock_.interpolation() : 1.0; }

    void store_state(StateWriter &out) const;
    void restore_state(StateReader &in);

  private:
    TickClock clock_;
    std::uint64_t ticks_{};
    bool ran_{}, resumed_{};
};

[[nodiscard]] inline std::uint64_t ticks_in(double seconds, double ticks_per_second) {
    const double ticks = seconds * ticks_per_second;
    if (!(ticks < 9e18))
        return std::numeric_limits<std::uint64_t>::max();
    return static_cast<std::uint64_t>(std::max<long long>(1, std::llround(ticks)));
}

class TickBudget {
  public:
    explicit TickBudget(std::uint64_t first = 64) : first_(first) {
        if (first == 0)
            throw std::invalid_argument("A first tick budget must be positive");
    }
    void record(std::uint64_t ticks, double seconds) {
        if (!std::isfinite(seconds) || seconds < 0)
            throw std::invalid_argument("Tick time must be finite and nonnegative");
        if (ticks == 0)
            return;
        const double cost = seconds / double(ticks);
        cost_ = cost_ > 0 && cost < cost_ ? cost_ + (cost - cost_) * 0.25 : cost;
    }
    std::uint64_t ticks(double seconds) const {
        if (!std::isfinite(seconds) || seconds < 0)
            throw std::invalid_argument("A tick budget must be finite and nonnegative");
        if (cost_ <= 0)
            return first_;
        return std::max<std::uint64_t>(1, static_cast<std::uint64_t>(std::min(seconds / cost_, 1e12)));
    }
    double cost() const { return cost_; }

  private:
    std::uint64_t first_;
    double cost_{};
};

}
