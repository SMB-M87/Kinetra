# Comments of labs/i4sim/include/i4sim/simulation/detail/routing.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/routing.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// The shortcut of a PassWithinReach that allows every one.
````

Before: `struct AnyShortcut {`

## Line 18

````cpp
/// i4sim's waypoint rule, a target policy of kinetra::RouteFollower: a mover at `position`
````

Before: `template <class Shortcut = AnyShortcut> struct PassWithinReach {`

## Line 19

````cpp
/// passes the next waypoint of `route` while another one follows it, it lies within
````

Before: `template <class Shortcut = AnyShortcut> struct PassWithinReach {`

## Line 20

````cpp
/// `reach` (waypoint_reach_mm in world units) of the next one, the leg from `position` to the one after it is
````

Before: `template <class Shortcut = AnyShortcut> struct PassWithinReach {`

## Line 21

````cpp
/// clear for its footprint `half_extents` on `grid`, and `shortcut` allows the waypoints that would remain.
````

Before: `template <class Shortcut = AnyShortcut> struct PassWithinReach {`

## Line 22

````cpp
/// Returns the next waypoint left. It never passes the last waypoint, and never one out of reach: waypoints
````

Before: `template <class Shortcut = AnyShortcut> struct PassWithinReach {`

## Line 23

````cpp
/// in sight are not skipped. `route` must hold a waypoint.
````

Before: `template <class Shortcut = AnyShortcut> struct PassWithinReach {`

## Line 27

````cpp
/// waypoint_reach_mm in world units: `PerTickSettings::scaled(waypoint_reach_mm)`.
````

Before: `float reach;`

## Line 29

````cpp
/// Called with the waypoints after the next one, at least one; true allows passing it.
````

Before: `Shortcut shortcut{};`

## Line 43

````cpp
/// Plans a grid route for `mover` to `destination`; empty when there is none.
````

Before: `std::vector<Vec2> plan_route(const FloorPlan &floor, const Fleet &fleet, const PerTickSettings &motion,`

## Line 44

````cpp
///
````

Before: `std::vector<Vec2> plan_route(const FloorPlan &floor, const Fleet &fleet, const PerTickSettings &motion,`

## Line 45

````cpp
/// A plain grid route is returned unless the mover departs (`require_departure`), returns
````

Before: `std::vector<Vec2> plan_route(const FloorPlan &floor, const Fleet &fleet, const PerTickSettings &motion,`

## Line 46

````cpp
/// to its own parking place, or has made no progress for `obstruction_seconds`. Then the
````

Before: `std::vector<Vec2> plan_route(const FloorPlan &floor, const Fleet &fleet, const PerTickSettings &motion,`

## Line 47

````cpp
/// route is checked against every stationary or obstructed mover and, when one is in the
````

Before: `std::vector<Vec2> plan_route(const FloorPlan &floor, const Fleet &fleet, const PerTickSettings &motion,`

## Line 48

````cpp
/// way, refined through the corners around those movers. With `require_departure`, a route
````

Before: `std::vector<Vec2> plan_route(const FloorPlan &floor, const Fleet &fleet, const PerTickSettings &motion,`

## Line 49

````cpp
/// that cannot be cleared is empty; otherwise the plain grid route is kept.
````

Before: `std::vector<Vec2> plan_route(const FloorPlan &floor, const Fleet &fleet, const PerTickSettings &motion,`

## Line 50

````cpp
///
````

Before: `std::vector<Vec2> plan_route(const FloorPlan &floor, const Fleet &fleet, const PerTickSettings &motion,`

## Line 51

````cpp
/// With `motion.settings.path_planning` off, the grid route still decides whether the destination
````

Before: `std::vector<Vec2> plan_route(const FloorPlan &floor, const Fleet &fleet, const PerTickSettings &motion,`

## Line 52

````cpp
/// is reachable (and, with `require_departure`, whether the mover can depart), but the route
````

Before: `std::vector<Vec2> plan_route(const FloorPlan &floor, const Fleet &fleet, const PerTickSettings &motion,`

## Line 53

````cpp
/// returned is the destination alone: the mover steers straight at it.
````

Before: `std::vector<Vec2> plan_route(const FloorPlan &floor, const Fleet &fleet, const PerTickSettings &motion,`

## Line 57

````cpp
/// Finds a route with the mover's full static clearance and clearance from every given
````

Before: `std::vector<Vec2> clearance_route(const FloorPlan &floor, const Mover &mover, Vec2 target,`

## Line 58

````cpp
/// body. Returns empty if the bounded search cannot confirm a route. With planning off,
````

Before: `std::vector<Vec2> clearance_route(const FloorPlan &floor, const Mover &mover, Vec2 target,`

## Line 59

````cpp
/// only the direct leg is considered.
````

Before: `std::vector<Vec2> clearance_route(const FloorPlan &floor, const Mover &mover, Vec2 target,`

## Line 63

````cpp
/// Whether `mover` has no clearance route (see clearance_route) to any of `goals` while every
````

Before: `bool enclosed(const FloorPlan &floor, const Fleet &fleet, std::size_t mover, std::span<const Vec2> goals);`

## Line 64

````cpp
/// other mover of `fleet` stands where it is now. False for no goals.
````

Before: `bool enclosed(const FloorPlan &floor, const Fleet &fleet, std::size_t mover, std::span<const Vec2> goals);`

## Line 66

````cpp
/// Replaces the route of `mover` with a Navigation route around blocked cells and all other
````

Before: `void recover_route(const FloorPlan &floor, Fleet &fleet, const PerTickSettings &motion, std::size_t mover);`

## Line 67

````cpp
/// movers, when one reaches the destination (within `motion.same_point()`), and marks it as a
````

Before: `void recover_route(const FloorPlan &floor, Fleet &fleet, const PerTickSettings &motion, std::size_t mover);`

## Line 68

````cpp
/// detour. Resets the progress measurement either way.
````

Before: `void recover_route(const FloorPlan &floor, Fleet &fleet, const PerTickSettings &motion, std::size_t mover);`

## Line 70

````cpp
// namespace i4sim::detail
````
