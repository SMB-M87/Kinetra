#pragma once

#include <kinetra/view/camera.h>
#include <kinetra/view/debug_menu.h>

#include <string>
#include <utility>

namespace kinetra {

/// The zoom row of a debug menu.
///
/// The camera belongs to the host, and a menu row runs before the frame's camera update, so
/// the row only collects the steps its buttons ask for. Once per frame the application adds
/// take_steps() to the wheel's steps for zoom(), and calls observe() with the result, which
/// the row then shows. Not copyable, because the row refers to it.
class ZoomControl {
  public:
    ZoomControl() = default;
    ZoomControl(const ZoomControl &) = delete;
    ZoomControl &operator=(const ZoomControl &) = delete;

    /// The row: `label`, the zoom last observed in pixels per world unit, and `[-]` `[+]`
    /// buttons of one zoom step each. The row borrows this object.
    DebugEntry entry(std::string label, int depth = 0) {
        return {.label = std::move(label),
                .value = [this] { return debug_number_text(shown_); },
                .decrease = [this] { --steps_; },
                .increase = [this] { ++steps_; },
                .depth = depth};
    }
    /// The zoom steps the buttons asked for since the last call; positive zooms in.
    float take_steps() { return std::exchange(steps_, 0.f); }
    /// Remembers the camera's zoom for the row to show.
    void observe(const Camera2D &camera) { shown_ = camera.pixels_per_unit; }

  private:
    float shown_{}, steps_{};
};

} // namespace kinetra
