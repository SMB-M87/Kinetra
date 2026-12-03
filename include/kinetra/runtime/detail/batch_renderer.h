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
/// Needs the Runtime's OpenGL 3.3 context current, with the window as the draw framebuffer,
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
    /// Adds one corner of a triangle to the batch: every three calls make a triangle. With
    /// straight alpha.
    void vertex(Vec2 point, Color color);
    /// Uploads and draws the batch, then empties it; does nothing for an empty batch.
    void flush();
    /// Draws `image` in the rectangle from `first`, where its top left texel goes, to `last`,
    /// over the shapes added before it: binds its texture, flushes the batch, then draws.
    /// `pixels` are the image's premultiplied bytes, uploaded only when `image` is not the
    /// image of the last upload, which is not kept alive. The image shader is compiled on
    /// the first call. Throws std::invalid_argument for dimensions above the context's
    /// texture limit, and std::runtime_error when the shader or the upload fails or an OpenGL
    /// error was pending before the upload; that pending error and the size limit leave the
    /// last upload usable.
    void image(const std::shared_ptr<const RgbaImage> &image, std::span<const std::uint8_t> pixels,
               Vec2 first, Vec2 last);

  private:
    /// One corner in the vertex buffer: a point in clip coordinates and its color.
    struct Vertex {
        float x, y, r, g, b, a;
    };

    void bind_image_texture(const std::shared_ptr<const RgbaImage> &image,
                            std::span<const std::uint8_t> pixels);

    /// OpenGL names, zero until made: the shape shader with its vertex array and buffer, and
    /// the image shader with its texture.
    unsigned int program_{}, vao_{}, vbo_{};
    unsigned int image_program_{}, texture_{};
    /// Location of the image shader's `bounds` uniform.
    int image_bounds_{};
    /// The image whose pixels the texture holds; expired when that image is gone.
    std::weak_ptr<const RgbaImage> uploaded_image_;
    std::vector<Vertex> vertices_;
};
} // namespace kinetra::detail
