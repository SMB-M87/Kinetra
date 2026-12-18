# Comments of include/kinetra/runtime/detail/batch_renderer.h

Raw material, not published: the comments removed from `include/kinetra/runtime/detail/batch_renderer.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Internal to Kinetra::Runtime: draws a frame's shapes and images with OpenGL. The header
````

Before: `#include <kinetra/runtime/renderer.h>`

## Line 3

````cpp
// names no OpenGL type, so it compiles without OpenGL headers.
````

Before: `#include <kinetra/runtime/renderer.h>`

## Line 15

````cpp
/// Draws the frames of one Runtime with OpenGL: shapes as a batch of colored triangles, and
````

Before: `class BatchRenderer {`

## Line 16

````cpp
/// images as textured rectangles, in the order of the calls. Every point is in clip
````

Before: `class BatchRenderer {`

## Line 17

````cpp
/// coordinates, -1 to 1 on both axes with y up; the Runtime maps world coordinates to them.
````

Before: `class BatchRenderer {`

## Line 18

````cpp
///
````

Before: `class BatchRenderer {`

## Line 19

````cpp
/// Needs the Runtime's OpenGL 3.3 (or ES 3.0) context current, with the window as the draw framebuffer,
````

Before: `class BatchRenderer {`

## Line 20

````cpp
/// from construction to destruction. Not copyable: it owns its OpenGL objects.
````

Before: `class BatchRenderer {`

## Line 23

````cpp
/// Compiles the shape shader, makes the batch's vertex buffer and switches blending on.
````

Before: `BatchRenderer();`

## Line 24

````cpp
/// Throws std::runtime_error when the shader does not compile or link.
````

Before: `BatchRenderer();`

## Line 26

````cpp
/// Deletes the OpenGL objects.
````

Before: `~BatchRenderer();`

## Line 31

````cpp
/// Starts a frame of `width` x `height` drawable pixels: sets the viewport, clears it to
````

Before: `void begin(int width, int height, Color background);`

## Line 32

````cpp
/// `background` and empties the batch.
````

Before: `void begin(int width, int height, Color background);`

## Line 34

````cpp
/// Flushes the batch, then draws from here on into the `width` x `height` drawable pixels
````

Before: `void begin_inset(int x, int y, int width, int height, Color background);`

## Line 35

````cpp
/// at `x`, `y` (from the bottom left) only: sets the viewport and the scissor to them and
````

Before: `void begin_inset(int x, int y, int width, int height, Color background);`

## Line 36

````cpp
/// clears them to `background`.
````

Before: `void begin_inset(int x, int y, int width, int height, Color background);`

## Line 38

````cpp
/// Flushes the batch, then draws into the whole `width` x `height` frame again, unclipped.
````

Before: `void end_inset(int width, int height);`

## Line 40

````cpp
/// Adds one corner of a triangle to the batch: every three calls make a triangle. With
````

Before: `void vertex(Vec2 point, Color color);`

## Line 41

````cpp
/// straight alpha.
````

Before: `void vertex(Vec2 point, Color color);`

## Line 43

````cpp
/// Uploads and draws the pending shapes or glyphs, then empties the batch; does nothing
````

Before: `void flush();`

## Line 44

````cpp
/// for an empty batch.
````

Before: `void flush();`

## Line 46

````cpp
/// Draws `image` in the rectangle from `first`, where its top left texel goes, to `last`,
````

Before: `void image(const std::shared_ptr<const RgbaImage> &image, std::span<const std::uint8_t> pixels,`

## Line 47

````cpp
/// over the shapes added before it: flushes the batch, binds its texture, then draws.
````

Before: `void image(const std::shared_ptr<const RgbaImage> &image, std::span<const std::uint8_t> pixels,`

## Line 48

````cpp
/// `pixels` are the image's premultiplied bytes, uploaded only when `image` is not the
````

Before: `void image(const std::shared_ptr<const RgbaImage> &image, std::span<const std::uint8_t> pixels,`

## Line 49

````cpp
/// image of the last upload, which is not kept alive. Every pixel is multiplied by
````

Before: `void image(const std::shared_ptr<const RgbaImage> &image, std::span<const std::uint8_t> pixels,`

## Line 50

````cpp
/// `opacity`, 0 to 1, which fades a premultiplied image. The image shader is compiled on
````

