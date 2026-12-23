#pragma once

#include <kinetra/simulation/math.h>
#include <kinetra/view/camera.h>
#include <kinetra/view/input.h>

#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace kinetra {
class SceneCamera;
namespace detail {
class BatchRenderer;
class MuralTextures;
}

class RgbaImage {
  public:
    RgbaImage(int width, int height, std::span<const std::uint8_t> pixels);
    RgbaImage(const RgbaImage &) = delete;
    RgbaImage &operator=(const RgbaImage &) = delete;
    int width() const { return width_; }
    int height() const { return height_; }

  private:
    friend class Renderer;
    friend class detail::MuralTextures;
    int width_, height_;
    std::vector<std::uint8_t> pixels_;
};

enum class BehindSolids {
    shown,
    hidden,
};

struct GlyphQuad {
    Vec2 top_left, bottom_right;
    Vec2 atlas_top_left, atlas_bottom_right;
};

struct GlyphOutline {
    Color color{0, 0, 0, 0};
    float width{0};
};

class Renderer {
  public:
    Renderer(const Renderer &) = delete;
    Renderer &operator=(const Renderer &) = delete;

    void circle(Vec2 center, float radius, Color color);
    void ellipse(Vec2 center, Vec2 radii, float angle, Color color);
    void ellipse_outline(Vec2 center, Vec2 radii, float angle, float width, Color color);
    void box(Vec2 center, Vec2 half_extents, float angle, Color color);
    void polygon(std::span<const Vec2> vertices, Color color);
    void faded_polygon(std::span<const Vec2> inner, std::span<const Vec2> outer, Color color);
    void line(Vec2 from, Vec2 to, float width, Color color);
    void image(const std::shared_ptr<const RgbaImage> &image, Vec2 top_left, Vec2 size);
    bool text_available();
    void force_text_fallback(bool forced);
    bool shadows_available() const;
    void glyphs(std::span<const GlyphQuad> quads, Color color, GlyphOutline outline = {});
    float opacity() const { return opacity_; }
    void smooth_edges(bool smooth) { smooth_edges_ = smooth; }
    bool smooth_edges() const { return smooth_edges_; }
    bool in_scene() const { return scene_ != nullptr; }
    void require_screen(const char *drawn) const;

  private:
    friend class Runtime;
    friend class ScopedOpacity;
    friend class SceneScope;
    friend class RaisedScope;
    friend class Solids;
    Renderer(detail::BatchRenderer &batch, const Camera2D &camera) : batch_(batch), camera_(camera) {}

    const Camera2D &camera() const;
    bool draws_on_floor() const;
    void ring(Vec2 center, float radius, float width, std::span<const Vec2> directions, Color color);
    Vec2 clip_point(Vec2 world) const;
    void triangle(Vec2 a, Vec2 b, Vec2 c, Color color);
    void triangle(Vec2 a, Vec2 b, Vec2 c, Color ca, Color cb, Color cc);

    detail::BatchRenderer &batch_;
    const Camera2D &camera_;
    const SceneCamera *scene_{};
    float raised_to_{};
    BehindSolids behind_solids_{BehindSolids::shown};
    float drawable_scale_{1};
    float opacity_{1};
    bool smooth_edges_{true};
};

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
}
