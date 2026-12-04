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

/// How smooth_path() smooths a route. Each method keeps the route's start and its last
/// waypoint, bit for bit.
enum class PathSmoothing {
    /// The planner's waypoints unchanged.
    none,
    /// Line-of-sight shortcutting (string pulling): from each kept corner, the waypoints in
    /// sight are dropped up to the first one that is not; see shortcut().
    shortcut,
    /// The taut path inside the corridor of cells the route crosses; see funnel().
    funnel,
    /// A centripetal Catmull-Rom spline through the shortcut path's corners, sampled.
    catmull_rom,
    /// A centripetal Catmull-Rom spline through the taut path's corners, sampled.
    funnel_catmull_rom,
    /// Chaikin corner cutting at each of the shortcut path's corners, a few rounds
    /// (`PathSmoothingSettings::chaikin_rounds`); each cut stays inside the triangle of its
    /// corner and the cut points on its legs.
    chaikin,
    /// A circular arc of radius `PathSmoothingSettings::fillet_radius` at each of the shortcut
    /// path's corners, tangent to both legs and sampled; a corner too tight for the radius
    /// stays sharp.
    fillet,
};

/// A clearance test as smoothing calls it: `clear(a, b)` is true when a mover may travel the
/// straight segment from `a` to `b`, such as `Navigation::clear` or `WeightedGrid::clear` with
/// the mover's footprint. It must be deterministic and must not depend on earlier calls.
using ClearTest = std::function<bool(Vec2 a, Vec2 b)>;

/// The raster of corridor cells the funnel works in: cells of `cell` world units, the
/// corner of cell (0, 0) at `origin`, rows along +Y and columns along +X. For a WeightedGrid
/// the origin is (0, 0) and the cell its cell size; for a Navigation, whose waypoints are grid
/// points, the cell is the resolution in both axes and the origin half a resolution before
/// the rebuilt area's minimum, so each grid point is the center of its cell.
struct CorridorGrid {
    /// World position of the corner of cell (0, 0). Finite.
    Vec2 origin;
    /// Size of one cell in world units. Finite and positive in both axes.
    Vec2 cell;
};

/// The shared edge of two consecutive corridor cells, narrowed at both ends. `left` lies
/// counterclockwise of the travel direction (towards +Y when travelling along +X), `right`
/// clockwise of it; a portal of the start or goal has both at that point.
struct Portal {
    Vec2 left;
    Vec2 right;
};

/// Tuning of smooth_path() and smoothed(). Lengths are in the route's world units.
struct PathSmoothingSettings {
    /// The method.
    PathSmoothing method;
    /// Longest chord between two samples of a curve. Finite and positive. Straight parts of
    /// a smoothed path are not sampled: a straight segment is one waypoint.
    float spacing;
    /// The corridor raster of the funnel methods; read only by them, and still validated.
    CorridorGrid grid;
    /// How far each end of a portal is pulled inwards, as a fraction of the cell along the
    /// portal, so a taut path keeps off the corners of the corridor that its clearance test
    /// sees; in [0, 0.5). A quarter cell keeps a taut path off the corners where a grid
    /// point next to a blocked one is clear only at the point itself.
    float portal_margin = default_portal_margin;
    /// Rounds of corner cutting of `chaikin`; read only by it, and still validated. In
    /// [1, max_chaikin_rounds].
    int chaikin_rounds = default_chaikin_rounds;
    /// Radius of the arcs of `fillet`, at least turn_radius() of the mover's top speed and
    /// lateral acceleration; read only by it. Finite and nonnegative, and positive for
    /// `fillet`.
    float fillet_radius = 0;

    /// The default portal margin: a quarter cell.
    static constexpr float default_portal_margin = 0.25f;
    /// The default rounds of Chaikin corner cutting.
    static constexpr int default_chaikin_rounds = 3;
    /// The most rounds of Chaikin corner cutting: a corner then has 2^8 + 1 points.
    static constexpr int max_chaikin_rounds = 8;
};

/// A smoothed route: the waypoints after the start, the last one the route's own last
/// waypoint, and how often the obstacle check sent a part of it back to the unsmoothed path.
struct SmoothedPath {
    std::vector<Vec2> waypoints;
    /// Spans of a curve and corner cuts whose samples failed the clearance test, plus splits
    /// of a taut path one of whose segments failed it. Zero for `none` and `shortcut`.
    int fallbacks{};
    /// Corners of `fillet` whose arc does not fit between the cut points its legs allow, and
    /// that stay sharp: a mover slows down there to turn. Zero for every other method.
    int sharp_corners{};
};

/// The smallest radius a mover turns on at `speed` with at most `lateral_acceleration`
/// sideways: v² / a_lat, the least `PathSmoothingSettings::fillet_radius` for it. Throws
/// std::invalid_argument unless `speed` is finite and nonnegative and `lateral_acceleration`
/// finite and positive.
float turn_radius(float speed, float lateral_acceleration);

/// Throws std::invalid_argument unless every value of `settings` lies in its documented
/// range and the method is a PathSmoothing value.
void validate(const PathSmoothingSettings &settings);

/// The route after `start` with waypoints dropped by line of sight: from the start, and then
/// from each kept waypoint, the following waypoints are tested in order with `clear` from
/// that corner, and the last of the leading run in sight is kept; the first waypoint not in
/// sight ends the run, also when a later one is. The next waypoint after a corner is kept
/// without a test, so every segment of the result is either one `clear` accepted or one of
/// the route's own. Returns an empty vector for an empty route. Throws
/// std::invalid_argument for a nonfinite `start` or waypoint.
std::vector<Vec2> shortcut(Vec2 start, std::span<const Vec2> route, const ClearTest &clear);

