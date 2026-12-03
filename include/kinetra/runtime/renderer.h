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

/// The drawing of one Runtime, reached through Runtime::renderer(): filled shapes and images
/// in world coordinates, which go through the Runtime's `camera` as it is at the call. Call
/// between the Runtime's begin() and end(). Shapes fill a batch, which an image or end()
/// flushes, so everything is drawn in call order.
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
    /// Straight line of `width` world units.
    void line(Vec2 from, Vec2 to, float width, Color color);
    /// Draws `image` in a world-space rectangle starting at `top_left`, with positive `size`.
    /// The renderer reuses the last upload without keeping the CPU image alive. Throws
    /// std::invalid_argument for a null image, invalid bounds or dimensions exceeding the
    /// context's texture limit, and std::runtime_error if the image shader or texture cannot
    /// be prepared.
    void image(const std::shared_ptr<const RgbaImage> &image, Vec2 top_left, Vec2 size);

  private:
    friend class Runtime;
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
};
} // namespace kinetra
