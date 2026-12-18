# Comments of tools/capture/include/capture/png.h

Raw material, not published: the comments removed from `tools/capture/include/capture/png.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// Writes an eight-bit RGB image as a PNG file, replacing `path` if it exists.
````

Before: `void write_png(const std::filesystem::path &path, std::uint32_t width, std::uint32_t height,`

## Line 12

````cpp
///
````

Before: `void write_png(const std::filesystem::path &path, std::uint32_t width, std::uint32_t height,`

## Line 13

````cpp
/// `rgb` holds `width * height` pixels of three bytes, row by row from the top, without
````

Before: `void write_png(const std::filesystem::path &path, std::uint32_t width, std::uint32_t height,`

## Line 14

````cpp
/// padding. The image data is one zlib stream at the default compression level, with the
````

Before: `void write_png(const std::filesystem::path &path, std::uint32_t width, std::uint32_t height,`

## Line 15

````cpp
/// filter that suits each row (none or up), so flat-colored frames stay small.
````

Before: `void write_png(const std::filesystem::path &path, std::uint32_t width, std::uint32_t height,`

## Line 16

````cpp
/// Throws std::invalid_argument when a dimension is zero or `rgb` has the wrong size, and
````

Before: `void write_png(const std::filesystem::path &path, std::uint32_t width, std::uint32_t height,`

## Line 17

````cpp
/// std::runtime_error when the file cannot be written or zlib fails.
````

Before: `void write_png(const std::filesystem::path &path, std::uint32_t width, std::uint32_t height,`

## Line 21

````cpp
/// Replaces every pixel of the eight-bit RGB image `rgb` by what `vision` sees of it
````

Before: `void simulate_vision(std::span<std::uint8_t> rgb, kinetra::ColorVision vision);`

## Line 22

````cpp
/// (kinetra::simulate), for `kinetra_capture --color-vision`. Normal vision leaves the image
````

Before: `void simulate_vision(std::span<std::uint8_t> rgb, kinetra::ColorVision vision);`

## Line 23

````cpp
/// as it is; a channel rounds to the nearest byte.
````

Before: `void simulate_vision(std::span<std::uint8_t> rgb, kinetra::ColorVision vision);`

## Line 25

````cpp
// namespace capture
````
