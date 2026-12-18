#pragma once

#include <kinetra/view/camera.h>
#include <kinetra/view/debug_menu.h>

#include <string>
#include <utility>

namespace kinetra {

class ZoomControl {
  public:
    ZoomControl() = default;
    ZoomControl(const ZoomControl &) = delete;
    ZoomControl &operator=(const ZoomControl &) = delete;

    DebugEntry entry(std::string label, int depth = 0) {
        return {.label = std::move(label),
                .value = [this] { return debug_number_text(shown_); },
                .decrease = [this] { --steps_; },
                .increase = [this] { ++steps_; },
                .depth = depth};
    }
    float take_steps() { return std::exchange(steps_, 0.f); }
    void observe(const Camera2D &camera) { shown_ = camera.pixels_per_unit; }

  private:
    float shown_{}, steps_{};
};

}
