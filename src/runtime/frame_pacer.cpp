#include <kinetra/runtime/detail/frame_pacer.h>

#include <cmath>
#include <stdexcept>
#include <thread>

namespace kinetra::detail {
namespace {
/// How long before a frame deadline the limiter stops sleeping and polls the clock instead.
/// A sleep ends up to a scheduler tick late; the last stretch is waited out with yields,
/// which costs far less than busy-waiting the whole interval.
constexpr auto limiter_poll_margin = std::chrono::microseconds(1500);

/// Blocks until `deadline` on the steady clock.
void wait_until(std::chrono::steady_clock::time_point deadline) {
    if (deadline - std::chrono::steady_clock::now() > limiter_poll_margin)
        std::this_thread::sleep_until(deadline - limiter_poll_margin);
    while (std::chrono::steady_clock::now() < deadline)
        std::this_thread::yield();
}
} // namespace

FramePacer::FramePacer(bool waits_for_display, double refresh_interval)
    : waits_for_display_(waits_for_display), limiter_(refresh_interval), refresh_(refresh_interval) {
}

FramePacing FramePacer::pacing() const {
    if (waits_for_display_)
        return FramePacing::vsync;
    return limit_frames_ ? FramePacing::limited : FramePacing::uncapped;
}

void FramePacer::presented() {
    if (pacing() == FramePacing::limited) {
        const auto seconds = [&](Clock::time_point time) {
            return std::chrono::duration<double>(time - epoch_).count();
        };
        const double until = limiter_.next(seconds(Clock::now()));
        wait_until(epoch_ +
                   std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double>(until)));
    }
    // Measured after the swap and the limiter return, so a blocking VSync, a stalled
    // compositor and the limiter's wait all count.
    const auto now = Clock::now();
    if (presented_)
        frame_times_.record(
            fixed_frame_time_.value_or(std::chrono::duration<double>(now - *presented_).count()));
    presented_ = now;
}

void FramePacer::display_answered(bool waits_for_display) {
    waits_for_display_ = waits_for_display;
    limiter_.reset();
}

void FramePacer::limit_frames(bool limited) {
    // A series that was interrupted must not judge the first frame after it as late.
    if (limited && !limit_frames_)
        limiter_.reset();
    limit_frames_ = limited;
}

double FramePacer::frame_interval() const {
    return waits_for_display_ ? refresh_ : limiter_.interval();
}

void FramePacer::frame_limit(double frames_per_second) {
    if (!std::isfinite(frames_per_second) || frames_per_second < 1 || frames_per_second > 1000)
        throw std::invalid_argument("A frame limit must be 1 to 1000 frames per second");
    limiter_ = FrameLimiter(1 / frames_per_second);
}

void FramePacer::fix_frame_times(std::optional<double> seconds) {
    if (seconds && (!std::isfinite(*seconds) || *seconds < 0))
        throw std::invalid_argument("A fixed frame time must be finite and nonnegative");
    fixed_frame_time_ = seconds;
}
} // namespace kinetra::detail
