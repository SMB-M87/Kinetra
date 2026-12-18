# Comments of include/kinetra/simulation/navigation.h

Raw material, not published: the comments removed from `include/kinetra/simulation/navigation.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// Bounded eight-neighbor A* over body geometry, with swept circular clearance.
````

Before: `class Navigation {`

## Line 11

````cpp
/// The caller selects the envelope and grid resolution; world content stays external.
````

Before: `class Navigation {`

## Line 12

````cpp
///
````

Before: `class Navigation {`

## Line 13

````cpp
/// Call rebuild() whenever the obstacles or the planning area change; path() and clear()
````

Before: `class Navigation {`

## Line 14

````cpp
/// read only that snapshot. The full contract is in
````

Before: `class Navigation {`

## Line 15

````cpp
/// https://github.com/SMB-M87/Kinetra/wiki/Engine-navigation.
````

Before: `class Navigation {`

## Line 18

````cpp
/// `resolution`: grid spacing in world units. `radius`: clearance radius of the agent
````

Before: `explicit Navigation(float resolution = 1, float radius = 0.85f, Predicates signs = Predicates::filtered);`

## Line 19

````cpp
/// envelope in world units. Throws std::invalid_argument unless both are finite and
````

Before: `explicit Navigation(float resolution = 1, float radius = 0.85f, Predicates signs = Predicates::filtered);`

## Line 20

````cpp
/// positive. A new instance has an empty area, so path() fails until rebuild().
````

Before: `explicit Navigation(float resolution = 1, float radius = 0.85f, Predicates signs = Predicates::filtered);`

## Line 21

````cpp
///
````

Before: `explicit Navigation(float resolution = 1, float radius = 0.85f, Predicates signs = Predicates::filtered);`

## Line 22

````cpp
/// Every length inside the planner follows the resolution: the obstacle index has a cell
````

Before: `explicit Navigation(float resolution = 1, float radius = 0.85f, Predicates signs = Predicates::filtered);`

## Line 23

````cpp
/// of four grid steps, or more where a sweep across the rebuilt area would otherwise span
````

Before: `explicit Navigation(float resolution = 1, float radius = 0.85f, Predicates signs = Predicates::filtered);`

## Line 24

````cpp
/// too many cells, and a start inside the envelope departs two grid steps. A scene in
````

Before: `explicit Navigation(float resolution = 1, float radius = 0.85f, Predicates signs = Predicates::filtered);`

## Line 25

````cpp
/// other units, with the resolution and radius scaled alike, therefore plans the same
````

Before: `explicit Navigation(float resolution = 1, float radius = 0.85f, Predicates signs = Predicates::filtered);`

## Line 26

````cpp
/// route in those units, in millimeters as in meters.
````

Before: `explicit Navigation(float resolution = 1, float radius = 0.85f, Predicates signs = Predicates::filtered);`

## Line 27

````cpp
///
````

Before: `explicit Navigation(float resolution = 1, float radius = 0.85f, Predicates signs = Predicates::filtered);`

## Line 28

````cpp
/// `signs` decides the signs of the planner's geometry: whether a sweep crosses an edge
````

Before: `explicit Navigation(float resolution = 1, float radius = 0.85f, Predicates signs = Predicates::filtered);`

## Line 29

````cpp
/// of a box, and the convexity of a polygon in rebuild() (validate(const Body &,
````

Before: `explicit Navigation(float resolution = 1, float radius = 0.85f, Predicates signs = Predicates::filtered);`

## Line 30

````cpp
/// Predicates)). Predicates::filtered, the default, solves the crossing in float and counts
````

Before: `explicit Navigation(float resolution = 1, float radius = 0.85f, Predicates signs = Predicates::filtered);`

## Line 31

````cpp
/// a sweep and an edge whose cross product is within a millionth of a squared grid step as
````

Before: `explicit Navigation(float resolution = 1, float radius = 0.85f, Predicates signs = Predicates::filtered);`

## Line 32

````cpp
/// parallel, leaving them to the clearance test; Predicates::exact decides the crossing by
````

Before: `explicit Navigation(float resolution = 1, float radius = 0.85f, Predicates signs = Predicates::filtered);`

## Line 33

````cpp
/// orient2d(), so there is no parallel case. Throws std::invalid_argument for an unknown value.
````

Before: `explicit Navigation(float resolution = 1, float radius = 0.85f, Predicates signs = Predicates::filtered);`

## Line 35

````cpp
/// Copies `obstacles`, then caches grid occupancy, swept neighbor links and connected
````

Before: `void rebuild(kinetra::Aabb bounds, const std::vector<kinetra::Body> &obstacles);`

## Line 36

````cpp
/// regions for the area `bounds`. Throws std::invalid_argument for invalid bounds, more
````

Before: `void rebuild(kinetra::Aabb bounds, const std::vector<kinetra::Body> &obstacles);`

## Line 37

````cpp
/// than 262,144 grid points, an invalid body, or a body that spans more than 100,000
````

Before: `void rebuild(kinetra::Aabb bounds, const std::vector<kinetra::Body> &obstacles);`

## Line 38

````cpp
/// cells of the obstacle index, whose cell is at least four grid steps and at least a
````

Before: `void rebuild(kinetra::Aabb bounds, const std::vector<kinetra::Body> &obstacles);`

## Line 39

````cpp
/// 300th of the area's larger side plus twice the radius. It checks all of them before
````

Before: `void rebuild(kinetra::Aabb bounds, const std::vector<kinetra::Body> &obstacles);`

## Line 40

````cpp
/// changing anything, so after such a throw path() and clear() still answer from the
````

Before: `void rebuild(kinetra::Aabb bounds, const std::vector<kinetra::Body> &obstacles);`

## Line 41

````cpp
/// previous snapshot.
````

Before: `void rebuild(kinetra::Aabb bounds, const std::vector<kinetra::Body> &obstacles);`

## Line 44

````cpp
/// Exact free goals are retained. Occupied goals resolve to the closest reachable
````

Before: `std::vector<kinetra::Vec2> path(kinetra::Vec2 start, kinetra::Vec2 goal) const;`

## Line 45

````cpp
/// free grid point (configured resolution); disconnected free goals still fail.
````

Before: `std::vector<kinetra::Vec2> path(kinetra::Vec2 start, kinetra::Vec2 goal) const;`

## Line 46

````cpp
///
````

Before: `std::vector<kinetra::Vec2> path(kinetra::Vec2 start, kinetra::Vec2 goal) const;`

## Line 47

````cpp
/// Returns waypoints after `start`, ending at the goal or its replacement; empty when
````

Before: `std::vector<kinetra::Vec2> path(kinetra::Vec2 start, kinetra::Vec2 goal) const;`

## Line 48

````cpp
/// `start` or `goal` lies outside the rebuilt area or no route exists. A start inside the
````

Before: `std::vector<kinetra::Vec2> path(kinetra::Vec2 start, kinetra::Vec2 goal) const;`

## Line 49

````cpp
/// clearance envelope first departs outward, two grid steps and never through a surface;
````

Before: `std::vector<kinetra::Vec2> path(kinetra::Vec2 start, kinetra::Vec2 goal) const;`

## Line 50

````cpp
/// that departure point is the first waypoint.
````

Before: `std::vector<kinetra::Vec2> path(kinetra::Vec2 start, kinetra::Vec2 goal) const;`

## Line 53

````cpp
/// Any-angle route (Theta*) from `start` to `goal`: path()'s search, where a grid point
````

Before: `std::vector<kinetra::Vec2> any_angle_path(kinetra::Vec2 start, kinetra::Vec2 goal) const;`

## Line 54

````cpp
/// may instead be reached straight from its predecessor's predecessor, or from `start`,
````

Before: `std::vector<kinetra::Vec2> any_angle_path(kinetra::Vec2 start, kinetra::Vec2 goal) const;`

## Line 55

````cpp
/// when clear() holds for that leg, so legs leave the grid's eight directions. Endpoints,
````

Before: `std::vector<kinetra::Vec2> any_angle_path(kinetra::Vec2 start, kinetra::Vec2 goal) const;`

## Line 56

````cpp
/// goal replacement, departure from inside the envelope and the final string pulling are
````

Before: `std::vector<kinetra::Vec2> any_angle_path(kinetra::Vec2 start, kinetra::Vec2 goal) const;`

## Line 57

````cpp
/// those of path(). Every leg after the departure is clear. The route is often shorter
````

Before: `std::vector<kinetra::Vec2> any_angle_path(kinetra::Vec2 start, kinetra::Vec2 goal) const;`

## Line 58

````cpp
/// than path()'s and can be a little longer: Theta* picks its corners among grid points,
````

Before: `std::vector<kinetra::Vec2> any_angle_path(kinetra::Vec2 start, kinetra::Vec2 goal) const;`

## Line 59

````cpp
/// and path()'s string pulling of its grid route sometimes finds a better corner.
````

Before: `std::vector<kinetra::Vec2> any_angle_path(kinetra::Vec2 start, kinetra::Vec2 goal) const;`

## Line 60

````cpp
/// Deterministic. Empty when path() is.
````

Before: `std::vector<kinetra::Vec2> any_angle_path(kinetra::Vec2 start, kinetra::Vec2 goal) const;`

## Line 63

````cpp
/// Continuous swept-circle clearance, shared by planning and route following.
````

Before: `bool clear(kinetra::Vec2 a, kinetra::Vec2 b) const;`

## Line 64

````cpp
/// Touching the envelope counts as blocked; the rebuilt area is not enforced. Every sweep
````

Before: `bool clear(kinetra::Vec2 a, kinetra::Vec2 b) const;`

## Line 65

````cpp
/// between points of the rebuilt area fits the obstacle index; one far beyond it can span
````

Before: `bool clear(kinetra::Vec2 a, kinetra::Vec2 b) const;`

## Line 66

````cpp
/// more cells than the index accepts and throws std::invalid_argument.
````

Before: `bool clear(kinetra::Vec2 a, kinetra::Vec2 b) const;`

## Line 70

````cpp
/// How plan() searches the grid: A* over the eight neighbor links, or Theta*.
````

Before: `enum class Search { grid, any_angle };`

## Line 72

````cpp
/// path() and any_angle_path(), which differ only in `search`.
````

Before: `std::vector<kinetra::Vec2> plan(kinetra::Vec2 start, kinetra::Vec2 goal, Search search) const;`

## Line 80

````cpp
// Opposite directions have complementary indices (7 - direction).
````

Before: `static constexpr std::pair<int, int> offsets[]{{-1, -1}, {0, -1}, {1, -1}, {-1, 0},`

## Line 87

````cpp
// Obstacle index, with a cell of four grid steps or more (navigation.cpp).
````

Before: `kinetra::SpatialGrid index;`

## Line 90

````cpp
/// Permit only outward departure from an inflated surface, never a shortcut
````

Before: `bool can_depart(kinetra::Vec2 start, kinetra::Vec2 end) const;`

## Line 91

````cpp
/// through it. Convex distance cannot decrease along an outward segment.
````

Before: `bool can_depart(kinetra::Vec2 start, kinetra::Vec2 end) const;`

## Line 99

````cpp
/// Advance along visible segments using a lookahead target. Intermediate corners
````

Before: `kinetra::Vec2 route_target(kinetra::Vec2 position, std::vector<kinetra::Vec2> &route,`

## Line 100

````cpp
/// are passed without arrival braking; the final endpoint still uses normal arrival.
````

Before: `kinetra::Vec2 route_target(kinetra::Vec2 position, std::vector<kinetra::Vec2> &route,`

## Line 101

````cpp
///
````

Before: `kinetra::Vec2 route_target(kinetra::Vec2 position, std::vector<kinetra::Vec2> &route,`

## Line 102

````cpp
/// Erases leading waypoints of `route` once the next one is visible from `position`, then
````

Before: `kinetra::Vec2 route_target(kinetra::Vec2 position, std::vector<kinetra::Vec2> &route,`

## Line 103

````cpp
/// returns the point to steer toward: a visible point up to `lookahead` world units along the
````

Before: `kinetra::Vec2 route_target(kinetra::Vec2 position, std::vector<kinetra::Vec2> &route,`

## Line 104

````cpp
/// route via a near corner, counted from `position`, or the last waypoint. Returns `position`
````

Before: `kinetra::Vec2 route_target(kinetra::Vec2 position, std::vector<kinetra::Vec2> &route,`

## Line 105

````cpp
/// for an empty route. The default of 2 world units is the lookahead of the callers before it
````

Before: `kinetra::Vec2 route_target(kinetra::Vec2 position, std::vector<kinetra::Vec2> &route,`

## Line 106

````cpp
/// was a parameter. Throws std::invalid_argument for a nonfinite or negative lookahead.
````

Before: `kinetra::Vec2 route_target(kinetra::Vec2 position, std::vector<kinetra::Vec2> &route,`

## Line 110

````cpp
// namespace kinetra
````
