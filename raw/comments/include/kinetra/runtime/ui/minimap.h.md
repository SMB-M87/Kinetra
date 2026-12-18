# Comments of include/kinetra/runtime/ui/minimap.h

Raw material, not published: the comments removed from `include/kinetra/runtime/ui/minimap.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The minimap of the UI kit (SMB-M87/Kinetra-Lab#631): a small map of a world that is larger
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 3

````cpp
// than the screen, with what the caller shades on it, dots for things to find and the
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 4

````cpp
// camera's view, which a press on the map moves. Evo's open world shows its explored squares
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 5

````cpp
// and its groups of creatures on it; Dotio's maze (SMB-M87/Kinetra-Lab#489) its explored
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 6

````cpp
// passages and fog. The widget draws the map alone: a title, buttons or a legend around it are
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 7

````cpp
// the caller's, from the other widgets (runtime/ui/widgets.h).
````

Before: `#include <kinetra/runtime/ui/frame.h>`

## Line 18

````cpp
/// A rectangle of the world that the map shades in `color`, such as an explored square.
````

Before: `struct MinimapArea {`

## Line 24

````cpp
/// A dot on the map at world point `at`: `radius` panel pixels, the same at every map scale, so
````

Before: `struct MinimapMark {`

## Line 25

````cpp
/// that a small thing stays visible on a map of a large world.
````

Before: `struct MinimapMark {`

## Line 32

````cpp
/// What a map shows, in world units with Y up, as Camera2D has them. The spans must outlive the
````

Before: `struct MinimapView {`

## Line 33

````cpp
/// minimap() call.
````

Before: `struct MinimapView {`

## Line 35

````cpp
/// The part of the world the map shows, fitted into it with its aspect kept. Valid when
````

Before: `Aabb world{};`

## Line 36

````cpp
/// finite with `min` <= `max`; a world of zero width or height still maps. An invalid world,
````

Before: `Aabb world{};`

## Line 37

````cpp
/// such as an empty bounds accumulator, draws the map's frame alone and takes no press.
````

Before: `Aabb world{};`

## Line 39

````cpp
/// Shaded in order, over the map's background; parts outside the map are cut off.
````

Before: `std::span<const MinimapArea> areas{};`

## Line 41

````cpp
/// Drawn in order, over the areas; a dot whose center lies outside the map is left out, one on
````

Before: `std::span<const MinimapMark> marks{};`

## Line 42

````cpp
/// its edge is drawn (MinimapFit::shows()).
````

Before: `std::span<const MinimapMark> marks{};`

## Line 44

````cpp
/// What the camera sees, outlined in the theme's accent over everything, cut off at the
````

Before: `std::optional<Aabb> camera{};`

## Line 45

````cpp
/// map's edge; none draws no outline.
````

Before: `std::optional<Aabb> camera{};`

## Line 49

````cpp
/// How a map over a screen rectangle shows a world: `world` fitted into `inner` with its
````

Before: `struct MinimapFit {`

## Line 50

````cpp
/// aspect kept and centered, Y flipped to screen pixels (y down).
````

Before: `struct MinimapFit {`

## Line 52

````cpp
/// The part of the map's rectangle the world is drawn in: inside its border and a gap.
````

Before: `Rect inner{};`

## Line 55

````cpp
/// Screen pixels per world unit; positive, the smallest positive float when the map has no
````

Before: `float pixels_per_unit{1};`

## Line 56

````cpp
/// room on an axis the world spans.
````

Before: `float pixels_per_unit{1};`

## Line 59

````cpp
/// Screen point of world `point`.
````

Before: `Vec2 to_screen(Vec2 point) const;`

## Line 61

````cpp
/// World point under screen `point`; the inverse of to_screen().
````

Before: `Vec2 to_world(Vec2 point) const;`

## Line 63

````cpp
/// Whether screen `point` lies on the map: inside `inner`, its four edges included and a
````

Before: `bool shows(Vec2 point) const;`

## Line 64

````cpp
/// hundredth of a pixel beyond them, so a thing on the world's edge shows despite rounding.
````

Before: `bool shows(Vec2 point) const;`

## Line 66

````cpp
/// The screen rectangle of world box `box`, not cut to `inner`.
````

Before: `Rect to_screen(Aabb box) const;`

## Line 70

````cpp
/// The fit minimap() uses for `world` on a map over `rect` at `frame`'s theme and scale. A world
````

Before: `MinimapFit minimap_fit(const Frame &frame, Rect rect, Aabb world);`

## Line 71

````cpp
/// of zero width or height takes the scale of the other axis, and a world of a single point, or
````

Before: `MinimapFit minimap_fit(const Frame &frame, Rect rect, Aabb world);`

## Line 72

````cpp
/// an invalid one, one screen pixel per unit, centered.
````

Before: `MinimapFit minimap_fit(const Frame &frame, Rect rect, Aabb world);`

## Line 75

````cpp
/// A map over `rect` showing `view`, registered with `card`. On the frame the left button goes
````

Before: `std::optional<Vec2> minimap(Frame &frame, Rect rect, const MinimapView &view, std::string_view card);`

## Line 76

````cpp
/// down on it, and on every frame after while it stays down (a drag, also with the pointer
````

Before: `std::optional<Vec2> minimap(Frame &frame, Rect rect, const MinimapView &view, std::string_view card);`

## Line 77

````cpp
/// beyond the map), returns the world point under the pointer, clamped to `view.world`: the
````

Before: `std::optional<Vec2> minimap(Frame &frame, Rect rect, const MinimapView &view, std::string_view card);`

## Line 78

````cpp
/// caller moves its camera there. Returns nothing on other frames, also for a press elsewhere
````

Before: `std::optional<Vec2> minimap(Frame &frame, Rect rect, const MinimapView &view, std::string_view card);`

## Line 79

````cpp
/// dragged onto it.
````

Before: `std::optional<Vec2> minimap(Frame &frame, Rect rect, const MinimapView &view, std::string_view card);`

## Line 82

````cpp
// namespace kinetra::ui
````
