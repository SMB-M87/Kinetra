# Comments of labs/evo/src/film/gif.cpp

Raw material, not published: the comments removed from `labs/evo/src/film/gif.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// Colors of a frame's table besides the transparent one, and the transparent index.
````

Before: `constexpr std::size_t palette_colors = 255;`

## Line 13

````cpp
/// A color's bin: the upper five bits of each channel.
````

Before: `constexpr std::size_t bins = 32768;`

## Line 15

````cpp
/// LZW with eight-bit symbols: the clear code, the end code and the first free code.
````

Before: `constexpr int symbol_bits = 8, clear_code = 256, end_code = 257, first_code = 258, most_codes = 4096;`

## Line 27

````cpp
/// Packs LZW codes into GIF's sub-blocks of at most 255 bytes, lowest bit first.
````

Before: `class CodeStream {`

## Line 64

````cpp
/// Writes `indices` as GIF's LZW data: the code size, the packed codes and the terminator.
````

Before: `void write_lzw(std::ostream &out, std::span<const std::uint8_t> indices) {`

## Line 68

````cpp
// The dictionary as a table: per code and next symbol, the code of the longer string.
````

Before: `std::vector<std::int16_t> next(static_cast<std::size_t>(most_codes) * 256, -1);`

## Line 86

````cpp
// A decoder widens its codes one code later than the table grows.
````

Before: `if (free_code > (1 << width) && width < 12)`

## Line 102

````cpp
// namespace
````

Before: `GifWriter::GifWriter(std::ostream &out, int width, int height, int delay_hundredths)`

## Line 112

````cpp
// No global color table; background index and aspect ratio unused.
````

Before: `out_.put(0x70);`

## Line 116

````cpp
// The Netscape extension: loop forever.
````

Before: `out_.write("\x21\xff\x0bNETSCAPE2.0\x03\x01", 16);`

## Line 128

````cpp
// The frame's colors by bin: how often each occurs, and the first color seen in it.
````

Before: `std::vector<std::uint32_t> count(bins), sample(bins);`

## Line 143

````cpp
// The most frequent bins come first; ties go to the lower bin, so a frame always gives the
````

Before: `std::stable_sort(used.begin(), used.end(),`

## Line 144

````cpp
// same file.
````

Before: `std::stable_sort(used.begin(), used.end(),`

## Line 148

````cpp
// More colors than a table holds: the most frequent take half of it, and the other half
````

Before: `const auto gap = [&](std::uint32_t a, std::uint32_t b) {`

## Line 149

````cpp
// goes, one by one, to the color farthest from every color chosen so far, so that a rare
````

Before: `const auto gap = [&](std::uint32_t a, std::uint32_t b) {`

## Line 150

````cpp
// color still finds one near it.
````

Before: `const auto gap = [&](std::uint32_t a, std::uint32_t b) {`

## Line 182

````cpp
// Each bin's table entry: its own when it has one, otherwise the nearest, found once.
````

Before: `std::vector<std::int16_t> entry_of(bins, -1);`

## Line 219

````cpp
// Graphic control: leave the frame in place, a delay, and the transparent index.
````

Before: `out_.write("\x21\xf9\x04", 3);`

## Line 225

````cpp
// Image descriptor: the whole canvas, with a local table of 256 colors.
````

Before: `out_.put(0x2c);`

## Line 271

````cpp
// namespace evo::film
````
