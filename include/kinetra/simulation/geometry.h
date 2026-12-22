#pragma once

#include <array>
#include <cstddef>
#include <kinetra/simulation/math.h>
#include <kinetra/simulation/physics.h>
#include <optional>
#include <span>

namespace kinetra {

struct ConvexShape {
    static constexpr std::size_t capacity = 128;
    std::array<Vec2, capacity> points{};
    std::size_t count{};
    float radius{};
    std::span<const Vec2> core() const { return {points.data(), count}; }
};

void validate(const ConvexShape &shape);

ConvexShape convex_hull(std::span<const Vec2> points, float radius = 0);

ConvexShape convex_shape(const Body &body);

ConvexShape rounded(const ConvexShape &shape, float radius);

ConvexShape minkowski_sum(const ConvexShape &a, const ConvexShape &b);

Vec2 support(const ConvexShape &shape, Vec2 direction);
Vec2 support(const Body &body, Vec2 direction);

struct GeometrySettings {
    Predicates predicates{Predicates::filtered};
    float touching_distance{0.0001f};
};

void validate(const GeometrySettings &settings);

struct ShapeDistance {
    float distance;
    Vec2 point_a, point_b;
    Vec2 normal;
    bool overlap;
};

ShapeDistance distance(const ConvexShape &a, const ConvexShape &b, const GeometrySettings &settings = {});
ShapeDistance distance(const Body &a, const Body &b, const GeometrySettings &settings = {});

struct Penetration {
    float depth;
    Vec2 normal;
    Vec2 point_a, point_b;
};

std::optional<Penetration> penetration(const ConvexShape &a, const ConvexShape &b,
                                       const GeometrySettings &settings = {});
std::optional<Penetration> penetration(const Body &a, const Body &b, const GeometrySettings &settings = {});

bool covered(const ConvexShape &shape, std::span<const ConvexShape> covers, float tolerance = 0);

struct TimeOfImpact {
    float time;
    Vec2 normal;
    Vec2 point;
    float distance;
};

std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,
                                           const GeometrySettings &settings = {});

}
