# Comments of src/simulation/path_smoothing.cpp

Raw material, not published: the comments removed from `src/simulation/path_smoothing.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// More cells than one segment of a game's route crosses; a grid this fine for its route is a
````

Before: `constexpr std::int64_t max_corridor_cells = std::int64_t{1} << 20;`

## Line 16

````cpp
/// caller's error, reported before the walk allocates the corridor.
````

Before: `constexpr std::int64_t max_corridor_cells = std::int64_t{1} << 20;`

## Line 18

````cpp
/// Two crossings of a segment with a column and a row edge closer than this fraction of a
````

Before: `constexpr float corner_tolerance = 1.f / 1024;`

## Line 19

````cpp
/// cell pass the corner between them: a grid route's diagonal step goes through a corner
````

Before: `constexpr float corner_tolerance = 1.f / 1024;`

## Line 20

````cpp
/// exactly, and rounding must not decide which side cell the corridor takes.
````

Before: `constexpr float corner_tolerance = 1.f / 1024;`

## Line 22

````cpp
/// At most this many samples per span of a curve, however small the spacing against it.
````

Before: `constexpr int max_span_samples = 1024;`

## Line 48

````cpp
/// The corridor under construction: cells in order, and where each one stands, so a cell
````

Before: `class Corridor {`

## Line 49

````cpp
/// reached again cuts the loop since its first visit.
````

Before: `class Corridor {`

## Line 74

````cpp
/// The parameter along `a` to `b` (0 at `a`, 1 at `b`) where the segment crosses the edge
````

Before: `float crossing(float a, float delta, int index, int step, float origin, float cell) {`

## Line 75

````cpp
/// of cell index `index` it heads for, by `step`, on one axis; infinite without motion on
````

Before: `float crossing(float a, float delta, int index, int step, float origin, float cell) {`

## Line 76

````cpp
/// that axis. Computed from the index each time, so no error accumulates along a long walk.
````

Before: `float crossing(float a, float delta, int index, int step, float origin, float cell) {`

## Line 84

````cpp
/// Walks the cells from the cell of `a` to that of `b` along the segment (Amanatides and
````

Before: `void walk(Vec2 a, Vec2 b, CorridorGrid grid, const ClearTest &clear, Corridor &corridor) {`

## Line 85

````cpp
/// Woo), pushing each cell after the first onto `corridor`.
````

Before: `void walk(Vec2 a, Vec2 b, CorridorGrid grid, const ClearTest &clear, Corridor &corridor) {`

## Line 96

````cpp
// A tie is measured in cells crossed, so it does not depend on the segment's length.
````

Before: `const float tie = corner_tolerance * std::min(step_x ? grid.cell.x / std::abs(delta.x) : 1.f,`

## Line 99

````cpp
// Every step moves one index towards the end cell, so the walk ends there.
````

Before: `while (!(current == end)) {`

## Line 106

````cpp
// Through a corner: one side cell keeps the corridor connected by edges. The
````

Before: `const GridCell side_x{current.row, current.column + step_x};`

## Line 107

````cpp
// column's neighbor unless the clearance test rejects the way through it.
````

Before: `const GridCell side_x{current.row, current.column + step_x};`

## Line 125

````cpp
/// The corridor and portals of `points`, then the funnel's corners after the first point.
````

Before: `std::vector<Vec2> taut_corners(std::span<const Vec2> points, const PathSmoothingSettings &settings,`

## Line 133

````cpp
/// Appends the taut path from points[0] to points.back() to `out`, the corners after the
````

Before: `void append_taut(std::span<const Vec2> points, const PathSmoothingSettings &settings, const ClearTest &clear,`

## Line 134

````cpp
/// first point. A taut path with a segment `clear` rejects is split at its middle point and
````

Before: `void append_taut(std::span<const Vec2> points, const PathSmoothingSettings &settings, const ClearTest &clear,`

## Line 135

````cpp
/// each half is tightened alone, down to single segments of the route, which stay as they are.
````

Before: `void append_taut(std::span<const Vec2> points, const PathSmoothingSettings &settings, const ClearTest &clear,`

## Line 162

````cpp
/// Linear blend of `a` at parameter `ta` and `b` at `tb`, evaluated at `t`. The weights are
````

Before: `Vec2 blend(Vec2 a, Vec2 b, float ta, float tb, float t) {`

## Line 163

````cpp
/// ratios of parameters, so they do not change when the points are scaled.
````

Before: `Vec2 blend(Vec2 a, Vec2 b, float ta, float tb, float t) {`

## Line 168

````cpp
/// Whether the centripetal spline from p1 to p2 is the straight segment: each neighbor that
````

Before: `bool straight(Vec2 p0, Vec2 p1, Vec2 p2, Vec2 p3, bool first, bool last) {`

## Line 169

````cpp
/// is not a mirrored end lies on the line, before p1 or after p2.
````

Before: `bool straight(Vec2 p0, Vec2 p1, Vec2 p2, Vec2 p3, bool first, bool last) {`

## Line 177

````cpp
/// Appends the samples of the centripetal Catmull-Rom spline through `corners` after the
````

Before: `void append_spline(std::span<const Vec2> corners, float spacing, const ClearTest &clear,`

## Line 178

````cpp
/// first corner. A span whose sampled segments `clear` does not all accept is the straight
````

Before: `void append_spline(std::span<const Vec2> corners, float spacing, const ClearTest &clear,`

## Line 179

````cpp
/// segment between its corners instead.
````

Before: `void append_spline(std::span<const Vec2> corners, float spacing, const ClearTest &clear,`

## Line 189

````cpp
// Mirrored end points, so the curve leaves the start and reaches the goal along its
````

Before: `const Vec2 p0 = first ? p1 + (p1 - p2) : corners[k - 1];`

## Line 190

````cpp
// chord.
````

Before: `const Vec2 p0 = first ? p1 + (p1 - p2) : corners[k - 1];`

## Line 193

````cpp
// Knot intervals are the square roots of the chords (α = ½), measured in spacings so
````

Before: `const float t0 = 0;`

## Line 194

````cpp
// the parameters do not change when the route is scaled.
````

Before: `const float t0 = 0;`

## Line 208

````cpp
// Barry and Goldman's pyramid for a nonuniform Catmull-Rom spline.
````

Before: `const Vec2 a1 = blend(p0, p1, t0, t1, t);`

## Line 235

````cpp
/// `start` followed by `rest`, without consecutive equal points: a spline needs distinct
````

Before: `std::vector<Vec2> distinct_corners(Vec2 start, std::span<const Vec2> rest) {`

## Line 236

````cpp
/// corners.
````

Before: `std::vector<Vec2> distinct_corners(Vec2 start, std::span<const Vec2> rest) {`

## Line 240

````cpp
// An equal point replaces the one before, so the last corner keeps the route's bits.
````

Before: `if (point == corners.back())`

## Line 249

````cpp
/// A corner of a corner method: the points of its cut, from the cut point on the leg before
````

Before: `struct CornerCut {`

## Line 250

````cpp
/// the corner to the cut point on the leg after it, both included; none for a corner that
````

Before: `struct CornerCut {`

## Line 251

````cpp
/// stays, and whether it stays because the cut does not fit (a sharp corner).
````

Before: `struct CornerCut {`

## Line 257

````cpp
/// Where a corner method may put the cut point of `corner` on the leg to `next`: the leg's
````

Before: `Vec2 cut_bound(Vec2 corner, Vec2 next, bool whole) {`

## Line 258

````cpp
/// middle between two corners, or the leg's far end when that is the start or the goal.
````

Before: `Vec2 cut_bound(Vec2 corner, Vec2 next, bool whole) {`

## Line 259

````cpp
/// `whole` is whether the leg ends at the start or goal.
````

Before: `Vec2 cut_bound(Vec2 corner, Vec2 next, bool whole) {`

## Line 264

````cpp
/// Chaikin's corner cutting of the corner `corner` between the cut points `a` and `b`:
````

Before: `CornerCut chaikin_cut(Vec2 a, Vec2 corner, Vec2 b, int rounds) {`

## Line 265

````cpp
/// `rounds` rounds at a quarter and three quarters of each segment, the ends kept.
````

Before: `CornerCut chaikin_cut(Vec2 a, Vec2 corner, Vec2 b, int rounds) {`

## Line 274

````cpp
// The first segment keeps its start and the last its end, so a cut next to either
````

Before: `if (i > 0)`

## Line 275

````cpp
// would be a point on a straight line.
````

Before: `if (i > 0)`

## Line 287

````cpp
/// A circular arc of `radius` tangent to the legs from `before` to `corner` and from `corner`
````

Before: `CornerCut fillet_cut(Vec2 before, Vec2 corner, Vec2 after, float limit_in, float limit_out, float radius,`

## Line 288

````cpp
/// to `after`, sampled at most every `spacing` along it, from tangent point to tangent point;
````

Before: `CornerCut fillet_cut(Vec2 before, Vec2 corner, Vec2 after, float limit_in, float limit_out, float radius,`

## Line 289

````cpp
/// sharp when its tangent points lie beyond `limit_in` or `limit_out` from the corner or
````

Before: `CornerCut fillet_cut(Vec2 before, Vec2 corner, Vec2 after, float limit_in, float limit_out, float radius,`

## Line 290

````cpp
/// the corner turns back on itself.
````

Before: `CornerCut fillet_cut(Vec2 before, Vec2 corner, Vec2 after, float limit_in, float limit_out, float radius,`

## Line 299

````cpp
// tan(θ / 2) of the turn θ, from its sine and cosine; a U-turn has none.
````

Before: `const float half_turn_tangent = std::abs(sine) / (1 + cosine);`

## Line 308

````cpp
// Toward the inside of the turn: left of the leg in for a left turn.
````

Before: `const Vec2 inside = perpendicular(u) * sign;`

## Line 316

````cpp
// Each sample turns the arm from the first tangent point anew, so no error accumulates.
````

Before: `const float angle = sign * turn * (float(i) / float(count));`

## Line 326

````cpp
/// Appends the path through `corners` (the first one the start) with each interior corner
````

Before: `template <class CutAt>`

## Line 327

````cpp
/// cut by `cut_at(k)`, after the start. A cut is tested from the path's last point through
````

Before: `template <class CutAt>`

## Line 328

````cpp
/// its points (and on to the goal for the last corner); one that fails keeps its corner, as
````

Before: `template <class CutAt>`

## Line 329

````cpp
/// does a sharp one. Before a kept corner is appended, the segment into it must be a whole
````

Before: `template <class CutAt>`

## Line 330

````cpp
/// leg between two corners or one `clear` accepts; else the cut before it is undone and its
````

Before: `template <class CutAt>`

## Line 331

````cpp
/// corner kept, in turn.
````

Before: `template <class CutAt>`

## Line 342

````cpp
// The path ends at corner `at_corner` while `on_corner`, else at the end of the last cut.
````

Before: `bool on_corner = true;`

## Line 347

````cpp
// An equal point replaces the one before, so a corner keeps its bits.
````

Before: `if (!out.empty() && out.back() == point)`

## Line 364

````cpp
// The path ends at the cut of the corner before `target`: undo it and keep that
````

Before: `const Piece piece = pieces.back();`

## Line 365

````cpp
// corner first.
````

Before: `const Piece piece = pieces.back();`

## Line 409

````cpp
// namespace
````

Before: `void validate(const PathSmoothingSettings &settings) {`

## Line 522

````cpp
// Travelling along +X, +Y is to the left.
````

Before: `portals.push_back(columns > 0 ? Portal{{x, high}, {x, low}} : Portal{{x, low}, {x, high}});`

## Line 528

````cpp
// Travelling along +Y, -X is to the left.
````

Before: `portals.push_back(rows > 0 ? Portal{{low, y}, {high, y}} : Portal{{high, y}, {low, y}});`

## Line 536

````cpp
// The start and the goal are portals of one point at either end of the sequence.
````

Before: `const std::size_t count = portals.size() + 2;`

## Line 554

````cpp
// The right side tightens when its new end lies counterclockwise of it.
````

Before: `if (cross(right - apex, next_right - apex) >= 0) {`

## Line 560

````cpp
// The right side crossed the left: the left end is a corner, and the scan
````

Before: `apex = left;`

## Line 561

````cpp
// restarts from it.
````

Before: `apex = left;`

## Line 571

````cpp
// The left side tightens when its new end lies clockwise of it.
````

Before: `if (cross(left - apex, next_left - apex) <= 0) {`

## Line 588

````cpp
// A corner exactly on the line through its neighbors, heading on, bends nothing.
````

Before: `std::vector<Vec2> bends;`

## Line 636

````cpp
// Every waypoint is the start itself: the route's last one is the path.
````

Before: `result.waypoints.push_back(route.back());`

## Line 670

````cpp
// namespace kinetra
````
