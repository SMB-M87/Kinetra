#pragma once
#include <kinetra/simulation/math.h>
#include <kinetra/simulation/weighted_grid.h>

#include <cstdint>
#include <span>
#include <vector>

namespace kinetra {
class DistanceField {
  public:
    DistanceField(const WeightedGrid &grid, Vec2 goal, Vec2 half_extents = {});
    DistanceField(const WeightedGrid &grid, std::span<const Vec2> goals, Vec2 half_extents = {});
    int width() const { return width_; }
    int height() const { return height_; }
    Vec2 goal() const { return goal_; }
    bool reachable(int cell) const;
    double time(int cell) const;
    Vec2 direction(Vec2 position) const;
    void walk(Vec2 position, float length, float step, std::vector<Vec2> &route) const;

  private:
    struct Corner {
        int cell{};
        bool open{};
    };

    int cell(Vec2 position) const;
    bool marked(int cell, std::uint8_t mark) const;
    Corner corner_of(int own, bool right, bool up) const;
    Vec2 descent(int cell) const;
    Vec2 keep_out(int own, Vec2 d) const;
    Vec2 blended(int own, Vec2 position) const;
    Vec2 stepped(int own, Vec2 position, float stride) const;
    void march(const WeightedGrid &grid, std::span<const Vec2> goals, Vec2 half_extents);
    const Vec2 *goal_of(int cell) const;
    const Vec2 *goal_in_sight(int own, Vec2 position, float reach) const;
    bool straight(int own, Vec2 from, int other, Vec2 to) const;

    int width_{}, height_{};
    Vec2 cell_size_{};
    Vec2 goal_{};
    std::vector<int> goal_cells_;
    std::vector<Vec2> cell_goals_;
    std::vector<double> time_;
    std::vector<double> slowness_;
    std::vector<std::uint8_t> marks_;
    std::vector<Vec2> down_;
};
}
