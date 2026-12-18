# Comments of launcher/tests/png_reader_tests.cpp

Raw material, not published: the comments removed from `launcher/tests/png_reader_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests of the launcher's own PNG reader (launcher/png_reader.h) on PNG files built
````

Before: `#include "launcher/png_reader.h"`

## Line 2

````cpp
// here byte by byte: a zlib stream of stored blocks or of fixed-Huffman blocks with back
````

Before: `#include "launcher/png_reader.h"`

## Line 3

````cpp
// references, every row filter on RGB and RGBA, the image data split over IDAT chunks,
````

Before: `#include "launcher/png_reader.h"`

## Line 4

````cpp
// ancillary chunks, and the files it must refuse. Also the stills (launcher/stills.h): their
````

Before: `#include "launcher/png_reader.h"`

## Line 5

````cpp
// names and one shared image per still. Part of kinetra_menu_tests.
````

Before: `#include "launcher/png_reader.h"`

## Line 53

````cpp
/// A chunk: its length, type, data and CRC.
````

Before: `Bytes chunk(std::string_view type, const Bytes &data) {`

## Line 73

````cpp
/// A PNG file of the signature and `chunks`, in order.
````

Before: `Bytes file(std::initializer_list<Bytes> chunks) {`

## Line 81

````cpp
/// Appends the Adler-32 of `raw` to the zlib stream `stream`.
````

Before: `Bytes with_adler(Bytes stream, std::span<const std::uint8_t> raw) {`

## Line 87

````cpp
/// A zlib stream of `raw` in stored blocks of at most `block` bytes (at least one block).
````

Before: `Bytes stored(const Bytes &raw, std::size_t block = 65535) {`

## Line 106

````cpp
/// Writes bits least significant first, as DEFLATE does (RFC 1951).
````

Before: `class BitWriter {`

## Line 113

````cpp
/// A Huffman code, its most significant bit first.
````

Before: `void code(unsigned value, int length) {`

## Line 155

````cpp
/// One final fixed-Huffman block of `tokens` (without the zlib header and Adler-32).
````

Before: `void fixed_block(BitWriter &out, const std::vector<Token> &tokens, bool last = true) {`

## Line 189

````cpp
/// A zlib stream of one fixed-Huffman block of `tokens`, whose Adler-32 is that of `raw`.
````

Before: `Bytes fixed(const std::vector<Token> &tokens, const Bytes &raw) {`

## Line 199

````cpp
/// The Paeth predictor, as the PNG specification writes it.
````

Before: `int paeth(int a, int b, int c) {`

## Line 207

````cpp
/// The filtered scanlines of `pixels` (`width` × rows of `channels` bytes), row y with filter
````

Before: `Bytes filter_rows(const Bytes &pixels, std::size_t width, std::size_t channels,`

## Line 208

````cpp
/// `filters[y % filters.size()]`.
````

Before: `Bytes filter_rows(const Bytes &pixels, std::size_t width, std::size_t channels,`

## Line 232

````cpp
/// `width` × `height` pixels of `channels` bytes that vary in every channel, many of whose
````

Before: `Bytes pattern(std::size_t width, std::size_t height, std::size_t channels) {`

## Line 233

````cpp
/// neighbours sum above 255.
````

Before: `Bytes pattern(std::size_t width, std::size_t height, std::size_t channels) {`

## Line 244

````cpp
/// `pixels` of `channels` bytes as the reader returns them: RGBA, RGB made opaque.
````

Before: `Bytes as_rgba(const Bytes &pixels, std::size_t channels) {`

## Line 254

````cpp
/// An RGB `width` × `height` file whose image data is the zlib stream `zlib`.
````

Before: `Bytes rgb_file(std::size_t width, std::size_t height, const Bytes &zlib) {`

## Line 259

````cpp
/// A valid 2 × 2 RGB file, its scanlines unfiltered.
````

Before: `Bytes small_file() {`

## Line 273

````cpp
// namespace
````

Before: `TEST_CASE("the PNG reader reads every row filter on RGB and RGBA") {`

## Line 300

