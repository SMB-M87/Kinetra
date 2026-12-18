# Comments of labs/i4sim/include/i4sim/simulation/detail/motion_tick.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/motion_tick.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The contexts of a motion tick: what its systems, and the steps of one mover in it, read and
````

Before: `#include "i4sim/simulation/detail/goals.h"`

## Line 3

````cpp
// hand each other. Private to the i4sim library.
````

Before: `#include "i4sim/simulation/detail/goals.h"`

## Line 19

````cpp
/// The context of one motion tick, which the systems of `MotionStep`'s pipeline run on: the
````

Before: `struct MotionTick {`

## Line 20

````cpp
/// simulation's components for this tick, and what a system hands the systems after it. Made
````

Before: `struct MotionTick {`

## Line 21

````cpp
/// anew for every tick. Each handed-over span or pointer points into the system that wrote it
````

Before: `struct MotionTick {`

## Line 22

````cpp
/// and is valid until that system runs again, so the context must not outlive its tick.
````

Before: `struct MotionTick {`

## Line 24

````cpp
/// The goal view of this tick: floor, fleet, traffic, passing, event log, the motion
````

Before: `Goals &goals;`

## Line 25

````cpp
/// settings at their step and the tick's number.
````

Before: `Goals &goals;`

## Line 27

````cpp
/// Production, which takes each product's travelled distance.
````

Before: `Production &production;`

## Line 30

````cpp
/// From `PrepareRoutes`: whether every mover's route was followed before coordination, so
````

Before: `bool routes_prepared{};`

## Line 31

````cpp
/// that no mover follows its route again in its own step.
````

Before: `bool routes_prepared{};`

## Line 33

````cpp
/// From `RightOfWayAdapter`: RIGHT OF WAY while it may hold a grant, null otherwise, as
````

Before: `const kinetra::RightOfWay *right_of_way{};`

## Line 34

````cpp
/// with the setting off.
````

Before: `const kinetra::RightOfWay *right_of_way{};`

## Line 36

````cpp
/// From `RightOfWayAdapter`: per mover, the direction in which it clears the leg of a
````

Before: `std::span<const std::optional<Vec2>> clearing{};`

## Line 37

````cpp
/// head-on holder that RIGHT OF WAY names it for; no direction for a mover that yields to
````

Before: `std::span<const std::optional<Vec2>> clearing{};`

## Line 38

````cpp
/// none, and empty while RIGHT OF WAY is off.
````

Before: `std::span<const std::optional<Vec2>> clearing{};`

## Line 41

````cpp
/// From `SnapshotBodies`: every mover's body before any mover moves, by mover index, its
````

Before: `std::span<const kinetra::Body> snapshot{};`

## Line 42

````cpp
/// bounds, and the spatial index over those bounds.
````

Before: `std::span<const kinetra::Body> snapshot{};`

## Line 46

````cpp
/// From `SnapshotBodies`: under guaranteed avoidance, the farthest that any mover's
````

Before: `float guarantee_reach{};`

## Line 47

````cpp
/// guarantee bounds (kinetra::guarantee_bounds()) reach from its center along an axis, so
````

Before: `float guarantee_reach{};`

## Line 48

````cpp
/// that a neighbor query that reaches its own bounds and this much farther finds every mover
````

Before: `float guarantee_reach{};`

## Line 49

````cpp
/// the guarantee needs; zero otherwise.
````

Before: `float guarantee_reach{};`

## Line 52

````cpp
/// Whether mover `mover` holds the right of way in this tick.
````

Before: `bool holds_right_of_way(std::size_t mover) const { return right_of_way && right_of_way->granted(mover); }`

## Line 56

````cpp
/// What one mover steers around: nearby movers from the snapshot and their indices, the same
````

Before: `struct Surroundings {`

## Line 57

````cpp
/// movers as avoidance agents (Reciprocal only), and nearby borders followed by its stop lines;
````

Before: `struct Surroundings {`

## Line 58

````cpp
/// `border_ids` index `Simulation::floor_plan().borders()` for the first entries of `edges`.
````

Before: `struct Surroundings {`

## Line 62

````cpp
/// Per neighbor, where it heads: its route's next waypoint, else its destination; a mover
````

Before: `std::vector<Vec2> neighbor_goals;`

## Line 63

````cpp
/// that does not move heads nowhere but where it stands. Parallel to `neighbors`.
````

Before: `std::vector<Vec2> neighbor_goals;`

## Line 68

````cpp
/// Half the side of the square in which movers were taken, and the distance within
````

Before: `float reach{}, border_limit{};`

## Line 69

````cpp
/// which borders were.
````

Before: `float reach{}, border_limit{};`

## Line 73

````cpp
/// The context of one mover's step in a motion tick: the tick, the mover, and what a step
````

Before: `struct MoverStep {`

## Line 74

````cpp
/// hands the steps after it. Made anew for every mover that moves in a tick.
````

Before: `struct MoverStep {`

## Line 76

````cpp
/// The tick the mover moves in.
````

Before: `MotionTick &tick;`

## Line 78

````cpp
/// The mover, by its index in the fleet.
````

Before: `std::size_t mover;`

## Line 81

````cpp
/// What the mover steers around, and what its move must keep clear of. Valid until the
````

Before: `const Surroundings *around{};`

## Line 82

````cpp
/// next mover's step.
````

Before: `const Surroundings *around{};`

## Line 84

````cpp
/// Where the mover steers in this tick, in millimeters, and whether it slows down to stop
````

Before: `Vec2 target{};`

## Line 85

````cpp
/// there.
````

Before: `Vec2 target{};`

## Line 88

````cpp
/// Whether something other than its route chose the target: a traffic control or a
````

Before: `bool controlled{};`

## Line 89

````cpp
/// make-way stop. Such a mover does not arrive at its destination in this tick.
````

Before: `bool controlled{};`

## Line 91

````cpp
/// From `MoverSteering`: whether the mover's reciprocal avoidance found no velocity that
````

Before: `bool infeasible{};`

## Line 92

````cpp
/// satisfies every constraint in this tick (`kinetra::AvoidanceResult::feasible` false), so
````

Before: `bool infeasible{};`

## Line 93

````cpp
/// that `SafetyStop` can tell a cut that followed such a solve.
````

Before: `bool infeasible{};`

## Line 95

````cpp
/// From `SafetyStop`: whether SAFETY STOP guarded the move of this step.
````

Before: `bool safety_stopped{};`

## Line 98

````cpp
// namespace i4sim::detail
````
