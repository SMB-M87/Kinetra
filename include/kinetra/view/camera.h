#pragma once

#include <algorithm>
#include <cmath>
#include <kinetra/simulation/math.h>
#include <stdexcept>

namespace kinetra {

/// Camera with Y-up world coordinates and Y-down screen pixels. Screen dimensions
/// are logical window pixels (not framebuffer pixels), so picking works at high DPI.
struct Camera2D {
    /// World point shown at the center of the viewport.
    Vec2 position{};
    /// Zoom: screen pixels per world unit. Must be finite and positive.
    float pixels_per_unit{20};
    /// Window size in logical pixels; Runtime::poll() keeps it current.
    Vec2 viewport{1280, 800};
    /// Throws std::invalid_argument for a nonfinite position, a nonpositive viewport or a
    /// nonpositive zoom.
    void validate() const {
        if (!finite(position) || !finite(viewport) || viewport.x <= 0 || viewport.y <= 0 ||
            !std::isfinite(pixels_per_unit) || pixels_per_unit <= 0)
            throw std::invalid_argument("Invalid camera position, viewport or zoom");
    }
    /// Screen pixel of a world point. Validates the camera first.
    Vec2 world_to_screen(Vec2 point) const {
        validate();
        const Vec2 delta = (point - position) * pixels_per_unit;
        return {viewport.x / 2 + delta.x, viewport.y / 2 - delta.y};
    }
    /// World point under a screen pixel; the inverse of world_to_screen(). Validates the
    /// camera first.
    Vec2 screen_to_world(Vec2 point) const {
        validate();
        return position + Vec2{point.x - viewport.x / 2, viewport.y / 2 - point.y} / pixels_per_unit;
    }
    /// The length in world units that covers `pixels` on screen at this zoom: the width of
    /// a line that stays `pixels` wide at every zoom. Does not validate; the zoom must be
    /// positive.
    float world_length(float pixels) const { return pixels / pixels_per_unit; }
};

/// Inclusive camera zoom range in pixels per world unit; minimum <= maximum.
struct ZoomLimits {
    float minimum, maximum;
};

/// Throws std::invalid_argument unless 0 < minimum <= maximum and both are finite.
inline void validate(ZoomLimits limits) {
    if (!std::isfinite(limits.minimum) || !std::isfinite(limits.maximum) || limits.minimum <= 0 ||
        limits.minimum > limits.maximum)
        throw std::invalid_argument("Invalid zoom limits");
}

/// Zoom change per step: one wheel notch or one ZOOM IN / ZOOM OUT click.
inline constexpr float zoom_factor = 1.1f;

/// Zooms `camera` by `steps` steps of zoom_factor (positive zooms in) and clamps the result
/// to `limits`. Fractional steps come from smooth wheels. Zero steps still clamp, so a
/// change of limits (for example leaving a debug mode) takes effect on the next frame.
/// Throws std::invalid_argument when the limits are not finite, positive and ordered.
inline void zoom(Camera2D &camera, float steps, ZoomLimits limits) {
    validate(limits);
    camera.pixels_per_unit =
        std::clamp(camera.pixels_per_unit * std::pow(zoom_factor, steps), limits.minimum, limits.maximum);
}

/// How far a camera pans in one frame, in world units, at `pixels_per_second` on screen, so
/// panning feels the same at every zoom. A frame longer than `longest_frame` seconds counts
/// as that long, so the view does not jump after a hitch. Multiply a direction by it. Does
/// not validate; the camera's zoom must be positive.
inline float pan_step(const Camera2D &camera, double elapsed, float pixels_per_second,
                      double longest_frame = 0.1) {
    return static_cast<float>(std::min(elapsed, longest_frame)) * pixels_per_second / camera.pixels_per_unit;
}

/// Moves a camera by `offset` world units and puts it back when destroyed, also when the
/// code in between throws.
///
/// For one frame's drawing around a point other than the camera's own, such as the drawn
/// pose of a body that the camera follows, while the session keeps the camera of the
/// simulated one. `camera` is borrowed and must outlive the shift.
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

} // namespace kinetra
