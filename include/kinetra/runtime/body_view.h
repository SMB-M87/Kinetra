#pragma once

#include <kinetra/runtime/engine.h>
#include <kinetra/simulation/physics.h>

#include <vector>

namespace kinetra {

inline void draw_body(Runtime &runtime, const Body &body, Color color) {
    if (body.shape == Shape::circle)
        runtime.renderer().circle(body.position, body.radius, color);
    else if (body.shape == Shape::polygon) {
        std::vector<Vec2> vertices;
        vertices.reserve(body.vertices.size());
        for (const auto vertex : body.vertices)
            vertices.push_back(body.position + rotated(vertex, body.angle));
        runtime.renderer().polygon(vertices, color);
    } else
        runtime.renderer().box(body.position, body.half_extents, body.angle, color);
}

inline void draw_heading(Runtime &runtime, const Body &body, float width, Color color) {
    runtime.renderer().line(body.position, body.position + rotated({local_extents(body).x, 0}, body.angle),
                            width, color);
}

}
