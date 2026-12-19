# Comments of labs/demo/include/demo/zoom.h

Raw material, not published: the comments removed from `labs/demo/include/demo/zoom.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 5

````cpp
/// Camera zoom policy of the Demo, in pixels per world unit. Kept apart from the simulation
````

Before: `namespace demo {`

## Line 6

````cpp
/// headers so the launcher can start a Demo without compiling the simulation.
````

Before: `namespace demo {`

## Line 8

````cpp
/// Zoom range outside Debug Mode.
````

Before: `inline constexpr kinetra::ZoomLimits zoom_limits{17, 100};`

## Line 10

````cpp
/// Debug Mode lets the camera zoom further out, to inspect streaming and crowds.
````

Before: `inline constexpr kinetra::ZoomLimits debug_zoom_limits{5, 100};`

## Line 12

````cpp
/// Zoom of a new session.
````

Before: `inline constexpr float initial_zoom = zoom_limits.minimum;`

## Line 14

````cpp
// namespace demo
````
