# Comments of include/kinetra/simulation/weighted_grid.h

Raw material, not published: the comments removed from `include/kinetra/simulation/weighted_grid.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// The sight test of WeightedGrid::any_angle_path(): when a leg may run straight past cells.
````

Before: `struct AnyAngleOptions {`

## Line 14

````cpp
/// Half extents of the footprint in grid world units, as in WeightedGrid::path(). Zero is
````

Before: `Vec2 half_extents{};`

## Line 15

````cpp
/// a point.
````

Before: `Vec2 half_extents{};`

## Line 17

````cpp
/// Added to both half extents for a leg in sight only, in grid world units, so an
````

Before: `float clearance{};`

## Line 18

````cpp
/// any-angle leg keeps that distance from blocked cells and the grid's edge. A move to a
````

Before: `float clearance{};`

## Line 19

````cpp
/// neighboring cell that is not in sight is still taken as path() takes it.
````

Before: `float clearance{};`

## Line 21

````cpp
/// Cells a leg in sight may not overlap, beside the blocked ones: a leg from `from` to `to`
````

Before: `std::function<bool(int cell, Vec2 from, Vec2 to)> forbidden;`

## Line 22

````cpp
/// is in sight only if its footprint, grown by the clearance, overlaps no cell for which
````

Before: `std::function<bool(int cell, Vec2 from, Vec2 to)> forbidden;`

## Line 23

````cpp
/// `forbidden(cell, from, to)` is true. Called for cells near the leg, any number of times;
````

Before: `std::function<bool(int cell, Vec2 from, Vec2 to)> forbidden;`

## Line 24

````cpp
/// it must not change the grid. Empty forbids no cell. A caller's own rule goes here, such
````

Before: `std::function<bool(int cell, Vec2 from, Vec2 to)> forbidden;`

## Line 25

````cpp
/// as a leg that may not pass along a place it does not end at.
````

Before: `std::function<bool(int cell, Vec2 from, Vec2 to)> forbidden;`

## Line 29

````cpp
/// Eight-neighbor A* with rectangular cells and nonnegative congestion costs.
````

Before: `class WeightedGrid {`

## Line 30

````cpp
/// Blocked cells and both side cells of a diagonal are excluded. Coordinates outside
````

Before: `class WeightedGrid {`

## Line 31

````cpp
/// the grid are rejected; unreachable endpoints return an empty path.
````

Before: `class WeightedGrid {`

## Line 32

````cpp
///
````

Before: `class WeightedGrid {`

## Line 33

````cpp
/// Positions are in the caller's world units with the grid's corner at (0, 0); cell ids
````

Before: `class WeightedGrid {`

## Line 34

````cpp
/// are row-major, `y * width() + x`. An edge costs its length times (1 + the weight of the
````

Before: `class WeightedGrid {`

## Line 35

````cpp
/// cell it enters). All cells start free with weight zero.
````

Before: `class WeightedGrid {`

## Line 38

````cpp
/// Covers `dimension` with whole cells of `cell_size`; a partial last row or column is
````

Before: `WeightedGrid(Vec2 dimension, Vec2 cell_size);`

## Line 39

````cpp
/// dropped. Throws std::invalid_argument for nonfinite or nonpositive sizes, a dimension
````

Before: `WeightedGrid(Vec2 dimension, Vec2 cell_size);`

## Line 40

````cpp
/// smaller than one cell, more than 100,000 cells per axis or more than a million cells.
````

Before: `WeightedGrid(Vec2 dimension, Vec2 cell_size);`

## Line 42

````cpp
/// Number of columns.
````

Before: `int width() const { return width_; }`

## Line 44

````cpp
/// Number of rows.
````

Before: `int height() const { return height_; }`

## Line 46

````cpp
/// Size of one cell in world units, with the bits passed to the constructor.
````

Before: `Vec2 cell_size() const { return cell_size_; }`

## Line 48

````cpp
/// Id of the cell containing `position`, or -1 when it is outside the grid or nonfinite.
````

Before: `int cell(Vec2 position) const;`

## Line 50

````cpp
/// Center of cell `cell`; throws std::out_of_range for an invalid id.
````

Before: `Vec2 center(int cell) const;`

## Line 52

````cpp
/// Whether `cell` is blocked; ids outside the grid count as blocked.
````

Before: `bool blocked(int cell) const;`

## Line 54

````cpp
/// Blocks or frees `cell`; throws std::out_of_range for an invalid id.
````

Before: `void block(int cell, bool blocked = true);`

## Line 56

````cpp
/// Replaces all weights at once, indexed by cell id. Throws std::invalid_argument, and
````

Before: `void weights(std::span<const float> values);`

## Line 57

````cpp
/// keeps the old weights, unless there is one finite nonnegative value per cell.
````

Before: `void weights(std::span<const float> values);`

## Line 59

````cpp
/// Weight of `cell`; throws std::out_of_range for an invalid id.
````

Before: `float weight(int cell) const;`

## Line 61

````cpp
/// Exact swept axis-aligned footprint; touching a surface is permitted.
````

Before: `bool clear(Vec2 start, Vec2 goal, Vec2 half_extents = {}) const;`

## Line 62

````cpp
///
````

Before: `bool clear(Vec2 start, Vec2 goal, Vec2 half_extents = {}) const;`

## Line 63

````cpp
/// True when a rectangle of `half_extents` moving from `start` to `goal` stays inside the
````

Before: `bool clear(Vec2 start, Vec2 goal, Vec2 half_extents = {}) const;`

## Line 64

````cpp
/// grid and enters no blocked cell. Throws std::invalid_argument for nonfinite points or
````

Before: `bool clear(Vec2 start, Vec2 goal, Vec2 half_extents = {}) const;`

## Line 65

````cpp
/// negative half extents.
````

Before: `bool clear(Vec2 start, Vec2 goal, Vec2 half_extents = {}) const;`

## Line 67

````cpp
/// Cheapest route for a footprint of `half_extents` from `start` to `goal`. Returns
````

Before: `std::vector<Vec2> path(Vec2 start, Vec2 goal, Vec2 half_extents = {}) const;`

## Line 68

````cpp
/// waypoints after `start`: cell centers, then the exact `goal`. Empty when an endpoint
````

Before: `std::vector<Vec2> path(Vec2 start, Vec2 goal, Vec2 half_extents = {}) const;`

## Line 69

````cpp
/// is nonfinite, blocked or outside the grid, or no route exists. Throws
````

Before: `std::vector<Vec2> path(Vec2 start, Vec2 goal, Vec2 half_extents = {}) const;`

## Line 70

````cpp
/// std::invalid_argument for negative half extents.
````

Before: `std::vector<Vec2> path(Vec2 start, Vec2 goal, Vec2 half_extents = {}) const;`

## Line 72

````cpp
/// Any-angle route (Theta*) for a footprint from `start` to `goal`: path()'s search, where
````

Before: `std::vector<Vec2> any_angle_path(Vec2 start, Vec2 goal, const AnyAngleOptions &options = {}) const;`

## Line 73

````cpp
/// a cell may instead be reached straight from its predecessor's predecessor, past at
````

Before: `std::vector<Vec2> any_angle_path(Vec2 start, Vec2 goal, const AnyAngleOptions &options = {}) const;`

## Line 74

````cpp
/// least one cell, when that leg is in sight, so legs leave the grid's eight directions.
````

Before: `std::vector<Vec2> any_angle_path(Vec2 start, Vec2 goal, const AnyAngleOptions &options = {}) const;`

## Line 75

````cpp
/// A leg is in sight when the footprint of `options.half_extents` grown by
````

Before: `std::vector<Vec2> any_angle_path(Vec2 start, Vec2 goal, const AnyAngleOptions &options = {}) const;`

## Line 76

````cpp
/// `options.clearance` clears it (`clear(from, to, grown)`, where touching is permitted)
````

Before: `std::vector<Vec2> any_angle_path(Vec2 start, Vec2 goal, const AnyAngleOptions &options = {}) const;`

## Line 77

````cpp
/// and overlaps no cell that `options.forbidden` takes.
````

Before: `std::vector<Vec2> any_angle_path(Vec2 start, Vec2 goal, const AnyAngleOptions &options = {}) const;`

## Line 78

````cpp
///
````

Before: `std::vector<Vec2> any_angle_path(Vec2 start, Vec2 goal, const AnyAngleOptions &options = {}) const;`

## Line 79

````cpp
/// Endpoints, moves to a neighboring cell and their costs are those of path(); a leg in
````

Before: `std::vector<Vec2> any_angle_path(Vec2 start, Vec2 goal, const AnyAngleOptions &options = {}) const;`

## Line 80

````cpp
/// sight costs its length in each cell its line crosses times one plus that cell's weight.
````

Before: `std::vector<Vec2> any_angle_path(Vec2 start, Vec2 goal, const AnyAngleOptions &options = {}) const;`

## Line 81

````cpp
/// A leg in sight is taken over moves of the same cost. Returns waypoints after `start`,
````

Before: `std::vector<Vec2> any_angle_path(Vec2 start, Vec2 goal, const AnyAngleOptions &options = {}) const;`

## Line 82

````cpp
/// the corners of the route at cell centers, then the exact `goal`. Every leg is clear for
````

Before: `std::vector<Vec2> any_angle_path(Vec2 start, Vec2 goal, const AnyAngleOptions &options = {}) const;`

## Line 83

````cpp
/// `options.half_extents`. On a grid without weights the route is never longer than
````

Before: `std::vector<Vec2> any_angle_path(Vec2 start, Vec2 goal, const AnyAngleOptions &options = {}) const;`

## Line 84

````cpp
/// path()'s, but for rounding; where no leg is in sight, as when `options.forbidden` takes
````

Before: `std::vector<Vec2> any_angle_path(Vec2 start, Vec2 goal, const AnyAngleOptions &options = {}) const;`

## Line 85

````cpp
/// every cell, it is path()'s route. Deterministic. Empty when path() is; throws
````

Before: `std::vector<Vec2> any_angle_path(Vec2 start, Vec2 goal, const AnyAngleOptions &options = {}) const;`

## Line 86

````cpp
/// std::invalid_argument for negative or nonfinite half extents or clearance.
````

Before: `std::vector<Vec2> any_angle_path(Vec2 start, Vec2 goal, const AnyAngleOptions &options = {}) const;`

## Line 88

````cpp
/// Cheapest route from `start` to the nearest cell, by route cost, that `accept` takes:
````

Before: `std::vector<Vec2> search(Vec2 start, const std::function<bool(int cell)> &accept,`

## Line 89

````cpp
/// a search for a cell with a property (cover, a free spot, an exit) rather than for a
````

Before: `std::vector<Vec2> search(Vec2 start, const std::function<bool(int cell)> &accept,`

## Line 90

````cpp
/// known goal. Costs and moves are those of path().
````

Before: `std::vector<Vec2> search(Vec2 start, const std::function<bool(int cell)> &accept,`

## Line 91

````cpp
///
````

Before: `std::vector<Vec2> search(Vec2 start, const std::function<bool(int cell)> &accept,`

## Line 92

````cpp
/// Cells are offered to `accept` once each, in nondecreasing route cost, the cell of
````

Before: `std::vector<Vec2> search(Vec2 start, const std::function<bool(int cell)> &accept,`

## Line 93

````cpp
/// `start` first, so a predicate that counts the cells it sees is well defined. A route
````

Before: `std::vector<Vec2> search(Vec2 start, const std::function<bool(int cell)> &accept,`

## Line 94

````cpp
/// enters only free cells that `enter` admits; an empty `enter` admits every free cell,
````

Before: `std::vector<Vec2> search(Vec2 start, const std::function<bool(int cell)> &accept,`

## Line 95

````cpp
/// and the cell of `start` is always admitted. Returns waypoints after `start`: cell
````

Before: `std::vector<Vec2> search(Vec2 start, const std::function<bool(int cell)> &accept,`

## Line 96

````cpp
/// centers, ending at the center of the accepted cell (only that center when the start's
````

Before: `std::vector<Vec2> search(Vec2 start, const std::function<bool(int cell)> &accept,`

## Line 97

````cpp
/// own cell is accepted). Empty when `start` is nonfinite, blocked or outside the grid, or
````

Before: `std::vector<Vec2> search(Vec2 start, const std::function<bool(int cell)> &accept,`

## Line 98

````cpp
/// no reachable admitted cell is accepted. Throws std::invalid_argument for negative half
````

Before: `std::vector<Vec2> search(Vec2 start, const std::function<bool(int cell)> &accept,`

## Line 99

````cpp
/// extents. The predicates must not change the grid.
````

Before: `std::vector<Vec2> search(Vec2 start, const std::function<bool(int cell)> &accept,`

## Line 102

````cpp
/// Merged boundary edges of the free-cell union, including outer boundaries.
````

Before: `std::vector<Segment> borders() const;`

## Line 105

````cpp
/// Writes the state that changes while running to `out` (state_text.h); the rules it was
````

Before: `void store_state(StateWriter &out) const;`

## Line 106

````cpp
/// built with are not part of it.
````

Before: `void store_state(StateWriter &out) const;`

## Line 108

````cpp
/// Reads what store_state() wrote into an object built with the same rules, after which it
````

Before: `void restore_state(StateReader &in);`

## Line 109

````cpp
/// behaves as the stored one did. Throws std::runtime_error for text it did not write.
````

Before: `void restore_state(StateReader &in);`

## Line 113

````cpp
/// Best-first expansion shared by path(), search() and any_angle_path(): settles cells
````

Before: `template <typename Point, typename Heuristic, typename Accept, typename Enter, typename Shortcut>`

## Line 114

````cpp
/// from `first` in order of cost plus `heuristic`, and returns the route to the first
````

Before: `template <typename Point, typename Heuristic, typename Accept, typename Enter, typename Shortcut>`

## Line 115

````cpp
/// settled cell that `accept` takes, ending at `point` of that cell. A cell is reached from
````

Before: `template <typename Point, typename Heuristic, typename Accept, typename Enter, typename Shortcut>`

## Line 116

````cpp
/// the cell it neighbors, or, where `shortcut` gives a finite cost for the leg from that
````

Before: `template <typename Point, typename Heuristic, typename Accept, typename Enter, typename Shortcut>`

## Line 117

````cpp
/// cell's predecessor, straight from the predecessor when that is cheaper. Defined and
````

Before: `template <typename Point, typename Heuristic, typename Accept, typename Enter, typename Shortcut>`

## Line 118

````cpp
/// used in the .cpp only.
````

Before: `template <typename Point, typename Heuristic, typename Accept, typename Enter, typename Shortcut>`

## Line 122

````cpp
/// Whether a box of `half_extents` swept from `start` to `goal` overlaps, with positive
````

Before: `template <typename Hit> bool touches(Vec2 start, Vec2 goal, Vec2 half_extents, Hit hit) const;`

## Line 123

````cpp
/// area, a cell of the grid that `hit` takes. The sweep must lie within the grid. Defined
````

Before: `template <typename Hit> bool touches(Vec2 start, Vec2 goal, Vec2 half_extents, Hit hit) const;`

## Line 124

````cpp
/// and used in the .cpp only.
````

Before: `template <typename Hit> bool touches(Vec2 start, Vec2 goal, Vec2 half_extents, Hit hit) const;`

## Line 129

````cpp
// One byte per cell, nonzero when blocked: clear() tests every cell its box covers, and a
````

Before: `std::vector<unsigned char> blocked_;`

## Line 130

````cpp
// byte is read without the shift and mask of a packed bit.
````

Before: `std::vector<unsigned char> blocked_;`

## Line 135

````cpp
/// Clearance and lookahead settings for following a WeightedGrid route.
````

Before: `struct GridRouteOptions {`

## Line 137

````cpp
/// Distance budget in grid world units. Zero still permits skipping visible waypoints.
````

Before: `float lookahead{};`

## Line 139

````cpp
/// Half extents of the swept axis-aligned footprint in grid world units. Zero uses a point.
````

Before: `Vec2 half_extents{};`

## Line 141

````cpp
/// How waypoints are found to lie on the ray from `position` through the first one, which
````

Before: `Predicates predicates{Predicates::filtered};`

## Line 142

````cpp
/// lets route_target() skip them together: by the cross product in double, the default, or
````

Before: `Predicates predicates{Predicates::filtered};`

## Line 143

````cpp
/// exactly by orient2d().
````

Before: `Predicates predicates{Predicates::filtered};`

## Line 147

````cpp
/// Erases leading waypoints whose successor is reachable by a direct swept segment from `position`.
````

Before: `Vec2 route_target(Vec2 position, std::vector<Vec2> &route, const WeightedGrid &grid,`

## Line 148

````cpp
/// Returns the first remaining waypoint or a visible point up to `options.lookahead` units along
````

Before: `Vec2 route_target(Vec2 position, std::vector<Vec2> &route, const WeightedGrid &grid,`

## Line 149

````cpp
/// the route via that waypoint. Returns the exact final waypoint when only it remains, or
````

Before: `Vec2 route_target(Vec2 position, std::vector<Vec2> &route, const WeightedGrid &grid,`

## Line 150

````cpp
/// `position` when the route is empty.
````

Before: `Vec2 route_target(Vec2 position, std::vector<Vec2> &route, const WeightedGrid &grid,`

## Line 151

````cpp
///
````

Before: `Vec2 route_target(Vec2 position, std::vector<Vec2> &route, const WeightedGrid &grid,`

## Line 152

````cpp
/// Use grid coordinates and a valid route whose first waypoint is reachable from `position`.
````

Before: `Vec2 route_target(Vec2 position, std::vector<Vec2> &route, const WeightedGrid &grid,`

## Line 153

````cpp
/// Clearance follows `grid.clear`; grid weights and search predicates do not affect shortcuts.
````

Before: `Vec2 route_target(Vec2 position, std::vector<Vec2> &route, const WeightedGrid &grid,`

## Line 154

````cpp
/// The caller owns arrival and replanning after grid changes. Throws std::invalid_argument
````

Before: `Vec2 route_target(Vec2 position, std::vector<Vec2> &route, const WeightedGrid &grid,`

## Line 155

````cpp
/// for nonfinite `position`, nonfinite or negative option values or an unknown Predicates value,
````

Before: `Vec2 route_target(Vec2 position, std::vector<Vec2> &route, const WeightedGrid &grid,`

## Line 156

````cpp
/// before erasing any waypoints.
````

Before: `Vec2 route_target(Vec2 position, std::vector<Vec2> &route, const WeightedGrid &grid,`

## Line 159

````cpp
// namespace kinetra
````
