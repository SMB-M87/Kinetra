# Comments of include/kinetra/runtime/renderer.h

Raw material, not published: the comments removed from `include/kinetra/runtime/renderer.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The drawing part of a Runtime (Runtime::renderer()): colored shapes and images in world
````

Before: `#include <kinetra/simulation/math.h>`

## Line 3

````cpp
// coordinates, through the Runtime's camera.
````

Before: `#include <kinetra/simulation/math.h>`

## Line 19

````cpp
/// Immutable, CPU-side RGBA image. Supply bytes by row from the top left, four bytes per
````

Before: `class RgbaImage {`

## Line 20

````cpp
/// pixel with straight alpha and no row padding. The image stores premultiplied pixels.
````

Before: `class RgbaImage {`

## Line 23

````cpp
/// Copies and premultiplies the pixels. Throws std::invalid_argument for nonpositive dimensions or
````

Before: `RgbaImage(int width, int height, std::span<const std::uint8_t> pixels);`

## Line 24

````cpp
/// a byte count other than width * height * 4.
````

Before: `RgbaImage(int width, int height, std::span<const std::uint8_t> pixels);`

## Line 28

````cpp
/// Width in pixels.
````

Before: `int width() const { return width_; }`

## Line 30

````cpp
/// Height in pixels.
````

Before: `int height() const { return height_; }`

## Line 39

````cpp
/// One glyph of the UI font's distance-field atlas to draw: the world rectangle from
````

Before: `struct GlyphQuad {`

## Line 40

````cpp
/// `top_left` to `bottom_right` shows the atlas pixels from `atlas_top_left` to
````

Before: `struct GlyphQuad {`

## Line 41

````cpp
/// `atlas_bottom_right` (font.h holds each glyph's rectangle).
````

Before: `struct GlyphQuad {`

## Line 47

````cpp
/// A line of `color` around drawn glyphs, `width` atlas pixels wide outside their edge; zero
````

Before: `struct GlyphOutline {`

## Line 48

````cpp
/// width draws none. At most the atlas's spread (font.h, `detail::font_spread`).
````

Before: `struct GlyphOutline {`

## Line 54

````cpp
/// The drawing of one Runtime, reached through Runtime::renderer(): filled shapes and images
````

Before: `class Renderer {`

## Line 55

````cpp
/// in world coordinates, which go through the Runtime's `camera` as it is at the call. Call
````

Before: `class Renderer {`

## Line 56

````cpp
/// between the Runtime's begin() and end(). Shapes fill a batch, which an image or end()
````

Before: `class Renderer {`

## Line 57

````cpp
/// flushes, so everything is drawn in call order. Every draw's alpha is multiplied by
````

Before: `class Renderer {`

## Line 58

````cpp
/// opacity(), which a ScopedOpacity lowers for the draws in its scope.
````

Before: `class Renderer {`

## Line 59

````cpp
///
````

Before: `class Renderer {`

## Line 60

````cpp
/// The Runtime owns it; the reference stays valid for the Runtime's lifetime. Main thread
````

Before: `class Renderer {`

## Line 61

````cpp
/// only, like the Runtime. Not copyable.
````

Before: `class Renderer {`

## Line 67

````cpp
/// Filled antialiased circle; `radius` in world units.
````

Before: `void circle(Vec2 center, float radius, Color color);`

## Line 69

````cpp
/// Filled rectangle of `half_extents` world units, rotated by `angle` radians.
````

Before: `void box(Vec2 center, Vec2 half_extents, float angle, Color color);`

## Line 71

````cpp
/// Filled convex polygon in world coordinates; caller supplies convex ordered vertices.
````

Before: `void polygon(std::span<const Vec2> vertices, Color color);`

## Line 72

````cpp
/// Throws std::invalid_argument for fewer than three or nonfinite vertices.
````

Before: `void polygon(std::span<const Vec2> vertices, Color color);`

## Line 74

````cpp
/// The convex polygon `inner` filled with `color`, and a band from its edge out to `outer`
````

Before: `void faded_polygon(std::span<const Vec2> inner, std::span<const Vec2> outer, Color color);`

## Line 75

````cpp
/// that fades from `color` to transparent: a soft edge, such as a panel's shadow.
````

Before: `void faded_polygon(std::span<const Vec2> inner, std::span<const Vec2> outer, Color color);`

## Line 76

````cpp
/// `outer[i]` is where `inner[i]` fades out, so both list their points in the same order
````

Before: `void faded_polygon(std::span<const Vec2> inner, std::span<const Vec2> outer, Color color);`

## Line 77

````cpp
/// and `outer` surrounds `inner`. Throws std::invalid_argument for fewer than three points,
````

Before: `void faded_polygon(std::span<const Vec2> inner, std::span<const Vec2> outer, Color color);`

## Line 78

````cpp
/// lists of different lengths or nonfinite points.
````

