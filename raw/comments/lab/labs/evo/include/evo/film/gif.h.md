# Comments of labs/evo/include/evo/film/gif.h

Raw material, not published: the comments removed from `labs/evo/include/evo/film/gif.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// Writes an animated GIF, frame by frame, to a stream the caller owns.
````

Before: `class GifWriter {`

## Line 11

````cpp
///
````

Before: `class GifWriter {`

## Line 12

````cpp
/// Every frame gets a color table of its own, 255 colors, and each pixel the nearest of
````

Before: `class GifWriter {`

## Line 13

````cpp
/// them: all of the frame's colors when they fit, otherwise the ones it uses most and, for
````

Before: `class GifWriter {`

## Line 14

````cpp
/// the rest of the table, colors spread over the others. A pixel that shows the same color
````

Before: `class GifWriter {`

## Line 15

````cpp
/// as in the frame before is written as transparent, so a still background costs almost
````

Before: `class GifWriter {`

## Line 16

````cpp
/// nothing. A frame of at most 255 colors whose colors differ in their upper five bits per
````

Before: `class GifWriter {`

## Line 17

````cpp
/// channel comes back exactly. The same frames give the same file. The file loops forever.
````

Before: `class GifWriter {`

## Line 18

````cpp
/// Not copyable; the stream must outlive the writer.
````

Before: `class GifWriter {`

## Line 21

````cpp
/// Starts a GIF of `width` by `height` pixels, each 1 to 65535, whose frames each show
````

Before: `GifWriter(std::ostream &out, int width, int height, int delay_hundredths);`

## Line 22

````cpp
/// for `delay_hundredths` hundredths of a second, 1 to 65535. Writes the header. Throws
````

Before: `GifWriter(std::ostream &out, int width, int height, int delay_hundredths);`

## Line 23

````cpp
/// std::invalid_argument for a value outside those ranges.
````

Before: `GifWriter(std::ostream &out, int width, int height, int delay_hundredths);`

## Line 28

````cpp
/// Appends a frame: `rgba` holds `width * height * 4` bytes, rows from the top left, four
````

Before: `void frame(std::span<const std::uint8_t> rgba);`

## Line 29

````cpp
/// bytes per pixel; alpha is ignored. Throws std::invalid_argument for another size and
````

Before: `void frame(std::span<const std::uint8_t> rgba);`

## Line 30

````cpp
/// std::logic_error after finish().
````

Before: `void frame(std::span<const std::uint8_t> rgba);`

## Line 32

````cpp
/// Writes the trailer; the file is complete then. A second call does nothing.
````

Before: `void finish();`

## Line 34

````cpp
/// Frames written so far.
````

Before: `std::size_t frames() const { return frames_; }`

## Line 42

````cpp
/// What the file shows after the last frame: one packed color (red, green, blue) per pixel.
````

Before: `std::vector<std::uint32_t> canvas_;`

## Line 46

````cpp
/// `rgba`, an image of `width` by `height` pixels, made `factor` times smaller on both axes:
````

Before: `std::vector<std::uint8_t> shrunk(std::span<const std::uint8_t> rgba, int width, int height, int factor);`

## Line 47

````cpp
/// each pixel of the result is the mean of a `factor` by `factor` block, and the columns and
````

Before: `std::vector<std::uint8_t> shrunk(std::span<const std::uint8_t> rgba, int width, int height, int factor);`

## Line 48

````cpp
/// rows that fill no whole block are dropped. `width` and `height` of the result are the
````

Before: `std::vector<std::uint8_t> shrunk(std::span<const std::uint8_t> rgba, int width, int height, int factor);`

## Line 49

````cpp
/// source's divided by `factor`, rounded down. Throws std::invalid_argument for a factor
````

Before: `std::vector<std::uint8_t> shrunk(std::span<const std::uint8_t> rgba, int width, int height, int factor);`

## Line 50

````cpp
/// below one, a size below `factor` or a byte count other than `width * height * 4`.
````

Before: `std::vector<std::uint8_t> shrunk(std::span<const std::uint8_t> rgba, int width, int height, int factor);`

## Line 53

````cpp
// namespace evo::film
````
