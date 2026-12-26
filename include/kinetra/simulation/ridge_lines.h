#pragma once

#include <kinetra/simulation/collision_grid.h>
#include <kinetra/simulation/math.h>

#include <span>
#include <vector>

namespace kinetra {

struct GridValue {
    GridCell cell{};
    float value{};
};

struct RidgeLineSettings {
    float threshold{};
    float cell_size{1};
    Vec2 origin{};
    int bridged_gap{1};
    int largest_filled_hole{12};
    int shortest_branch{3};
    int smoothing_rounds{4};

    static constexpr int max_bridged_gap = 8;
    static constexpr int max_filled_hole = 256;
    static constexpr int max_shortest_branch = 64;
    static constexpr int max_smoothing_rounds = 64;
};

struct RidgePoint {
    Vec2 position{};
    float value{};
    bool operator==(const RidgePoint &) const = default;
};

struct RidgeLine {
    std::vector<RidgePoint> points;
    bool closed{};
    bool start_joined{};
    bool end_joined{};
    bool operator==(const RidgeLine &) const = default;
};

void validate(const RidgeLineSettings &settings);

std::vector<RidgeLine> ridge_lines(std::span<const GridValue> squares, const RidgeLineSettings &settings);

}
