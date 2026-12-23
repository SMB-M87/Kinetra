#pragma once

#include <kinetra/runtime/detail/mural_textures.h>
#include <kinetra/runtime/detail/shadow_map.h>
#include <kinetra/runtime/lit_scene.h>

#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace kinetra {
class Log;
}

namespace kinetra::detail {
class LitRenderer {
  public:
    explicit LitRenderer(Log &log);
    ~LitRenderer();
    LitRenderer(const LitRenderer &) = delete;
    LitRenderer &operator=(const LitRenderer &) = delete;

    void begin_frame();
    void prepare(const LitScene &scene, const EyeCamera &eye);
    void draw();
    bool shadows_available() const { return !shadows_refused_; }

  private:
    struct Grain {
        static constexpr float given = 0, in_world = 1, along_piece = 2;
    };
    struct Kind {
        float material{}, mural_depth{}, grain{};
    };
    struct Vertex {
        Vec3 position, normal;
        float open;
        Color color;
        Vec3 grain;
        Vec4 painted;
        Vec4 part;
        Kind kind;
    };
    struct Instance {
        Color tint;
        Quaternion turn;
        Vec3 place;
        float sky;
        Vec4 part;
        Kind kind;
        Vec4 across, up, ahead;
    };
    struct Projection {
        Vec4 across, up, ahead, part;
        float depth;
    };
    struct Shape {
        unsigned int vao{}, vertices{}, indices{};
        int index_count{};
    };
    struct Extent {
        Vec3 low, high;
    };
    struct FixedSet {
        std::vector<LitPiece> pieces;
        std::vector<Extent> extents;
        Shape shape;
        bool drawn;
        std::unique_ptr<ShadowMap> shadow{};
    };
    struct MovingShape {
        std::weak_ptr<const LitMesh> owner;
        const LitMesh *mesh;
        Vec3 center;
        float radius;
        Shape shape;
        unsigned int opaque_instances, translucent_instances;
        std::vector<Instance> opaque, translucent;
    };

    static Projection projection(const Surface &surface);
    static Extent extent(std::span<const Vertex> vertices);
    static void append(const LitPiece &piece, std::vector<Vertex> &vertices,
                       std::vector<std::uint32_t> &indices);
    static Shape created(std::span<const Vertex> vertices, std::span<const std::uint32_t> indices);
    static void destroy(Shape &shape);
    static void destroy(MovingShape &moving);
    static void upload(unsigned int buffer, const std::vector<Instance> &instances);
    static void draw(const MovingShape &moving, unsigned int buffer, const std::vector<Instance> &instances);
    void keep_fixed(std::vector<LitPiece> pieces);
    MovingShape &moving_shape(const std::shared_ptr<const LitMesh> &mesh);
    void queue(const LitPiece &piece, bool fixed);
    void draw_fixed() const;
    void draw_moving() const;
    void cast_moving() const;
    void draw_translucent(unsigned int program) const;
    void cast_shadows(const LitScene &scene, Vec3 eye);
    void take_unused_map(FixedSet &set, const ShadowView &view);
    static void keep_map(std::unique_ptr<ShadowMap> &map, int pixels);
    void show_parts(const ShadowParts &parts) const;
    void open_map(ShadowMap &map, const ShadowParts &parts) const;
    void make_shadow_programs();
    int drawable_pixels(int asked) const;
    static void bind_shadows(const ShadowMap *fixed, const ShadowMap *moving, unsigned int parts);

    unsigned int program_{}, sky_program_{}, sky_vao_{}, air_{}, parts_{};
    std::vector<FixedSet> fixed_sets_;
    std::vector<MovingShape> moving_shapes_;
    FixedSet *fixed_{};
    Log &log_;
    unsigned int shadowed_program_{}, caster_program_{};
    int ball_{}, most_pixels_{};
    std::unique_ptr<ShadowMap> moving_shadow_;
    const ShadowMap *fixed_map_{}, *moving_map_{};
    std::vector<CasterGroups> groups_, groups_before_;
    bool shadows_refused_{};
    MuralTextures murals_;
    unsigned int mural_image_{};
};
}
