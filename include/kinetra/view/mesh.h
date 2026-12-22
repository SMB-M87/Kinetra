#pragma once

#include <kinetra/simulation/math3.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numbers>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace kinetra {

struct MeshVertex {
    Vec3 position, normal;
};

struct Mesh {
    std::vector<MeshVertex> vertices;
    std::vector<std::uint16_t> indices;
};

namespace detail {
enum class SideShading {
    faceted,
    smooth,
};

inline constexpr std::size_t vertices_per_point = 6;

inline void require_indexable(std::span<const Vec2> outline) {
    if (outline.size() > std::numeric_limits<std::uint16_t>::max() / vertices_per_point)
        throw std::invalid_argument("A mesh outline has too many points for 16-bit indices");
}

inline void require_prism_points(std::span<const Vec2> outline) {
    if (outline.size() < 3)
        throw std::invalid_argument("A prism needs at least three points");
    require_indexable(outline);
    for (const auto point : outline)
        if (!finite(point))
            throw std::invalid_argument("A prism needs finite points");
}

inline int strictly_convex_winding(std::span<const Vec2> outline) {
    require_prism_points(outline);
    const int winding = orient2d(outline[0], outline[1], outline[2]);
    for (std::size_t i = 0; i < outline.size(); ++i) {
        const std::size_t next = (i + 1) % outline.size();
        for (std::size_t j = 0; j < outline.size(); ++j)
            if (j != i && j != next &&
                (winding == 0 || orient2d(outline[i], outline[next], outline[j]) != winding))
                throw std::invalid_argument("A prism needs a strictly convex outline");
    }
    return winding;
}

inline int convex_winding_within_rounding(std::span<const Vec2> outline) {
    require_prism_points(outline);
    struct Point {
        double x, y;
    };
    const auto side = [&](std::size_t from, std::size_t to) {
        return Point{double(outline[to].x) - outline[from].x, double(outline[to].y) - outline[from].y};
    };
    const auto length = [](Point p) { return std::abs(p.x) + std::abs(p.y); };
    double doubled_area = 0, farthest = 0;
    for (std::size_t i = 0; i < outline.size(); ++i) {
        const Point a = side(0, i), b = side(0, (i + 1) % outline.size());
        doubled_area += a.x * b.y - a.y * b.x;
        farthest = std::max({farthest, std::abs(double(outline[i].x)), std::abs(double(outline[i].y))});
    }
    const int winding = doubled_area < 0 ? -1 : 1;
    constexpr double rounding_steps = 2;
    const double rounding = rounding_steps * double(std::numeric_limits<float>::epsilon()) * farthest;
    const auto dented = [&](std::size_t a, std::size_t b, std::size_t c) {
        const Point ab = side(a, b), ac = side(a, c), bc = side(b, c);
        const double undecided = rounding * (length(ab) + length(ac) + length(bc)) + 6 * rounding * rounding;
        return winding * (ab.x * ac.y - ab.y * ac.x) < -undecided;
    };
    for (std::size_t i = 0; i < outline.size(); ++i)
        for (std::size_t j = 0; j < outline.size(); ++j)
            if (dented(i, (i + 1) % outline.size(), j) || (i < j && dented(0, i, j)))
                throw std::invalid_argument("A prism needs a convex outline");
    return winding;
}

inline Mesh extruded(std::span<const Vec2> outline, SideShading shading) {
    require_indexable(outline);
    Mesh mesh;
    mesh.vertices.reserve(outline.size() * vertices_per_point);
    mesh.indices.reserve((outline.size() * 4 - 4) * 3);
    const auto add = [&](Vec2 point, float height, Vec3 normal) {
        mesh.vertices.push_back({at_height(point, height), normal});
        return static_cast<std::uint16_t>(mesh.vertices.size() - 1);
    };
    const auto triangle = [&](std::size_t a, std::size_t b, std::size_t c) {
        for (const auto index : {a, b, c})
            mesh.indices.push_back(static_cast<std::uint16_t>(index));
    };
    for (const auto point : outline)
        add(point, 1, {0, 0, 1});
    for (const auto point : outline)
        add(point, 0, {0, 0, -1});
    for (std::size_t i = 1; i + 1 < outline.size(); ++i) {
        triangle(0, i, i + 1);
        triangle(outline.size(), outline.size() + i + 1, outline.size() + i);
    }
    for (std::size_t i = 0; i < outline.size(); ++i) {
        const Vec2 start = outline[i], end = outline[(i + 1) % outline.size()];
        const Vec2 face = normalized(-perpendicular(end - start));
        const Vec3 start_normal = at_height(shading == SideShading::smooth ? normalized(start) : face, 0);
        const Vec3 end_normal = at_height(shading == SideShading::smooth ? normalized(end) : face, 0);
        const auto low_start = add(start, 0, start_normal), low_end = add(end, 0, end_normal);
        const auto high_end = add(end, 1, end_normal), high_start = add(start, 1, start_normal);
        triangle(low_start, low_end, high_end);
        triangle(low_start, high_end, high_start);
    }
    return mesh;
}

inline std::vector<Vec2> circle_points(std::size_t segments) {
    std::vector<Vec2> circle;
    circle.reserve(segments);
    for (std::size_t i = 0; i < segments; ++i)
        circle.push_back(unit_vector(2 * std::numbers::pi_v<float> * static_cast<float>(i) /
                                     static_cast<float>(segments)));
    return circle;
}

inline Mesh prism(std::span<const Vec2> outline, int winding) {
    if (winding > 0)
        return extruded(outline, SideShading::faceted);
    const std::vector<Vec2> reversed(outline.rbegin(), outline.rend());
    return extruded(reversed, SideShading::faceted);
}
}

