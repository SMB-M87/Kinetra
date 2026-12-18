# Comments of include/kinetra/simulation/path_smoothing.h

Raw material, not published: the comments removed from `include/kinetra/simulation/path_smoothing.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
/// How smooth_path() smooths a route. Each method keeps the route's start and its last
````

Before: `enum class PathSmoothing {`

## Line 18

````cpp
/// waypoint, bit for bit.
````

Before: `enum class PathSmoothing {`

## Line 20

````cpp
/// The planner's waypoints unchanged.
````

Before: `none,`

## Line 22

````cpp
/// Line-of-sight shortcutting (string pulling): from each kept corner, the waypoints in
````

Before: `shortcut,`

## Line 23

````cpp
/// sight are dropped up to the first one that is not; see shortcut().
````

Before: `shortcut,`

## Line 25

````cpp
/// The taut path inside the corridor of cells the route crosses; see funnel().
````

Before: `funnel,`

## Line 27

````cpp
/// A centripetal Catmull-Rom spline through the shortcut path's corners, sampled.
````

Before: `catmull_rom,`

## Line 29

````cpp
/// A centripetal Catmull-Rom spline through the taut path's corners, sampled.
````

Before: `funnel_catmull_rom,`

## Line 31

````cpp
/// Chaikin corner cutting at each of the shortcut path's corners, a few rounds
````

Before: `chaikin,`

## Line 32

````cpp
/// (`PathSmoothingSettings::chaikin_rounds`); each cut stays inside the triangle of its
````

Before: `chaikin,`

## Line 33

````cpp
/// corner and the cut points on its legs.
````

Before: `chaikin,`

## Line 35

````cpp
/// A circular arc of radius `PathSmoothingSettings::fillet_radius` at each of the shortcut
````

Before: `fillet,`

## Line 36

````cpp
/// path's corners, tangent to both legs and sampled; a corner too tight for the radius
````

Before: `fillet,`

## Line 37

````cpp
/// stays sharp.
````

Before: `fillet,`

## Line 41

````cpp
/// A clearance test as smoothing calls it: `clear(a, b)` is true when a mover may travel the
````

Before: `using ClearTest = std::function<bool(Vec2 a, Vec2 b)>;`

## Line 42

````cpp
/// straight segment from `a` to `b`, such as `Navigation::clear` or `WeightedGrid::clear` with
````

Before: `using ClearTest = std::function<bool(Vec2 a, Vec2 b)>;`

## Line 43

````cpp
/// the mover's footprint. It must be deterministic and must not depend on earlier calls.
````

Before: `using ClearTest = std::function<bool(Vec2 a, Vec2 b)>;`

## Line 46

````cpp
/// The raster of corridor cells the funnel works in: cells of `cell` world units, the
````

Before: `struct CorridorGrid {`

## Line 47

````cpp
/// corner of cell (0, 0) at `origin`, rows along +Y and columns along +X. For a WeightedGrid
````

Before: `struct CorridorGrid {`

## Line 48

````cpp
/// the origin is (0, 0) and the cell its cell size; for a Navigation, whose waypoints are grid
````

Before: `struct CorridorGrid {`

## Line 49

````cpp
/// points, the cell is the resolution in both axes and the origin half a resolution before
````

Before: `struct CorridorGrid {`

## Line 50

````cpp
/// the rebuilt area's minimum, so each grid point is the center of its cell.
````

Before: `struct CorridorGrid {`

## Line 52

````cpp
/// World position of the corner of cell (0, 0). Finite.
````

Before: `Vec2 origin;`

## Line 54

````cpp
/// Size of one cell in world units. Finite and positive in both axes.
````

Before: `Vec2 cell;`

## Line 58

````cpp
/// The shared edge of two consecutive corridor cells, narrowed at both ends. `left` lies
````

Before: `struct Portal {`

## Line 59

````cpp
/// counterclockwise of the travel direction (towards +Y when travelling along +X), `right`
````

Before: `struct Portal {`

## Line 60

````cpp
/// clockwise of it; a portal of the start or goal has both at that point.
````

Before: `struct Portal {`

## Line 66

````cpp
/// Tuning of smooth_path() and smoothed(). Lengths are in the route's world units.
````

Before: `struct PathSmoothingSettings {`

## Line 68

````cpp
/// The method.
````

Before: `PathSmoothing method;`

## Line 70

````cpp
/// Longest chord between two samples of a curve. Finite and positive. Straight parts of
````

Before: `float spacing;`

## Line 71

````cpp
/// a smoothed path are not sampled: a straight segment is one waypoint.
````

Before: `float spacing;`

## Line 73

````cpp
/// The corridor raster of the funnel methods; read only by them, and still validated.
````

Before: `CorridorGrid grid;`

## Line 75

````cpp
/// How far each end of a portal is pulled inwards, as a fraction of the cell along the
````

Before: `float portal_margin = default_portal_margin;`

## Line 76

````cpp
/// portal, so a taut path keeps off the corners of the corridor that its clearance test
````

Before: `float portal_margin = default_portal_margin;`

## Line 77

````cpp
/// sees; in [0, 0.5). A quarter cell keeps a taut path off the corners where a grid
````

Before: `float portal_margin = default_portal_margin;`

## Line 78

````cpp
/// point next to a blocked one is clear only at the point itself.
````

Before: `float portal_margin = default_portal_margin;`

## Line 80

````cpp
/// Rounds of corner cutting of `chaikin`; read only by it, and still validated. In
````

Before: `int chaikin_rounds = default_chaikin_rounds;`

## Line 81

````cpp
/// [1, max_chaikin_rounds].
````

Before: `int chaikin_rounds = default_chaikin_rounds;`

## Line 83

````cpp
/// Radius of the arcs of `fillet`, at least turn_radius() of the mover's top speed and
````

Before: `float fillet_radius = 0;`

## Line 84

````cpp
/// lateral acceleration; read only by it. Finite and nonnegative, and positive for
````

Before: `float fillet_radius = 0;`

## Line 85

````cpp
/// `fillet`.
````

Before: `float fillet_radius = 0;`

## Line 88

````cpp
/// The default portal margin: a quarter cell.
````

Before: `static constexpr float default_portal_margin = 0.25f;`

## Line 90

````cpp
/// The default rounds of Chaikin corner cutting.
````

Before: `static constexpr int default_chaikin_rounds = 3;`

## Line 92

````cpp
/// The most rounds of Chaikin corner cutting: a corner then has 2^8 + 1 points.
````

Before: `static constexpr int max_chaikin_rounds = 8;`

## Line 96

````cpp
/// A smoothed route: the waypoints after the start, the last one the route's own last
````

Before: `struct SmoothedPath {`

## Line 97

````cpp
/// waypoint, and how often the obstacle check sent a part of it back to the unsmoothed path.
````

Before: `struct SmoothedPath {`

## Line 100

````cpp
/// Spans of a curve and corner cuts whose samples failed the clearance test, plus splits
````

Before: `int fallbacks{};`

## Line 101

````cpp
/// of a taut path one of whose segments failed it. Zero for `none` and `shortcut`.
````

Before: `int fallbacks{};`

## Line 103

````cpp
/// Corners of `fillet` whose arc does not fit between the cut points its legs allow, and
````

Before: `int sharp_corners{};`

## Line 104

````cpp
/// that stay sharp: a mover slows down there to turn. Zero for every other method.
````

Before: `int sharp_corners{};`

## Line 108

````cpp
/// The smallest radius a mover turns on at `speed` with at most `lateral_acceleration`
````

Before: `float turn_radius(float speed, float lateral_acceleration);`

## Line 109

````cpp
/// sideways: v² / a_lat, the least `PathSmoothingSettings::fillet_radius` for it. Throws
````

Before: `float turn_radius(float speed, float lateral_acceleration);`

## Line 110

````cpp
/// std::invalid_argument unless `speed` is finite and nonnegative and `lateral_acceleration`
````

Before: `float turn_radius(float speed, float lateral_acceleration);`

## Line 111

````cpp
/// finite and positive.
````

Before: `float turn_radius(float speed, float lateral_acceleration);`

## Line 114

````cpp
/// Throws std::invalid_argument unless every value of `settings` lies in its documented
````

Before: `void validate(const PathSmoothingSettings &settings);`

## Line 115

````cpp
/// range and the method is a PathSmoothing value.
````

Before: `void validate(const PathSmoothingSettings &settings);`

## Line 118

````cpp
/// The route after `start` with waypoints dropped by line of sight: from the start, and then
````

Before: `std::vector<Vec2> shortcut(Vec2 start, std::span<const Vec2> route, const ClearTest &clear);`

## Line 119

````cpp
/// from each kept waypoint, the following waypoints are tested in order with `clear` from
````

Before: `std::vector<Vec2> shortcut(Vec2 start, std::span<const Vec2> route, const ClearTest &clear);`

## Line 120

````cpp
/// that corner, and the last of the leading run in sight is kept; the first waypoint not in
````

Before: `std::vector<Vec2> shortcut(Vec2 start, std::span<const Vec2> route, const ClearTest &clear);`

## Line 121

````cpp
/// sight ends the run, also when a later one is. The next waypoint after a corner is kept
````

Before: `std::vector<Vec2> shortcut(Vec2 start, std::span<const Vec2> route, const ClearTest &clear);`

## Line 122

````cpp
/// without a test, so every segment of the result is either one `clear` accepted or one of
````

Before: `std::vector<Vec2> shortcut(Vec2 start, std::span<const Vec2> route, const ClearTest &clear);`

## Line 123

````cpp
/// the route's own. Returns an empty vector for an empty route. Throws
````

Before: `std::vector<Vec2> shortcut(Vec2 start, std::span<const Vec2> route, const ClearTest &clear);`

## Line 124

````cpp
/// std::invalid_argument for a nonfinite `start` or waypoint.
````

Before: `std::vector<Vec2> shortcut(Vec2 start, std::span<const Vec2> route, const ClearTest &clear);`

## Line 127

````cpp
/// The corridor cells the polyline `points` crosses, in order, from the cell of its first
````

Before: `std::vector<GridCell> corridor_cells(std::span<const Vec2> points, CorridorGrid grid, const ClearTest &clear);`

## Line 128

````cpp
/// point to the cell of its last, each sharing an edge with the next. A point on an edge
````

Before: `std::vector<GridCell> corridor_cells(std::span<const Vec2> points, CorridorGrid grid, const ClearTest &clear);`

## Line 129

````cpp
/// belongs to the cell after it, as in grid_cell(). Where a segment passes a cell corner
````

Before: `std::vector<GridCell> corridor_cells(std::span<const Vec2> points, CorridorGrid grid, const ClearTest &clear);`

## Line 130

````cpp
/// (within a 1024th of a cell), one of the two side cells joins the corridor: the column's
````

Before: `std::vector<GridCell> corridor_cells(std::span<const Vec2> points, CorridorGrid grid, const ClearTest &clear);`

## Line 131

````cpp
/// neighbor when `clear` accepts the path between the cell centers through it, else the
````

Before: `std::vector<GridCell> corridor_cells(std::span<const Vec2> points, CorridorGrid grid, const ClearTest &clear);`

## Line 132

````cpp
/// row's. A cell the walk reaches again cuts the loop since its first visit, so no cell
````

Before: `std::vector<GridCell> corridor_cells(std::span<const Vec2> points, CorridorGrid grid, const ClearTest &clear);`

## Line 133

````cpp
/// repeats. Empty for an empty polyline. Throws std::invalid_argument for a nonfinite point,
````

Before: `std::vector<GridCell> corridor_cells(std::span<const Vec2> points, CorridorGrid grid, const ClearTest &clear);`

## Line 134

````cpp
/// an invalid grid, a cell beyond the range of int, or a segment that crosses more than 2^20
````

Before: `std::vector<GridCell> corridor_cells(std::span<const Vec2> points, CorridorGrid grid, const ClearTest &clear);`

## Line 135

````cpp
/// cells.
````

Before: `std::vector<GridCell> corridor_cells(std::span<const Vec2> points, CorridorGrid grid, const ClearTest &clear);`

## Line 138

````cpp
/// The portals between consecutive `cells`: their shared edge, each end pulled inwards by
````

Before: `std::vector<Portal> corridor_portals(std::span<const GridCell> cells, CorridorGrid grid, float margin);`

## Line 139

````cpp
/// `margin` times the cell's size along the edge. Throws std::invalid_argument for an invalid
````

Before: `std::vector<Portal> corridor_portals(std::span<const GridCell> cells, CorridorGrid grid, float margin);`

## Line 140

````cpp
/// grid, a margin outside [0, 0.5), or two consecutive cells that share no edge.
````

Before: `std::vector<Portal> corridor_portals(std::span<const GridCell> cells, CorridorGrid grid, float margin);`

## Line 143

````cpp
/// The funnel algorithm (simple stupid funnel): the shortest path from `start` to `goal` that
````

Before: `std::vector<Vec2> funnel(Vec2 start, Vec2 goal, std::span<const Portal> portals);`

## Line 144

````cpp
/// crosses each portal in order, bending only at portal ends. Returns the corners after
````

Before: `std::vector<Vec2> funnel(Vec2 start, Vec2 goal, std::span<const Portal> portals);`

## Line 145

````cpp
/// `start`, ending at `goal`. With `start` in the first cell of a corridor, `goal` in its
````

Before: `std::vector<Vec2> funnel(Vec2 start, Vec2 goal, std::span<const Portal> portals);`

## Line 146

````cpp
/// last and the corridor's portals, that is the shortest path inside the corridor. A corner
````

Before: `std::vector<Vec2> funnel(Vec2 start, Vec2 goal, std::span<const Portal> portals);`

## Line 147

````cpp
/// that lies on the line of the path is not one. Deterministic: ties go by the portal order.
````

Before: `std::vector<Vec2> funnel(Vec2 start, Vec2 goal, std::span<const Portal> portals);`

## Line 150

````cpp
/// Smooths `route`, the waypoints a planner returned after `start`, by `settings.method`.
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 151

````cpp
///
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 152

````cpp
/// The funnel methods tighten the route inside its corridor (corridor_cells(),
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 153

````cpp
/// corridor_portals(), funnel()); a taut segment that `clear` rejects splits the route at
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 154

````cpp
/// its middle waypoint, which the taut path then passes, until each part is taut and clear
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 155

````cpp
/// or one segment of the route. The spline methods run a centripetal Catmull-Rom spline
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 156

````cpp
/// (α = ½) through the corners, with mirrored end points, sampled every `spacing`; a span
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 157

````cpp
/// between two corners whose sampled segments `clear` does not all accept falls back to the
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 158

````cpp
/// straight segment between them.
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 159

````cpp
///
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 160

````cpp
/// The corner methods cut each interior corner of the shortcut path between a cut point on
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 161

````cpp
/// either leg: `chaikin` at the middle of a leg between two corners and at the start or goal
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 162

````cpp
/// of a leg that ends there, after `chaikin_rounds` rounds of cutting at a quarter and three
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 163

````cpp
/// quarters; `fillet` where an arc of `fillet_radius` is tangent to both legs, sampled every
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 164

````cpp
/// `spacing`. A fillet whose cut point would lie beyond those of `chaikin` keeps its corner
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 165

````cpp
/// sharp (SmoothedPath::sharp_corners), as does a U-turn. Each cut is tested with `clear`
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 166

````cpp
/// from the path's last point, through the straight part of the leg before it, to its last
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 167

````cpp
/// cut point (and on to the goal for the last corner); a cut that fails keeps its corner,
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 168

````cpp
/// and so does every cut before it whose straight run to that corner `clear` rejects.
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 169

````cpp
///
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 170

````cpp
/// So every segment of the result is one `clear` accepted or a segment of the route between
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 171

````cpp
/// two of its own waypoints, and a route whose segments are clear smooths to a clear path.
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 172

````cpp
///
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 173

````cpp
/// Lengths scale with the route and every tolerance is relative, so a route, grid and
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 174

````cpp
/// spacing scaled by a power of two, with a clearance test that scales alike, smooth to the
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 175

````cpp
/// same path scaled, bit for bit. Deterministic. Throws std::invalid_argument for invalid
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 176

````cpp
/// settings (validate()), a nonfinite `start` or waypoint, or a corridor_cells() failure.
````

Before: `SmoothedPath smooth_path(Vec2 start, std::span<const Vec2> route, const ClearTest &clear,`

## Line 180

````cpp
/// The pure-pursuit target policy: erases each leading waypoint, but the last, that lies
````

Before: `Vec2 pursuit_target(Vec2 position, std::vector<Vec2> &route, float lookahead);`

## Line 181

````cpp
/// within `lookahead` of `position` and that the mover is past along the segment after it
````

Before: `Vec2 pursuit_target(Vec2 position, std::vector<Vec2> &route, float lookahead);`

## Line 182

````cpp
/// (its offset from the waypoint points along that segment), and returns the
````

Before: `Vec2 pursuit_target(Vec2 position, std::vector<Vec2> &route, float lookahead);`

## Line 183

````cpp
/// point `lookahead` along the polyline from `position` through the waypoints left, or the
````

Before: `Vec2 pursuit_target(Vec2 position, std::vector<Vec2> &route, float lookahead);`

## Line 184

````cpp
/// last waypoint when that polyline is shorter. No visibility test: on a smoothed, sampled
````

Before: `Vec2 pursuit_target(Vec2 position, std::vector<Vec2> &route, float lookahead);`

## Line 185

````cpp
/// route the mover cuts no more than the look-ahead across its curves. Returns `position`
````

Before: `Vec2 pursuit_target(Vec2 position, std::vector<Vec2> &route, float lookahead);`

## Line 186

````cpp
/// for an empty route. Lengths scale with the route, bit for bit by a power of two. Throws
````

Before: `Vec2 pursuit_target(Vec2 position, std::vector<Vec2> &route, float lookahead);`

## Line 187

````cpp
/// std::invalid_argument for a nonfinite or nonpositive `lookahead` or a nonfinite
````

Before: `Vec2 pursuit_target(Vec2 position, std::vector<Vec2> &route, float lookahead);`

## Line 188

````cpp
/// `position`.
````

Before: `Vec2 pursuit_target(Vec2 position, std::vector<Vec2> &route, float lookahead);`

## Line 191

````cpp
/// pursuit_target() with a fixed `lookahead`, as a RouteTargetPolicy. Throws
````

Before: `inline auto pursuit(float lookahead) {`

## Line 192

````cpp
/// std::invalid_argument for a nonfinite or nonpositive `lookahead` here, before any call.
````

Before: `inline auto pursuit(float lookahead) {`

## Line 201

````cpp
/// A RoutePlanner that calls `planner` and smooths its route from the position it was
````

Before: `template <RoutePlanner Planner, std::predicate<Vec2, Vec2> Clear>`

## Line 202

````cpp
/// called with by smooth_path(). An empty route stays empty. When `fallbacks` is not null,
````

Before: `template <RoutePlanner Planner, std::predicate<Vec2, Vec2> Clear>`

## Line 203

````cpp
/// each plan adds its SmoothedPath::fallbacks to it; it must outlive the planner. Throws
````

Before: `template <RoutePlanner Planner, std::predicate<Vec2, Vec2> Clear>`

## Line 204

````cpp
/// std::invalid_argument for invalid settings here, before any plan.
````

Before: `template <RoutePlanner Planner, std::predicate<Vec2, Vec2> Clear>`

## Line 218

````cpp
// namespace kinetra
````
