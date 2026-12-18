#pragma once

#include <cstddef>
#include <functional>
#include <kinetra/simulation/math.h>
#include <kinetra/simulation/physics.h>
#include <kinetra/simulation/weighted_grid.h>
#include <optional>
#include <span>
#include <vector>

namespace kinetra {

std::optional<Vec2> fitting_point(const WeightedGrid &grid, Vec2 target, Vec2 half_extents);

std::vector<Vec2> shortest_clear_path(std::span<const Vec2> nodes,
                                      const std::function<bool(Vec2 from, Vec2 to)> &clear);

struct BoxRouteOptions {
    Vec2 half_extents{};
    Vec2 clearance{};
    Vec2 corner_margin{};
    std::size_t max_nodes{256};
};

std::vector<Vec2> route_around_boxes(const WeightedGrid &grid, Vec2 start, std::span<const Vec2> route,
                                     std::span<const Body *const> obstacles, const BoxRouteOptions &options);
}
