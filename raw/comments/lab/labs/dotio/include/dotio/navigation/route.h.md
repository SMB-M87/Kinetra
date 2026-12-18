# Comments of labs/dotio/include/dotio/navigation/route.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/navigation/route.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// The settings of every enemy's kinetra::RouteFollower (Enemy::route). The AI decides when
````

Before: `inline constexpr kinetra::RouteFollowerSettings route_settings{`

## Line 15

````cpp
/// to plan: it plans with plan_route() or plan_shelter() itself and starts a trip with
````

Before: `inline constexpr kinetra::RouteFollowerSettings route_settings{`

## Line 16

````cpp
/// RouteFollower::follow(route) only for a route it found, except that an enemy whose
````

Before: `inline constexpr kinetra::RouteFollowerSettings route_settings{`

## Line 17

````cpp
/// passing plan ended follows its new plan even when it is empty, which stops it. So the
````

Before: `inline constexpr kinetra::RouteFollowerSettings route_settings{`

## Line 18

````cpp
/// replan time never runs out and the replan policies never apply. A trip ends when the
````

Before: `inline constexpr kinetra::RouteFollowerSettings route_settings{`

## Line 19

````cpp
/// enemy passes its last waypoint by PassWithin: the AI then stops the follower, so there is
````

Before: `inline constexpr kinetra::RouteFollowerSettings route_settings{`

## Line 20

````cpp
/// no arrival distance. While an enemy follows a trip, its route therefore has a waypoint
````

Before: `inline constexpr kinetra::RouteFollowerSettings route_settings{`

## Line 21

````cpp
/// left and the goal is the route's last waypoint.
````

Before: `inline constexpr kinetra::RouteFollowerSettings route_settings{`

## Line 28

````cpp
/// Dotio's target policy for a kinetra::RouteFollower, in legacy pixels: the next waypoint is
````

Before: `struct PassWithin {`

## Line 29

````cpp
/// passed once the enemy is closer to it than `reach`, and the one after it taken. After the
````

Before: `struct PassWithin {`

## Line 30

````cpp
/// last one is passed the route is empty, and the enemy still steers toward that last
````

Before: `struct PassWithin {`

## Line 31

````cpp
/// waypoint for this update. Waypoints in sight are not skipped: an enemy follows its route
````

Before: `struct PassWithin {`

## Line 32

````cpp
/// cell by cell.
````

Before: `struct PassWithin {`

## Line 36

````cpp
/// Erases the waypoint passed from the front of `route`, which has one left, and returns
````

Before: `kinetra::Vec2 operator()(kinetra::Vec2 position, std::vector<kinetra::Vec2> &route) const;`

## Line 37

````cpp
/// the point to steer toward.
````

Before: `kinetra::Vec2 operator()(kinetra::Vec2 position, std::vector<kinetra::Vec2> &route) const;`

## Line 41

````cpp
/// Dotio's target policy with the path switches (#247): PassWithin, or with `pursuit` pure
````

Before: `struct FollowRoute {`

## Line 42

````cpp
/// pursuit (kinetra::pursuit_target()) `lookahead` legacy pixels along the route while more
````

Before: `struct FollowRoute {`

## Line 43

````cpp
/// than one waypoint is left, so that the last one is passed by PassWithin as before and a
````

Before: `struct FollowRoute {`

## Line 44

````cpp
/// trip still ends when the enemy passes it.
````

Before: `struct FollowRoute {`

## Line 50

````cpp
/// As PassWithin's operator(), or pure pursuit while more than one waypoint is left.
````

Before: `kinetra::Vec2 operator()(kinetra::Vec2 position, std::vector<kinetra::Vec2> &route) const;`

## Line 54

````cpp
/// A route smoothed by smooth_route(), and the spans the smoothing sent back to the route.
````

Before: `struct SmoothedRoute {`

## Line 60

````cpp
/// `route`, planned from `from` by plan_route() or plan_shelter(), smoothed as `paths` asks by
````

Before: `SmoothedRoute smooth_route(const Grid &grid, kinetra::Vec2 from, std::vector<kinetra::Vec2> route,`

## Line 61

````cpp
/// kinetra::smooth_path() over `grid`'s cells, samples half a cell apart, a fillet of
````

Before: `SmoothedRoute smooth_route(const Grid &grid, kinetra::Vec2 from, std::vector<kinetra::Vec2> route,`

## Line 62

````cpp
/// `fillet_radius` and the clearance of a square footprint of half extent `radius`
````

