#pragma once

#include <kinetra/runtime/renderer.h>
#include <kinetra/simulation/math.h>
#include <kinetra/simulation/math3.h>
#include <kinetra/view/input.h>

#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <vector>

namespace kinetra::detail {
class SolidRenderer;

class BatchRenderer {
  public:
    BatchRenderer();
    ~BatchRenderer();
    BatchRenderer(const BatchRenderer &) = delete;
    BatchRenderer &operator=(const BatchRenderer &) = delete;

    void begin(int width, int height, Color background);
    void begin_inset(int x, int y, int width, int height, Color background, float opacity = 1);
    void end_inset(int width, int height);
    void vertex(Vec2 point, Color color);
    void begin_scene(const Mat4 &matrix);
    void end_scene();
    void free_released_meshes();
    void floor_vertex(Vec2 world, Color color);
    SolidRenderer &solids();
    void flush();
    void image(const std::shared_ptr<const RgbaImage> &image, std::span<const std::uint8_t> pixels,
               Vec2 first, Vec2 last, float opacity = 1);

    bool glyphs_ready();
    void force_glyph_fallback(bool forced) { glyphs_forced_off_ = forced; }
    void glyph_vertex(Vec2 point, Vec2 uv, Color color);
    void glyph_outline(Color color, float width);

  private:
    struct Vertex {
        float x, y, r, g, b, a;
    };
    struct GlyphVertex {
        float x, y, u, v, r, g, b, a;
    };

    void flush_shapes();
    void flush_solids();
    void flush_glyphs();

    void bind_image_texture(const std::shared_ptr<const RgbaImage> &image,
                            std::span<const std::uint8_t> pixels);

    unsigned int program_{}, vao_{}, vbo_{};
    unsigned int floor_program_{};
    int floor_scene_{};
    std::optional<Mat4> scene_;
    std::unique_ptr<SolidRenderer> solids_;
    unsigned int image_program_{}, texture_{};
    int image_bounds_{};
    int image_opacity_{};
    std::weak_ptr<const RgbaImage> uploaded_image_;
    std::vector<Vertex> vertices_;
    unsigned int glyph_program_{}, glyph_vao_{}, glyph_vbo_{}, atlas_{};
    int outline_color_{}, outline_width_{};
    bool glyphs_failed_{};
    bool glyphs_forced_off_{};
    Color outline_{0, 0, 0, 0};
    float outline_pixels_{};
    std::vector<GlyphVertex> glyph_vertices_;
};
}