inline Mesh box_mesh() {
    constexpr std::array<Vec2, 4> corners{Vec2{-1, -1}, Vec2{1, -1}, Vec2{1, 1}, Vec2{-1, 1}};
    return detail::extruded(corners, detail::SideShading::faceted);
}

inline constexpr std::size_t default_cylinder_segments = 32;

inline Mesh cylinder_mesh(std::size_t segments = default_cylinder_segments) {
    constexpr std::size_t most_segments = 4096;
    if (segments < 3 || segments > most_segments)
        throw std::invalid_argument("A cylinder mesh needs 3 to 4096 segments");
    return detail::extruded(detail::circle_points(segments), detail::SideShading::smooth);
}

inline constexpr std::size_t default_sphere_segments = 32;

inline Mesh sphere_mesh(std::size_t segments = default_sphere_segments) {
    constexpr std::size_t most_segments = 256;
    if (segments < 3 || segments > most_segments)
        throw std::invalid_argument("A sphere mesh needs 3 to 256 segments");
    const std::size_t bands = 2 * ((segments + 2) / 4), rings = bands - 1;
    const std::vector<Vec2> circle = detail::circle_points(segments);
    Mesh mesh;
    mesh.vertices.reserve(rings * segments + 2);
    mesh.indices.reserve(rings * segments * 6);
    const auto add = [&](Vec3 direction) {
        mesh.vertices.push_back({{direction.x, direction.y, (1 + direction.z) / 2},
                                 normalized({direction.x, direction.y, 2 * direction.z})});
    };
    add({0, 0, 1});
    for (std::size_t ring = 1; ring <= rings; ++ring) {
        const Vec2 down =
            unit_vector(std::numbers::pi_v<float> * static_cast<float>(ring) / static_cast<float>(bands));
        for (const Vec2 point : circle)
            add(at_height(point * down.y, down.x));
    }
    add({0, 0, -1});
    const auto triangle = [&](std::size_t a, std::size_t b, std::size_t c) {
        for (const auto index : {a, b, c})
            mesh.indices.push_back(static_cast<std::uint16_t>(index));
    };
    const std::size_t top = 0, bottom = mesh.vertices.size() - 1, last_ring = 1 + (rings - 1) * segments;
    for (std::size_t i = 0; i < segments; ++i) {
        const std::size_t next = (i + 1) % segments;
        triangle(top, 1 + i, 1 + next);
        for (std::size_t upper = 1; upper < last_ring; upper += segments) {
            const std::size_t lower = upper + segments;
            triangle(lower + i, lower + next, upper + next);
            triangle(lower + i, upper + next, upper + i);
        }
        triangle(bottom, last_ring + next, last_ring + i);
    }
    return mesh;
}

inline Mesh prism_mesh(std::span<const Vec2> outline) {
    return detail::prism(outline, detail::strictly_convex_winding(outline));
}

