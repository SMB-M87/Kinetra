# Comments of labs/dotio/include/dotio/zoom.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/zoom.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 5

````cpp
/// Camera zoom policy of Dotio, in pixels per world unit. Kept apart from the world
````

Before: `namespace dotio {`

## Line 6

````cpp
/// headers so the launcher can start Dotio without compiling the world.
````

Before: `namespace dotio {`

## Line 8

````cpp
/// Zoom range outside Debug Mode.
````

Before: `inline constexpr kinetra::ZoomLimits zoom_limits{25, 50};`

## Line 10

````cpp
/// Debug Mode lets the camera zoom further out, to watch enemies stream in.
````

Before: `inline constexpr kinetra::ZoomLimits debug_zoom_limits{2.5f, 50};`

## Line 12

````cpp
/// Zoom of a new session: 25 pixels per world unit, the legacy coordinate scale.
````

Before: `inline constexpr float initial_zoom = zoom_limits.minimum;`

## Line 14

````cpp
// namespace dotio
````
