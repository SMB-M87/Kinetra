#pragma once

#include <cstdint>
#include <kinetra/simulation/physics.h>
#include <utility>
#include <vector>

namespace kinetra {

class Navigation {
  public:
    explicit Navigation(float resolution = 1, float radius = 0.85f, Predicates signs = Predicates::filtered);
    void rebuild(kinetra::Aabb bounds, const std::vector<kinetra::Body> &obstacles);

    std::vector<kinetra::Vec2> path(kinetra::Vec2 start, kinetra::Vec2 goal) const;

    std::vector<kinetra::Vec2> any_angle_path(kinetra::Vec2 start, kinetra::Vec2 goal) const;

    bool clear(kinetra::Vec2 a, kinetra::Vec2 b) const;

  private:
    enum class Search { grid, any_angle };
    std::vector<kinetra::Vec2> plan(kinetra::Vec2 start, kinetra::Vec2 goal, Search search) const;
    bool clear_body(const kinetra::Body &body, kinetra::Vec2 a, kinetra::Vec2 b) const;

    float spacing, clearance;
    Predicates predicates;
    kinetra::Aabb area{};
    int width{}, height{};
    static constexpr std::pair<int, int> offsets[]{{-1, -1}, {0, -1}, {1, -1}, {-1, 0},
                                                   {1, 0},   {-1, 1}, {0, 1},  {1, 1}};
    std::vector<bool> blocked;
    std::vector<std::uint8_t> links;
    std::vector<int> region;
    std::vector<kinetra::Body> geometry;
    kinetra::SpatialGrid index;

    bool can_depart(kinetra::Vec2 start, kinetra::Vec2 end) const;

    int neighbor(int id, int direction) const;
    bool inside(kinetra::Vec2 p) const;
    kinetra::Vec2 point(int id) const;
};

kinetra::Vec2 route_target(kinetra::Vec2 position, std::vector<kinetra::Vec2> &route,
                           const Navigation &navigation, float lookahead = 2);

}
