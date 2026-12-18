# Comments of src/runtime/frame_reader.cpp

Raw material, not published: the comments removed from `src/runtime/frame_reader.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// The state glReadPixels reads through: which framebuffer and buffer it reads, where it
````

Before: `class DefaultReadState {`

## Line 15

````cpp
/// writes, and how it packs rows. Sets OpenGL's defaults, with the window's draw buffer as
````

Before: `class DefaultReadState {`

## Line 16

````cpp
/// the read buffer, and restores what the caller had on destruction, so a read neither
````

Before: `class DefaultReadState {`

## Line 17

````cpp
/// depends on nor changes the caller's state. Assumes the window is the draw framebuffer,
````

Before: `class DefaultReadState {`

## Line 18

````cpp
/// as it is for every Runtime drawing call: `GL_DRAW_BUFFER0` names the window's buffer only then.
````

Before: `class DefaultReadState {`

## Line 27

````cpp
// The read buffer belongs to the bound read framebuffer: save the window's own, after
````

Before: `glGetIntegerv(GL_READ_BUFFER, &read_buffer_);`

## Line 28

````cpp
// the unbind, so the destructor restores it onto the window and not a caller's object.
````

Before: `glGetIntegerv(GL_READ_BUFFER, &read_buffer_);`

## Line 30

````cpp
// Read the buffer that was drawn: after a swap OpenGL leaves the back buffer
````

Before: `GLint draw_buffer{};`

## Line 31

````cpp
// undefined, and the front buffer of a composited window need not hold the frame.
````

Before: `GLint draw_buffer{};`

## Line 32

````cpp
// `GL_DRAW_BUFFER0`, not `GL_DRAW_BUFFER`: OpenGL ES 3.0 knows only the former.
````

Before: `GLint draw_buffer{};`

## Line 36

````cpp
// With a pack buffer bound, glReadPixels would write into it instead of into memory.
````

Before: `glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);`

## Line 38

````cpp
// Rows without padding or offsets: an alignment of 8 at an odd width, a row length
````

Before: `glPixelStorei(GL_PACK_ALIGNMENT, 1);`

## Line 39

````cpp
// above the width, or a skip would overrun the destination.
````

Before: `glPixelStorei(GL_PACK_ALIGNMENT, 1);`

## Line 61

````cpp
// namespace
````

Before: `void FrameReader::enable(bool enabled) {`

## Line 84

````cpp
// OpenGL's rows run bottom-up; FramePixels' top-down, as window coordinates do.
````

Before: `for (std::size_t y = 0; y < height; ++y)`

## Line 87

````cpp
// The framebuffer's alpha depends on whether the platform gave it an alpha channel and on
````

Before: `for (std::size_t i = 3; i < frame_.rgba.size(); i += 4)`

## Line 88

````cpp
// blending; the window shows the frame opaque.
````

Before: `for (std::size_t i = 3; i < frame_.rgba.size(); i += 4)`

## Line 99

````cpp
// namespace kinetra::detail
````

Before: `namespace kinetra {`

## Line 113

````cpp
// The public face of the reader (Runtime::reader()): passes each call to the internal reader.
````

Before: `void FrameReader::read_back(bool enabled) {`

## Line 122

````cpp
// namespace kinetra
````
