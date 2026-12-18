# Comments of include/kinetra/view/zoom_control.h

Raw material, not published: the comments removed from `include/kinetra/view/zoom_control.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// The zoom row of a debug menu.
````

Before: `class ZoomControl {`

## Line 12

````cpp
///
````

Before: `class ZoomControl {`

## Line 13

````cpp
/// The camera belongs to the host, and a menu row runs before the frame's camera update, so
````

Before: `class ZoomControl {`

## Line 14

````cpp
/// the row only collects the steps its buttons ask for. Once per frame the application adds
````

Before: `class ZoomControl {`

## Line 15

````cpp
/// take_steps() to the wheel's steps for zoom(), and calls observe() with the result, which
````

Before: `class ZoomControl {`

## Line 16

````cpp
/// the row then shows. Not copyable, because the row refers to it.
````

Before: `class ZoomControl {`

## Line 23

````cpp
/// The row: `label`, the zoom last observed in pixels per world unit, and `[-]` `[+]`
````

Before: `DebugEntry entry(std::string label, int depth = 0) {`

## Line 24

````cpp
/// buttons of one zoom step each. The row borrows this object.
````

Before: `DebugEntry entry(std::string label, int depth = 0) {`

## Line 32

````cpp
/// The zoom steps the buttons asked for since the last call; positive zooms in.
````

Before: `float take_steps() { return std::exchange(steps_, 0.f); }`

## Line 34

````cpp
/// Remembers the camera's zoom for the row to show.
````

Before: `void observe(const Camera2D &camera) { shown_ = camera.pixels_per_unit; }`

## Line 41

````cpp
// namespace kinetra
````
