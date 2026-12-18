#pragma once

#include <kinetra/runtime/frame_pacer.h>
#include <kinetra/view/timing.h>

#include <chrono>
#include <optional>

namespace kinetra::detail {
class FramePacer {
  public:
    FramePacer(bool waits_for_display, double refresh_interval);

    FramePacing pacing() const;
    void presented();

    bool waits_for_display() const { return waits_for_display_; }
    void display_answered(bool waits_for_display);
    void limit_frames(bool limited);

    double frame_interval() const;
    void frame_limit(double frames_per_second);
    double refresh_interval() const { return refresh_; }

    const FrameTimes &frame_times() const { return frame_times_; }
    void fix_frame_times(std::optional<double> seconds);

  private:
    using Clock = std::chrono::steady_clock;

    FrameTimes frame_times_;
    std::optional<double> fixed_frame_time_;
    std::optional<Clock::time_point> presented_;
    bool waits_for_display_, limit_frames_{true};
    FrameLimiter limiter_;
    double refresh_;
    Clock::time_point epoch_{Clock::now()};
};
}
