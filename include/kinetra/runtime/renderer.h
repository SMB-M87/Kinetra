#pragma once
// The drawing part of a Runtime (Runtime::renderer()): colored shapes and images in world
// coordinates, through the Runtime's camera.

#include <kinetra/simulation/math.h>
#include <kinetra/view/camera.h>
#include <kinetra/view/input.h>

#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace kinetra {
namespace detail {
class BatchRenderer;
}

/// Immutable, CPU-side RGBA image. Supply bytes by row from the top left, four bytes per
/// pixel with straight alpha and no row padding. The image stores premultiplied pixels.
class RgbaImage {
  public:
    /// Copies and premultiplies the pixels. Throws std::invalid_argument for nonpositive dimensions or
    /// a byte count other than width * height * 4.
    RgbaImage(int width, int height, std::span<const std::uint8_t> pixels);
    RgbaImage(const RgbaImage &) = delete;
    RgbaImage &operator=(const RgbaImage &) = delete;
    /// Width in pixels.
    int width() const { return width_; }
    /// Height in pixels.
    int height() const { return height_; }

  private:
    friend class Renderer;
    int width_, height_;
    std::vector<std::uint8_t> pixels_;
};

/// One glyph of the UI font's distance-field atlas to draw: the world rectangle from
/// `top_left` to `bottom_right` shows the atlas pixels from `atlas_top_left` to
/// `atlas_bottom_right` (font.h holds each glyph's rectangle).
struct GlyphQuad {
    Vec2 top_left, bottom_right;
    Vec2 atlas_top_left, atlas_bottom_right;
};

/// A line of `color` around drawn glyphs, `width` atlas pixels wide outside their edge; zero
/// width draws none. At most the atlas's spread (font.h, `detail::font_spread`).
struct GlyphOutline {
    Color color{0, 0, 0, 0};
    float width{0};
};

/// The drawing of one Runtime, reached through Runtime::renderer(): filled shapes and images
/// in world coordinates, which go through the Runtime's `camera` as it is at the call. Call
/// between the Runtime's begin() and end(). Shapes fill a batch, which an image or end()
/// flushes, so everything is drawn in call order. Every draw's alpha is multiplied by
/// opacity(), which a ScopedOpacity lowers for the draws in its scope.
///
/// The Runtime owns it; the reference stays valid for the Runtime's lifetime. Main thread
/// only, like the Runtime. Not copyable.
class Renderer {
  public:
    Renderer(const Renderer &) = delete;
    Renderer &operator=(const Renderer &) = delete;

    /// Filled antialiased circle; `radius` in world units.
    void circle(Vec2 center, float radius, Color color);
    /// Filled rectangle of `half_extents` world units, rotated by `angle` radians.
    void box(Vec2 center, Vec2 half_extents, float angle, Color color);
    /// Filled convex polygon in world coordinates; caller supplies convex ordered vertices.
    /// Throws std::invalid_argument for fewer than three or nonfinite vertices.
    void polygon(std::span<const Vec2> vertices, Color color);
    /// The convex polygon `inner` filled with `color`, and a band from its edge out to `outer`
    /// that fades from `color` to transparent: a soft edge, such as a panel's shadow.
    /// `outer[i]` is where `inner[i]` fades out, so both list their points in the same order
    /// and `outer` surrounds `inner`. Throws std::invalid_argument for fewer than three points,
    /// lists of different lengths or nonfinite points.
    void faded_polygon(std::span<const Vec2> inner, std::span<const Vec2> outer, Color color);
    /// Straight line of `width` world units.
    void line(Vec2 from, Vec2 to, float width, Color color);
    /// Draws `image` in a world-space rectangle starting at `top_left`, with positive `size`.
    /// The renderer reuses the last upload without keeping the CPU image alive. Throws
    /// std::invalid_argument for a null image, invalid bounds or dimensions exceeding the
    /// context's texture limit, and std::runtime_error if the image shader or texture cannot
    /// be prepared.
    void image(const std::shared_ptr<const RgbaImage> &image, Vec2 top_left, Vec2 size);
    /// Whether glyphs() can draw: compiles the distance-field shader and uploads the font
    /// atlas on the first call. False when the OpenGL context cannot, such as on a driver that
    /// fails the shader; text then falls back to the 5x7 bitmap font (bitmap_text.h).
    bool text_available();
    /// Makes text_available() false while `forced` is true, as on a context that fails the
    /// distance-field shader, so text falls back to the bitmap font; false gives the context's
    /// own answer again. For tests and checks of a layout under the fallback.
    void force_text_fallback(bool forced);
    /// Draws `quads` of the font atlas in `color`, sharp at any size, with `outline` around
    /// them, in call order with the shapes. Throws std::logic_error when text_available() is
    /// false, and std::invalid_argument for a nonfinite quad or an outline width outside zero
    /// to the atlas's spread.
    void glyphs(std::span<const GlyphQuad> quads, Color color, GlyphOutline outline = {});
    /// The factor, 0 to 1, that multiplies the alpha of every draw: shapes, glyphs and their
    /// outline, and images. 1 unless a ScopedOpacity is alive.
    float opacity() const { return opacity_; }

  private:
    friend class Runtime;
    friend class ScopedOpacity;
    /// Draws into `batch` through `camera`, both owned by the Runtime, which outlive this.
    Renderer(detail::BatchRenderer &batch, const Camera2D &camera) : batch_(batch), camera_(camera) {}

    /// `world` in clip coordinates, -1 to 1 on both axes with y up.
    Vec2 clip_point(Vec2 world) const;
    void triangle(Vec2 a, Vec2 b, Vec2 c, Color color);
    void triangle(Vec2 a, Vec2 b, Vec2 c, Color ca, Color cb, Color cc);

    detail::BatchRenderer &batch_;
    const Camera2D &camera_;
    /// Drawable pixels per logical pixel in the frame that the Runtime's begin() started.
    float drawable_scale_{1};
    /// See opacity().
    float opacity_{1};
};

/// Fades the draws of a scope: while it lives, `renderer`'s opacity() is multiplied by
/// `factor`, so a whole element (its panel, shapes, text and images) fades by one amount.
/// Nested scopes multiply; each gives back, when it ends, the opacity it found. End them in
/// reverse order of their start, as scopes do. A factor outside 0 to 1 is clamped; a
/// nonfinite one throws std::invalid_argument. Not copyable.
class ScopedOpacity {
  public:
    ScopedOpacity(Renderer &renderer, float factor);
    ~ScopedOpacity();
    ScopedOpacity(const ScopedOpacity &) = delete;
    ScopedOpacity &operator=(const ScopedOpacity &) = delete;

  private:
    Renderer &renderer_;
    float previous_;
};
} // namespace kinetra