Before: `SmoothedRoute smooth_route(const Grid &grid, kinetra::Vec2 from, std::vector<kinetra::Vec2> route,`

## Line 63

````cpp
/// (WeightedGrid::clear), all in legacy pixels. A start whose footprint is not clear keeps
````

Before: `SmoothedRoute smooth_route(const Grid &grid, kinetra::Vec2 from, std::vector<kinetra::Vec2> route,`

## Line 64

````cpp
/// its route's first leg as planned and smoothing starts where it ends, so that no curve bends
````

Before: `SmoothedRoute smooth_route(const Grid &grid, kinetra::Vec2 from, std::vector<kinetra::Vec2> route,`

## Line 65

````cpp
/// back toward the wall the enemy leaves. With smoothing off, `route` unchanged.
````

Before: `SmoothedRoute smooth_route(const Grid &grid, kinetra::Vec2 from, std::vector<kinetra::Vec2> route,`

## Line 69

````cpp
/// The cheapest route over the free cells of `grid` from `from` to `to`, both in legacy
````

Before: `std::vector<kinetra::Vec2> plan_route(const Grid &grid, kinetra::Vec2 from, kinetra::Vec2 to);`

## Line 70

````cpp
/// pixels, as the waypoints after `from`: the centers of the cells between them, then `to`
````

Before: `std::vector<kinetra::Vec2> plan_route(const Grid &grid, kinetra::Vec2 from, kinetra::Vec2 to);`

## Line 71

````cpp
/// itself. Eight neighbors per cell; a diagonal step needs both cells beside it free. Empty
````

Before: `std::vector<kinetra::Vec2> plan_route(const Grid &grid, kinetra::Vec2 from, kinetra::Vec2 to);`

## Line 72

````cpp
/// when either point lies in a wall or outside the grid, or no route exists.
````

Before: `std::vector<kinetra::Vec2> plan_route(const Grid &grid, kinetra::Vec2 from, kinetra::Vec2 to);`

## Line 75

````cpp
/// A route from `from` to a shelter from `player`, both in legacy pixels: the recovery
````

Before: `std::vector<kinetra::Vec2> plan_shelter(const Grid &grid, kinetra::Vec2 from, kinetra::Vec2 player,`

## Line 76

````cpp
/// state's search for a place to reload out of sight.
````

Before: `std::vector<kinetra::Vec2> plan_shelter(const Grid &grid, kinetra::Vec2 from, kinetra::Vec2 player,`

## Line 77

````cpp
///
````

Before: `std::vector<kinetra::Vec2> plan_shelter(const Grid &grid, kinetra::Vec2 from, kinetra::Vec2 player,`

## Line 78

````cpp
/// The search spreads from the enemy's cell in order of route cost, entering only cells on
````

Before: `std::vector<kinetra::Vec2> plan_shelter(const Grid &grid, kinetra::Vec2 from, kinetra::Vec2 player,`

## Line 79

````cpp
/// the side of the player it started on (the half-planes through the player's cell that
````

Before: `std::vector<kinetra::Vec2> plan_shelter(const Grid &grid, kinetra::Vec2 from, kinetra::Vec2 player,`

## Line 80

````cpp
/// contain the enemy's cell) and more than one cell away from the player. A cell is out of
````

Before: `std::vector<kinetra::Vec2> plan_shelter(const Grid &grid, kinetra::Vec2 from, kinetra::Vec2 player,`

## Line 81

````cpp
/// sight when the line from its center to `player` meets a wall. Counting out-of-sight cells
````

Before: `std::vector<kinetra::Vec2> plan_shelter(const Grid &grid, kinetra::Vec2 from, kinetra::Vec2 player,`

## Line 82

````cpp
/// in that order, the start's own cell included, the route ends at the center of the first
````

Before: `std::vector<kinetra::Vec2> plan_shelter(const Grid &grid, kinetra::Vec2 from, kinetra::Vec2 player,`

## Line 83

````cpp
/// one whose count exceeds `fear`, so a more fearful enemy runs further. Empty when there is
````

Before: `std::vector<kinetra::Vec2> plan_shelter(const Grid &grid, kinetra::Vec2 from, kinetra::Vec2 player,`

## Line 84

````cpp
/// no such cell.
````

Before: `std::vector<kinetra::Vec2> plan_shelter(const Grid &grid, kinetra::Vec2 from, kinetra::Vec2 player,`

## Line 87

````cpp
// namespace dotio
````
