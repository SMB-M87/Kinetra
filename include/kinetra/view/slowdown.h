#pragma once

#include <cmath>
#include <stdexcept>

namespace kinetra {

class Slowdown {
  public:
    Slowdown(double length, double hold) : length_(length), hold_(hold) {
        if (!std::isfinite(length) || !std::isfinite(hold) || length < 0 || hold < 0)
            throw std::invalid_argument("Slowdown: length and hold must be finite and zero or more");
    }

    double length() const { return length_; }
    double hold() const { return hold_; }

    void start() {
        started_ = true;
        elapsed_ = 0;
    }
    bool started() const { return started_; }
    void advance(double real_seconds) {
        if (started_ && std::isfinite(real_seconds) && real_seconds > 0)
            elapsed_ += real_seconds;
    }
    double elapsed() const { return elapsed_; }

    double rate_factor(double elapsed) const {
        if (elapsed >= length_)
            return 0;
        if (elapsed <= 0)
            return 1;
        const double left = 1 - elapsed / length_;
        return left * left;
    }
    double rate_factor() const { return started_ ? rate_factor(elapsed_) : 1; }

    double run_seconds(double elapsed) const {
        if (elapsed <= 0)
            return 0;
        if (elapsed >= length_)
            return length_ / 3;
        const double left = 1 - elapsed / length_;
        return length_ / 3 * (1 - left * left * left);
    }

    bool frozen(double elapsed) const { return elapsed >= length_; }
    bool frozen() const { return started_ && frozen(elapsed_); }

    bool done(double elapsed) const { return elapsed >= length_ + hold_; }
    bool done() const { return started_ && done(elapsed_); }

  private:
    double length_, hold_;
    double elapsed_{};
    bool started_{};
};

}