struct RingPart {
    float start{};
    float share{1};
};

namespace detail {
inline void require_ring(Vec2 center, float radius, float width, RingPart part) {
    if (!finite(center) || !std::isfinite(radius) || radius < 0 || !std::isfinite(width) || width < 0 ||
        !std::isfinite(part.start) || !std::isfinite(part.share))
        throw std::invalid_argument(
            "A ring needs a finite place, a finite radius and width of 0 or more, and a finite part");
}

inline bool whole(RingPart part) {
    return std::abs(part.share) >= 1;
}

inline std::vector<Vec2> ring_directions(RingPart part) {
    constexpr float whole_segments = 64;
    constexpr float full_turn = 2 * std::numbers::pi_v<float>;
    const float share = std::clamp(part.share, -1.f, 1.f);
    const auto segments = static_cast<std::size_t>(std::ceil(std::abs(share) * whole_segments));
    std::vector<Vec2> directions;
    if (segments == 0)
        return directions;
    directions.reserve(segments + 1);
    const float step = std::copysign(full_turn / whole_segments, share);
    for (std::size_t i = 0; i < segments; ++i)
        directions.push_back(unit_vector(part.start + step * static_cast<float>(i)));
    directions.push_back(whole(part) ? directions.front() : unit_vector(part.start + share * full_turn));
    if (share < 0)
        std::ranges::reverse(directions);
    return directions;
}
}

inline Mesh ring_mesh(Vec2 center, float radius, float width, RingPart part = {}) {
    detail::require_ring(center, radius, width, part);
    const std::vector<Vec2> directions = detail::ring_directions(part);
    const float inner = std::max(0.f, radius - width / 2), outer = radius + width / 2;
    Mesh mesh;
    const auto quad = [&](const std::array<MeshVertex, 4> &corners) {
        const std::size_t first = mesh.vertices.size();
        mesh.vertices.insert(mesh.vertices.end(), corners.begin(), corners.end());
        for (const std::size_t corner : {0u, 1u, 2u, 0u, 2u, 3u})
            mesh.indices.push_back(static_cast<std::uint16_t>(first + corner));
    };
    const auto end = [&](Vec2 direction, float from, float to, Vec2 facing) {
        const Vec2 a = center + direction * from, b = center + direction * to;
        const Vec3 normal = at_height(facing, 0);
        quad({{{at_height(a, 0), normal},
               {at_height(b, 0), normal},
               {at_height(b, 1), normal},
               {at_height(a, 1), normal}}});
    };
    for (std::size_t i = 1; i < directions.size(); ++i) {
        const Vec2 from = directions[i - 1], to = directions[i];
        const Vec2 a = center + from * inner, b = center + from * outer;
        const Vec2 c = center + to * outer, d = center + to * inner;
        const Vec3 up{0, 0, 1}, out_from = at_height(from, 0), out_to = at_height(to, 0);
        quad({{{at_height(a, 1), up}, {at_height(b, 1), up}, {at_height(c, 1), up}, {at_height(d, 1), up}}});
        quad({{{at_height(d, 0), -up},
               {at_height(c, 0), -up},
               {at_height(b, 0), -up},
               {at_height(a, 0), -up}}});
        quad({{{at_height(b, 0), out_from},
               {at_height(c, 0), out_to},
               {at_height(c, 1), out_to},
               {at_height(b, 1), out_from}}});
        quad({{{at_height(d, 0), -out_to},
               {at_height(a, 0), -out_from},
               {at_height(a, 1), -out_from},
               {at_height(d, 1), -out_to}}});
    }
    if (!directions.empty() && !detail::whole(part)) {
        end(directions.front(), inner, outer, -perpendicular(directions.front()));
        end(directions.back(), outer, inner, perpendicular(directions.back()));
    }
    return mesh;
}

class SolidMesh {
  public:
    static constexpr std::size_t most_vertices = std::numeric_limits<std::uint16_t>::max();

    explicit SolidMesh(Mesh mesh) : mesh_(std::move(mesh)) {
        require_triangles();
        for (auto &vertex : mesh_.vertices)
            vertex.normal = checked_normal(vertex);
        require_outward_faces();
        require_closed();
        low_ = high_ = position(0);
        for (std::size_t i = 1; i < mesh_.indices.size(); ++i) {
            const Vec3 p = position(i);
            low_ = {std::min(low_.x, p.x), std::min(low_.y, p.y), std::min(low_.z, p.z)};
            high_ = {std::max(high_.x, p.x), std::max(high_.y, p.y), std::max(high_.z, p.z)};
        }
    }
    SolidMesh(const SolidMesh &) = default;
    SolidMesh &operator=(const SolidMesh &) = delete;

