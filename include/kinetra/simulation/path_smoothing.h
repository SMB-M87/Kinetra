#pragma once

#include <kinetra/simulation/collision_grid.h>
#include <kinetra/simulation/math.h>
#include <kinetra/simulation/route_follower.h>

#include <cmath>
#include <concepts>
#include <functional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace kinetra {

enum class PathSmoothing {
    none,
    shortcut,
    funnel,
    catmull_rom,
    funnel_catmull_rom,
    chaikin,
    fillet,
};

using ClearTest = std::function<bool(Vec2 a, Vec2 b)>;

struct CorridorGrid {
    Vec2 origin;
    Vec2 cell;
};

struct Portal {
    Vec2 left;
    Vec2 right;
};

struct PathSmoothingSettings {
    PathSmoothing method;
    float spacing;
    CorridorGrid grid;
    float portal_margin = default_portal_margin;
    int chaikin_rounds = default_chaikin_rounds;
    float fillet_radius = 0;

    static constexpr float default_portal_margin = 0.25f;
    static constexpr int default_chaikin_rounds = 3;
    static constexpr int max_chaikin_rounds = 8;
};

struct SmoothedPath {
    std::vector<Vec2> waypoints;
    int fallbacks{};
    int sharp_corners{};
};

float turn_radius(float speed, float lateral_acceleration);

void validate(const PathSmoothingSettings &settings);

std::vector<Vec2> shortcut(Vec2 start, std::span<const Vec2> route, const ClearTest &clear);

std::vector<GridCell> corridor_cells(std::span<const Vec2> points, CorridorGrid grid, const ClearTest &clear);

std::vector<Portal> corridor_portals(std::span<const GridCell> cells, CorridorGrid grid, float margin);

std::vector<Vec2> funnel(Vec2 start, Vec2 goal, std::span<const Portal> portals);

SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,
                         const PathSmoothingSettings &settings);

Vec2 pursuit_target(Vec2 position, std::vector<Vec2> &route, float lookahead);

Vec2 pursuit_target(Vec2 position, std::vector<Vec2> &route, float lookahead, const ClearTest &clear);

inline auto pursuit(float lookahead) {
    if (!std::isfinite(lookahead) || !(lookahead > 0))
        throw std::invalid_argument("Pure pursuit requires a finite positive look-ahead");
    return [lookahead](Vec2 position, std::vector<Vec2> &route) {
        return pursuit_target(position, route, lookahead);
    };
}

inline auto pursuit(float lookahead, ClearTest clear) {
    if (!std::isfinite(lookahead) || !(lookahead > 0))
        throw std::invalid_argument("Pure pursuit requires a finite positive look-ahead");
    if (!clear)
        throw std::invalid_argument("Pure pursuit requires a clear test");
    return [lookahead, clear = std::move(clear)](Vec2 position, std::vector<Vec2> &route) {
        return pursuit_target(position, route, lookahead, clear);
    };
}

template <RoutePlanner Planner, std::predicate<Vec2, Vec2> Clear>
auto smoothed(Planner planner, Clear clear, PathSmoothingSettings settings, int *fallbacks = nullptr) {
    validate(settings);
    return [planner = std::move(planner), clear = ClearTest(std::move(clear)), settings,
            fallbacks](Vec2 position, Vec2 goal) mutable -> std::vector<Vec2> {
        const std::vector<Vec2> route = planner(position, goal);
        SmoothedPath path = smooth_path(position, route, clear, settings);
        if (fallbacks)
            *fallbacks += path.fallbacks;
        return std::move(path.waypoints);
    };
}

}
