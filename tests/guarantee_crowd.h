#pragma once

#include <kinetra/simulation/avoidance.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

namespace guarantee_testing {
using namespace kinetra;

struct Envelope {
    std::vector<Vec2> points;
    float radius{};
};

inline Envelope envelope_of(const AvoidanceAgent &agent) {
    const Rotation turn{agent.angle};
    Envelope result;
    if (!agent.polygon.empty()) {
        for (const auto vertex : agent.polygon)
            result.points.push_back(agent.position + rotated(vertex, turn));
    } else if (agent.half_extents.x > 0) {
        const Vec2 h = agent.half_extents;
        for (const Vec2 corner : {Vec2{-h.x, -h.y}, Vec2{h.x, -h.y}, h, Vec2{-h.x, h.y}})
            result.points.push_back(agent.position + rotated(corner, turn));
    } else {
        result.points.push_back(agent.position);
        result.radius = agent.radius;
    }
    return result;
}

inline double segment_distance(Vec2 p, Vec2 a, Vec2 b) {
    const double ex = double(b.x) - a.x, ey = double(b.y) - a.y;
    const double px = double(p.x) - a.x, py = double(p.y) - a.y;
    const double square = ex * ex + ey * ey;
    const double t = square > 0 ? std::clamp((px * ex + py * ey) / square, 0.0, 1.0) : 0.0;
    return std::hypot(px - t * ex, py - t * ey);
}

inline bool separated_by_edges(const std::vector<Vec2> &inner, const std::vector<Vec2> &other) {
    for (std::size_t i = 0; i < inner.size(); ++i) {
        const Vec2 a = inner[i], b = inner[(i + 1) % inner.size()];
        const double nx = double(b.y) - a.y, ny = double(a.x) - b.x;
        bool all_outside = true;
        for (const Vec2 q : other)
            all_outside = all_outside && (double(q.x) - a.x) * nx + (double(q.y) - a.y) * ny > 0;
        if (all_outside)
            return true;
    }
    return false;
}

inline double gap(const Envelope &a, const Envelope &b) {
    const bool a_polygon = a.points.size() >= 3, b_polygon = b.points.size() >= 3;
    const bool apart = (a_polygon && separated_by_edges(a.points, b.points)) ||
                       (b_polygon && separated_by_edges(b.points, a.points)) || (!a_polygon && !b_polygon);
    if (!apart)
        return -1;
    double nearest = std::numeric_limits<double>::max();
    for (std::size_t i = 0; i < a.points.size(); ++i)
        for (std::size_t j = 0; j < b.points.size(); ++j) {
            const Vec2 a0 = a.points[i], a1 = a.points[(i + 1) % a.points.size()];
            const Vec2 b0 = b.points[j], b1 = b.points[(j + 1) % b.points.size()];
            nearest = std::min({nearest, segment_distance(a0, b0, b1), segment_distance(b0, a0, a1)});
        }
    return nearest - a.radius - b.radius;
}

inline AvoidanceSettings guaranteed_settings(float scale) {
    AvoidanceSettings settings;
    settings.max_speed = 2 * scale;
    settings.max_acceleration = 6 * scale;
    settings.clearance = 0.1f * scale;
    settings.tolerances = ToleranceMode::relative;
    settings.mixed_pairs = MixedPairs::shapes;
    settings.guarantee = AvoidanceGuarantee::hard;
    return settings;
}

inline std::vector<Vec2> regular_polygon(std::size_t count, float radius, float phase) {
    std::vector<Vec2> vertices;
    for (std::size_t i = 0; i < count; ++i)
        vertices.push_back(rotated({radius, 0}, phase + 2 * 3.14159265f * float(i) / float(count)));
    return vertices;
}

struct Crowd {
    std::vector<AvoidanceAgent> bodies;
    std::size_t agents{};
    std::vector<Vec2> goals;
    std::vector<std::vector<Vec2>> shapes;
};

inline Crowd random_crowd(std::mt19937 &random, std::size_t count, float side, float scale, float clearance) {
    Crowd crowd;
    crowd.shapes.reserve(count);
    std::uniform_real_distribution<float> unit(0, 1);
    auto in_arena = [&] {
        return Vec2{(1 + unit(random) * (side - 2)) * scale, (1 + unit(random) * (side - 2)) * scale};
    };
    const float s = side * scale, t = 0.25f * scale;
    std::uint64_t wall_id = 1000;
    auto wall = [&](Vec2 center, Vec2 half, float angle) {
        AvoidanceAgent body;
        body.id = wall_id++;
        body.position = center;
        body.half_extents = half;
        body.angle = angle;
        body.radius = length(half);
        body.cooperative = false;
        return body;
    };
    std::vector<AvoidanceAgent> walls{wall({s / 2, -t}, {s / 2 + t, t}, 0),
                                      wall({s / 2, s + t}, {s / 2 + t, t}, 0),
                                      wall({-t, s / 2}, {t, s / 2 + t}, 0),
                                      wall({s + t, s / 2}, {t, s / 2 + t}, 0),
                                      wall({s * 0.3f, s * 0.6f}, {1.5f * scale, 0.3f * scale}, 0.6f),
                                      wall({s * 0.7f, s * 0.35f}, {0.4f * scale, 1.2f * scale}, -0.3f)};
    auto clear_of = [&](const AvoidanceAgent &candidate, const std::vector<AvoidanceAgent> &others) {
        const auto mine = envelope_of(candidate);
        return std::all_of(others.begin(), others.end(),
                           [&](const auto &other) { return gap(mine, envelope_of(other)) >= 2 * clearance; });
    };
    while (crowd.bodies.size() < count) {
        AvoidanceAgent agent;
        agent.id = crowd.bodies.size();
        agent.position = in_arena();
        const int kind = int(crowd.bodies.size() % 4);
        if (kind == 0) {
            agent.radius = (0.3f + 0.3f * unit(random)) * scale;
        } else if (kind == 1 || kind == 2) {
            agent.half_extents = Vec2{0.2f + 0.3f * unit(random), 0.15f + 0.2f * unit(random)} * scale;
            agent.radius = length(agent.half_extents);
            agent.angle = kind == 2 ? 6.2831853f * unit(random) : 0;
        } else {
            const float radius = (0.3f + 0.25f * unit(random)) * scale;
            crowd.shapes.push_back(regular_polygon(3 + random() % 5, 0.999f * radius, unit(random)));
            agent.polygon = crowd.shapes.back();
            agent.radius = radius;
            agent.angle = 6.2831853f * unit(random);
        }
        std::vector<AvoidanceAgent> others = walls;
        others.insert(others.end(), crowd.bodies.begin(), crowd.bodies.end());
        if (clear_of(agent, others)) {
            crowd.bodies.push_back(agent);
            crowd.goals.push_back(in_arena());
        } else if (kind == 3) {
            crowd.shapes.pop_back();
        }
    }
    crowd.agents = crowd.bodies.size();
    crowd.bodies.insert(crowd.bodies.end(), walls.begin(), walls.end());
    return crowd;
}

inline double least_gap(const std::vector<AvoidanceAgent> &bodies, std::size_t agents) {
    std::vector<Envelope> envelopes;
    for (const auto &body : bodies)
        envelopes.push_back(envelope_of(body));
    double least = std::numeric_limits<double>::max();
    for (std::size_t i = 0; i < agents; ++i)
        for (std::size_t j = i + 1; j < bodies.size(); ++j) {
            const double centers = length(bodies[j].position - bodies[i].position);
            if (centers - bodies[i].radius - bodies[j].radius < least)
                least = std::min(least, gap(envelopes[i], envelopes[j]));
        }
    return least;
}

}
