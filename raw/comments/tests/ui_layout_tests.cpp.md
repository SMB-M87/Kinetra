# Comments of tests/ui_layout_tests.cpp

Raw material, not published: the comments removed from `tests/ui_layout_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests for the UI kit's headless parts (include/kinetra/view/ui/layout.h, theme.h,
````

Before: `#include <kinetra/view/ui/explain.h>`

## Line 2

````cpp
// explain.h and placement.h): rectangles, rows and columns by width, rounded outlines, the default
````

Before: `#include <kinetra/view/ui/explain.h>`

## Line 3

````cpp
// theme, which is the user's style pick ("Calm", SMB-M87/Kinetra-Lab#745), the card catalog, and
````

Before: `#include <kinetra/view/ui/explain.h>`

## Line 4

````cpp
// the placements of movable elements (SMB-M87/Kinetra-Lab#943).
````

Before: `#include <kinetra/view/ui/explain.h>`

## Line 32

````cpp
// namespace
````

Before: `TEST_CASE("a rectangle holds its left and top edges but not its right and bottom ones") {`

## Line 42

````cpp
// Two rectangles that touch share no point.
````

Before: `constexpr Rect right_neighbor{{40, 20}, {10, 40}};`

## Line 52

````cpp
// Six on each side would cross the middle of the 10-pixel height: it stops at zero there.
````

Before: `constexpr Rect crushed = inset(rect, 6);`

## Line 90

````cpp
// A label column as wide as its longest measured text, a value column that takes the rest,
````

Before: `const Rect row{{0, 0}, {200, 14}};`

## Line 91

````cpp
// and a unit column: proportional text is laid out by width, never by character count.
````

Before: `const Rect row{{0, 0}, {200, 14}};`

## Line 104

````cpp
// A negative width other than fill counts as zero.
````

Before: `const float negative[]{-5, 10};`

## Line 120

````cpp
// Clockwise on a y-down screen: every turn has the same sign (or is none).
````

Before: `for (std::size_t i = 0; i < points.size(); ++i) {`

## Line 128

````cpp
// A zero radius gives the four corners, each repeated, starting at the top left.
````

Before: `const auto square = rounded_outline(rect, 0, 1);`

## Line 135

````cpp
// The radius is clamped to half the shorter side: the left and right ends become half circles.
````

Before: `const auto pill = rounded_outline(rect, 100, 8);`

## Line 143

````cpp
// Style 1 "Calm", picked by the user on 2026-12-10 from the mockups of SMB-M87/Kinetra-Lab#745.
````

Before: `constexpr auto theme = kinetra::ui::default_theme();`

## Line 144

````cpp
// A change here is a new style pick, which updates this test with it.
````

Before: `constexpr auto theme = kinetra::ui::default_theme();`

## Line 196

````cpp
// An application's own theme keeps its look under calm mode.
````

Before: `auto pixel = plain;`

## Line 231

````cpp
// namespace
````

Before: `TEST_CASE("a placement ties an element to one of nine anchors at any window size and scale") {`

## Line 244

````cpp
// Inward from the anchor: away from the edges it touches, so nothing clamps.
````

Before: `const Vec2 offset{fraction.x < 0.5f   ? 8.f`

## Line 260

````cpp
// The anchors' points in reading order.
````

Before: `const Rect area{{0, 0}, {200, 100}};`

## Line 279

````cpp
// Past every edge: pulled back inside.
````

Before: `CHECK(ui::placed({ui::Anchor::top_left, {-40, -30}}, size, area, 1) == Rect{{0, 0}, size});`

## Line 283

````cpp
// A band at the top kept free: the element moves below it, its anchor is still the area's.
````

Before: `const Rect below_toolbar{{0, 40}, {800, 560}};`

## Line 287

````cpp
// Larger than its bounds: starts at their top-left corner.
````

Before: `CHECK(ui::kept_inside({{-50, 300}, {900, 700}}, area) == Rect{{0, 0}, {900, 700}});`

## Line 309

````cpp
// Halfway between top_left and top: both 200 pixels off, so the first wins.
````

Before: `CHECK(anchor_at({200, 0}) == Anchor::top_left);`

## Line 311

````cpp
// The offset is in panel pixels: screen pixels divided by the scale.
````

Before: `const auto at_two = ui::placement_of({{20, 30}, size}, area, 2);`

## Line 321

````cpp
// Near edges: onto the margin.
````

Before: `CHECK(drop({455, 200}) == Vec2{450, 200});`

## Line 322

````cpp
// Far edges: their far side onto the margin.
````

Before: `CHECK(drop({455, 200}) == Vec2{450, 200});`

## Line 323

````cpp
// The center onto the middle.
````

Before: `CHECK(drop({455, 200}) == Vec2{450, 200});`

## Line 324

````cpp
// Exactly the distance still snaps.
````

Before: `CHECK(drop({455, 200}) == Vec2{450, 200});`

## Line 325

````cpp
// Farther keeps its place.
````

Before: `CHECK(drop({455, 200}) == Vec2{450, 200});`

## Line 326

````cpp
// From outside the margin too.
````

Before: `CHECK(drop({455, 200}) == Vec2{450, 200});`

## Line 327

````cpp
// Each axis on its own: x snaps to the middle while y stays.
````

Before: `CHECK(drop({455, 200}) == Vec2{450, 200});`

## Line 329

````cpp
// Nearest of two lines in reach: in a narrow area both edges lie close.
````

Before: `const Rect narrow{{0, 0}, {140, 800}};`

## Line 349

````cpp
// No other anchor's point lies nearer its point on the area.
````

Before: `const float chosen = length(placement.offset * scale);`

## Line 360

````cpp
// An area that does not start at the window's origin, such as one right of a side panel.
````

Before: `const Rect area{{100, 40}, {600, 400}};`

## Line 364

````cpp
// Near edges: 8 inside the area's left and top.
````

Before: `CHECK(ui::placed({}, size, area, 1) == Rect{{100, 40}, size});`

## Line 365

````cpp
// Far edges: 8 inside its right (700) and bottom (440).
````

Before: `CHECK(ui::placed({}, size, area, 1) == Rect{{100, 40}, size});`

## Line 366

````cpp
// The center onto the area's center (400, 240).
````

Before: `CHECK(ui::placed({}, size, area, 1) == Rect{{100, 40}, size});`

## Line 367

````cpp
// Nothing in reach: no move.
````

Before: `CHECK(ui::placed({}, size, area, 1) == Rect{{100, 40}, size});`

## Line 371

````cpp
// Taller than the bounds below a band: it starts at the bounds' top, not the window's.
````

Before: `const Rect window{{0, 0}, {800, 600}}, below_band{{0, 40}, {800, 560}};`

## Line 378

````cpp
// A map dropped 7 pixels short of the right margin at scale 2 (a margin of 8 panel pixels).
````

Before: `const Rect window{{0, 0}, {1280, 800}};`

## Line 387

````cpp
// A wider window at scale 1: the same element at half the screen size, 8 screen pixels from
````

Before: `CHECK(ui::placed(placement, size / 2, {{0, 0}, {1920, 1080}}, 1) == Rect{{1812, 490}, {100, 75}});`

## Line 388

````cpp
// the right edge and 12.5 above the middle.
````

Before: `CHECK(ui::placed(placement, size / 2, {{0, 0}, {1920, 1080}}, 1) == Rect{{1812, 490}, {100, 75}});`
