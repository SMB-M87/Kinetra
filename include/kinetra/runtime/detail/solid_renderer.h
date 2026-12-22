#pragma once

#include <kinetra/runtime/solids.h>
#include <kinetra/simulation/math3.h>
#include <kinetra/view/mesh.h>

#include <memory>
#include <vector>

namespace kinetra::detail {
class SolidRenderer {
  public:
    SolidRenderer();
    ~SolidRenderer();
    SolidRenderer(const SolidRenderer &) = delete;
    SolidRenderer &operator=(const SolidRenderer &) = delete;

    void begin_scene() { depth_is_clear_ = false; }
    void free_released_meshes();
    void box(Vec2 center, Vec2 half_extents, Rotation rotation, SolidHeight rise, Color color);
    void cylinder(Vec2 center, float radius, SolidHeight rise, Color color);
    void mesh(const std::shared_ptr<const SolidMesh> &mesh, Vec3 place, Vec3 scale, Rotation rotation,
              Color color);
    void prism(const Mesh &mesh, SolidHeight rise, Color color);
    bool pending() const { return pending_; }
    bool drawn_in_scene() const { return depth_is_clear_; }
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
    struct FreeShape {
        std::weak_ptr<const SolidMesh> owner;
        const SolidMesh *mesh;
        Shape shape;
    };

    template <typename Visit> void each_shape(const Visit &visit) {
        visit(boxes_);
        visit(cylinders_);
        for (auto &free : free_shapes_)
            visit(free.shape);
    }
    template <typename Item> std::vector<Item> &queued(Queue<Item> &queue, Color color) {
        pending_ = true;
        return queue.of(color);
    }
    Shape &shape_of(const std::shared_ptr<const SolidMesh> &mesh);
    static void create(Shape &shape, const Mesh &mesh);
    static void destroy(Shape &shape);
    template <typename Item> static void upload(unsigned int buffer, const std::vector<Item> &items);
    void upload_translucent();
    void draw_opaque();
    void draw_translucent();
    static void draw(const Shape &shape, const std::vector<Instance> &instances);
    void draw(const std::vector<LooseVertex> &loose) const;

    unsigned int program_{};
    int scene_{};
    Shape boxes_, cylinders_;
    std::vector<FreeShape> free_shapes_;
    unsigned int loose_vao_{}, loose_vertices_{};
    Queue<LooseVertex> loose_;
    bool depth_is_clear_{}, pending_{};
};
}
