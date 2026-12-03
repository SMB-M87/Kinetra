#pragma once

#include <kinetra/runtime/engine.h>
#include <kinetra/simulation/physics.h>

#include <vector>

namespace kinetra {

/// Draws `body` filled in `color` at its position and angle, in world coordinates: a circle of
/// its radius, a box of its half extents or the polygon of its vertices, whichever its shape
/// names. The application chooses the color, by motion, role or state.
///
/// Header-only, and it reads only the body's fields, so it needs Kinetra::Runtime alone. It does
/// not validate the body: a circle or a box with nonfinite or negative dimensions draws what the
/// runtime makes of them, and Renderer::polygon() throws std::invalid_argument for a polygon of
/// fewer than three vertices or a nonfinite one.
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

/// Draws the heading of `body`: a line `width` world units wide in `color` from its center
/// along its local +X axis turned by its angle, `local_extents(body).x` long, so it ends on the
/// edge of a circle or a box and at the widest point of a polygon. Draw it over draw_body(),
/// for the bodies whose turning the viewer should see.
///
/// Header-only; local_extents() is defined in Kinetra::Simulation, which a caller links too.
/// Does not validate the body or the width.
inline void draw_heading(Runtime &runtime, const Body &body, float width, Color color) {
    runtime.renderer().line(body.position, body.position + rotated({local_extents(body).x, 0}, body.angle),
                            width, color);
}

} // namespace kinetra
