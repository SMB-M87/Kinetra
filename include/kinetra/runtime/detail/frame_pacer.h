#pragma once
// Internal to Kinetra::Runtime: what spaces the frames a Runtime presents, and how long they
// take. No window and no OpenGL: the Runtime and kinetra::FramePacer tell the pacer what the
// platform accepted.

#include <kinetra/runtime/frame_pacer.h>
#include <kinetra/view/timing.h>

#include <chrono>
#include <optional>

namespace kinetra::detail {
/// Spaces and times the frames of one Runtime: whether the display, the frame limiter or
/// nothing paces them, the limiter's wait after each presented frame, and the time between
/// presented frames. The contract of each function is that of the kinetra::FramePacer
/// function it serves (frame_pacer.h).
class FramePacer {
  public:
    /// `waits_for_display`: whether presenting waits for the display, because the platform
    /// accepted a swap interval. `refresh_interval`: seconds between refreshes of the
    /// window's display, which the frame limiter starts with; finite and positive, or
    /// std::invalid_argument is thrown.
    FramePacer(bool waits_for_display, double refresh_interval);

    /// What spaces the frames (kinetra::FramePacer::pacing).
    FramePacing pacing() const;
    /// Call directly after a frame was presented. While pacing() is `limited`, blocks until
    /// the limiter's deadline; then records the time since the previous call in
    /// frame_times(), or the fixed time, from the second call on.
    void presented();

    /// Whether presenting waits for the display, as the pacer was last told.
    bool waits_for_display() const { return waits_for_display_; }
    /// Tells the pacer what the platform answered to a request to wait for the display or to
    /// stop waiting, and starts the limiter's series anew: it was paused while the display
    /// spaced the frames.
    void display_answered(bool waits_for_display);
    /// Chooses between `limited` (true) and `uncapped` where the display does not pace
    /// (kinetra::FramePacer::limit_frames).
    void limit_frames(bool limited);

    /// Seconds between frames that the pacing aims for (kinetra::FramePacer::frame_interval).
    double frame_interval() const;
    /// Makes the limiter aim for `frames_per_second`, from 1 to 1000; throws
    /// std::invalid_argument outside that range (kinetra::FramePacer::frame_limit).
    void frame_limit(double frames_per_second);
    /// Seconds between refreshes of the display, as given at construction.
    double refresh_interval() const { return refresh_; }

    /// Time between the presented frames, oldest first (kinetra::FramePacer::frame_times).
    const FrameTimes &frame_times() const { return frame_times_; }
    /// Records `seconds` for every frame instead of the measured time, or measures again for
    /// std::nullopt; throws std::invalid_argument for a negative or non-finite time
    /// (kinetra::FramePacer::fix_frame_times).
    void fix_frame_times(std::optional<double> seconds);

  private:
    using Clock = std::chrono::steady_clock;

    FrameTimes frame_times_;
    /// What presented() records for a frame instead of the measured time; empty to measure.
    std::optional<double> fixed_frame_time_;
    /// When the previous frame was presented; empty before the first one.
    std::optional<Clock::time_point> presented_;
    /// Whether the platform accepted a swap interval, and whether the limiter replaces it
    /// when it did not.
    bool waits_for_display_, limit_frames_{true};
    /// Paces frames while pacing() is `limited`; its times are seconds since `epoch_`.
    FrameLimiter limiter_;
    /// The display's refresh interval when the window was opened.
    double refresh_;
    Clock::time_point epoch_{Clock::now()};
};
} // namespace kinetra::detail
