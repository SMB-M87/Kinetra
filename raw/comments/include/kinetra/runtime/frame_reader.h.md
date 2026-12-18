# Comments of include/kinetra/runtime/frame_reader.h

Raw material, not published: the comments removed from `include/kinetra/runtime/frame_reader.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The read-back part of a Runtime (Runtime::reader()): copies of the frames that the
````

Before: `#include <array>`

## Line 3

````cpp
// Runtime's end() draws, for tests and programs that render frames into files.
````

Before: `#include <array>`

## Line 14

````cpp
/// The pixels of one frame that Runtime::end() presented, read back before the buffer swap
````

Before: `struct FramePixels {`

## Line 15

````cpp
/// (see FrameReader::read_back()). A plain value: copying it copies the pixels.
````

Before: `struct FramePixels {`

## Line 17

````cpp
/// Size in drawable pixels: the viewport that the frame's begin() set. With display
````

Before: `int width{}, height{};`

## Line 18

````cpp
/// scaling this is larger than the window's logical size in `Camera2D::viewport`.
````

Before: `int width{}, height{};`

## Line 20

````cpp
/// Rows from the top left, four bytes per pixel (red, green, blue, alpha) and no row
````

Before: `std::vector<std::uint8_t> rgba;`

## Line 21

````cpp
/// padding: `width * height * 4` bytes, the layout RgbaImage takes. Alpha is always 255,
````

Before: `std::vector<std::uint8_t> rgba;`

## Line 22

````cpp
/// because the window is opaque.
````

Before: `std::vector<std::uint8_t> rgba;`

## Line 24

````cpp
/// Red, green, blue and alpha of the drawable pixel at column `x` and row `y`, counted
````

Before: `std::array<std::uint8_t, 4> pixel(int x, int y) const;`

## Line 25

````cpp
/// from the top left. Throws std::out_of_range outside the frame, or when `rgba` holds
````

Before: `std::array<std::uint8_t, 4> pixel(int x, int y) const;`

## Line 26

````cpp
/// fewer than `width * height * 4` bytes.
````

Before: `std::array<std::uint8_t, 4> pixel(int x, int y) const;`

## Line 30

````cpp
/// The frame read-back of one Runtime, reached through Runtime::reader(). Off by default.
````

Before: `class FrameReader {`

## Line 31

````cpp
///
````

Before: `class FrameReader {`

## Line 32

````cpp
/// The Runtime owns it; the reference stays valid for the Runtime's lifetime. Main thread
````

Before: `class FrameReader {`

## Line 33

````cpp
/// only, like the Runtime. Not copyable.
````

Before: `class FrameReader {`

## Line 39

````cpp
/// Makes every following end() copy the frame into frame() after drawing it and before
````

Before: `void read_back(bool enabled);`

## Line 40

````cpp
/// presenting it, or stops that and releases the copy for false, the default. The copy is
````

Before: `void read_back(bool enabled);`

## Line 41

````cpp
/// taken before the buffer swap, when the drawn buffer is defined on every platform; after
````

Before: `void read_back(bool enabled);`

## Line 42

````cpp
/// the swap it is not. For tests and programs that render frames into files: each frame
````

Before: `void read_back(bool enabled);`

## Line 43

````cpp
/// then waits for the GPU and copies the whole drawable. Switching it on while it is on
````

Before: `void read_back(bool enabled);`

## Line 44

````cpp
/// changes nothing.
````

Before: `void read_back(bool enabled);`

## Line 46

````cpp
/// The frame that the last end() read back. The reference stays valid for the Runtime's
````

Before: `const FramePixels &frame() const;`

## Line 47

````cpp
/// lifetime; the next end() overwrites what it refers to, and read_back(false) empties it.
````

Before: `const FramePixels &frame() const;`

## Line 48

````cpp
/// Throws std::logic_error while read-back is off, and while no end() has read a frame since
````

Before: `const FramePixels &frame() const;`

## Line 49

````cpp
/// it was switched on.
````

Before: `const FramePixels &frame() const;`

## Line 54

````cpp
/// Reads with `reader`, owned by the Runtime, which outlives this.
````

Before: `explicit FrameReader(detail::FrameReader &reader) : reader_(reader) {}`

## Line 59

````cpp
// namespace kinetra
````
