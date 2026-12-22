#pragma once

#include <algorithm>
#include <cmath>
#include <kinetra/simulation/math.h>
#include <optional>
#include <stdexcept>

namespace kinetra {

inline constexpr int default_window_width = 1280;
inline constexpr int default_window_height = 800;

struct Camera2D {
    Vec2 position{};
    float pixels_per_unit{20};
    Vec2 viewport{default_window_width, default_window_height};
    void validate() const {
        if (!finite(position) || !finite(viewport) || viewport.x <= 0 || viewport.y <= 0 ||
            !std::isfinite(pixels_per_unit) || pixels_per_unit <= 0)
            throw std::invalid_argument("Invalid camera position, viewport or zoom");
    }
    Vec2 world_to_screen(Vec2 point) const {
        validate();
        const Vec2 delta = (point - position) * pixels_per_unit;
        return {viewport.x / 2 + delta.x, viewport.y / 2 - delta.y};
    }
    Vec2 screen_to_world(Vec2 point) const {
        validate();
        return position + Vec2{point.x - viewport.x / 2, viewport.y / 2 - point.y} / pixels_per_unit;
    }
    float world_length(float pixels) const { return pixels / pixels_per_unit; }
};

struct ZoomLimits {
    float minimum, maximum;
};

inline void validate(ZoomLimits limits) {
    if (!std::isfinite(limits.minimum) || !std::isfinite(limits.maximum) || limits.minimum <= 0 ||
        limits.minimum > limits.maximum)
        throw std::invalid_argument("Invalid zoom limits");
}

inline constexpr float zoom_factor = 1.1f;

inline void zoom(Camera2D &camera, float steps, ZoomLimits limits) {
    validate(limits);
    camera.pixels_per_unit =
        std::clamp(camera.pixels_per_unit * std::pow(zoom_factor, steps), limits.minimum, limits.maximum);
}

inline float pan_step(const Camera2D &camera, double elapsed, float pixels_per_second,
                      double longest_frame = 0.1) {
    return static_cast<float>(std::min(elapsed, longest_frame)) * pixels_per_second / camera.pixels_per_unit;
}

inline std::optional<float> fitting_zoom(Vec2 room, Vec2 size) {
    std::optional<float> zoom;
    if (size.x > 0)
        zoom = room.x / size.x;
    if (size.y > 0)
        zoom = std::min(zoom.value_or(room.y / size.y), room.y / size.y);
    return zoom;
}

class ScopedCameraShift {
  public:
    ScopedCameraShift(Camera2D &camera, Vec2 offset) : camera_(camera), saved_(camera.position) {
        camera_.position += offset;
    }
    ~ScopedCameraShift() { camera_.position = saved_; }
    ScopedCameraShift(const ScopedCameraShift &) = delete;
    ScopedCameraShift &operator=(const ScopedCameraShift &) = delete;

  private:
    Camera2D &camera_;
    Vec2 saved_;
};

}