````cpp
// Row 0 unfiltered: (50, 50, 0) and (30, 60, 0). Row 1 Paeth: its first pixel predicts from
````

Before: `const Bytes raw{0, 50, 50, 0, 30, 60, 0, 4, 10, 236, 0, 70, 70, 0};`

## Line 301

````cpp
// above, (10, -20) + 50 = (60, 30); its second pixel's red has left 60, up 30, up-left 50,
````

Before: `const Bytes raw{0, 50, 50, 0, 30, 60, 0, 4, 10, 236, 0, 70, 70, 0};`

## Line 302

````cpp
// so up and up-left tie at 10 and up (30) wins; its green has left 30, up 60, up-left 50,
````

Before: `const Bytes raw{0, 50, 50, 0, 30, 60, 0, 4, 10, 236, 0, 70, 70, 0};`

## Line 303

````cpp
// so left and up-left tie at 10 and left (30) wins. Both get 70 added: (100, 100).
````

Before: `const Bytes raw{0, 50, 50, 0, 30, 60, 0, 4, 10, 236, 0, 70, 70, 0};`

## Line 310

````cpp
// Row 0 unfiltered: (0, 0, 0) and (100, 100, 100). Row 1 average: its first pixel has left
````

Before: `const Bytes raw{0, 0, 0, 0, 100, 100, 100, 3, 200, 200, 200, 1, 1, 1};`

## Line 311

````cpp
// and up 0, so it is 200; its second has left 200 and up 100, so it predicts 150, not
````

Before: `const Bytes raw{0, 0, 0, 0, 100, 100, 100, 3, 200, 200, 200, 1, 1, 1};`

## Line 312

````cpp
// (300 - 256) / 2 = 22, and is 151.
````

Before: `const Bytes raw{0, 0, 0, 0, 100, 100, 100, 3, 200, 200, 200, 1, 1, 1};`

## Line 331

````cpp
// 40 × 30 pixels of one grey: each row's first pixel as literals, then the rest of the
````

Before: `const unsigned w = 40, h = 30, stride = (w * 3) + 1, copied = stride * (h - 1);`

## Line 332

````cpp
// row a copy at distance 3, the overlap that a run makes; then each row a copy of the
````

Before: `const unsigned w = 40, h = 30, stride = (w * 3) + 1, copied = stride * (h - 1);`

## Line 333

````cpp
// row above at distance 121, in matches of up to 258 bytes.
````

Before: `const unsigned w = 40, h = 30, stride = (w * 3) + 1, copied = stride * (h - 1);`

## Line 336

````cpp
// All tokens are reserved up front: four literals, the run, the short copy and the full
````

Before: `std::vector<Token> tokens;`

## Line 337

````cpp
// ones. Growing a vector built from a braced list made g++ 16 at -O2 (MSYS2 UCRT64) report
````

Before: `std::vector<Token> tokens;`

## Line 338

````cpp
// a write past that list's array, which the code never does (#970).
````

Before: `std::vector<Token> tokens;`

## Line 358

````cpp
// 3 × 4 pixels: rows 0 and 1 stored (20 bytes), rows 2 and 3 a copy of them.
````

Before: `const auto top = pattern(3, 2, 3);`

## Line 440

````cpp
// Reserved up front, as in the overlap subcase above, so g++ 16 sees no growth (#970).
````

Before: `std::vector<Token> tokens;`

## Line 478

````cpp
// A preset dictionary: 0x7820 is a multiple of 31 with FDICT set.
````

Before: `zlib[0] = 0x78;`

## Line 499

````cpp
// The top byte of IDAT's length, after the signature and IHDR: a length of about 4 GB.
````

Before: `bytes[8 + 25] = 0xff;`

## Line 533

````cpp
// The name of a still, not its file name.
````

Before: `CHECK(launcher::still(std::string(names.front()) + ".png") == nullptr);`

## Line 541

````cpp
// A copy of the name finds the same image.
````

Before: `CHECK(launcher::still(std::string(name)) == image);`

## Line 544

````cpp
// Threads that ask at once get the same image.
````

Before: `const auto last = names.back();`
