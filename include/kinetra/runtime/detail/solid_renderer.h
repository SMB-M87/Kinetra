#pragma once

#include <kinetra/runtime/solids.h>
#include <kinetra/simulation/math3.h>
#include <kinetra/view/mesh.h>

#include <vector>

namespace kinetra::detail {
class SolidRenderer {
  public:
    SolidRenderer();
    ~SolidRenderer();
    SolidRenderer(const SolidRenderer &) = delete;
    SolidRenderer &operator=(const SolidRenderer &) = delete;

    void begin_scene() { depth_is_clear_ = false; }
    void box(Vec2 center, Vec2 half_extents, Rotation rotation, SolidHeight rise, Color color);
    void cylinder(Vec2 center, float radius, SolidHeight rise, Color color);
    void prism(const Mesh &mesh, SolidHeight rise, Color color);
    bool pending() const;
    void flush(const Mat4 &matrix);

  private:
    struct Instance {
        Vec2 center;
        float cosine, sine;
        Vec2 half_extents;
        SolidHeight rise;
        Color color;
    };
    struct LooseVertex {
        Vec3 position, normal;
        Color color;
    };
    template <typename Item> struct Queue {
        std::vector<Item> opaque, translucent;
        std::vector<Item> &of(Color color) { return color.a < 1 ? translucent : opaque; }
        bool empty() const { return opaque.empty() && translucent.empty(); }
        void clear() {
            opaque.clear();
            translucent.clear();
        }
    };
    struct Shape {
        unsigned int vao{}, vertices{}, indices{}, instances{};
        int index_count{};
        Queue<Instance> queue;
    };

    static void create(Shape &shape, const Mesh &mesh);
    static void destroy(Shape &shape);
    template <typename Item> static void upload(unsigned int buffer, const std::vector<Item> &items);
    void upload_translucent() const;
    void draw_opaque() const;
    void draw_translucent() const;
    static void draw(const Shape &shape, const std::vector<Instance> &instances);
    void draw(const std::vector<LooseVertex> &loose) const;

    unsigned int program_{};
    int scene_{};
    Shape boxes_, cylinders_;
    unsigned int loose_vao_{}, loose_vertices_{};
    Queue<LooseVertex> loose_;
    bool depth_is_clear_{};
};
}
