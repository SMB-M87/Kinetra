# Comments of labs/i4sim/include/i4sim/simulation/detail/fleet.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/fleet.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// A temporary target that overrides a mover's route for one tick.
````

Before: `struct TrafficControl {`

## Line 15

````cpp
/// Traffic zone that issued the control, or `passing_control` for a passing plan.
````

Before: `std::size_t zone;`

## Line 17

````cpp
/// Where the mover steers this tick, in millimeters.
````

Before: `Vec2 target;`

## Line 19

````cpp
/// Whether the mover should slow down to stop at `target`.
````

Before: `bool arrival;`

## Line 22

````cpp
/// `TrafficControl::zone` of a control that a passing plan issued.
````

Before: `inline constexpr std::size_t passing_control = std::numeric_limits<std::size_t>::max();`

## Line 25

````cpp
/// Route-following counters of one mover.
````

Before: `struct RouteProgress {`

## Line 27

````cpp
/// Ticks since the last replanning attempt.
````

Before: `unsigned replan{};`

## Line 29

````cpp
/// Ticks since the remaining route last shrank by a progress step.
````

Before: `unsigned no_progress{};`

## Line 31

````cpp
/// Shortest remaining route length seen since the route changed, in millimeters.
````

Before: `float best_remaining{};`

## Line 33

````cpp
/// Route recoveries since the last goal; lengthens the wait before the next one.
````

Before: `unsigned route_recovery_attempts{};`

## Line 35

````cpp
/// An invalidated make-way leg is braking in place until a checked return opens.
````

Before: `bool make_way_braking{};`

## Line 37

````cpp
/// The part of the mover's moves that its float position could not hold yet, in
````

Before: `Vec2 carry{};`

## Line 38

````cpp
/// millimeters, which the next move takes along (`kinetra::advance`): under half the
````

Before: `Vec2 carry{};`

## Line 39

````cpp
/// spacing of floats at the position on each axis. Zero after a stop, a contact or an
````

Before: `Vec2 carry{};`

## Line 40

````cpp
/// arrival set the position.
````

Before: `Vec2 carry{};`

## Line 44

````cpp
/// The movers and the per-mover data the components share. Every vector is indexed by
````

Before: `struct Fleet {`

## Line 45

````cpp
/// mover. `controls` and `stops` are rebuilt by traffic coordination in each tick and are
````

Before: `struct Fleet {`

## Line 46

````cpp
/// empty before the first one.
````

Before: `struct Fleet {`

## Line 48

````cpp
/// All movers, in blueprint order.
````

Before: `std::vector<Mover> movers;`

## Line 50

````cpp
/// Same size and order as `movers`.
````

Before: `std::vector<RouteProgress> progress;`

## Line 52

````cpp
/// Temporary targets of this tick, from corridor recovery and passing plans.
````

Before: `std::vector<std::optional<TrafficControl>> controls;`

## Line 54

````cpp
/// Stop lines of this tick, before junctions, corridors and exit pockets.
````

Before: `std::vector<std::vector<kinetra::Segment>> stops;`

## Line 56

````cpp
/// Per mover: whether its parking place is enclosed, so that it cannot leave it while
````

Before: `std::vector<bool> enclosed;`

## Line 57

````cpp
/// every other mover stands at its own parking place, as at an inner place of a parking
````

Before: `std::vector<bool> enclosed;`

## Line 58

````cpp
/// block. Fixed at construction, from the blueprint.
````

Before: `std::vector<bool> enclosed;`

## Line 60

````cpp
/// The largest half extents over all movers, per axis.
````

Before: `Vec2 max_half{};`

## Line 63

````cpp
/// Whether mover `index` has an enclosed parking place; false for an index `enclosed`
````

Before: `bool parks_enclosed(std::size_t index) const { return index < enclosed.size() && enclosed[index]; }`

## Line 64

````cpp
/// does not cover, as in a fleet a test assembles.
````

Before: `bool parks_enclosed(std::size_t index) const { return index < enclosed.size() && enclosed[index]; }`

## Line 66

````cpp
/// Index of `mover`, which must be an element of `movers`.
````

Before: `std::size_t index(const Mover &mover) const { return std::size_t(&mover - movers.data()); }`

## Line 69

````cpp
/// Automatic parking returns temporarily staged outside active departure routes.
````

Before: `std::size_t parking_waiting() const {`

## Line 73

````cpp
/// Movers stopped before a junction in the last tick.
````

Before: `std::size_t junction_waiting() const {`

## Line 77

````cpp
/// Movers stopped in the last tick because the exit space behind a junction or corridor
````

Before: `std::size_t exit_waiting() const {`

## Line 78

````cpp
/// was not free.
````

Before: `std::size_t exit_waiting() const {`

## Line 82

````cpp
/// Movers stopped before or held in a corridor in the last tick.
````

Before: `std::size_t corridor_waiting() const {`

## Line 88

````cpp
/// Movers for which `holds` is true.
````

Before: `template <class Predicate> std::size_t count(Predicate holds) const {`

## Line 93

````cpp
// namespace i4sim::detail
````
