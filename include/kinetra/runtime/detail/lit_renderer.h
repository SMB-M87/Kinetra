#pragma once

#include <kinetra/runtime/lit_scene.h>

#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace kinetra::detail {
class LitRenderer {
  public:
    LitRenderer();
    ~LitRenderer();
    LitRenderer(const LitRenderer &) = delete;
    LitRenderer &operator=(const LitRenderer &) = delete;

    void begin_frame();
    void prepare(const LitScene &scene, const EyeCamera &eye);
    void draw();

  private:
    struct Vertex {
        Vec3 position, normal;
        float open;
        Color color;
    };
    struct Instance {
        Color tint;
        Quaternion turn;
        Vec3 place;
        float sky;
    };
    struct Shape {
        unsigned int vao{}, vertices{}, indices{};
        int index_count{};
    };
    struct FixedSet {
        std::vector<LitPiece> pieces;
        Shape shape;
        bool drawn;
    };
    struct MovingShape {
        std::weak_ptr<const LitMesh> owner;
        const LitMesh *mesh;
        Shape shape;
        unsigned int opaque_instances, translucent_instances;
        std::vector<Instance> opaque, translucent;
    };

    static void append(const LitPiece &piece, std::vector<Vertex> &vertices,
                       std::vector<std::uint32_t> &indices);
    static Shape created(std::span<const Vertex> vertices, std::span<const std::uint32_t> indices);
    static void destroy(Shape &shape);
    static void destroy(MovingShape &moving);
    static void upload(unsigned int buffer, const std::vector<Instance> &instances);
    static void draw(const MovingShape &moving, unsigned int buffer, const std::vector<Instance> &instances);
    void keep_fixed(std::vector<LitPiece> pieces);
    MovingShape &moving_shape(const std::shared_ptr<const LitMesh> &mesh);
    void queue(const LitPiece &piece);
    void draw_translucent() const;

    unsigned int program_{}, sky_program_{}, sky_vao_{}, air_{};
    std::vector<FixedSet> fixed_sets_;
    std::vector<MovingShape> moving_shapes_;
    const Shape *fixed_{};
};
}
