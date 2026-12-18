#pragma once

#include <kinetra/simulation/math.h>

#include <cmath>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace kinetra {

class Trail {
  public:
    explicit Trail(double seconds = 3) : seconds_(seconds) {
        if (!std::isfinite(seconds) || seconds <= 0)
            throw std::invalid_argument("A trail requires a finite and positive length in seconds");
    }

    void add(double time, Vec2 point) {
        if (!std::isfinite(time) || !finite(point))
            throw std::invalid_argument("A trail point requires a finite time and position");
        if (!times_.empty() && time < times_.back())
            clear();
        if (!times_.empty() && time == times_.back()) {
            points_.back() = point;
            return;
        }
        times_.push_back(time);
        points_.push_back(point);
        std::size_t old = 0;
        while (old < times_.size() && times_[old] < time - seconds_)
            ++old;
        times_.erase(times_.begin(), times_.begin() + static_cast<std::ptrdiff_t>(old));
        points_.erase(points_.begin(), points_.begin() + static_cast<std::ptrdiff_t>(old));
    }
    void clear() {
        times_.clear();
        points_.clear();
    }

    std::span<const Vec2> points() const { return points_; }
    std::span<const double> times() const { return times_; }
    double seconds() const { return seconds_; }

  private:
    double seconds_;
    std::vector<double> times_;
    std::vector<Vec2> points_;
};

}
