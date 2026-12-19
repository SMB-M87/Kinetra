# Comments of labs/demo/include/demo/world/route.h

Raw material, not published: the comments removed from `labs/demo/include/demo/world/route.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// How a trip plans and follows its route (#247): over `navigation`, smoothed by
````

Before: `struct RoutePlanning {`

## Line 17

````cpp
/// kinetra::smooth_path() with `smoothing` unless its method is none, and steered by pure
````

Before: `struct RoutePlanning {`

## Line 18

````cpp
/// pursuit instead of kinetra::route_target() when `pursuit` holds. Each plan adds its
````

Before: `struct RoutePlanning {`

## Line 19

````cpp
/// smoothing's fallbacks to `fallbacks` and one to `plans` when they are not null. Refers to
````

Before: `struct RoutePlanning {`

## Line 20

````cpp
/// `navigation`, `fallbacks` and `plans`, which must outlive the planners and policies made
````

Before: `struct RoutePlanning {`

## Line 21

````cpp
/// from it.
````

Before: `struct RoutePlanning {`

## Line 24

````cpp
/// The method none, the default, plans exactly as Navigation::path() does.
````

Before: `kinetra::PathSmoothingSettings smoothing{`

## Line 32

````cpp
/// The planning `paths` asks for over `navigation` with its corridor raster `grid` (see
````

Before: `inline RoutePlanning route_planning(const kinetra::Navigation &navigation, kinetra::CorridorGrid grid,`

## Line 33

````cpp
/// TerrainStreamer::corridor_grid()): samples of a curve half a resolution apart, which is
````

Before: `inline RoutePlanning route_planning(const kinetra::Navigation &navigation, kinetra::CorridorGrid grid,`

## Line 34

````cpp
/// `length_scale`, a fillet of the turn radius of `motion`'s top speed and acceleration, and
````

Before: `inline RoutePlanning route_planning(const kinetra::Navigation &navigation, kinetra::CorridorGrid grid,`

## Line 35

````cpp
/// fallbacks counted in `fallbacks`. With smoothing off, `grid` and `motion` are not read.
````

Before: `inline RoutePlanning route_planning(const kinetra::Navigation &navigation, kinetra::CorridorGrid grid,`

## Line 50

````cpp
/// The planner that the player's walk and every trip of an agent give their
````

Before: `inline auto route_planner(const RoutePlanning &planning) {`

## Line 51

````cpp
/// kinetra::RouteFollower: Navigation::path() on the planning's navigation, which ends a route
````

Before: `inline auto route_planner(const RoutePlanning &planning) {`

## Line 52

````cpp
/// beside an occupied goal, smoothed as the planning asks. Refers to what `planning` refers to.
````

Before: `inline auto route_planner(const RoutePlanning &planning) {`

## Line 62

````cpp
// A start inside an obstacle's clearance envelope departs outward first (Navigation::
````

Before: `const bool departs = route.size() > 1 && !navigation.clear(from, from);`

## Line 63

````cpp
// path()); that leg stays as planned, and smoothing starts where it ends, so no curve
````

Before: `const bool departs = route.size() > 1 && !navigation.clear(from, from);`

## Line 64

````cpp
// bends back toward the surface the mover leaves.
````

Before: `const bool departs = route.size() > 1 && !navigation.clear(from, from);`

## Line 77

````cpp
/// route_planner() of `navigation` without smoothing. Refers to `navigation`, which must
````

Before: `inline auto route_planner(const kinetra::Navigation &navigation) {`

## Line 78

````cpp
/// outlive the call it is passed to.
````

Before: `inline auto route_planner(const kinetra::Navigation &navigation) {`

## Line 83

````cpp
/// The target policy that goes with route_planner(): kinetra::route_target() on
````

Before: `inline auto visible_route_target(const kinetra::Navigation &navigation, float length_scale = 1) {`

## Line 84

````cpp
/// `navigation`, which skips the waypoints in sight and looks two units along the next leg.
````

Before: `inline auto visible_route_target(const kinetra::Navigation &navigation, float length_scale = 1) {`

## Line 85

````cpp
/// kinetra::route_target() over `navigation` with its lookahead of 2 units times
````

Before: `inline auto visible_route_target(const kinetra::Navigation &navigation, float length_scale = 1) {`

## Line 86

````cpp
/// `length_scale`, the simulation's (Simulation's `length_scale`).
````

Before: `inline auto visible_route_target(const kinetra::Navigation &navigation, float length_scale = 1) {`

## Line 94

````cpp
/// The target policy of `planning`: visible_route_target(), or with `pursuit`
````

Before: `inline auto route_target(const RoutePlanning &planning, float length_scale = 1) {`

## Line 95

````cpp
/// kinetra::pursuit_target() with the same look-ahead.
````

Before: `inline auto route_target(const RoutePlanning &planning, float length_scale = 1) {`

## Line 104

````cpp
/// `settings` with its arrival distance times `length_scale`.
````

Before: `constexpr kinetra::RouteFollowerSettings scaled(kinetra::RouteFollowerSettings settings, float length_scale) {`

## Line 110

````cpp
// namespace demo
````
