# Comments of include/kinetra/runtime/debug_shapes.h

Raw material, not published: the comments removed from `include/kinetra/runtime/debug_shapes.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Debug shapes drawn in the world: outlines, arrows, routes, trails and labels, at a width
````

Before: `#include <algorithm>`

## Line 3

````cpp
// on screen that stays the same at every zoom.
````

Before: `#include <algorithm>`

## Line 20

````cpp
/// Draw collision outlines at a stable two-pixel width without covering the body.
````

Before: `inline void draw_debug_circle(Runtime &runtime, Vec2 center, float radius, Color color) {`

## Line 21

````cpp
///
````

Before: `inline void draw_debug_circle(Runtime &runtime, Vec2 center, float radius, Color color) {`

## Line 22

````cpp
/// Circle outline in world coordinates, as 32 line segments.
````

Before: `inline void draw_debug_circle(Runtime &runtime, Vec2 center, float radius, Color color) {`

## Line 33

````cpp
/// Outline of a box with half extents `half`, rotated by `angle` radians, at a two-pixel
````

Before: `inline void draw_debug_box(Runtime &runtime, Vec2 center, Vec2 half, float angle, Color color) {`

## Line 34

````cpp
/// width; world coordinates.
````

Before: `inline void draw_debug_box(Runtime &runtime, Vec2 center, Vec2 half, float angle, Color color) {`

## Line 44

````cpp
/// Draws `arrow` (debug_arrow.h): its shaft, then its head as two lines or a filled triangle.
````

Before: `inline void draw_debug_arrow(Runtime &runtime, const DebugArrow &arrow, Color color) {`

## Line 56

````cpp
/// Draws `vector` as an arrow from `position` to `position + vector` in `style`, with strokes
````

Before: `inline void draw_debug_arrow(Runtime &runtime, Vec2 position, Vec2 vector, float reference, Color color,`

## Line 57

````cpp
/// for a `reference` length (debug_arrow.h): the arrow scales with the world, so it looks the
````

Before: `inline void draw_debug_arrow(Runtime &runtime, Vec2 position, Vec2 vector, float reference, Color color,`

## Line 58

````cpp
/// same at every zoom, and a zero vector draws nothing. Pass arrow_vector(value, limit,
````

Before: `inline void draw_debug_arrow(Runtime &runtime, Vec2 position, Vec2 vector, float reference, Color color,`

## Line 59

````cpp
/// reference) to draw a value as its share of a limit.
````

Before: `inline void draw_debug_arrow(Runtime &runtime, Vec2 position, Vec2 vector, float reference, Color color,`

## Line 66

````cpp
/// Draws the polyline from `start` through `route` in `color`, `width_pixels` wide on screen
````

Before: `template <typename ToWorld>`

## Line 67

````cpp
/// at every zoom: a route of a debug layer. `to_world` maps a point of the caller's own
````

Before: `template <typename ToWorld>`

## Line 68

````cpp
/// space (legacy pixels, a factory floor with y down) to the runtime's world; pass
````

Before: `template <typename ToWorld>`

## Line 69

````cpp
/// std::identity when they are the same.
````

Before: `template <typename ToWorld>`

## Line 80

````cpp
/// Draws `trail` as a polyline `width_pixels` wide on screen at every zoom, in `color` at its
````

Before: `template <typename ToWorld>`

## Line 81

````cpp
/// newest point and fading to transparent at its oldest, so the direction of travel reads
````

Before: `template <typename ToWorld>`

## Line 82

````cpp
/// without arrows. `to_world` maps the trail's points to the runtime's world, as in
````

Before: `template <typename ToWorld>`

## Line 83

````cpp
/// draw_debug_route(). A trail of fewer than two points draws nothing.
````

Before: `template <typename ToWorld>`

## Line 101

````cpp
/// Draws `text` in the bitmap font beside the world point `at`: its top-left corner lies
````

Before: `inline void draw_debug_label(Runtime &runtime, Vec2 at, std::string_view text, Color color,`

## Line 102

````cpp
/// `offset` logical screen pixels from that point's place on screen, on whole pixels, so the
````

Before: `inline void draw_debug_label(Runtime &runtime, Vec2 at, std::string_view text, Color color,`

## Line 103

````cpp
/// label keeps its size at every zoom. For a short value next to what it describes, such
````

Before: `inline void draw_debug_label(Runtime &runtime, Vec2 at, std::string_view text, Color color,`

## Line 104

````cpp
/// as the time until a predicted contact.
````

Before: `inline void draw_debug_label(Runtime &runtime, Vec2 at, std::string_view text, Color color,`

## Line 110

````cpp
/// How DebugLabels draws its labels. Sizes are logical screen pixels at every zoom; the
````

Before: `struct DebugLabelStyle {`

## Line 111

````cpp
/// defaults are the look of Kinetra-Lab's i4sim name labels.
````

Before: `struct DebugLabelStyle {`

## Line 113

````cpp
/// Where the labels go (label_stack.h).
````

Before: `LabelStackStyle stack{};`

## Line 115

