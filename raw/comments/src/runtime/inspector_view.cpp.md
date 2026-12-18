# Comments of src/runtime/inspector_view.cpp

Raw material, not published: the comments removed from `src/runtime/inspector_view.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 19

````cpp
// Between a row's label column and its value column, in screen pixels.
````

Before: `constexpr float column_gap = 6;`

## Line 21

````cpp
// From the check mark to the label LOCKED, in screen pixels.
````

Before: `constexpr float lock_label_offset = 12;`

## Line 24

````cpp
// The check LOCKED: its mark and label, left of the close button.
````

Before: `constexpr float lock_width = 54;`

## Line 32

````cpp
// Width of the text between the paddings, in screen pixels (text is drawn at scale 1).
````

Before: `float text_width{};`

## Line 37

````cpp
// A row's label takes the left half less the gap; its value starts at the middle.
````

Before: `float label_width() const { return std::floor(text_width / 2) - column_gap; }`

## Line 46

````cpp
// Lines of `text` wrapped to `width` screen pixels; one for empty text, which keeps its row.
````

Before: `std::size_t wrapped_lines(std::string_view text, float width) {`

## Line 52

````cpp
// Align inward so the same logical pixels are available to both input and painting.
````

Before: `area.min = {std::ceil(area.min.x), std::ceil(area.min.y)};`

## Line 93

````cpp
// Line `line` of `text` wrapped to `width` screen pixels; empty past its last line.
````

Before: `std::string_view line_text(std::string_view text, std::size_t line, float width) {`

## Line 98

````cpp
// namespace
````

Before: `Aabb InspectorView::bounds(const InspectorSnapshot &snapshot, Aabb area) const {`

## Line 135

````cpp
// The mark and label sit on the font's 7-pixel cell, centered in the button's height.
````

Before: `const Vec2 at = panel.lock_origin() + Vec2{2, (close_size - 7) / 2};`

## Line 194

````cpp
// namespace kinetra
````
