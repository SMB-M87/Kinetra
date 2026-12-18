#pragma once

#include <kinetra/view/timing.h>

#include <optional>

namespace kinetra {
namespace detail {
class FramePacer;
class Window;
}

enum class FramePacing {
    vsync,
    limited,
    uncapped,
};

class FramePacer {
  public:
    FramePacer(const FramePacer &) = delete;
    FramePacer &operator=(const FramePacer &) = delete;

    FramePacing pacing() const;
    bool vsync(bool on);
    void limit_frames(bool limited);
    double frame_interval() const;
    void frame_limit(double frames_per_second);
    double refresh_interval() const;
    const FrameTimes &frame_times() const;
    void fix_frame_times(std::optional<double> seconds);

  private:
    friend class Runtime;
    FramePacer(detail::FramePacer &pacer, detail::Window &window) : pacer_(pacer), window_(window) {}

    detail::FramePacer &pacer_;
    detail::Window &window_;
};
}