````cpp
/// Size of a font pixel in screen pixels (draw_text); above 0.
````

Before: `float scale = 1;`

## Line 117

````cpp
/// Colors of the text, of the box behind it and of the leader line to the anchor.
````

Before: `Color text{1, 1, 1}, background{0.025f, 0.035f, 0.06f}, leader{0.7f, 0.7f, 0.7f};`

## Line 119

````cpp
/// Width of the leader line; not negative.
````

Before: `float leader_width = 1;`

## Line 121

````cpp
/// How far the box behind the text reaches beyond it: left and right, above, and below.
````

Before: `float pad_side = 3, pad_above = 3, pad_below = 4;`

## Line 122

````cpp
/// Not negative.
````

Before: `float pad_side = 3, pad_above = 3, pad_below = 4;`

## Line 126

````cpp
/// Draws text labels above world points for one frame, stacked by a LabelStack so that no
````

Before: `class DebugLabels {`

## Line 127

````cpp
/// label covers an earlier one: each label is a box behind its text and a leader line from
````

Before: `class DebugLabels {`

## Line 128

````cpp
/// the point to the middle of the text's bottom edge, under its own box. Labels are drawn in
````

Before: `class DebugLabels {`

## Line 129

````cpp
/// the order added, so the leader of a label that moved up crosses the labels below it. A
````

Before: `class DebugLabels {`

## Line 130

````cpp
/// label is as wide as its characters' cells, six font pixels each, and seven font pixels
````

Before: `class DebugLabels {`

## Line 131

````cpp
/// high (bitmap_text.h).
````

Before: `class DebugLabels {`

## Line 132

````cpp
///
````

Before: `class DebugLabels {`

## Line 133

````cpp
/// Borrows `runtime`, whose camera it reads on every add(); make one per frame, after the
````

Before: `class DebugLabels {`

## Line 134

````cpp
/// camera is set. Not thread-safe.
````

Before: `class DebugLabels {`

## Line 137

````cpp
/// Throws std::invalid_argument for an invalid stack style (LabelStack), a scale that is
````

Before: `explicit DebugLabels(Runtime &runtime, DebugLabelStyle style = {})`

## Line 138

````cpp
/// not finite and above zero, or a leader width or padding that is not finite and at
````

Before: `explicit DebugLabels(Runtime &runtime, DebugLabelStyle style = {})`

## Line 139

````cpp
/// least zero.
````

Before: `explicit DebugLabels(Runtime &runtime, DebugLabelStyle style = {})`

## Line 148

````cpp
/// Draws `text` above the world point `at`, moved up until it is clear of the labels this
````

Before: `void add(std::string_view text, Vec2 at) {`

## Line 149

````cpp
/// object drew before. Throws std::invalid_argument for a point that the camera maps to
````

Before: `void add(std::string_view text, Vec2 at) {`

## Line 150

````cpp
/// no finite screen point, drawing nothing.
````

Before: `void add(std::string_view text, Vec2 at) {`

## Line 157

````cpp
// The leader goes first, so the box hides the part of it that runs under the text.
````

Before: `runtime_.renderer().line(camera.screen_to_world(anchor),`

## Line 161

````cpp
// Center and half height of the padded box; whole numbers with the defaults, so the
````

Before: `const float middle = (height + style_.pad_below - style_.pad_above) / 2;`

## Line 162

````cpp
// sums keep the bits of the constants i4sim wrote by hand.
````

Before: `const float middle = (height + style_.pad_below - style_.pad_above) / 2;`

## Line 171

````cpp
/// Where the labels drawn so far are (LabelStack::placed).
````

Before: `const LabelStack &stack() const { return stack_; }`

## Line 180

````cpp
/// Draws the part of `line`, a line `width` world units wide from `line[0]` to `line[1]`,
````

Before: `inline void draw_debug_line_within(Runtime &runtime, std::array<Vec2, 2> line, float width, float radius,`

## Line 181

````cpp
/// that lies within `radius` of its start, edges included: a body's own line drawn over
````

Before: `inline void draw_debug_line_within(Runtime &runtime, std::array<Vec2, 2> line, float width, float radius,`

## Line 182

````cpp
/// that body up to its edge (polyline_within).
````

Before: `inline void draw_debug_line_within(Runtime &runtime, std::array<Vec2, 2> line, float width, float radius,`

## Line 191

````cpp
/// Draws the part of the arrow that draw_debug_arrow() draws for the same `position`, `vector`,
````

Before: `inline void draw_debug_arrow_within(Runtime &runtime, Vec2 position, Vec2 vector, float reference,`

## Line 192

````cpp
/// `reference` and `style` that lies within `radius` of `position`: the whole arrow when it
````

Before: `inline void draw_debug_arrow_within(Runtime &runtime, Vec2 position, Vec2 vector, float reference,`

## Line 193

````cpp
/// ends inside, otherwise its shaft up to the edge.
````

Before: `inline void draw_debug_arrow_within(Runtime &runtime, Vec2 position, Vec2 vector, float reference,`

## Line 205

````cpp
// namespace kinetra
````
