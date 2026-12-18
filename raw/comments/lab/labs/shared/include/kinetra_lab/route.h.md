# Comments of labs/shared/include/kinetra_lab/route.h

Raw material, not published: the comments removed from `labs/shared/include/kinetra_lab/route.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 8

````cpp
/// How the Lab applications draw a PATHS layer without hiding the bodies under it. Needs the
````

Before: `namespace kinetra_lab {`

## Line 9

````cpp
/// runtime, so only presentations include it.
````

Before: `namespace kinetra_lab {`

## Line 10

````cpp
///
````

Before: `namespace kinetra_lab {`

## Line 11

````cpp
/// Each application draws every route before its moving bodies, so no route hides a player
````

Before: `namespace kinetra_lab {`

## Line 12

````cpp
/// or an agent, and draws the start of a body's own route, kinetra::polyline_within(), right
````

Before: `namespace kinetra_lab {`

## Line 13

````cpp
/// after that body and before the next one. The start shows whose route it is; a neighbor
````

Before: `namespace kinetra_lab {`

## Line 14

````cpp
/// drawn later covers it again where the two bodies overlap. The same holds for a body's own
````

Before: `namespace kinetra_lab {`

## Line 15

````cpp
/// lines and arrows (kinetra::draw_debug_line_within, kinetra::draw_debug_arrow_within).
````

Before: `namespace kinetra_lab {`

## Line 18

````cpp
/// Width in screen pixels of a route line of a PATHS layer, the same in every Lab
````

Before: `inline constexpr float route_line_pixels = 2.5f;`

## Line 19

````cpp
/// application and at every zoom. Divide by the camera's pixels per unit for a world width.
````

Before: `inline constexpr float route_line_pixels = 2.5f;`

## Line 22

````cpp
/// Draws the polyline from `start` through `route` in `color`, route_line_pixels wide on screen
````

Before: `template <typename ToWorld>`

## Line 23

````cpp
/// at every zoom: a route of a PATHS layer (kinetra::draw_debug_route). `to_world` maps a point
````

Before: `template <typename ToWorld>`

## Line 24

````cpp
/// of the application's own space (Dotio's legacy pixels, i4sim's factory with y down) to the
````

Before: `template <typename ToWorld>`

## Line 25

````cpp
/// runtime's world; std::identity when they are the same.
````

Before: `template <typename ToWorld>`

## Line 32

````cpp
// namespace kinetra_lab
````