Before: `void image(const std::shared_ptr<const RgbaImage> &image, std::span<const std::uint8_t> pixels,`

## Line 51

````cpp
/// the first call. Throws std::invalid_argument for dimensions above the context's
````

Before: `void image(const std::shared_ptr<const RgbaImage> &image, std::span<const std::uint8_t> pixels,`

## Line 52

````cpp
/// texture limit, and std::runtime_error when the shader or the upload fails or an OpenGL
````

Before: `void image(const std::shared_ptr<const RgbaImage> &image, std::span<const std::uint8_t> pixels,`

## Line 53

````cpp
/// error was pending before the upload; that pending error and the size limit leave the
````

Before: `void image(const std::shared_ptr<const RgbaImage> &image, std::span<const std::uint8_t> pixels,`

## Line 54

````cpp
/// last upload usable.
````

Before: `void image(const std::shared_ptr<const RgbaImage> &image, std::span<const std::uint8_t> pixels,`

## Line 58

````cpp
/// Compiles the glyph shader and uploads the font atlas on the first call; true when
````

Before: `bool glyphs_ready();`

## Line 59

````cpp
/// both succeeded, now or before. A failure is kept: later calls return false at once.
````

Before: `bool glyphs_ready();`

## Line 61

````cpp
/// Makes glyphs_ready() false while `forced` is true, without touching the shader.
````

Before: `void force_glyph_fallback(bool forced) { glyphs_forced_off_ = forced; }`

## Line 63

````cpp
/// Adds one corner of a glyph triangle at `point` showing atlas texel coordinates `uv`
````

Before: `void glyph_vertex(Vec2 point, Vec2 uv, Color color);`

## Line 64

````cpp
/// (0 to 1, from the top left) in `color`, with straight alpha. Flushes the shape batch
````

Before: `void glyph_vertex(Vec2 point, Vec2 uv, Color color);`

## Line 65

````cpp
/// first, so the draw order holds. Requires glyphs_ready().
````

Before: `void glyph_vertex(Vec2 point, Vec2 uv, Color color);`

## Line 67

````cpp
/// Sets the outline of the glyphs added after this call; flushes pending glyphs when it
````

Before: `void glyph_outline(Color color, float width);`

## Line 68

````cpp
/// changes. `width` in atlas pixels.
````

Before: `void glyph_outline(Color color, float width);`

## Line 72

````cpp
/// One corner in the vertex buffer: a point in clip coordinates and its color.
````

Before: `struct Vertex {`

## Line 76

````cpp
/// One corner of a glyph: a point in clip coordinates, its atlas coordinates and color.
````

Before: `struct GlyphVertex {`

## Line 87

````cpp
/// OpenGL names, zero until made: the shape shader with its vertex array and buffer, and
````

Before: `unsigned int program_{}, vao_{}, vbo_{};`

## Line 88

````cpp
/// the image shader with its texture.
````

Before: `unsigned int program_{}, vao_{}, vbo_{};`

## Line 91

````cpp
/// Location of the image shader's `bounds` uniform.
````

Before: `int image_bounds_{};`

## Line 93

````cpp
/// Location of the image shader's `opacity` uniform.
````

Before: `int image_opacity_{};`

## Line 95

````cpp
/// The image whose pixels the texture holds; expired when that image is gone.
````

Before: `std::weak_ptr<const RgbaImage> uploaded_image_;`

## Line 98

````cpp
/// The glyph shader with its vertex array and buffer and the atlas texture; zero until
````

Before: `unsigned int glyph_program_{}, glyph_vao_{}, glyph_vbo_{}, atlas_{};`

## Line 99

````cpp
/// glyphs_ready() made them.
````

Before: `unsigned int glyph_program_{}, glyph_vao_{}, glyph_vbo_{}, atlas_{};`

## Line 101

````cpp
/// Locations of the glyph shader's outline uniforms.
````

Before: `int outline_color_{}, outline_width_{};`

## Line 103

````cpp
/// Whether glyphs_ready() failed once.
````

Before: `bool glyphs_failed_{};`

## Line 105

````cpp
/// Whether force_glyph_fallback() turned the glyphs off.
````

Before: `bool glyphs_forced_off_{};`

## Line 107

````cpp
/// The outline of the pending glyphs; width in atlas pixels.
````

Before: `Color outline_{0, 0, 0, 0};`

## Line 112

````cpp
// namespace kinetra::detail
````
