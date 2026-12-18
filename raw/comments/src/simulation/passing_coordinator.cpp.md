# Comments of src/simulation/passing_coordinator.cpp

Raw material, not published: the comments removed from `src/simulation/passing_coordinator.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// Cells of the spatial grid across the formation range around a mover: few enough that a
````

Before: `constexpr float cells_per_formation_range = 8;`

## Line 13

````cpp
/// formation query visits a bounded number of cells, many enough that it does not return
````

Before: `constexpr float cells_per_formation_range = 8;`

## Line 14

````cpp
/// every mover of a dense crowd.
````

Before: `constexpr float cells_per_formation_range = 8;`

## Line 16

````cpp
/// Most cells a query may cover before the index scans its boxes one by one instead. Far
````

Before: `constexpr float largest_grid_query = 4096;`

## Line 17

````cpp
/// below SpatialGrid's own limit, so a query never throws, and still cheap per query.
````

Before: `constexpr float largest_grid_query = 4096;`

## Line 19

````cpp
/// Largest cell coordinate the grid is used for: SpatialGrid rejects more than ±10^9, and a
````

Before: `constexpr float largest_grid_coordinate = 1e8f;`

## Line 20

````cpp
/// stored box or query beyond this scans instead.
````

Before: `constexpr float largest_grid_coordinate = 1e8f;`

## Line 22

````cpp
/// Tolerance on the length of a heading, which must be one or zero.
````

Before: `constexpr float heading_tolerance = 1e-3f;`

## Line 47

````cpp
/// How far ahead plans are formed: the horizon in steps, at least long enough for two lane
````

Before: `struct FormationReach {`

## Line 48

````cpp
/// changes before the movers meet, and the distance around a mover within which an oncoming
````

Before: `struct FormationReach {`

## Line 49

````cpp
/// one can conflict within it. `largest` is the length of the largest half extents.
````

Before: `struct FormationReach {`

## Line 62

````cpp
/// `point` moved by `offset` in one addition per axis. An axis whose offset is zero keeps its
````

Before: `Vec2 moved(Vec2 point, Vec2 offset) {`

## Line 63

````cpp
/// bits: -0 + 0 is +0, and a rebase along one axis must not change the other.
````

Before: `Vec2 moved(Vec2 point, Vec2 offset) {`

## Line 68

````cpp
/// Target of one participant in its current phase, ignoring a wait.
````

Before: `Vec2 lane_target(const PassingLane &lane, bool crossing) {`

## Line 72

````cpp
// namespace
````

Before: `std::vector<PassingEvent> PassingCoordinator::step(std::span<const PassingMover> movers,`

## Line 104

````cpp
// A cell near the largest footprint, or a fraction of the formation range when that is
````

Before: `const float cell =`

## Line 105

````cpp
// longer, keeps the formation queries to a few cells for any scale and tuning: a range
````

Before: `const float cell =`

## Line 106

````cpp
// set by slow braking (speed²/acceleration) would otherwise span more cells than the grid
````

Before: `const float cell =`

## Line 107

````cpp
// allows. Guard and lane queries follow a plan's legs, which a participant far from its
````

Before: `const float cell =`

## Line 108

````cpp
// lanes makes arbitrarily long; Neighbors::query scans those.
````

Before: `const float cell =`

## Line 121

````cpp
// An absent mover's index may get a new occupant, which must not inherit a retry delay.
````

Before: `for (std::size_t id = 0; id < movers.size(); ++id)`

## Line 141

````cpp
// The grid returns sorted positions, and ids is ascending, so the result stays sorted.
````

Before: `for (auto &position : found)`

## Line 160

````cpp
// A caller cancels when a new occupant takes the index, which must not wait for its
````

Before: `if (mover < retry_.size())`

## Line 161

````cpp
// predecessor's retry delay.
````

Before: `if (mover < retry_.size())`

## Line 171

````cpp
// The caller renumbers its movers after clear(), so no delay may stay with an index.
````

Before: `std::fill(retry_.begin(), retry_.end(), std::uint64_t{0});`

## Line 181

````cpp
// Every point moves by one addition per axis, so it rounds at most once. Only points move:
````

Before: `for (auto &plan : plans_) {`

## Line 182

````cpp
// the counters, retry delays and ids count steps and name indices, which no origin
````

Before: `for (auto &plan : plans_) {`

## Line 183

````cpp
// changes, and the one distance a plan keeps, best_remaining, is a difference of points.
````

Before: `for (auto &plan : plans_) {`

## Line 218

````cpp
// After a failed plan the movers wait before they try again, so they do not thrash.
````

Before: `const bool failed = outcome != PassingOutcome::completed && outcome != PassingOutcome::cancelled;`

## Line 219

````cpp
// After a completed or cancelled one they may pass the next oncoming mover at once:
````

Before: `const bool failed = outcome != PassingOutcome::completed && outcome != PassingOutcome::cancelled;`

## Line 220

````cpp
// waiting only lets it come too close for a plan.
````

Before: `const bool failed = outcome != PassingOutcome::completed && outcome != PassingOutcome::cancelled;`

## Line 231

````cpp
// A neighbor ahead matters while its footprint can reach a remaining leg within the horizon.
````

Before: `const float margin =`

## Line 236

````cpp
// The first reason found ends the plan.
````

Before: `std::optional<PassingOutcome> outcome;`

## Line 306

````cpp
// A stationary mover is an obstruction regardless of passing priority.
````

Before: `if (!stationary && !yields_to(plan, other))`

## Line 320

````cpp
// Within the braking distance the lane ahead reserves, so the stop needs no
````

Before: `plan.hold[side] = lane_guard.braking_target();`

## Line 321

````cpp
// more than the acceleration limit and the participant does not overshoot.
````

Before: `plan.hold[side] = lane_guard.braking_target();`

## Line 342

````cpp
// Look far enough ahead to fit two lane changes before the movers meet.
````

Before: `const auto [horizon, range] = formation_reach(settings, largest);`

## Line 358

````cpp
// Oncoming movers whose closest approach, at full speed, would bring them into contact,
````

Before: `std::vector<std::pair<float, std::size_t>> candidates;`

## Line 359

````cpp
// nearest in time first.
````

Before: `std::vector<std::pair<float, std::size_t>> candidates;`

## Line 398

````cpp
// Each participant's two legs must stay clear of the caller's world, of third movers and
````

Before: `for (std::size_t side = 0; side < 2; ++side) {`

## Line 399

````cpp
// of the space other plans reserved; the swept areas are recorded in `plan.space`.
````

Before: `for (std::size_t side = 0; side < 2; ++side) {`

## Line 422

````cpp
// namespace kinetra
````
