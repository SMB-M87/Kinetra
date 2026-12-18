#pragma once

#include <compare>
#include <cstddef>
#include <kinetra/simulation/avoidance.h>
#include <kinetra/simulation/math.h>
#include <kinetra/simulation/physics.h>
#include <kinetra/simulation/spatial_grid.h>
#include <span>
#include <vector>

namespace kinetra {

struct OverlapPair {
    std::size_t first{};
    std::size_t second{};
    friend auto operator<=>(const OverlapPair &, const OverlapPair &) = default;
};

class BoundsCache {
  public:
    Aabb of(std::size_t id, const Body &body);
    void clear() { known_.clear(); }

  private:
    struct Known {
        Vec2 position, half_extents;
        float angle{};
        Aabb box;
    };
    std::vector<Known> known_;
};

class OverlapSweep {
  public:
    std::span<const OverlapPair> pairs(std::span<const Aabb> boxes);

  private:
    std::vector<std::size_t> order_;
    std::vector<OverlapPair> pairs_;
};

class WideQuery {
  public:
    bool covers(Aabb area) const {
        return valid_ && area.min.x >= wide_.min.x && area.min.y >= wide_.min.y &&
               area.max.x <= wide_.max.x && area.max.y <= wide_.max.y;
    }
    const std::vector<std::size_t> &ids() const { return ids_; }

    const std::vector<std::size_t> &candidates(const SpatialGrid &index, Aabb area, float slack,
                                               std::vector<std::size_t> &exact);
    void query(const SpatialGrid &index, Aabb area, float slack, std::vector<std::size_t> &result);

    void clear() { valid_ = false; }

  private:
    bool valid_{};
    Aabb wide_;
    std::vector<std::size_t> ids_;
};

class SweptNeighbors {
  public:
    std::span<const OverlapPair> pairs(std::span<const AvoidanceAgent> agents, float dt,
                                       const AvoidanceSettings &settings);
    std::span<const Aabb> bounds() const { return bounds_; }

  private:
    std::vector<Aabb> bounds_;
    OverlapSweep sweep_;
};

}
