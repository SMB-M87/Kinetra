# Comments of include/kinetra/view/camera.h

Raw material, not published: the comments removed from `include/kinetra/view/camera.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// Camera with Y-up world coordinates and Y-down screen pixels. Screen dimensions
````

Before: `struct Camera2D {`

## Line 11

````cpp
/// are logical window pixels (not framebuffer pixels), so picking works at high DPI.
````

Before: `struct Camera2D {`

## Line 13

````cpp
/// World point shown at the center of the viewport.
````

Before: `Vec2 position{};`

## Line 15

````cpp
/// Zoom: screen pixels per world unit. Must be finite and positive.
````

Before: `float pixels_per_unit{20};`

## Line 17

````cpp
/// Window size in logical pixels; Runtime::poll() keeps it current.
````

Before: `Vec2 viewport{1280, 800};`

## Line 19

````cpp
/// Throws std::invalid_argument for a nonfinite position, a nonpositive viewport or a
````

Before: `void validate() const {`

## Line 20

````cpp
/// nonpositive zoom.
````

Before: `void validate() const {`

## Line 26

````cpp
/// Screen pixel of a world point. Validates the camera first.
````

Before: `Vec2 world_to_screen(Vec2 point) const {`

## Line 32

````cpp
/// World point under a screen pixel; the inverse of world_to_screen(). Validates the
````

Before: `Vec2 screen_to_world(Vec2 point) const {`

## Line 33

````cpp
/// camera first.
````

Before: `Vec2 screen_to_world(Vec2 point) const {`

## Line 38

````cpp
/// The length in world units that covers `pixels` on screen at this zoom: the width of
````

Before: `float world_length(float pixels) const { return pixels / pixels_per_unit; }`

## Line 39

````cpp
/// a line that stays `pixels` wide at every zoom. Does not validate; the zoom must be
````

Before: `float world_length(float pixels) const { return pixels / pixels_per_unit; }`

## Line 40

````cpp
/// positive.
````

Before: `float world_length(float pixels) const { return pixels / pixels_per_unit; }`

## Line 44

````cpp
/// Inclusive camera zoom range in pixels per world unit; minimum <= maximum.
````

Before: `struct ZoomLimits {`

## Line 49

````cpp
/// Throws std::invalid_argument unless 0 < minimum <= maximum and both are finite.
````

Before: `inline void validate(ZoomLimits limits) {`

## Line 56

````cpp
/// Zoom change per step: one wheel notch or one ZOOM IN / ZOOM OUT click.
````

Before: `inline constexpr float zoom_factor = 1.1f;`

## Line 59

````cpp
/// Zooms `camera` by `steps` steps of zoom_factor (positive zooms in) and clamps the result
````

Before: `inline void zoom(Camera2D &camera, float steps, ZoomLimits limits) {`

## Line 60

````cpp
/// to `limits`. Fractional steps come from smooth wheels. Zero steps still clamp, so a
````

Before: `inline void zoom(Camera2D &camera, float steps, ZoomLimits limits) {`

## Line 61

````cpp
/// change of limits (for example leaving a debug mode) takes effect on the next frame.
````

Before: `inline void zoom(Camera2D &camera, float steps, ZoomLimits limits) {`

## Line 62

````cpp
/// Throws std::invalid_argument when the limits are not finite, positive and ordered.
````

Before: `inline void zoom(Camera2D &camera, float steps, ZoomLimits limits) {`

## Line 69

````cpp
/// How far a camera pans in one frame, in world units, at `pixels_per_second` on screen, so
````

Before: `inline float pan_step(const Camera2D &camera, double elapsed, float pixels_per_second,`

## Line 70

````cpp
/// panning feels the same at every zoom. A frame longer than `longest_frame` seconds counts
````

Before: `inline float pan_step(const Camera2D &camera, double elapsed, float pixels_per_second,`

## Line 71

````cpp
/// as that long, so the view does not jump after a hitch. Multiply a direction by it. Does
````

Before: `inline float pan_step(const Camera2D &camera, double elapsed, float pixels_per_second,`

## Line 72

````cpp
/// not validate; the camera's zoom must be positive.
````

Before: `inline float pan_step(const Camera2D &camera, double elapsed, float pixels_per_second,`

## Line 78

````cpp
/// Moves a camera by `offset` world units and puts it back when destroyed, also when the
````

Before: `class ScopedCameraShift {`

## Line 79

````cpp
/// code in between throws.
````

Before: `class ScopedCameraShift {`

## Line 80

````cpp
///
````

Before: `class ScopedCameraShift {`

## Line 81

````cpp
/// For one frame's drawing around a point other than the camera's own, such as the drawn
````

Before: `class ScopedCameraShift {`

## Line 82

````cpp
/// pose of a body that the camera follows, while the session keeps the camera of the
````

Before: `class ScopedCameraShift {`

## Line 83

````cpp
/// simulated one. `camera` is borrowed and must outlive the shift.
````

Before: `class ScopedCameraShift {`

## Line 98

````cpp
// namespace kinetra
````
