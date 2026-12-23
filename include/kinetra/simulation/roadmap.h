#pragma once
#include <kinetra/simulation/math.h>
#include <kinetra/simulation/weighted_grid.h>

#include <cstddef>
#include <span>
#include <vector>

namespace kinetra {
class Roadmap {
  public:
    std::size_t add_node(Vec2 position);
    void add_edge(std::size_t a, std::size_t b);
    void remove_last_node();

    std::size_t node_count() const { return positions_.size(); }
    Vec2 position(std::size_t node) const;
    std::span<const std::size_t> neighbors(std::size_t node) const;
    std::size_t edge_count() const { return edges_; }

  private:
    void check_node(std::size_t node) const;

    std::vector<Vec2> positions_;
    std::vector<std::vector<std::size_t>> neighbors_;
    std::size_t edges_{};
};

Roadmap grid_roadmap(const WeightedGrid &grid, Vec2 half_extents, std::span<const Vec2> places = {},
                     float sight_range = 0);
}
