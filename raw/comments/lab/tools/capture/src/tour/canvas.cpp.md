# Comments of tools/capture/src/tour/canvas.cpp

Raw material, not published: the comments removed from `tools/capture/src/tour/canvas.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// The arrow pointer at half its drawn size: `X` outline, `.` fill, space nothing.
````

Before: `constexpr std::array<std::string_view, 19> pointer_shape{`

## Line 22

````cpp
/// Pixels per cell of pointer_shape.
````

Before: `constexpr int pointer_scale = 2;`

## Line 27

````cpp
/// Text size and colors of a keycap.
````

Before: `constexpr int keycap_text_scale = 2;`

## Line 31

````cpp
/// Blends `color` at `coverage` of its alpha over pixel (x, y); ignores pixels outside.
````

Before: `void blend(Canvas &canvas, int x, int y, Color color, float coverage = 1) {`

## Line 51

````cpp
// namespace
````

Before: `Canvas::Canvas(int frame_width, int frame_height) : width(frame_width), height(frame_height) {`

## Line 70

````cpp
// The canvas draws the 5x7 bitmap font, so it measures with it, not with the UI font of
````

Before: `return static_cast<int>(kinetra::bitmap_text_width(text)) * scale;`

## Line 71

````cpp
// kinetra::text_width().
````

Before: `return static_cast<int>(kinetra::bitmap_text_width(text)) * scale;`

## Line 107

````cpp
// One pixel of falloff on both edges keeps the ring smooth without supersampling.
````

Before: `const float coverage = std::clamp(radius - distance + 0.5f, 0.f, 1.f) *`

## Line 150

````cpp
// namespace capture
````