Before: `void faded_polygon(std::span<const Vec2> inner, std::span<const Vec2> outer, Color color);`

## Line 80

````cpp
/// Straight line of `width` world units.
````

Before: `void line(Vec2 from, Vec2 to, float width, Color color);`

## Line 82

````cpp
/// Draws `image` in a world-space rectangle starting at `top_left`, with positive `size`.
````

Before: `void image(const std::shared_ptr<const RgbaImage> &image, Vec2 top_left, Vec2 size);`

## Line 83

````cpp
/// The renderer reuses the last upload without keeping the CPU image alive. Throws
````

Before: `void image(const std::shared_ptr<const RgbaImage> &image, Vec2 top_left, Vec2 size);`

## Line 84

````cpp
/// std::invalid_argument for a null image, invalid bounds or dimensions exceeding the
````

Before: `void image(const std::shared_ptr<const RgbaImage> &image, Vec2 top_left, Vec2 size);`

## Line 85

````cpp
/// context's texture limit, and std::runtime_error if the image shader or texture cannot
````

Before: `void image(const std::shared_ptr<const RgbaImage> &image, Vec2 top_left, Vec2 size);`

## Line 86

````cpp
/// be prepared.
````

Before: `void image(const std::shared_ptr<const RgbaImage> &image, Vec2 top_left, Vec2 size);`

## Line 88

````cpp
/// Whether glyphs() can draw: compiles the distance-field shader and uploads the font
````

Before: `bool text_available();`

## Line 89

````cpp
/// atlas on the first call. False when the OpenGL context cannot, such as on a driver that
````

Before: `bool text_available();`

## Line 90

````cpp
/// fails the shader; text then falls back to the 5x7 bitmap font (bitmap_text.h).
````

Before: `bool text_available();`

## Line 92

````cpp
/// Makes text_available() false while `forced` is true, as on a context that fails the
````

Before: `void force_text_fallback(bool forced);`

## Line 93

````cpp
/// distance-field shader, so text falls back to the bitmap font; false gives the context's
````

Before: `void force_text_fallback(bool forced);`

## Line 94

````cpp
/// own answer again. For tests and checks of a layout under the fallback.
````

Before: `void force_text_fallback(bool forced);`

## Line 96

````cpp
/// Draws `quads` of the font atlas in `color`, sharp at any size, with `outline` around
````

Before: `void glyphs(std::span<const GlyphQuad> quads, Color color, GlyphOutline outline = {});`

## Line 97

````cpp
/// them, in call order with the shapes. Throws std::logic_error when text_available() is
````

Before: `void glyphs(std::span<const GlyphQuad> quads, Color color, GlyphOutline outline = {});`

## Line 98

````cpp
/// false, and std::invalid_argument for a nonfinite quad or an outline width outside zero
````

Before: `void glyphs(std::span<const GlyphQuad> quads, Color color, GlyphOutline outline = {});`

## Line 99

````cpp
/// to the atlas's spread.
````

Before: `void glyphs(std::span<const GlyphQuad> quads, Color color, GlyphOutline outline = {});`

## Line 101

````cpp
/// The factor, 0 to 1, that multiplies the alpha of every draw: shapes, glyphs and their
````

Before: `float opacity() const { return opacity_; }`

## Line 102

````cpp
/// outline, and images. 1 unless a ScopedOpacity is alive.
````

Before: `float opacity() const { return opacity_; }`

## Line 108

````cpp
/// Draws into `batch` through `camera`, both owned by the Runtime, which outlive this.
````

Before: `Renderer(detail::BatchRenderer &batch, const Camera2D &camera) : batch_(batch), camera_(camera) {}`

## Line 111

````cpp
/// `world` in clip coordinates, -1 to 1 on both axes with y up.
````

Before: `Vec2 clip_point(Vec2 world) const;`

## Line 118

````cpp
/// Drawable pixels per logical pixel in the frame that the Runtime's begin() started.
````

Before: `float drawable_scale_{1};`

## Line 120

````cpp
/// See opacity().
````

Before: `float opacity_{1};`

## Line 124

````cpp
/// Fades the draws of a scope: while it lives, `renderer`'s opacity() is multiplied by
````

Before: `class ScopedOpacity {`

## Line 125

````cpp
/// `factor`, so a whole element (its panel, shapes, text and images) fades by one amount.
````

Before: `class ScopedOpacity {`

## Line 126

````cpp
/// Nested scopes multiply; each gives back, when it ends, the opacity it found. End them in
````

Before: `class ScopedOpacity {`

## Line 127

````cpp
/// reverse order of their start, as scopes do. A factor outside 0 to 1 is clamped; a
````

Before: `class ScopedOpacity {`

## Line 128

````cpp
/// nonfinite one throws std::invalid_argument. Not copyable.
````

Before: `class ScopedOpacity {`

## Line 140

````cpp
// namespace kinetra
````
