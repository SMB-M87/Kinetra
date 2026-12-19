# Comments of labs/i4sim/src/control/view_control.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/control/view_control.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 7

````cpp
/// Screen height the fit keeps free for the toolbar and the HUD lines, in pixels, and the
````

Before: `constexpr float fit_reserved_height = 120, fit_fill = 0.9f;`

## Line 8

````cpp
/// share of the remaining viewport the floor fills.
````

Before: `constexpr float fit_reserved_height = 120, fit_fill = 0.9f;`

## Line 10

````cpp
/// Camera pan speed in screen pixels per second, so panning feels the same at every zoom.
````

Before: `constexpr float pan_speed = 400;`

## Line 12

````cpp
/// Longest frame time that still moves the camera its full distance, in seconds: after a
````

Before: `constexpr double longest_pan_frame = 0.1;`

## Line 13

````cpp
/// hitch the view does not jump.
````

Before: `constexpr double longest_pan_frame = 0.1;`

## Line 15

````cpp
// namespace
````

Before: `void ViewControl::frame_scene_now(kinetra::Camera2D &camera, Vec2 floor) {`

## Line 36

````cpp
// Panning by hand takes the camera back from LOCKED.
````

Before: `if (pan != Vec2{})`

## Line 64

````cpp
// Drawn between the last two ticks: one tick back and the share of the next, or the last
````

Before: `const double time = (double(simulation.ticks()) - 1 + simulation.interpolation()) /`

## Line 65

````cpp
// tick itself while the scene stands (interpolation() is one then).
````

Before: `const double time = (double(simulation.ticks()) - 1 + simulation.interpolation()) /`

## Line 80

````cpp
// namespace i4sim
````
