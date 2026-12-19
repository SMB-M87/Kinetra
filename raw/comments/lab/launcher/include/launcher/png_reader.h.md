# Comments of launcher/include/launcher/png_reader.h

Raw material, not published: the comments removed from `launcher/include/launcher/png_reader.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 8

````cpp
/// A decoded image: `width` × `height` pixels of four bytes (red, green, blue, alpha) with
````

Before: `struct DecodedPng {`

## Line 9

````cpp
/// straight alpha, row by row from the top, without padding.
````

Before: `struct DecodedPng {`

## Line 16

````cpp
/// Decodes the PNG file `bytes`, as the launcher's stills are stored (`launcher/previews`).
````

Before: `DecodedPng read_png(std::span<const std::uint8_t> bytes);`

## Line 17

````cpp
///
````

Before: `DecodedPng read_png(std::span<const std::uint8_t> bytes);`

## Line 18

````cpp
/// Reads eight-bit truecolor images, RGB or RGBA, without interlacing, with any of the five
````

Before: `DecodedPng read_png(std::span<const std::uint8_t> bytes);`

## Line 19

````cpp
/// row filters; an RGB image gets opaque alpha. The image data is inflated by the launcher's
````

Before: `DecodedPng read_png(std::span<const std::uint8_t> bytes);`

## Line 20

````cpp
/// own decoder, so the launcher needs no zlib: the Windows zip ships only SDL2.dll beside
````

Before: `DecodedPng read_png(std::span<const std::uint8_t> bytes);`

## Line 21

````cpp
/// its executables. Checks every chunk's CRC and the data's Adler-32, and skips the
````

Before: `DecodedPng read_png(std::span<const std::uint8_t> bytes);`

## Line 22

````cpp
/// ancillary chunks and a suggested palette (PLTE). Throws std::invalid_argument, its message starting with
````

Before: `DecodedPng read_png(std::span<const std::uint8_t> bytes);`

## Line 23

````cpp
/// "PNG: ", for anything else: another bit depth or color type, interlacing, a corrupt or truncated file, or
````

Before: `DecodedPng read_png(std::span<const std::uint8_t> bytes);`

## Line 24

````cpp
/// a width or height above 8192.
````

Before: `DecodedPng read_png(std::span<const std::uint8_t> bytes);`

## Line 26

````cpp
// namespace launcher
````
