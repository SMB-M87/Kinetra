#pragma once

#include <kinetra/simulation/math3.h>
#include <kinetra/simulation/quaternion.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <variant>
#include <vector>

namespace kinetra {

enum class SurfaceKind {
    face,
    smooth,
    edge,
};

struct SurfacePoint {
    float distance{};
    Vec3 normal{};
    SurfaceKind kind{SurfaceKind::face};
    constexpr Vec3 on_surface(Vec3 query) const { return query - normal * distance; }
};

class Block {
  public:
    static constexpr std::size_t corner_capacity = 8;
    static constexpr std::size_t face_capacity = 2 * corner_capacity - 4;
    struct Face {
        Vec3 normal{};
        std::array<std::uint8_t, corner_capacity> loop{};
        std::uint8_t count{};
        std::span<const std::uint8_t> corners() const { return {loop.data(), count}; }
    };
    struct CornerPair {
        std::size_t start{}, end{};
    };

    explicit Block(std::span<const Vec3> corners, std::span<const CornerPair> slide_edges = {});

    std::span<const Vec3> corners() const { return {corners_.data(), corner_count_}; }
    std::span<const Face> faces() const { return {faces_.data(), face_count_}; }
    std::span<const CornerPair> slide_edges() const { return slide_edges_; }

  private:
    std::array<Vec3, corner_capacity> corners_{};
    std::array<Face, face_capacity> faces_{};
    std::size_t corner_count_{}, face_count_{};
    std::vector<CornerPair> slide_edges_;
};

Block box_block(Vec3 half_extents);

struct BasinSize {
    Vec2 flat_half_extents{};
    float radius{};
    Vec2 slab_half_extents{};
    float slab_depth{};
};

class Basin {
  public:
    explicit Basin(const BasinSize &size);
    const BasinSize &size() const { return size_; }

  private:
    BasinSize size_;
};

struct CurveSize {
    float radius{};
    float height{};
    float width{};
    float arc{};
};

float arc_to_height(float radius, float height);

class Curve {
  public:
    explicit Curve(const CurveSize &size);
    const CurveSize &size() const { return size_; }
    float foot() const { return foot_; }
    float run() const { return run_; }

  private:
    CurveSize size_;
    float foot_{}, run_{};
};

struct TubeSize {
    float radius{};
    float length{};
    float bend{};
};

class Tube {
  public:
    explicit Tube(const TubeSize &size);
    const TubeSize &size() const { return size_; }
    bool closed() const { return closed_; }

  private:
    TubeSize size_;
    bool closed_{};
};

struct FieldGrid {
    std::vector<float> x{}, y{};
    float bottom{};
};

std::vector<float> even_lines(std::size_t count, float spacing);

class Field {
  public:
    Field(FieldGrid grid, std::vector<float> heights);
    const FieldGrid &grid() const { return grid_; }
    std::span<const float> heights() const { return heights_; }
    Vec3 corner(std::size_t column, std::size_t row) const;
    Aabb bounds() const;
    float height_at(Vec2 local) const;

  private:
    FieldGrid grid_;
    std::vector<float> heights_;
};

using SolidShape = std::variant<Block, Basin, Curve, Tube, Field>;

class Solid {
  public:
    explicit Solid(SolidShape shape, const Pose &pose = {});
    const SolidShape &shape() const { return shape_; }
    const Pose &pose() const { return pose_; }

  private:
    SolidShape shape_;
    Pose pose_;
};

Solid tube_between(Vec3 start, Vec3 end, float radius);

SurfacePoint nearest_surface(const Solid &solid, Vec3 point);

struct SlideEdge {
    float length{};
    float radius{};
    bool closed{};
};

struct SlideEdgePoint {
    Vec3 point{};
    Vec3 direction{};
};

struct NearestSlideEdge {
    std::size_t edge{};
    float along{};
    float distance{};
    SlideEdgePoint at{};
};

std::size_t slide_edge_count(const Solid &solid);
SlideEdge slide_edge(const Solid &solid, std::size_t edge);
SlideEdgePoint slide_edge_at(const Solid &solid, std::size_t edge, float along);
std::optional<NearestSlideEdge> nearest_slide_edge(const Solid &solid, Vec3 point);

}
