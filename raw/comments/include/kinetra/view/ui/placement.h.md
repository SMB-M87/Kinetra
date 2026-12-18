# Comments of include/kinetra/view/ui/placement.h

Raw material, not published: the comments removed from `include/kinetra/view/ui/placement.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Places of movable UI elements (SMB-M87/Kinetra-Lab#943): an element ties to one of nine
````

Before: `#include <kinetra/simulation/math.h>`

## Line 3

````cpp
// points of the window and keeps its offset from there, so a place survives another window
````

Before: `#include <kinetra/simulation/math.h>`

## Line 4

````cpp
// size or scale. Window geometry only, without a game rule; headless, next to layout.h.
````

Before: `#include <kinetra/simulation/math.h>`

## Line 18

````cpp
/// One of the nine points of an area an element ties to: its corners, the middles of its
````

Before: `enum class Anchor : unsigned char {`

## Line 19

````cpp
/// edges and its center, in reading order.
````

Before: `enum class Anchor : unsigned char {`

## Line 31

````cpp
/// The number of anchors, for loops over every Anchor.
````

Before: `inline constexpr std::size_t anchor_count = 9;`

## Line 34

````cpp
/// Where `anchor` lies on a rectangle, as a fraction of its size from its top-left corner:
````

Before: `constexpr Vec2 anchor_fraction(Anchor anchor) {`

## Line 35

````cpp
/// 0, 0.5 or 1 on each axis.
````

Before: `constexpr Vec2 anchor_fraction(Anchor anchor) {`

## Line 41

````cpp
/// The point of `rect` that `anchor` names, in `rect`'s pixels.
````

Before: `constexpr Vec2 anchor_point(Anchor anchor, Rect rect) {`

## Line 47

````cpp
/// The place of an element: its own point `anchor` lies `offset` from the same point of the
````

Before: `struct Placement {`

## Line 48

````cpp
/// area, in panel pixels (screen pixels divided by the UI scale). An element tied to
````

Before: `struct Placement {`

## Line 49

````cpp
/// `bottom_right` with a zero offset sits in the area's bottom-right corner at any size.
````

Before: `struct Placement {`

## Line 56

````cpp
/// `rect` moved the least so that it lies inside `bounds`. On an axis where it is larger than
````

Before: `constexpr Rect kept_inside(Rect rect, Rect bounds) {`

## Line 57

````cpp
/// `bounds`, it starts at `bounds`' left or top edge, so its start stays in reach.
````

Before: `constexpr Rect kept_inside(Rect rect, Rect bounds) {`

## Line 72

````cpp
// namespace detail
````

Before: `inline Rect placed(Placement placement, Vec2 size, Rect area, float scale, Rect bounds) {`

## Line 74

````cpp
/// The rectangle of `size` screen pixels at `placement` in `area`, at `scale` screen pixels
````

Before: `inline Rect placed(Placement placement, Vec2 size, Rect area, float scale, Rect bounds) {`

## Line 75

````cpp
/// per panel pixel, clamped into `bounds` by kept_inside(). Pass a `bounds` smaller than
````

Before: `inline Rect placed(Placement placement, Vec2 size, Rect area, float scale, Rect bounds) {`

## Line 76

````cpp
/// `area` to keep an element off a band, such as below a toolbar, while it stays tied to the
````

Before: `inline Rect placed(Placement placement, Vec2 size, Rect area, float scale, Rect bounds) {`

## Line 77

````cpp
/// whole window. Throws std::invalid_argument for a scale that is not positive and finite.
````

Before: `inline Rect placed(Placement placement, Vec2 size, Rect area, float scale, Rect bounds) {`

## Line 84

````cpp
/// placed() clamped into `area` itself.
````

Before: `inline Rect placed(Placement placement, Vec2 size, Rect area, float scale) {`

## Line 89

````cpp
/// The placement of `rect` in `area` at `scale`: tied to the anchor whose point on `rect` is
````

Before: `inline Placement placement_of(Rect rect, Rect area, float scale) {`

## Line 90

````cpp
/// nearest the same point on `area` (the first in Anchor's order on a tie), with the offset
````

Before: `inline Placement placement_of(Rect rect, Rect area, float scale) {`

## Line 91

````cpp
/// between them in panel pixels. placed() of the result at the same area and scale gives
````

Before: `inline Placement placement_of(Rect rect, Rect area, float scale) {`

## Line 92

````cpp
/// `rect` back when `rect` lies inside `area`. Throws std::invalid_argument for a scale that
````

Before: `inline Placement placement_of(Rect rect, Rect area, float scale) {`

## Line 93

````cpp
/// is not positive and finite.
````

Before: `inline Placement placement_of(Rect rect, Rect area, float scale) {`

## Line 109

````cpp
/// `rect`, dropped after a drag, snapped on each axis to the nearest of three lines when one
````

Before: `inline Rect snapped_drop(Rect rect, Rect area, float margin, float distance) {`

## Line 110

````cpp
/// lies within `distance`: its near edge `margin` inside `area`'s near edge, its far edge
````

Before: `inline Rect snapped_drop(Rect rect, Rect area, float margin, float distance) {`

## Line 111

````cpp
/// `margin` inside `area`'s far edge, or its center on `area`'s center. An axis with no line
````

Before: `inline Rect snapped_drop(Rect rect, Rect area, float margin, float distance) {`

## Line 112

````cpp
/// that near keeps its place. Every length is in `rect`'s pixels.
````

Before: `inline Rect snapped_drop(Rect rect, Rect area, float margin, float distance) {`

## Line 130

````cpp
// namespace kinetra::ui
````