/// The corridor cells the polyline `points` crosses, in order, from the cell of its first
/// point to the cell of its last, each sharing an edge with the next. A point on an edge
/// belongs to the cell after it, as in grid_cell(). Where a segment passes a cell corner
/// (within a 1024th of a cell), one of the two side cells joins the corridor: the column's
/// neighbor when `clear` accepts the path between the cell centers through it, else the
/// row's. A cell the walk reaches again cuts the loop since its first visit, so no cell
/// repeats. Empty for an empty polyline. Throws std::invalid_argument for a nonfinite point,
/// an invalid grid, a cell beyond the range of int, or a segment that crosses more than 2^20
/// cells.
std::vector<GridCell> corridor_cells(std::span<const Vec2> points, CorridorGrid grid, const ClearTest &clear);

/// The portals between consecutive `cells`: their shared edge, each end pulled inwards by
/// `margin` times the cell's size along the edge. Throws std::invalid_argument for an invalid
/// grid, a margin outside [0, 0.5), or two consecutive cells that share no edge.
std::vector<Portal> corridor_portals(std::span<const GridCell> cells, CorridorGrid grid, float margin);

/// The funnel algorithm (simple stupid funnel): the shortest path from `start` to `goal` that
/// crosses each portal in order, bending only at portal ends. Returns the corners after
/// `start`, ending at `goal`. With `start` in the first cell of a corridor, `goal` in its
/// last and the corridor's portals, that is the shortest path inside the corridor. A corner
/// that lies on the line of the path is not one. Deterministic: ties go by the portal order.
std::vector<Vec2> funnel(Vec2 start, Vec2 goal, std::span<const Portal> portals);

/// Smooths `route`, the waypoints a planner returned after `start`, by `settings.method`.
///
/// The funnel methods tighten the route inside its corridor (corridor_cells(),
/// corridor_portals(), funnel()); a taut segment that `clear` rejects splits the route at
/// its middle waypoint, which the taut path then passes, until each part is taut and clear
/// or one segment of the route. The spline methods run a centripetal Catmull-Rom spline
/// (α = ½) through the corners, with mirrored end points, sampled every `spacing`; a span
/// between two corners whose sampled segments `clear` does not all accept falls back to the
/// straight segment between them.
///
/// The corner methods cut each interior corner of the shortcut path between a cut point on
/// either leg: `chaikin` at the middle of a leg between two corners and at the start or goal
/// of a leg that ends there, after `chaikin_rounds` rounds of cutting at a quarter and three
/// quarters; `fillet` where an arc of `fillet_radius` is tangent to both legs, sampled every
/// `spacing`. A fillet whose cut point would lie beyond those of `chaikin` keeps its corner
/// sharp (SmoothedPath::sharp_corners), as does a U-turn. Each cut is tested with `clear`
/// from the path's last point, through the straight part of the leg before it, to its last
/// cut point (and on to the goal for the last corner); a cut that fails keeps its corner,
/// and so does every cut before it whose straight run to that corner `clear` rejects.
///
/// So every segment of the result is one `clear` accepted or a segment of the route between
/// two of its own waypoints, and a route whose segments are clear smooths to a clear path.
///
/// Lengths scale with the route and every tolerance is relative, so a route, grid and
/// spacing scaled by a power of two, with a clearance test that scales alike, smooth to the
/// same path scaled, bit for bit. Deterministic. Throws std::invalid_argument for invalid
/// settings (validate()), a nonfinite `start` or waypoint, or a corridor_cells() failure.
SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,
                         const PathSmoothingSettings &settings);

/// The pure-pursuit target policy: erases each leading waypoint, but the last, that lies
/// within `lookahead` of `position` and that the mover is past along the segment after it
/// (its offset from the waypoint points along that segment), and returns the
/// point `lookahead` along the polyline from `position` through the waypoints left, or the
/// last waypoint when that polyline is shorter. No visibility test: on a smoothed, sampled
/// route the mover cuts no more than the look-ahead across its curves. Returns `position`
/// for an empty route. Lengths scale with the route, bit for bit by a power of two. Throws
/// std::invalid_argument for a nonfinite or nonpositive `lookahead` or a nonfinite
/// `position`.
Vec2 pursuit_target(Vec2 position, std::vector<Vec2> &route, float lookahead);

/// pursuit_target() with a fixed `lookahead`, as a RouteTargetPolicy. Throws
/// std::invalid_argument for a nonfinite or nonpositive `lookahead` here, before any call.
inline auto pursuit(float lookahead) {
    if (!std::isfinite(lookahead) || !(lookahead > 0))
        throw std::invalid_argument("Pure pursuit requires a finite positive look-ahead");
    return [lookahead](Vec2 position, std::vector<Vec2> &route) {
        return pursuit_target(position, route, lookahead);
    };
}

/// A RoutePlanner that calls `planner` and smooths its route from the position it was
/// called with by smooth_path(). An empty route stays empty. When `fallbacks` is not null,
/// each plan adds its SmoothedPath::fallbacks to it; it must outlive the planner. Throws
/// std::invalid_argument for invalid settings here, before any plan.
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

} // namespace kinetra
