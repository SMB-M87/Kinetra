# Comments of src/runtime/ui/cards.cpp

Raw material, not published: the comments removed from `src/runtime/ui/cards.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// Lines of summary a picture card shows.
````

Before: `constexpr std::size_t summary_lines = 2;`

## Line 14

````cpp
/// The label of the overlay's button.
````

Before: `constexpr std::string_view start_label = "START";`

## Line 21

````cpp
/// The height of one line of `role` in screen pixels: the text and a gap below it.
````

Before: `float line_height(const Frame &frame, TextRole role) {`

## Line 26

````cpp
/// `width` screen pixels in panel pixels at scale 1, never below zero.
````

Before: `float panel_width(const Frame &frame, float width) {`

## Line 31

````cpp
/// The top-left corner for one line of `role` centered vertically on `rect`, at its left edge.
````

Before: `Vec2 line_origin(const Frame &frame, Rect rect, TextRole role) {`

## Line 36

````cpp
/// The name's color: `accent` when given, else the heading role's own.
````

Before: `Color name_color(const Theme &theme, Color accent) {`

## Line 41

````cpp
/// Draws `lines` in `role` and `color` from the top of `rect`, leaving out those that do not fit.
````

Before: `void draw_lines(Frame &frame, Rect rect, TextRole role, const std::vector<std::string> &lines, Color color) {`

## Line 54

````cpp
/// Fills `slot` dark and opaque and draws `picture` in it, as large as fits, centered.
````

Before: `void draw_picture(Frame &frame, Rect slot, const std::shared_ptr<const RgbaImage> &picture) {`

## Line 69

````cpp
/// The frame of a card: the panel's, with the accent border of a lit control while `lit`, and an
````

Before: `FrameStyle card_frame(const Theme &theme, bool lit, bool opaque) {`

## Line 70

````cpp
/// opaque fill when `opaque`.
````

Before: `FrameStyle card_frame(const Theme &theme, bool lit, bool opaque) {`

## Line 81

````cpp
// namespace
````

Before: `float picture_card_height(const Frame &frame, float width) {`

## Line 119

````cpp
// Drop one code point: its continuation bytes, then its lead byte.
````

Before: `while (!last.empty() && (static_cast<unsigned char>(last.back()) & 0xc0u) == 0x80u)`

## Line 172

````cpp
// The picture gives way first where the window is too low for all of it.
````

Before: `const float picture = std::clamp(room.y - fixed, 0.f, inner * 9 / 16);`

## Line 200

````cpp
// The overlay is on top: what the caller covered for the cards does not cover its button.
````

Before: `frame.cover({});`

## Line 223

````cpp
// namespace kinetra::ui
````
