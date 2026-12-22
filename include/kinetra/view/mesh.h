#pragma once

#include <kinetra/simulation/math3.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numbers>
#include <span>
#include <stdexcept>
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
    std::vector<Vec2> circle;
    circle.reserve(segments);
    for (std::size_t i = 0; i < segments; ++i)
        circle.push_back(unit_vector(2 * std::numbers::pi_v<float> * static_cast<float>(i) /
                                     static_cast<float>(segments)));
    return detail::extruded(circle, detail::SideShading::smooth);
}

inline Mesh prism_mesh(std::span<const Vec2> outline) {
    return detail::prism(outline, detail::strictly_convex_winding(outline));
}

}
