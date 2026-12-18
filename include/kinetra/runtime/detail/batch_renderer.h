#pragma once
// Internal to Kinetra::Runtime: draws a frame's shapes and images with OpenGL. The header
// names no OpenGL type, so it compiles without OpenGL headers.

#include <kinetra/runtime/renderer.h>
#include <kinetra/simulation/math.h>
#include <kinetra/view/input.h>

#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace kinetra::detail {
/// Draws the frames of one Runtime with OpenGL: shapes as a batch of colored triangles, and
/// images as textured rectangles, in the order of the calls. Every point is in clip
/// coordinates, -1 to 1 on both axes with y up; the Runtime maps world coordinates to them.
///
/// Needs the Runtime's OpenGL 3.3 (or ES 3.0) context current, with the window as the draw framebuffer,
/// from construction to destruction. Not copyable: it owns its OpenGL objects.
class BatchRenderer {
  public:
    /// Compiles the shape shader, makes the batch's vertex buffer and switches blending on.
    /// Throws std::runtime_error when the shader does not compile or link.
    BatchRenderer();
    /// Deletes the OpenGL objects.
    ~BatchRenderer();
    BatchRenderer(const BatchRenderer &) = delete;
    BatchRenderer &operator=(const BatchRenderer &) = delete;

    /// Starts a frame of `width` x `height` drawable pixels: sets the viewport, clears it to
    /// `background` and empties the batch.
    void begin(int width, int height, Color background);
    /// Flushes the batch, then draws from here on into the `width` x `height` drawable pixels
    /// at `x`, `y` (from the bottom left) only: sets the viewport and the scissor to them and
    /// clears them to `background`.
    void begin_inset(int x, int y, int width, int height, Color background);
    /// Flushes the batch, then draws into the whole `width` x `height` frame again, unclipped.
    void end_inset(int width, int height);
    /// Adds one corner of a triangle to the batch: every three calls make a triangle. With
    /// straight alpha.
    void vertex(Vec2 point, Color color);
    /// Uploads and draws the pending shapes or glyphs, then empties the batch; does nothing
    /// for an empty batch.
    void flush();
    /// Draws `image` in the rectangle from `first`, where its top left texel goes, to `last`,
    /// over the shapes added before it: flushes the batch, binds its texture, then draws.
    /// `pixels` are the image's premultiplied bytes, uploaded only when `image` is not the
    /// image of the last upload, which is not kept alive. Every pixel is multiplied by
    /// `opacity`, 0 to 1, which fades a premultiplied image. The image shader is compiled on
    /// the first call. Throws std::invalid_argument for dimensions above the context's
    /// texture limit, and std::runtime_error when the shader or the upload fails or an OpenGL
    /// error was pending before the upload; that pending error and the size limit leave the
    /// last upload usable.
    void image(const std::shared_ptr<const RgbaImage> &image, std::span<const std::uint8_t> pixels,
               Vec2 first, Vec2 last, float opacity = 1);

    /// Compiles the glyph shader and uploads the font atlas on the first call; true when
    /// both succeeded, now or before. A failure is kept: later calls return false at once.
    bool glyphs_ready();
    /// Makes glyphs_ready() false while `forced` is true, without touching the shader.
    void force_glyph_fallback(bool forced) { glyphs_forced_off_ = forced; }
    /// Adds one corner of a glyph triangle at `point` showing atlas texel coordinates `uv`
    /// (0 to 1, from the top left) in `color`, with straight alpha. Flushes the shape batch
    /// first, so the draw order holds. Requires glyphs_ready().
    void glyph_vertex(Vec2 point, Vec2 uv, Color color);
    /// Sets the outline of the glyphs added after this call; flushes pending glyphs when it
    /// changes. `width` in atlas pixels.
    void glyph_outline(Color color, float width);

  private:
    /// One corner in the vertex buffer: a point in clip coordinates and its color.
    struct Vertex {
        float x, y, r, g, b, a;
    };
    /// One corner of a glyph: a point in clip coordinates, its atlas coordinates and color.
    struct GlyphVertex {
        float x, y, u, v, r, g, b, a;
    };

    void flush_shapes();
    void flush_glyphs();

    void bind_image_texture(const std::shared_ptr<const RgbaImage> &image,
                            std::span<const std::uint8_t> pixels);

    /// OpenGL names, zero until made: the shape shader with its vertex array and buffer, and
    /// the image shader with its texture.
    unsigned int program_{}, vao_{}, vbo_{};
    unsigned int image_program_{}, texture_{};
    /// Location of the image shader's `bounds` uniform.
    int image_bounds_{};
    /// Location of the image shader's `opacity` uniform.
    int image_opacity_{};
    /// The image whose pixels the texture holds; expired when that image is gone.
    std::weak_ptr<const RgbaImage> uploaded_image_;
    std::vector<Vertex> vertices_;
    /// The glyph shader with its vertex array and buffer and the atlas texture; zero until
    /// glyphs_ready() made them.
    unsigned int glyph_program_{}, glyph_vao_{}, glyph_vbo_{}, atlas_{};
    /// Locations of the glyph shader's outline uniforms.
    int outline_color_{}, outline_width_{};
    /// Whether glyphs_ready() failed once.
    bool glyphs_failed_{};
    /// Whether force_glyph_fallback() turned the glyphs off.
    bool glyphs_forced_off_{};
    /// The outline of the pending glyphs; width in atlas pixels.
    Color outline_{0, 0, 0, 0};
    float outline_pixels_{};
    std::vector<GlyphVertex> glyph_vertices_;
};
} // namespace kinetra::detail
