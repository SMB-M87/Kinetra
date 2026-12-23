#pragma once
#include <kinetra/simulation/math.h>

#include <functional>
#include <span>
#include <vector>

namespace kinetra {

class StateWriter;
class StateReader;
struct AnyAngleOptions {
    Vec2 half_extents{};
    float clearance{};
    std::function<bool(int cell, Vec2 from, Vec2 to)> forbidden;
};

enum class RouteTies { index, travel };

class WeightedGrid {
  public:
    WeightedGrid(Vec2 dimension, Vec2 cell_size);
    int width() const { return width_; }
    int height() const { return height_; }
    Vec2 cell_size() const { return cell_size_; }
    int cell(Vec2 position) const;
    std::vector<int> crossed_cells(Vec2 start, Vec2 end) const;
    Vec2 center(int cell) const;
    bool blocked(int cell) const;
    void block(int cell, bool blocked = true);
    void weights(std::span<const float> values);
    float weight(int cell) const;
    bool clear(Vec2 start, Vec2 goal, Vec2 half_extents = {}, RouteTies ties = RouteTies::index) const;
    std::vector<Vec2> path(Vec2 start, Vec2 goal, Vec2 half_extents = {},
                           RouteTies ties = RouteTies::index) const;
    std::vector<Vec2> any_angle_path(Vec2 start, Vec2 goal, const AnyAngleOptions &options = {}) const;
    std::vector<Vec2> search(Vec2 start, const std::function<bool(int cell)> &accept,
                             const std::function<bool(int cell)> &enter = {}, Vec2 half_extents = {}) const;
    std::vector<Segment> borders() const;

    void store_state(StateWriter &out) const;
    void restore_state(StateReader &in);

  private:
    int id_at(int column, int row) const;
    std::vector<int> open_cells(Vec2 position) const;
    std::vector<Vec2> path_by_travel(Vec2 start, Vec2 goal, Vec2 half_extents) const;
    template <typename Point, typename Heuristic, typename Accept, typename Enter, typename Shortcut>
    std::vector<Vec2> expand(int first, Vec2 half_extents, Point point, Heuristic heuristic, Accept accept,
                             Enter enter, Shortcut shortcut) const;
    template <typename Hit> bool touches(Vec2 start, Vec2 goal, Vec2 half_extents, Hit hit) const;

    int width_, height_;
    Vec2 cell_size_;
    std::vector<unsigned char> blocked_;
    std::vector<float> weights_;
};

struct GridRouteOptions {
    float lookahead{};
    Vec2 half_extents{};
    Predicates predicates{Predicates::filtered};
    RouteTies ties{RouteTies::index};
};

Vec2 route_target(Vec2 position, std::vector<Vec2> &route, const WeightedGrid &grid,
                  GridRouteOptions options);
}
