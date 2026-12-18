#pragma once
#include <kinetra/simulation/physics.h>

#include <algorithm>

namespace kinetra::detail {
inline Body footprint(const Body &body) {
    const auto area = bounds(body);
    Body box;
    box.shape = Shape::box;
    box.motion = Motion::controlled;
    box.position = body.position;
    box.velocity = body.velocity;
    box.half_extents = {std::max(body.position.x - area.min.x, area.max.x - body.position.x),
                        std::max(body.position.y - area.min.y, area.max.y - body.position.y)};
    return box;
}
}
