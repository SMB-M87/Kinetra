# Comments of labs/i4sim/src/simulation/make_way.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/make_way.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// Search a bounded neighborhood around the blocker for a refuge.
````

Before: `constexpr int refuge_cell_radius = 2;`

## Line 17

````cpp
/// The coordinator's tuning at the step of `motion`.
````

Before: `MakeWaySettings settings(const PerTickSettings &motion) {`

## Line 23

````cpp
// A model threshold, unlike the same_point() of two places: a mover whose snap onto its
````

Before: `.home_tolerance = motion.scaled(same_point_mm),`

## Line 24

````cpp
// parking place was blocked stands up to arrival_distance_mm off it, and this decides
````

Before: `.home_tolerance = motion.scaled(same_point_mm),`

## Line 25

````cpp
// whether it counts as home. It stays in millimeters with relative rounding guards.
````

Before: `.home_tolerance = motion.scaled(same_point_mm),`

## Line 35

````cpp
/// Whether `m` stands idle on its parking place, within `same_point` (`same_point_mm` in world
````

Before: `bool at_parking(const Mover &m, float same_point) {`

## Line 36

````cpp
/// units, a model threshold as the coordinator's `home_tolerance` above).
````

Before: `bool at_parking(const Mover &m, float same_point) {`

## Line 42

````cpp
/// Whether `m`'s footprint grown by `clearance` crosses `body` along `route`.
````

Before: `bool crosses_route(const Mover &m, std::span<const Vec2> route, const Body &body, Vec2 clearance) {`

## Line 47

````cpp
/// A live policy change can enclose a mover. Allow it to leave by moving outward
````

Before: `bool can_leave_region(const Mover &m, std::span<const Vec2> route, const Body &region, Vec2 clearance) {`

## Line 48

````cpp
/// along one face of the expanded box, then keep off the reserved area. `clearance` grows the
````

Before: `bool can_leave_region(const Mover &m, std::span<const Vec2> route, const Body &region, Vec2 clearance) {`

## Line 49

````cpp
/// mover's footprint.
````

Before: `bool can_leave_region(const Mover &m, std::span<const Vec2> route, const Body &region, Vec2 clearance) {`

## Line 97

````cpp
/// A proposed path clears the static floor and all current footprints. A hypothetical
````

Before: `std::vector<Vec2> checked_route(const Goals &goals, std::size_t index, Vec2 target, MakeWayRoute purpose,`

## Line 98

````cpp
/// move substitutes the blocker's footprint at its proposed refuge.
````

Before: `std::vector<Vec2> checked_route(const Goals &goals, std::size_t index, Vec2 target, MakeWayRoute purpose,`

## Line 118

````cpp
// The beneficiary still uses ordinary traffic admission. The yielding mover
````

Before: `if (purpose == MakeWayRoute::yielding &&`

## Line 119

````cpp
// bypasses it, so only the yielding leg must steer clear of its reservations.
````

Before: `if (purpose == MakeWayRoute::yielding &&`

## Line 200

````cpp
// The engine decides when to request and return. Lab guards routes and retains the
````

Before: `class FactoryMakeWayWorld : public MakeWayWorld {`

## Line 201

````cpp
// mover's parking reservation, product and queue entry throughout a trip.
````

Before: `class FactoryMakeWayWorld : public MakeWayWorld {`

## Line 295

````cpp
// namespace
````

Before: `bool MakeWay::traffic_clear(const Goals &goals, const Mover &mover, std::span<const Vec2> route) {`

## Line 298

````cpp
// Leave enabled traffic zones and their exit pockets to the existing coordinator.
````

Before: `for (std::size_t i = 0; i < goals.floor.zones().size(); ++i) {`

## Line 339

````cpp
// Standing still on its own counts from the tick the mover last drove or was held.
````

Before: `if (m.operator_held) {`

## Line 346

````cpp
// A mover that drives is stranded when its route brings it no nearer. Nothing else
````

Before: `if (goals.fleet.progress[i].no_progress < goals.motion.stranded)`

## Line 347

````cpp
// ends that: no stall is observed for a yielding mover, so no right of way reaches
````

Before: `if (goals.fleet.progress[i].no_progress < goals.motion.stranded)`

## Line 348

````cpp
// it or the mover it faces, and a temporary route has no recovery. Nose to nose
````

Before: `if (goals.fleet.progress[i].no_progress < goals.motion.stranded)`

## Line 349

````cpp
// with a mover bound for the place behind it, it stayed under MAKE WAY for good,
````

Before: `if (goals.fleet.progress[i].no_progress < goals.motion.stranded)`

## Line 350

````cpp
// and with it the product it carries.
````

Before: `if (goals.fleet.progress[i].no_progress < goals.motion.stranded)`

## Line 356

````cpp
// The lifecycle sees a mover that no longer yields and forgets its trip.
````

Before: `ended_[i].reset();`

## Line 371

````cpp
// namespace i4sim::detail
````
