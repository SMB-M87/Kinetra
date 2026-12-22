#pragma once

#include <kinetra/runtime/engine.h>
#include <kinetra/runtime/solids.h>
#include <kinetra/simulation/physics.h>

#include <vector>

namespace kinetra {

inline std::vector<Vec2> placed_vertices(const Body &body) {
    std::vector<Vec2> vertices;
    vertices.reserve(body.vertices.size());
    for (const auto vertex : body.vertices)
        vertices.push_back(body.position + rotated(vertex, body.angle));
    return vertices;
}

inline void draw_body(Runtime &runtime, const Body &body, Color color) {
    if (body.shape == Shape::circle)
        runtime.renderer().circle(body.position, body.radius, color);
    else if (body.shape == Shape::polygon)
        runtime.renderer().polygon(placed_vertices(body), color);
    else
        runtime.renderer().box(body.position, body.half_extents, body.angle, color);
}

inline void draw_body(Runtime &runtime, const Body &body, SolidHeight rise, Color color) {
    if (body.shape == Shape::circle)
        runtime.solids().circle(body.position, body.radius, rise, color);
    else if (body.shape == Shape::polygon)
        runtime.solids().polygon(placed_vertices(body), rise, color);
    else
        runtime.solids().box(body.position, body.half_extents, body.angle, rise, color);
}

inline void draw_heading(Runtime &runtime, const Body &body, float width, Color color) {
    runtime.renderer().line(body.position, body.position + rotated({local_extents(body).x, 0}, body.angle),
                            width, color);
}

}
