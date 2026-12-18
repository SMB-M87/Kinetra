# Comments of tools/capture/include/capture/tour/canvas.h

Raw material, not published: the comments removed from `tools/capture/include/capture/tour/canvas.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// A video frame as pixels, and what the tour draws on top of a frame it read back: the
````

Before: `#include <kinetra/runtime/engine.h>`

## Line 3

````cpp
// pointer, click rings, keycaps and captions. Software drawing, so the applications do
````

Before: `#include <kinetra/runtime/engine.h>`

## Line 4

````cpp
// not know they are filmed.
````

Before: `#include <kinetra/runtime/engine.h>`

## Line 13

````cpp
/// One frame: eight-bit RGB, rows top-down, `width` × `height` pixels.
````

Before: `struct Canvas {`

## Line 14

````cpp
///
````

Before: `struct Canvas {`

## Line 15

````cpp
/// Drawing functions take positions in pixels with the origin at the top-left corner, clip
````

Before: `struct Canvas {`

## Line 16

````cpp
/// to the frame and blend with the color's alpha.
````

Before: `struct Canvas {`

## Line 19

````cpp
/// width × height × 3 bytes.
````

Before: `std::vector<std::uint8_t> rgb;`

## Line 22

````cpp
/// A black frame. Throws std::invalid_argument for a size that is not positive.
````

Before: `Canvas(int width, int height);`

## Line 24

````cpp
/// The color of pixel (x, y), each channel in [0, 1]. Throws std::out_of_range outside
````

Before: `kinetra::Color pixel(int x, int y) const;`

## Line 25

````cpp
/// the frame.
````

Before: `kinetra::Color pixel(int x, int y) const;`

## Line 29

````cpp
/// Side of one font pixel of text drawn at `scale`, and the size of one character cell
````

Before: `inline constexpr int glyph_cell_width = 6, glyph_height = 7;`

## Line 30

````cpp
/// (six by seven font pixels, the last column being the gap to the next character).
````

Before: `inline constexpr int glyph_cell_width = 6, glyph_height = 7;`

## Line 33

````cpp
/// Width in pixels of `text` drawn at `scale` in the bitmap font (kinetra::bitmap_text_width()):
````

Before: `int text_width(std::string_view text, int scale);`

## Line 34

````cpp
/// its cells less the gap after the last.
````

Before: `int text_width(std::string_view text, int scale);`

## Line 37

````cpp
/// Blends a filled rectangle from its top-left `corner`, `size` pixels large.
````

Before: `void fill(Canvas &canvas, kinetra::Vec2 corner, kinetra::Vec2 size, kinetra::Color color);`

## Line 40

````cpp
/// Draws `text` in the engine's bitmap font with its top-left corner at `corner`; every font
````

Before: `void draw_text(Canvas &canvas, std::string_view text, kinetra::Vec2 corner, int scale, kinetra::Color color);`

## Line 41

````cpp
/// pixel is a square of `scale` pixels.
````

Before: `void draw_text(Canvas &canvas, std::string_view text, kinetra::Vec2 corner, int scale, kinetra::Color color);`

## Line 44

````cpp
/// Blends a ring around `center` with outer radius `radius` and the given `thickness`.
````

Before: `void draw_ring(Canvas &canvas, kinetra::Vec2 center, float radius, float thickness, kinetra::Color color);`

## Line 47

````cpp
/// Size of the arrow pointer in pixels.
````

Before: `inline constexpr int pointer_width = 24, pointer_height = 38;`

## Line 50

````cpp
/// Draws the arrow pointer, white with a black outline, with its tip at `tip`.
````

Before: `void draw_pointer(Canvas &canvas, kinetra::Vec2 tip);`

## Line 53

````cpp
/// Height of a keycap and the space between its edge and its label, in pixels.
````

Before: `inline constexpr int keycap_height = 34, keycap_padding = 10;`

## Line 56

````cpp
/// Width of the keycap that shows `label`.
````

Before: `int keycap_width(std::string_view label);`

## Line 59

````cpp
/// Draws a keycap with `label` and its top-left corner at `corner`; `strength` in [0, 1]
````

Before: `void draw_keycap(Canvas &canvas, std::string_view label, kinetra::Vec2 corner, float strength);`

## Line 60

````cpp
/// fades it, for a key that was released a moment ago.
````

Before: `void draw_keycap(Canvas &canvas, std::string_view label, kinetra::Vec2 corner, float strength);`

## Line 63

````cpp
/// Scales every pixel's brightness by `brightness` in [0, 1], for a fade from or to black.
````

Before: `void dim(Canvas &canvas, float brightness);`

## Line 65

````cpp
// namespace capture
````
