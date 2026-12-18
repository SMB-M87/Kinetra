# Comments of src/runtime/ui/draw.cpp

Raw material, not published: the comments removed from `src/runtime/ui/draw.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// Segments per rounded corner for a radius in screen pixels: each about 1.6 pixels of arc,
````

Before: `int corner_segments(float radius) {`

## Line 15

````cpp
/// short enough that the corner reads as a curve, and at most 16.
````

Before: `int corner_segments(float radius) {`

## Line 20

````cpp
/// `points` from screen pixels to the world, where the renderer draws.
````

Before: `std::vector<Vec2> to_world(const Runtime &runtime, std::vector<Vec2> points) {`

## Line 35

````cpp
// Half the blur inside the edge and half outside, so the shadow's middle is the shape's edge.
````

Before: `const auto inner = rounded_outline(inset(moved, blur / 2), std::max(0.f, radius - blur / 2), segments);`

## Line 49

````cpp
// The border is a ring of convex quads between two outlines that pair point by point; the
````

Before: `const auto inner =`

## Line 50

````cpp
// fill covers only the inside, so a translucent fill does not show the border through it.
````

Before: `const auto inner =`

## Line 61

````cpp
// namespace
````

Before: `void draw_frame(Runtime &runtime, Rect rect, const FrameStyle &style, float scale) {`

## Line 77

````cpp
// Square corners: the overlays' own pieces, so a panel moved onto the kit keeps its pixels.
````

Before: `if (style.fill.a > 0)`

## Line 93

````cpp
// The rounded outline's top two corners, then the bottom two made square: still convex.
````

Before: `const int segments = corner_segments(r);`

## Line 107

````cpp
// The title bar follows the body's rounded top; the outline drawn last covers its edge.
````

Before: `draw_top_rounded(runtime, {rect.corner, {rect.size.x, title_height}}, theme.colors.title_bar,`

## Line 161

````cpp
// namespace kinetra::ui
````
