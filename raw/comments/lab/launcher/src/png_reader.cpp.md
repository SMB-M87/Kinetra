# Comments of launcher/src/png_reader.cpp

Raw material, not published: the comments removed from `launcher/src/png_reader.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 18

````cpp
/// The largest width or height read_png accepts: four times a 1080p screenshot's width.
````

Before: `constexpr std::uint32_t largest_side = 8192;`

## Line 21

````cpp
/// Reads the bits of a DEFLATE stream (RFC 1951), least significant bit of each byte first.
````

Before: `class Bits {`

## Line 26

````cpp
/// The next bit.
````

Before: `unsigned bit() {`

## Line 37

````cpp
/// The next `count` bits (at most 16), the first one least significant.
````

Before: `unsigned bits(int count) {`

## Line 44

````cpp
/// Skips to the next whole byte.
````

Before: `void align() {`

## Line 51

````cpp
/// The next two whole bytes, least significant first; call after align(). One read per
````

Before: `unsigned little_endian16() {`

## Line 52

````cpp
/// statement: the order of two reads in one expression is unspecified.
````

Before: `unsigned little_endian16() {`

## Line 58

````cpp
/// The next whole byte; call after align().
````

Before: `std::uint8_t byte() {`

## Line 71

````cpp
/// A canonical Huffman code: how many codes each length has, and the symbols in code order.
````

Before: `struct Huffman {`

## Line 77

````cpp
/// The canonical code of the code lengths `lengths`, one per symbol, 0 for an unused one.
````

Before: `Huffman build(std::span<const std::uint8_t> lengths) {`

## Line 78

````cpp
/// An incomplete code is allowed (RFC 1951 lets a distance code have one symbol).
````

Before: `Huffman build(std::span<const std::uint8_t> lengths) {`

## Line 99

````cpp
/// The next symbol of `code`.
````

Before: `unsigned decode(Bits &bits, const Huffman &code) {`

## Line 125

````cpp
/// Inflates one Huffman-coded block into `out`, which may hold at most `limit` bytes.
````

Before: `void inflate_block(Bits &bits, const Huffman &lengths, const Huffman &distances,`

## Line 151

````cpp
// Byte by byte: a copy may overlap what it writes.
````

Before: `for (std::size_t i = 0; i < length; ++i)`

## Line 157

````cpp
/// The literal and length code and the distance code of a block with dynamic codes.
````

Before: `std::pair<Huffman, Huffman> dynamic_codes(Bits &bits) {`

## Line 198

````cpp
/// The bytes of the zlib stream `data` (RFC 1950), which must inflate to exactly `size` bytes.
````

Before: `std::vector<std::uint8_t> inflate(std::span<const std::uint8_t> data, std::size_t size) {`

## Line 257

````cpp
/// The CRC-32 of a chunk's type and data (ISO 3309, as PNG uses it).
````

Before: `std::uint32_t crc32(std::span<const std::uint8_t> bytes) {`

## Line 280

````cpp
/// The Paeth predictor of PNG's filter type 4.
````

Before: `std::uint8_t paeth(int left, int up, int up_left) {`

## Line 289

````cpp
// namespace
````

Before: `DecodedPng read_png(std::span<const std::uint8_t> bytes) {`

## Line 334

````cpp
// A truecolor image may suggest a palette for screens with few colors: not needed.
````

Before: `} else if ((type[0] & 0x20) == 0) {`

## Line 384

````cpp
// namespace launcher
````
