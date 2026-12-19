# Comments of tools/capture/src/png.cpp

Raw material, not published: the comments removed from `tools/capture/src/png.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
/// PNG filter types for a scanline (PNG specification, section 9.2).
````

Before: `constexpr std::uint8_t filter_none = 0, filter_up = 2;`

## Line 25

````cpp
/// Appends one chunk: length, type, data and the CRC over type and data.
````

Before: `void append_chunk(std::vector<std::uint8_t> &out, const char (&type)[5], std::span<const std::uint8_t> data) {`

## Line 35

````cpp
/// The filtered scanlines: each row starts with its filter byte. A row equal or close to the
````

Before: `std::vector<std::uint8_t> filtered_rows(std::uint32_t width, std::uint32_t height,`

## Line 36

````cpp
/// one above compresses far better as differences ("up"); the cheaper of the two is chosen
````

Before: `std::vector<std::uint8_t> filtered_rows(std::uint32_t width, std::uint32_t height,`

## Line 37

````cpp
/// by the sum of absolute byte values, the usual heuristic.
````

Before: `std::vector<std::uint8_t> filtered_rows(std::uint32_t width, std::uint32_t height,`

## Line 68

````cpp
// namespace
````

Before: `void write_png(const std::filesystem::path &path, std::uint32_t width, std::uint32_t height,`

## Line 89

````cpp
// Bit depth 8, color type 2 (RGB), deflate, adaptive filtering, no interlace.
````

Before: `header.insert(header.end(), {8, 2, 0, 0, 0});`

## Line 106

````cpp
// The applications draw flat colors, so a frame holds few distinct pixels: each is
````

Before: `std::unordered_map<std::uint32_t, std::array<std::uint8_t, 3>> seen;`

## Line 107

````cpp
// simulated once.
````

Before: `std::unordered_map<std::uint32_t, std::array<std::uint8_t, 3>> seen;`

## Line 121

````cpp
// namespace capture
````
