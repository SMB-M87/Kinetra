# Comments of src/runtime/ui/widgets.cpp

Raw material, not published: the comments removed from `src/runtime/ui/widgets.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// Height of one row in screen pixels.
````

Before: `float row_height(const Frame &frame) {`

## Line 18

````cpp
/// Width of `text` in `role` as it is drawn, in screen pixels: drawn_text_width() when the frame
````

Before: `float drawn_width(const Frame &frame, TextRole role, std::string_view text) {`

## Line 19

````cpp
/// draws on a runtime, so text aligned to a right edge or centered follows the bitmap fallback,
````

Before: `float drawn_width(const Frame &frame, TextRole role, std::string_view text) {`

## Line 20

````cpp
/// and text_width() otherwise.
````

Before: `float drawn_width(const Frame &frame, TextRole role, std::string_view text) {`

## Line 27

````cpp
/// The top-left corner for `text` in `role` centered on `rect` vertically, `left` pixels in from
````

Before: `Vec2 text_origin(const Frame &frame, Rect rect, TextRole role, std::string_view text, float left,`

## Line 28

````cpp
/// its left edge, or centered both ways when `centered`.
````

Before: `Vec2 text_origin(const Frame &frame, Rect rect, TextRole role, std::string_view text, float left,`

## Line 36

````cpp
/// The highest scroll offset of a list of `count` items showing `visible` rows.
````

Before: `float max_scroll(std::size_t count, std::size_t visible) {`

## Line 40

````cpp
/// Whether `byte` continues a UTF-8 code point rather than starting one.
````

Before: `bool continues(char byte) {`

## Line 45

````cpp
/// The offset of the code point after the one at `at`, or the end.
````

Before: `std::size_t next_point(std::string_view text, std::size_t at) {`

## Line 55

````cpp
/// The offset of the code point before `at`, or zero.
````

Before: `std::size_t previous_point(std::string_view text, std::size_t at) {`

## Line 66

````cpp
/// `at` moved back onto the start of a code point of `text`.
````

Before: `std::size_t on_point(std::string_view text, std::size_t at) {`

## Line 74

````cpp
/// The number of code points of `text`.
````

Before: `std::size_t point_count(std::string_view text) {`

## Line 82

````cpp
/// The well-formed, printable code points of `typed`, each a whole UTF-8 sequence, in order.
````

Before: `std::vector<std::string_view> typed_points(std::string_view typed) {`

## Line 97

````cpp
// A broken byte: skip it and resynchronise on the next one.
````

Before: `continue;`

## Line 107

````cpp
/// The byte range [first, last) of `text` a field `width` pixels wide shows with its caret at
````

Before: `std::pair<std::size_t, std::size_t> shown_range(const Frame &frame, std::string_view text, std::size_t caret,`

## Line 108

````cpp
/// `caret`: the longest stretch from the start that keeps the caret in view.
````

Before: `std::pair<std::size_t, std::size_t> shown_range(const Frame &frame, std::string_view text, std::size_t caret,`

## Line 122

````cpp
// namespace
````

Before: `float slider_value(float value, SliderRange range) {`

## Line 153

````cpp
// The fewest decimals that make the step whole, within a float's precision.
````

Before: `decimals = 0;`

## Line 267

````cpp
// A finger dragged up shows the rows below, as a touch screen's lists do; a part of a row
````

Before: `if (lit && actions.pan.y != 0 && row_height(frame) > 0) {`

## Line 268

````cpp
// waits for the rest of the drag.
````

Before: `if (lit && actions.pan.y != 0 && row_height(frame) > 0) {`

## Line 308

````cpp
// Inside the list's border, so a band at its first or last row keeps the rounded edge.
````

Before: `draw_frame(*runtime, inset(at, border),`

## Line 339

````cpp
// The caret goes to the boundary nearest the pointer among those shown.
````

Before: `const auto [first, last] = shown_range(frame, state.text, state.caret, inner);`

## Line 357

````cpp
// Typed text first, then the keys: text and Backspace in one frame are rare, and this
````

Before: `std::size_t count = point_count(state.text);`

## Line 358

````cpp
// order lets a typed character be taken back within the frame it came in.
````

Before: `std::size_t count = point_count(state.text);`

## Line 378

````cpp
// Enter only: Space types a space
````

Before: `state.focused = false;`

## Line 421

````cpp
// The paragraph's leading spaces indent each of its lines, also the wrapped ones, unless
````

Before: `std::string_view indent =`

## Line 422

````cpp
// its first letter no longer fits after them. A line of only spaces has no indent.
````

Before: `std::string_view indent =`

## Line 450

````cpp
// A word wider than a line: cut it into the longest pieces that fit, a code point at least.
````

Before: `const auto fits_indented = [&](std::string_view piece) {`

## Line 479

````cpp
/// The height of one wrapped line of `role` in screen pixels: the text and a gap below it.
````

Before: `float line_height(const Frame &frame, TextRole role) {`

## Line 484

````cpp
/// The width in panel pixels at scale 1 that a card `width` screen pixels wide wraps its body to.
````

Before: `float card_wrap_width(const Frame &frame, float width) {`

## Line 489

````cpp
// namespace
````

Before: `float card_height(const Frame &frame, float width, std::string_view title, std::string_view body) {`

## Line 603

````cpp
// Rounded to the decimal shown first, so 41.96 shows as 42 and a tiny negative as 0, not -0.
````

Before: `const float tenths = std::round(value * 10) / 10 + 0.f;`

## Line 663

````cpp
// namespace kinetra::ui
````
