# Comments of include/kinetra/runtime/body_view.h

Raw material, not published: the comments removed from `include/kinetra/runtime/body_view.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// Draws `body` filled in `color` at its position and angle, in world coordinates: a circle of
````

Before: `inline void draw_body(Runtime &runtime, const Body &body, Color color) {`

## Line 11

````cpp
/// its radius, a box of its half extents or the polygon of its vertices, whichever its shape
````

Before: `inline void draw_body(Runtime &runtime, const Body &body, Color color) {`

## Line 12

````cpp
/// names. The application chooses the color, by motion, role or state.
````

Before: `inline void draw_body(Runtime &runtime, const Body &body, Color color) {`

## Line 13

````cpp
///
````

Before: `inline void draw_body(Runtime &runtime, const Body &body, Color color) {`

## Line 14

````cpp
/// Header-only, and it reads only the body's fields, so it needs Kinetra::Runtime alone. It does
````

Before: `inline void draw_body(Runtime &runtime, const Body &body, Color color) {`

## Line 15

````cpp
/// not validate the body: a circle or a box with nonfinite or negative dimensions draws what the
````

Before: `inline void draw_body(Runtime &runtime, const Body &body, Color color) {`

## Line 16

````cpp
/// runtime makes of them, and Renderer::polygon() throws std::invalid_argument for a polygon of
````

Before: `inline void draw_body(Runtime &runtime, const Body &body, Color color) {`

## Line 17

````cpp
/// fewer than three vertices or a nonfinite one.
````

Before: `inline void draw_body(Runtime &runtime, const Body &body, Color color) {`

## Line 31

````cpp
/// Draws the heading of `body`: a line `width` world units wide in `color` from its center
````

Before: `inline void draw_heading(Runtime &runtime, const Body &body, float width, Color color) {`

## Line 32

````cpp
/// along its local +X axis turned by its angle, `local_extents(body).x` long, so it ends on the
````

Before: `inline void draw_heading(Runtime &runtime, const Body &body, float width, Color color) {`

## Line 33

````cpp
/// edge of a circle or a box and at the widest point of a polygon. Draw it over draw_body(),
````

Before: `inline void draw_heading(Runtime &runtime, const Body &body, float width, Color color) {`

## Line 34

````cpp
/// for the bodies whose turning the viewer should see.
````

Before: `inline void draw_heading(Runtime &runtime, const Body &body, float width, Color color) {`

## Line 35

````cpp
///
````

Before: `inline void draw_heading(Runtime &runtime, const Body &body, float width, Color color) {`

## Line 36

````cpp
/// Header-only; local_extents() is defined in Kinetra::Simulation, which a caller links too.
````

Before: `inline void draw_heading(Runtime &runtime, const Body &body, float width, Color color) {`

## Line 37

````cpp
/// Does not validate the body or the width.
````

Before: `inline void draw_heading(Runtime &runtime, const Body &body, float width, Color color) {`

## Line 43

````cpp
// namespace kinetra
````
