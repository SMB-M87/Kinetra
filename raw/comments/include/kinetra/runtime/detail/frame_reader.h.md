# Comments of include/kinetra/runtime/detail/frame_reader.h

Raw material, not published: the comments removed from `include/kinetra/runtime/detail/frame_reader.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Internal to Kinetra::Runtime: reads a drawn frame back from the window's buffer.
````

Before: `#include <kinetra/runtime/frame_reader.h>`

## Line 10

````cpp
/// Copies drawn frames of one Runtime out of the window's draw buffer, for
````

Before: `class FrameReader {`

## Line 11

````cpp
/// kinetra::FrameReader::read_back and kinetra::FrameReader::frame. read() needs the
````

Before: `class FrameReader {`

## Line 12

````cpp
/// Runtime's OpenGL context current, with the window as the draw framebuffer; the other
````

Before: `class FrameReader {`

## Line 13

````cpp
/// functions make no OpenGL call.
````

Before: `class FrameReader {`

## Line 16

````cpp
/// Switches reading on or off. Off releases the frame and its memory; on while it is on
````

Before: `void enable(bool enabled);`

## Line 17

````cpp
/// changes nothing, so the frame read before stays.
````

Before: `void enable(bool enabled);`

## Line 19

````cpp
/// Whether the Runtime reads each frame back.
````

Before: `bool enabled() const { return enabled_; }`

## Line 21

````cpp
/// Reads `frame_width` x `frame_height` drawable pixels of the window's draw buffer into
````

Before: `void read(int frame_width, int frame_height);`

## Line 22

````cpp
/// frame(): the viewport that the drawn frame's begin() set. Call after drawing and before
````

Before: `void read(int frame_width, int frame_height);`

## Line 23

````cpp
/// the buffer swap, when the drawn buffer is defined. Neither depends on nor changes the
````

Before: `void read(int frame_width, int frame_height);`

## Line 24

````cpp
/// caller's OpenGL read state.
````

Before: `void read(int frame_width, int frame_height);`

## Line 26

````cpp
/// The frame of the last read(). Throws std::logic_error when none was read since
````

Before: `const FramePixels &frame() const;`

## Line 27

````cpp
/// reading was switched on.
````

Before: `const FramePixels &frame() const;`

## Line 31

````cpp
/// Whether the Runtime reads frames back, and whether `frame_` holds one since that was
````

Before: `bool enabled_{}, has_frame_{};`

## Line 32

````cpp
/// switched on.
````

Before: `bool enabled_{}, has_frame_{};`

## Line 35

````cpp
/// OpenGL's rows of the last read, bottom-up; kept so that each read reuses its memory.
````

Before: `std::vector<std::uint8_t> read_rows_;`

## Line 38

````cpp
// namespace kinetra::detail
````
