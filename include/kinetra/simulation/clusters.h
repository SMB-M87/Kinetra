#pragma once

#include <kinetra/simulation/math.h>

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace kinetra {

struct Cluster {
    std::size_t count{};
    Vec2 center{};
    Aabb bounds{};
    std::size_t first{};
};

struct Clusters {
    std::vector<Cluster> clusters;
    std::vector<std::uint32_t> labels;
};

inline constexpr float proximity_reach_floor = 1e-30f, proximity_reach_limit = 1e37f;

Clusters proximity_clusters(std::span<const Vec2> points, float reach);

}
