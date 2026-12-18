# Comments of labs/evo/tests/film_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/film_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// What a GIF shows, read back by a decoder written for this test, independent of the writer.
````

Before: `struct Decoded {`

## Line 17

````cpp
/// Per frame the canvas after it: red, green, blue per pixel.
````

Before: `std::vector<std::vector<std::uint8_t>> frames;`

## Line 70

````cpp
// LZW: codes of growing width, lowest bit first.
````

Before: `const int clear = 1 << symbol_bits, end = clear + 1;`

## Line 132

````cpp
/// A frame of `width` by `height` pixels whose pixel (x, y) is `color(x, y)`, packed as red,
````

Before: `template <class Color> std::vector<std::uint8_t> image(int width, int height, Color color) {`

## Line 133

````cpp
/// green, blue.
````

Before: `template <class Color> std::vector<std::uint8_t> image(int width, int height, Color color) {`

## Line 154

````cpp
// namespace
````

Before: `TEST_CASE("a GIF of frames with few colors reads back exactly, frame after frame") {`

## Line 159

````cpp
// A dark field with a block that moves, and a second color that appears later.
````

Before: `const auto scene = [](int step) {`

## Line 203

````cpp
// Two more frames of the same picture add their tables and little else.
````

Before: `CHECK(three.size() < one.size() + 2200);`

## Line 211

````cpp
// 4096 colors: every pixel its own.
````

Before: `const auto many = image(64, 64, [](int x, int y) -> std::uint32_t {`

## Line 229

````cpp
// Noise that never repeats a string for long: more than 4096 codes in one frame.
````

Before: `std::uint32_t state = 12345;`

## Line 255

````cpp
// Two by two blocks of 0, 40, 80 and 120 average to 60; a third column and row are dropped.
````

Before: `std::vector<std::uint8_t> rgba(100, 9);`
