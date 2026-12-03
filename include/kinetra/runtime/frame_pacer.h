#pragma once
// The frame pacing part of a Runtime (Runtime::pacer()): what spaces the frames that the
// Runtime's end() presents, and how long they took.

#include <kinetra/view/timing.h>

#include <optional>

namespace kinetra {
namespace detail {
class FramePacer;
class Window;
} // namespace detail

/// What spaces the frames Runtime::end() presents.
enum class FramePacing {
    /// The platform accepted a swap interval: presenting waits for the display.
    vsync,
    /// No swap interval is available; end() waits until one refresh interval has passed
    /// since the previous frame.
    limited,
    /// No swap interval and no waiting: frames are presented as fast as they are drawn.
    uncapped,
};

/// The frame pacing of one Runtime, reached through Runtime::pacer(): VSync, the frame
/// limiter that spaces frames without it, and the time between presented frames. The
/// window opens with VSync where the platform has it.
///
/// The Runtime owns it; the reference stays valid for the Runtime's lifetime. Main thread
/// only, like the Runtime. Not copyable.
class FramePacer {
  public:
    FramePacer(const FramePacer &) = delete;
    FramePacer &operator=(const FramePacer &) = delete;

    /// What spaces the frames: `vsync` while the platform accepts a swap interval (from the
    /// window's opening, until vsync(false)); otherwise `limited`, or `uncapped` after
    /// limit_frames(false).
    FramePacing pacing() const;
    /// Asks the platform to wait for the display when presenting (true), or not to (false),
    /// and returns whether it now waits. Without VSync, the frame limiter or its absence
    /// spaces the frames as limit_frames() chose.
    bool vsync(bool on);
    /// Chooses between `limited` (true, the default) and `uncapped` on a platform without
    /// VSync; does nothing where presenting already waits for the display. An application
    /// that renders frames for a file rather than for a viewer switches the limit off.
    void limit_frames(bool limited);
    /// Seconds between frames that end() aims for: one over the refresh rate of the window's
    /// display when it was opened, 1/60 when that is unknown, until frame_limit() sets
    /// another; under VSync always the display's. Without a limit (`uncapped`) frames come as
    /// fast as they are drawn, and this is the interval a limit would keep.
    double frame_interval() const;
    /// Makes the frame limiter aim for `frames_per_second`, from 1 to 1000. It paces frames
    /// only while pacing() is `limited`: switch VSync off for a limit above or below the
    /// display's rate. Throws std::invalid_argument outside that range.
    void frame_limit(double frames_per_second);
    /// Seconds between refreshes of the window's display when it was opened, 1/60 when that is
    /// unknown: what VSync spaces frames by, whatever frame_limit() set.
    double refresh_interval() const;
    /// Wall-clock time between the last presented frames, oldest first, from the Runtime's
    /// second end() on. With VSync or the frame limiter this is the display's refresh
    /// interval; a longer entry is a frame that reached the screen late. After
    /// fix_frame_times(seconds), every new entry is `seconds`. The reference stays valid for
    /// the Runtime's lifetime.
    const FrameTimes &frame_times() const;
    /// Makes end() record `seconds` in frame_times() for every frame instead of the measured
    /// time, or measure again for std::nullopt, the default. For a program that renders frames
    /// into files: each of its frames stands for one display refresh, not for the time it took
    /// to draw, and a measured graph would differ on every run. Pacing does not change; entries
    /// already recorded stay. Throws std::invalid_argument for a negative or non-finite time.
    void fix_frame_times(std::optional<double> seconds);

  private:
    friend class Runtime;
    /// Paces with `pacer` and asks `window` for VSync, both owned by the Runtime, which
    /// outlive this.
    FramePacer(detail::FramePacer &pacer, detail::Window &window) : pacer_(pacer), window_(window) {}

    detail::FramePacer &pacer_;
    detail::Window &window_;
};
} // namespace kinetra
