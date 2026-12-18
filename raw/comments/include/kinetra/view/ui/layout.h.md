# Comments of include/kinetra/view/ui/layout.h

Raw material, not published: the comments removed from `include/kinetra/view/ui/layout.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Layout of the UI kit (SMB-M87/Kinetra-Lab#701): rectangles in logical screen pixels and the
````

Before: `#include <kinetra/simulation/math.h>`

## Line 3

````cpp
// pure functions that cut them into rows and columns. Drawing and picking use the same
````

Before: `#include <kinetra/simulation/math.h>`

## Line 4

````cpp
// rectangles, so a widget is clicked where it is drawn. Headless: no window and no font, so a
````

Before: `#include <kinetra/simulation/math.h>`

## Line 5

````cpp
// caller measures text itself (text_width() of the runtime) and passes the widths in.
````

Before: `#include <kinetra/simulation/math.h>`

## Line 18

````cpp
/// An axis-aligned rectangle in logical screen pixels: `corner` is its top-left corner, y down,
````

Before: `struct Rect {`

## Line 19

````cpp
/// and `size` its width and height. A size component may be zero; the functions below never
````

Before: `struct Rect {`

## Line 20

````cpp
/// make one negative.
````

Before: `struct Rect {`

## Line 30

````cpp
/// Whether `point` lies inside: the left and top edges belong to the rectangle, the right
````

Before: `constexpr bool contains(Vec2 point) const {`

## Line 31

````cpp
/// and bottom edges to its neighbor, so two rectangles that touch never share a point.
````

Before: `constexpr bool contains(Vec2 point) const {`

## Line 38

````cpp
/// `rect` shrunk by `by.x` on the left and right and `by.y` on the top and bottom; a negative
````

Before: `constexpr Rect inset(Rect rect, Vec2 by) {`

## Line 39

````cpp
/// amount grows it. A side that would cross the opposite one stops at the center, so the size
````

Before: `constexpr Rect inset(Rect rect, Vec2 by) {`

## Line 40

````cpp
/// stays zero or more.
````

Before: `constexpr Rect inset(Rect rect, Vec2 by) {`

## Line 45

````cpp
/// `rect` shrunk by `by` on every side; see inset(Rect, Vec2).
````

Before: `constexpr Rect inset(Rect rect, float by) {`

## Line 50

````cpp
/// `rect` with every edge moved to the nearest whole pixel. Neighboring rectangles that share
````

Before: `inline Rect snapped(Rect rect) {`

## Line 51

````cpp
/// an edge still share it after snapping, so pieces drawn side by side meet without a seam.
````

Before: `inline Rect snapped(Rect rect) {`

## Line 58

````cpp
/// A width or height for rows() and columns() that takes a share of the space left over:
````

Before: `inline constexpr float fill = -1;`

## Line 59

````cpp
/// every `fill` gets the same share.
````

Before: `inline constexpr float fill = -1;`

## Line 63

````cpp
/// Lengths of the pieces of `total` pixels: fixed lengths as given (negative ones other than
````

Before: `inline std::vector<float> piece_lengths(float total, std::span<const float> lengths, float gap) {`

## Line 64

````cpp
/// `fill` count as zero), `gap` between neighbors, and what remains shared evenly by the
````

Before: `inline std::vector<float> piece_lengths(float total, std::span<const float> lengths, float gap) {`

## Line 65

````cpp
/// `fill` pieces. Nothing is negative; pieces past the end are cut to what is left.
````

Before: `inline std::vector<float> piece_lengths(float total, std::span<const float> lengths, float gap) {`

## Line 87

````cpp
// namespace detail
````

Before: `inline std::vector<Rect> rows(Rect rect, std::span<const float> heights, float gap = 0) {`

## Line 89

````cpp
/// `rect` cut into rows from the top, one per entry of `heights`, `gap` pixels apart, each as
````

Before: `inline std::vector<Rect> rows(Rect rect, std::span<const float> heights, float gap = 0) {`

## Line 90

````cpp
/// wide as `rect`. A height of `fill` shares what the others leave; rows past the bottom are
````

Before: `inline std::vector<Rect> rows(Rect rect, std::span<const float> heights, float gap = 0) {`

## Line 91

````cpp
/// cut to what remains, down to zero height, so no row leaves `rect`.
````

Before: `inline std::vector<Rect> rows(Rect rect, std::span<const float> heights, float gap = 0) {`

## Line 104

````cpp
/// `rect` cut into columns from the left, one per entry of `widths`, `gap` pixels apart, each
````

Before: `inline std::vector<Rect> columns(Rect rect, std::span<const float> widths, float gap = 0) {`

## Line 105

````cpp
/// as tall as `rect`. Measure text columns with the runtime's text_width() and pass the
````

Before: `inline std::vector<Rect> columns(Rect rect, std::span<const float> widths, float gap = 0) {`

## Line 106

````cpp
/// widths: proportional text cannot be laid out by counting characters. A width of `fill`
````

Before: `inline std::vector<Rect> columns(Rect rect, std::span<const float> widths, float gap = 0) {`

## Line 107

````cpp
/// shares what the others leave; columns past the right edge are cut, down to zero width.
````

Before: `inline std::vector<Rect> columns(Rect rect, std::span<const float> widths, float gap = 0) {`

## Line 120

````cpp
/// The outline of `rect` with corners rounded by `radius` pixels, as a convex polygon for
````

Before: `inline std::vector<Vec2> rounded_outline(Rect rect, float radius, int segments) {`

## Line 121

````cpp
/// Renderer::polygon() (after mapping to the world): clockwise on screen (y down), starting where
````

Before: `inline std::vector<Vec2> rounded_outline(Rect rect, float radius, int segments) {`

## Line 122

````cpp
/// the top-left arc meets the left edge, with `segments + 1` points per corner, `4 * (segments + 1)` in
````

Before: `inline std::vector<Vec2> rounded_outline(Rect rect, float radius, int segments) {`

## Line 123

````cpp
/// all. The radius is clamped to half the shorter side and to zero or more; a zero radius
````

Before: `inline std::vector<Vec2> rounded_outline(Rect rect, float radius, int segments) {`

## Line 124

````cpp
/// repeats each corner point, so two outlines with the same `segments` always pair point by
````

Before: `inline std::vector<Vec2> rounded_outline(Rect rect, float radius, int segments) {`

## Line 125

````cpp
/// point, as a soft edge between them needs. `segments` below one counts as one.
````

Before: `inline std::vector<Vec2> rounded_outline(Rect rect, float radius, int segments) {`

## Line 129

````cpp
// Corner centers and the angle each arc starts at, clockwise on a y-down screen.
````

Before: `const Vec2 centers[4]{{rect.left() + r, rect.top() + r},`

## Line 147

````cpp
// namespace kinetra::ui
````
