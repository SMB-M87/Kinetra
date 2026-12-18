#pragma once

#include <cstdint>
#include <kinetra/simulation/physics.h>
#include <utility>
#include <vector>

namespace kinetra {

/// Bounded eight-neighbor A* over body geometry, with swept circular clearance.
/// The caller selects the envelope and grid resolution; world content stays external.
///
/// Call rebuild() whenever the obstacles or the planning area change; path() and clear()
/// read only that snapshot. The full contract is in
/// https://github.com/SMB-M87/Kinetra/wiki/Engine-navigation.
class Navigation {
  public:
    /// `resolution`: grid spacing in world units. `radius`: clearance radius of the agent
    /// envelope in world units. Throws std::invalid_argument unless both are finite and
    /// positive. A new instance has an empty area, so path() fails until rebuild().
    ///
    /// Every length inside the planner follows the resolution: the obstacle index has a cell
    /// of four grid steps, or more where a sweep across the rebuilt area would otherwise span
    /// too many cells, and a start inside the envelope departs two grid steps. A scene in
    /// other units, with the resolution and radius scaled alike, therefore plans the same
    /// route in those units, in millimeters as in meters.
    ///
    /// `signs` decides the signs of the planner's geometry: whether a sweep crosses an edge
    /// of a box, and the convexity of a polygon in rebuild() (validate(const Body &,
    /// Predicates)). Predicates::filtered, the default, solves the crossing in float and counts
    /// a sweep and an edge whose cross product is within a millionth of a squared grid step as
    /// parallel, leaving them to the clearance test; Predicates::exact decides the crossing by
    /// orient2d(), so there is no parallel case. Throws std::invalid_argument for an unknown value.
    explicit Navigation(float resolution = 1, float radius = 0.85f, Predicates signs = Predicates::filtered);
    /// Copies `obstacles`, then caches grid occupancy, swept neighbor links and connected
    /// regions for the area `bounds`. Throws std::invalid_argument for invalid bounds, more
    /// than 262,144 grid points, an invalid body, or a body that spans more than 100,000
    /// cells of the obstacle index, whose cell is at least four grid steps and at least a
    /// 300th of the area's larger side plus twice the radius. It checks all of them before
    /// changing anything, so after such a throw path() and clear() still answer from the
    /// previous snapshot.
    void rebuild(kinetra::Aabb bounds, const std::vector<kinetra::Body> &obstacles);

    /// Exact free goals are retained. Occupied goals resolve to the closest reachable
    /// free grid point (configured resolution); disconnected free goals still fail.
    ///
    /// Returns waypoints after `start`, ending at the goal or its replacement; empty when
    /// `start` or `goal` lies outside the rebuilt area or no route exists. A start inside the
    /// clearance envelope first departs outward, two grid steps and never through a surface;
    /// that departure point is the first waypoint.
    std::vector<kinetra::Vec2> path(kinetra::Vec2 start, kinetra::Vec2 goal) const;

    /// Any-angle route (Theta*) from `start` to `goal`: path()'s search, where a grid point
    /// may instead be reached straight from its predecessor's predecessor, or from `start`,
    /// when clear() holds for that leg, so legs leave the grid's eight directions. Endpoints,
    /// goal replacement, departure from inside the envelope and the final string pulling are
    /// those of path(). Every leg after the departure is clear. The route is often shorter
    /// than path()'s and can be a little longer: Theta* picks its corners among grid points,
    /// and path()'s string pulling of its grid route sometimes finds a better corner.
    /// Deterministic. Empty when path() is.
    std::vector<kinetra::Vec2> any_angle_path(kinetra::Vec2 start, kinetra::Vec2 goal) const;

    /// Continuous swept-circle clearance, shared by planning and route following.
    /// Touching the envelope counts as blocked; the rebuilt area is not enforced. Every sweep
    /// between points of the rebuilt area fits the obstacle index; one far beyond it can span
    /// more cells than the index accepts and throws std::invalid_argument.
    bool clear(kinetra::Vec2 a, kinetra::Vec2 b) const;

  private:
    /// How plan() searches the grid: A* over the eight neighbor links, or Theta*.
    enum class Search { grid, any_angle };
    /// path() and any_angle_path(), which differ only in `search`.
    std::vector<kinetra::Vec2> plan(kinetra::Vec2 start, kinetra::Vec2 goal, Search search) const;
    bool clear_body(const kinetra::Body &body, kinetra::Vec2 a, kinetra::Vec2 b) const;

    float spacing, clearance;
    Predicates predicates;
    kinetra::Aabb area{};
    int width{}, height{};
    // Opposite directions have complementary indices (7 - direction).
    static constexpr std::pair<int, int> offsets[]{{-1, -1}, {0, -1}, {1, -1}, {-1, 0},
                                                   {1, 0},   {-1, 1}, {0, 1},  {1, 1}};
    std::vector<bool> blocked;
    std::vector<std::uint8_t> links;
    std::vector<int> region;
    std::vector<kinetra::Body> geometry;
    // Obstacle index, with a cell of four grid steps or more (navigation.cpp).
    kinetra::SpatialGrid index;

    /// Permit only outward departure from an inflated surface, never a shortcut
    /// through it. Convex distance cannot decrease along an outward segment.
    bool can_depart(kinetra::Vec2 start, kinetra::Vec2 end) const;

    int neighbor(int id, int direction) const;
    bool inside(kinetra::Vec2 p) const;
    kinetra::Vec2 point(int id) const;
};

/// Advance along visible segments using a lookahead target. Intermediate corners
/// are passed without arrival braking; the final endpoint still uses normal arrival.
///
/// Erases leading waypoints of `route` once the next one is visible from `position`, then
/// returns the point to steer toward: a visible point up to `lookahead` world units along the
/// route via a near corner, counted from `position`, or the last waypoint. Returns `position`
/// for an empty route. The default of 2 world units is the lookahead of the callers before it
/// was a parameter. Throws std::invalid_argument for a nonfinite or negative lookahead.
kinetra::Vec2 route_target(kinetra::Vec2 position, std::vector<kinetra::Vec2> &route,
                           const Navigation &navigation, float lookahead = 2);

} // namespace kinetra