    const Mesh &mesh() const { return mesh_; }
    Vec3 low() const { return low_; }
    Vec3 high() const { return high_; }

  private:
    struct Exact {
        double x, y, z;
    };
    static double dot(Exact a, Exact b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
    static Exact cross(Exact a, Exact b) {
        return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
    }
    static double length(Exact a) { return std::sqrt(dot(a, a)); }
    static Exact between(Vec3 from, Vec3 to) {
        return {double(to.x) - from.x, double(to.y) - from.y, double(to.z) - from.z};
    }
    static Vec3 checked_normal(const MeshVertex &vertex) {
        if (!finite(vertex.position) || !finite(vertex.normal))
            throw std::invalid_argument("A solid mesh needs finite positions and normals");
        const Vec3 normal = vertex.normal;
        const float largest = std::max({std::abs(normal.x), std::abs(normal.y), std::abs(normal.z)});
        if (!(largest > 0))
            throw std::invalid_argument("A solid mesh needs normals with a direction");
        return normalized(normal / largest);
    }
    void require_triangles() const {
        if (mesh_.vertices.size() > most_vertices)
            throw std::invalid_argument("A solid mesh has too many vertices for 16-bit indices");
        if (mesh_.indices.empty() || mesh_.indices.size() % 3 != 0)
            throw std::invalid_argument("A solid mesh needs three indices for each triangle");
        for (const auto index : mesh_.indices)
            if (index >= mesh_.vertices.size())
                throw std::invalid_argument("A solid mesh has an index without a vertex");
    }
    static bool flat_within_rounding(Vec3 a, Vec3 b, Vec3 c, Exact face) {
        constexpr double rounding_steps = 4;
        constexpr Vec3 origin{};
        const double farthest =
            std::max({length(between(origin, a)), length(between(origin, b)), length(between(origin, c))});
        const double rounding = rounding_steps * double(std::numeric_limits<float>::epsilon()) * farthest;
        const double around = length(between(a, b)) + length(between(b, c)) + length(between(c, a));
        return length(face) <= rounding * (around + 3 * rounding);
    }
    void require_outward_faces() const {
        const Vec3 origin = mesh_.vertices[mesh_.indices.front()].position;
        double volume = 0;
        for (std::size_t i = 0; i < mesh_.indices.size(); i += 3) {
            const Vec3 a = position(i), b = position(i + 1), c = position(i + 2);
            const Exact face = cross(between(a, b), between(a, c));
            volume += dot(between(origin, a), face);
            if (!flat_within_rounding(a, b, c, face))
                for (std::size_t corner = i; corner < i + 3; ++corner) {
                    const Vec3 normal = mesh_.vertices[mesh_.indices[corner]].normal;
                    if (!(dot(face, {normal.x, normal.y, normal.z}) > 0))
                        throw std::invalid_argument("A solid mesh needs triangles that run counterclockwise "
                                                    "seen from the side their normals point to");
                }
        }
        if (!(volume > 0))
            throw std::invalid_argument("A solid mesh is inside out or encloses nothing");
    }
    void require_closed() const {
        using Point = std::array<float, 3>;
        std::map<std::pair<Point, Point>, int> open_edges;
        const auto point = [&](std::size_t i) {
            const Vec3 p = position(i);
            return Point{p.x, p.y, p.z};
        };
        for (std::size_t i = 0; i < mesh_.indices.size(); ++i) {
            const Point from = point(i), to = point(i % 3 == 2 ? i - 2 : i + 1);
            if (from < to)
                ++open_edges[{from, to}];
            else if (to < from)
                --open_edges[{to, from}];
        }
        for (const auto &[edge, count] : open_edges)
            if (count != 0)
                throw std::invalid_argument("A solid mesh needs a closed surface: an edge has one side only");
    }
    Vec3 position(std::size_t corner) const { return mesh_.vertices[mesh_.indices[corner]].position; }

    Mesh mesh_;
    Vec3 low_, high_;
};

}
