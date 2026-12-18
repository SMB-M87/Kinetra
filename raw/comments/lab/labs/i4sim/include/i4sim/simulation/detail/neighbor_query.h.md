# Comments of labs/i4sim/include/i4sim/simulation/detail/neighbor_query.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/neighbor_query.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// The snapshot of a motion tick, a system of the tick: every mover's body before any mover
````

Before: `class SnapshotBodies {`

## Line 17

````cpp
/// moves, its bounds, and a spatial index over those bounds.
````

Before: `class SnapshotBodies {`

## Line 18

````cpp
///
````

Before: `class SnapshotBodies {`

## Line 19

````cpp
/// Every mover steers against this one snapshot, so what a mover steers around does not
````

Before: `class SnapshotBodies {`

## Line 20

````cpp
/// depend on mover order. In it a held or standing mover is a fixed body without velocity,
````

Before: `class SnapshotBodies {`

## Line 21

````cpp
/// and a mover that holds the right of way is a fixed body too: the others stop counting on
````

Before: `class SnapshotBodies {`

## Line 22

````cpp
/// it to make room. It keeps its storage from tick to tick, so a tick allocates no snapshot,
````

Before: `class SnapshotBodies {`

## Line 23

````cpp
/// bounds or index, and hands the tick views of it (`MotionTick::snapshot`, `boxes`, `index`).
````

Before: `class SnapshotBodies {`

## Line 26

````cpp
/// Takes the snapshot of the fleet as it stands and hands it to the tick.
````

Before: `void run(MotionTick &tick);`

## Line 32

````cpp
/// The index over `boxes_`, made for the floor's cell size.
````

Before: `std::optional<kinetra::SpatialGrid> index_;`

## Line 35

````cpp
/// The movers' bounds before they move, by mover index.
````

Before: `kinetra::BoundsCache boxes_of_;`

## Line 39

````cpp
/// The neighbor query, the first step of a mover's move: what the mover steers around, from
````

Before: `class NeighborQuery {`

## Line 40

````cpp
/// the tick's snapshot and the floor's borders.
````

Before: `class NeighborQuery {`

## Line 41

````cpp
///
````

Before: `class NeighborQuery {`

## Line 42

````cpp
/// It takes the movers of the snapshot in a square around the mover, each validated once a
````

Before: `class NeighborQuery {`

## Line 43

````cpp
/// tick, the same movers as avoidance agents under Reciprocal, and the borders within reach
````

Before: `class NeighborQuery {`

## Line 44

````cpp
/// followed by the mover's stop lines. Each mover has its own lists, which its next step
````

Before: `class NeighborQuery {`

## Line 45

````cpp
/// replaces: it keeps their storage, the valid bodies and each mover's border candidates from
````

Before: `class NeighborQuery {`

## Line 46

````cpp
/// tick to tick, so a tick allocates no lists per mover, and the lists of the last tick stay
````

Before: `class NeighborQuery {`

## Line 47

````cpp
/// for MoverSteering::refill().
````

Before: `class NeighborQuery {`

## Line 50

````cpp
/// Starts a tick over a fleet of `movers`: the valid bodies of the last tick stay, each
````

Before: `void begin_tick(std::size_t movers);`

## Line 51

````cpp
/// to be assigned again when this tick first reads it. Call it once before the first
````

Before: `void begin_tick(std::size_t movers);`

## Line 52

````cpp
/// mover of a tick.
````

Before: `void begin_tick(std::size_t movers);`

## Line 54

````cpp
/// Finds mover `step.mover`'s surroundings and hands them to its step (`MoverStep::around`).
````

Before: `void run(MoverStep &step);`

## Line 56

````cpp
/// What each mover steered around in the last tick it moved, by mover index; for a mover
````

Before: `std::span<const Surroundings> surroundings() const { return around_; }`

## Line 57

````cpp
/// that did not move in the last tick, an older tick's or nothing.
````

Before: `std::span<const Surroundings> surroundings() const { return around_; }`

## Line 61

````cpp
/// Per mover, its surroundings.
````

Before: `std::vector<Surroundings> around_;`

## Line 63

````cpp
/// The buffer of the spatial queries.
````

Before: `std::vector<std::size_t> ids_;`

## Line 65

````cpp
/// Per mover, the candidates of its steering borders: the floor's border index asked over a
````

Before: `std::vector<kinetra::WideQuery> borders_;`

## Line 66

````cpp
/// square `border_slack_mm` wider than the mover's area.
````

Before: `std::vector<kinetra::WideQuery> borders_;`

## Line 68

````cpp
/// The snapshot's bodies as valid bodies, kept from tick to tick: each is assigned once in
````

Before: `std::vector<kinetra::ValidBody> valid_;`

## Line 69

````cpp
/// a tick, when it first becomes a neighbor, with assign_valid(), which checks only what
````

Before: `std::vector<kinetra::ValidBody> valid_;`

## Line 70

````cpp
/// changed since the tick it was last read in. `valid_in_` holds the tick of that
````

Before: `std::vector<kinetra::ValidBody> valid_;`

## Line 71

````cpp
/// assignment, counted by `tick_` from one, so a new mover's zero matches none.
````

Before: `std::vector<kinetra::ValidBody> valid_;`

## Line 76

````cpp
// namespace i4sim::detail
````
