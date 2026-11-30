#pragma once

#include <kinetra/simulation/math.h>

#include <cmath>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace kinetra {

/// Where a body was during the last `seconds` of a time that the caller supplies: the points
/// of a debug trail, without a window. The caller adds a point per frame or per update with
/// its own clock, so a paused simulation adds none and its trail stands still. Points are in
/// the caller's world units, oldest first. Not thread-safe.
class Trail {
  public:
    /// A trail that keeps `seconds` of points. Throws std::invalid_argument unless `seconds`
    /// is finite and positive.
    explicit Trail(double seconds = 3) : seconds_(seconds) {
        if (!std::isfinite(seconds) || seconds <= 0)
            throw std::invalid_argument("A trail requires a finite and positive length in seconds");
    }

    /// Adds `point` at `time` and drops the points older than `time - seconds()`. A time before
    /// the newest point's, as after a restart, starts the trail again; the time of the newest
    /// point replaces that point, so a caller that adds once per frame keeps one point per
    /// update while its clock stands still. Throws std::invalid_argument for a nonfinite time
    /// or point, changing nothing.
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
    /// Forgets every point, as when another body is followed.
    void clear() {
        times_.clear();
        points_.clear();
    }

    /// The kept points, oldest first.
    std::span<const Vec2> points() const { return points_; }
    /// The time of each point in points(), in the same order.
    std::span<const double> times() const { return times_; }
    /// How long the trail is, in the caller's seconds.
    double seconds() const { return seconds_; }

  private:
    double seconds_;
    std::vector<double> times_;
    std::vector<Vec2> points_;
};

} // namespace kinetra
