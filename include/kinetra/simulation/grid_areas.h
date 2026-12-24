#pragma once
#include <kinetra/simulation/math.h>
#include <kinetra/simulation/weighted_grid.h>

#include <vector>

namespace kinetra {
class GridAreas {
  public:
    GridAreas() = default;
    explicit GridAreas(const WeightedGrid &grid);
    int count() const { return count_; }
    int area(int cell) const;
    int area(Vec2 position) const;

  private:
    int width_{}, height_{};
    Vec2 cell_size_{};
    int count_{};
    std::vector<int> areas_;
};
}
