#pragma once

#include <kinetra/runtime/detail/scene_target.h>
#include <kinetra/runtime/renderer.h>
#include <kinetra/simulation/math.h>
#include <kinetra/simulation/math3.h>
#include <kinetra/view/input.h>

#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <vector>

namespace kinetra {
class EyeCamera;
struct LitScene;
}

namespace kinetra::detail {
class LitRenderer;
class SolidRenderer;

class BatchRenderer {
  public:
    explicit BatchRenderer(Log &log);
    ~BatchRenderer();
    BatchRenderer(const BatchRenderer &) = delete;
    BatchRenderer &operator=(const BatchRenderer &) = delete;

    void begin(int width, int height, Color background);
    void begin_inset(int x, int y, int width, int height, Color background, float opacity = 1);
    void end_inset(int width, int height);
    void vertex(Vec2 point, Color color);
    void begin_scene(const Mat4 &matrix, const Mat4 &on_tops, bool smooth);
    void end_scene();
    void free_released_meshes();
    void lit_scene(const LitScene &scene, const EyeCamera &eye, bool smooth, float opacity);
    bool shadows_available() const;
    void scene_vertex(Vec3 point, Color color, BehindSolids behind);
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

    struct SceneVertex {
        Vec3 point;
        Color color;
    };
    struct Scene {
        Mat4 matrix, on_tops;
    };
    struct Window {
        int x, y, width, height;
        bool inset;
    };

    void draw_in(const Window &window);
    void flush_shapes();
    void flush_scene_shapes();
    void flush_solids();
    void flush_glyphs();

    void bind_image_texture(const std::shared_ptr<const RgbaImage> &image,
                            std::span<const std::uint8_t> pixels);

    unsigned int program_{}, vao_{}, vbo_{};
    unsigned int scene_program_{}, scene_vao_{}, scene_vbo_{};
    int scene_matrix_{};
    std::optional<Scene> scene_;
    Log &log_;
    Window window_{};
    SceneTarget scene_target_, smaller_target_;
    std::vector<SceneVertex> scene_vertices_;
    BehindSolids behind_solids_{BehindSolids::shown};
    std::unique_ptr<SolidRenderer> solids_;
    std::unique_ptr<LitRenderer> lit_;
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
