# Comments of src/runtime/ui/minimap.cpp

Raw material, not published: the comments removed from `src/runtime/ui/minimap.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// The part of `rect` inside `clip`; zero size when they do not meet.
````

Before: `Rect clipped(Rect rect, Rect clip) {`

## Line 22

````cpp
/// Whether `world` can be mapped: finite, with `min` <= `max` on both axes.
````

Before: `bool valid_world(Aabb world) {`

## Line 32

````cpp
/// The outline of `box` cut to `clip`: each edge that lies inside `clip`, `width` pixels thick
````

Before: `void draw_clipped_outline(Runtime &runtime, Rect box, Rect clip, float width, Color color) {`

## Line 33

````cpp
/// inward, so an edge beyond the map is not drawn on the map's border.
````

Before: `void draw_clipped_outline(Runtime &runtime, Rect box, Rect clip, float width, Color color) {`

## Line 49

````cpp
// namespace
````

Before: `Vec2 MinimapFit::to_screen(Vec2 point) const {`

## Line 52

````cpp
// The world's top-left corner (min x, max y) lands where the centered world starts.
````

Before: `const Vec2 size = (world.max - world.min) * pixels_per_unit;`

## Line 67

````cpp
// A hundredth of a pixel of slack: the world's far edge, mapped through its span, can round
````

Before: `constexpr float slack = 0.01f;`

## Line 68

````cpp
// an ulp past the map's edge.
````

Before: `constexpr float slack = 0.01f;`

## Line 87

````cpp
// The axis that fills the map first sets the scale; an axis of zero width has no say, but
````

Before: `std::optional<float> scale;`

## Line 88

````cpp
// one with a span does even when the map has no room on it.
````

Before: `std::optional<float> scale;`

## Line 125

````cpp
// shows() and not Rect::contains(), which leaves out the right and bottom edges,
````

Before: `if (fit.shows(at) && per_unit > 0)`

## Line 126

````cpp
// where a world's outermost thing lands.
````

Before: `if (fit.shows(at) && per_unit > 0)`

## Line 138

````cpp
// namespace kinetra::ui
````
