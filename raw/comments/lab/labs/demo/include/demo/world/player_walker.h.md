# Comments of labs/demo/include/demo/world/player_walker.h

Raw material, not published: the comments removed from `labs/demo/include/demo/world/player_walker.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// The player's walk to a clicked point, around a kinetra::RouteFollower: its goal is the
````

Before: `class PlayerWalker {`

## Line 15

````cpp
/// end of the first route and stays there, the route is planned again every two seconds
````

Before: `class PlayerWalker {`

## Line 16

````cpp
/// and after invalidate(), a plan that finds none drops the route, and the player arrives
````

Before: `class PlayerWalker {`

## Line 17

````cpp
/// within 0.4 units of the goal. Player input ends the walk. Distances are world units,
````

Before: `class PlayerWalker {`

## Line 18

````cpp
/// times seconds. A value type.
````

Before: `class PlayerWalker {`

## Line 21

````cpp
/// The settings of the walk, as the class describes them.
````

Before: `static constexpr kinetra::RouteFollowerSettings settings{2, 0.4f, kinetra::ReplanGoal::kept,`

## Line 25

````cpp
/// A walker whose arrival distance and route lookahead are times `length_scale`, the
````

Before: `explicit PlayerWalker(float length_scale = 1)`

## Line 26

````cpp
/// simulation's.
````

Before: `explicit PlayerWalker(float length_scale = 1)`

## Line 30

````cpp
/// Waypoints of the route; empty while the player has no goal.
````

Before: `std::span<const kinetra::Vec2> route() const { return walk_.route(); }`

## Line 32

````cpp
/// Where the player walks to, if anywhere.
````

Before: `std::optional<kinetra::Vec2> goal() const { return walk_.goal(); }`

## Line 34

````cpp
/// Whether the player walks.
````

Before: `bool walking() const { return walk_.following(); }`

## Line 37

````cpp
/// Plans a route from `from` to `destination` over `navigation`, or to the nearest
````

Before: `bool walk_to(kinetra::Vec2 from, kinetra::Vec2 destination, const kinetra::Navigation &navigation);`

## Line 38

````cpp
/// reachable point when it is occupied. Returns false, ending the walk, when no route
````

Before: `bool walk_to(kinetra::Vec2 from, kinetra::Vec2 destination, const kinetra::Navigation &navigation);`

## Line 39

````cpp
/// exists or `destination` is not finite.
````

Before: `bool walk_to(kinetra::Vec2 from, kinetra::Vec2 destination, const kinetra::Navigation &navigation);`

## Line 41

````cpp
/// walk_to() whose route is planned as `planning` asks (#247).
````

Before: `bool walk_to(kinetra::Vec2 from, kinetra::Vec2 destination, const RoutePlanning &planning);`

## Line 43

````cpp
/// Ends the walk.
````

Before: `void stop() { walk_.stop(); }`

## Line 45

````cpp
/// Plans the route again at the next advance(), for a navigation that changed.
````

Before: `void invalidate() { walk_.invalidate(); }`

## Line 47

````cpp
/// Moves the goal and the route by `offset`, for a simulation whose origin moved; the
````

Before: `void translate(kinetra::Vec2 offset) { walk_.translate(offset); }`

## Line 48

````cpp
/// replan time stays (kinetra::RouteFollower::translate()).
````

Before: `void translate(kinetra::Vec2 offset) { walk_.translate(offset); }`

## Line 50

````cpp
/// Ends the walk when `control` moves or turns the player: input takes over.
````

Before: `void yield_to(const PlayerControl &control);`

## Line 52

````cpp
/// Counts `dt` seconds down, plans again when due, and returns the point to steer the
````

Before: `kinetra::Vec2 advance(kinetra::Vec2 position, float dt, const kinetra::Navigation &navigation);`

## Line 53

````cpp
/// player at `position` toward. Call it only while walking().
````

Before: `kinetra::Vec2 advance(kinetra::Vec2 position, float dt, const kinetra::Navigation &navigation);`

## Line 55

````cpp
/// advance() whose route is planned and followed as `planning` asks (#247).
````

Before: `kinetra::Vec2 advance(kinetra::Vec2 position, float dt, const RoutePlanning &planning);`

## Line 57

````cpp
/// Ends the walk when the player at `position` reached the goal; called after the
````

Before: `void arrive(kinetra::Vec2 position) { walk_.arrive(position); }`

## Line 58

````cpp
/// player steered in the tick.
````

Before: `void arrive(kinetra::Vec2 position) { walk_.arrive(position); }`

## Line 62

````cpp
/// The walk; follows nothing while the player does not walk.
````

Before: `float length_scale_;`

## Line 66

````cpp
// namespace demo
````
