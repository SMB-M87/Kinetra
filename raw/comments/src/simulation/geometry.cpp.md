# Comments of src/simulation/geometry.cpp

Raw material, not published: the comments removed from `src/simulation/geometry.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
// Double vectors for GJK and EPA. Their inputs are float core points, so a difference of two
````

Before: `struct D2 {`

## Line 14

````cpp
// points is exact in double unless their exponents lie far apart, and the dot and cross products
````

Before: `struct D2 {`

## Line 15

````cpp
// of such differences keep 53 bits where float keeps 24: the measured distances and depths are
````

Before: `struct D2 {`

## Line 16

````cpp
// then rounded to float once.
````

Before: `struct D2 {`

## Line 42

````cpp
// 2^-53
````

Before: `constexpr std::size_t simplex_size = 3;`

## Line 44

````cpp
// The bound of GJK's simplex sizes: a 2D simplex has at most three vertices.
````

Before: `constexpr std::size_t simplex_size = 3;`

## Line 46

````cpp
// EPA's polytope grows by one vertex per iteration and holds at most every vertex of the
````

Before: `constexpr std::size_t polytope_capacity = 2 * ConvexShape::capacity + simplex_size;`

## Line 47

````cpp
// Minkowski difference of two cores, so this many iterations end it for any two shapes.
````

Before: `constexpr std::size_t polytope_capacity = 2 * ConvexShape::capacity + simplex_size;`

## Line 49

````cpp
// Conservative advancement stops after this many advances (geometry.h): a loose bound on the
````

Before: `constexpr int advancement_limit = 128;`

## Line 50

````cpp
// closing speed, a thin body turning fast past a corner, converges slowly, and a frame must end.
````

Before: `constexpr int advancement_limit = 128;`

## Line 52

````cpp
// The floor of the touching distance, in float epsilons of the pair's magnitude: below it the
````

Before: `constexpr float touching_epsilons = 64;`

## Line 53

````cpp
// rounding of the poses decides the distance, so advancement could not reach it.
````

Before: `constexpr float touching_epsilons = 64;`

## Line 55

````cpp
// EPA's stopping tolerance, in double epsilons of the difference's magnitude: a support no
````

Before: `constexpr double expansion_epsilons = 64;`

## Line 56

````cpp
// farther than this beyond the nearest edge adds nothing that float output could show.
````

Before: `constexpr double expansion_epsilons = 64;`

## Line 59

````cpp
// The core points of a shape, which GJK and EPA name by index: a vertex of the difference is a
````

Before: `struct CoreView {`

## Line 60

````cpp
// pair of indices, so they recognise one they already hold.
````

Before: `struct CoreView {`

## Line 78

````cpp
// A vertex of the Minkowski difference B - A: the core points it comes from and their difference,
````

Before: `struct Vertex {`

## Line 79

````cpp
// which points from A's point toward B's.
````

Before: `struct Vertex {`

## Line 90

````cpp
// Support of B - A in `direction`: B's farthest point along it and A's farthest against it.
````

Before: `Vertex support_vertex(CoreView a, CoreView b, D2 direction) {`

## Line 95

````cpp
// The exact sign of cross(w_i, w_j) for w = b - a of float points:
````

Before: `int exact_cross_sign(const Vertex &i, const Vertex &j) {`

## Line 96

````cpp
// cross(b_i, b_j) - cross(b_i, a_j) - cross(a_i, b_j) + cross(a_i, a_j), eight products of floats,
````

Before: `int exact_cross_sign(const Vertex &i, const Vertex &j) {`

## Line 97

````cpp
// each exact in double, summed exactly. Behind a static filter on the double cross of the
````

Before: `int exact_cross_sign(const Vertex &i, const Vertex &j) {`

## Line 98

````cpp
// differences: each component of w is within a double epsilon of its exact value relative to
````

Before: `int exact_cross_sign(const Vertex &i, const Vertex &j) {`

## Line 99

````cpp
// itself, so the products and their difference are within 8 epsilons of the sum of their
````

Before: `int exact_cross_sign(const Vertex &i, const Vertex &j) {`

## Line 100

````cpp
// magnitudes, and a cross beyond that has the exact sign.
````

Before: `int exact_cross_sign(const Vertex &i, const Vertex &j) {`

## Line 116

````cpp
// The exact sign of cross(w2 - w1, w3 - w1) = cross(w1, w2) + cross(w2, w3) + cross(w3, w1): the
````

Before: `int exact_triangle_sign(const Vertex &v1, const Vertex &v2, const Vertex &v3) {`

## Line 117

````cpp
// orientation of the simplex triangle, 24 products of floats summed exactly.
````

Before: `int exact_triangle_sign(const Vertex &v1, const Vertex &v2, const Vertex &v3) {`

## Line 135

````cpp
// The orientation signs GJK branches on, filtered or exact as the settings choose.
````

Before: `struct Signs {`

## Line 138

````cpp
// orient(w_i, w_j, origin), the side of the origin from the directed edge w_i to w_j, which
````

Before: `int edge(const Vertex &i, const Vertex &j) const {`

## Line 139

````cpp
// is the sign of cross(w_i, w_j).
````

Before: `int edge(const Vertex &i, const Vertex &j) const {`

## Line 143

````cpp
// The orientation of the triangle w1, w2, w3.
````

Before: `int triangle(const Vertex &v1, const Vertex &v2, const Vertex &v3) const {`

## Line 150

````cpp
// GJK's simplex: its vertices and their barycentric weights of the point nearest the origin.
````

Before: `struct Simplex {`

## Line 157

````cpp
// Reduces a segment to the feature nearest the origin (Box2D's Solve2): the dot products of the
````

Before: `void solve2(Simplex &s) {`

## Line 158

````cpp
// Voronoi regions pick a vertex or the edge; they measure, so they stay double.
````

Before: `void solve2(Simplex &s) {`

## Line 180

````cpp
// Reduces a triangle to the feature nearest the origin (Box2D's Solve3), or keeps it when the
````

Before: `void solve3(Simplex &s, const Signs &signs) {`

## Line 181

````cpp
// origin lies inside. Whether the origin lies beyond an edge is the sign of the triangle's
````

Before: `void solve3(Simplex &s, const Signs &signs) {`

## Line 182

````cpp
// orientation times that of the origin from the edge: those signs come from `signs`.
````

Before: `void solve3(Simplex &s, const Signs &signs) {`

## Line 233

````cpp
// The origin lies inside the triangle, or on it: the cores overlap or touch.
````

Before: `s.count = 3;`

## Line 237

````cpp
// Where GJK ended: its simplex, the nearest points of both cores and whether the origin lies in
````

Before: `struct GjkResult {`

## Line 238

````cpp
// the simplex (the cores touch or overlap).
````

Before: `struct GjkResult {`

## Line 250

````cpp
// Each iteration adds a support that was not in the simplex, or stops; the distance to the
````

Before: `const std::size_t limit = 4 * (a.points.size() + b.points.size()) + 8;`

## Line 251

````cpp
// simplex shrinks as it does, so it ends within the vertex count of the difference. The bound
````

Before: `const std::size_t limit = 4 * (a.points.size() + b.points.size()) + 8;`

## Line 252

````cpp
// only stops a cycle that rounding could cause near a tie.
````

Before: `const std::size_t limit = 4 * (a.points.size() + b.points.size()) + 8;`

## Line 269

````cpp
// Perpendicular to the edge, toward the origin: the side is orient(w1, w2, origin).
````

Before: `const D2 edge = s.v[1].w - s.v[0].w;`

## Line 273

````cpp
// The origin lies on the edge: the cores touch.
````

Before: `contains_origin = true;`

## Line 280

````cpp
// The origin is a vertex of the difference: the cores touch.
````

Before: `contains_origin = true;`

## Line 289

````cpp
// No progress: the current feature is the nearest.
````

Before: `s.v[s.count] = next;`

## Line 304

````cpp
// The magnitude of a pair's coordinates, for relative tolerances.
````

Before: `double magnitude_of(CoreView a, CoreView b) {`

## Line 313

````cpp
// The depth and outward normal of the origin's nearest edge in the Minkowski difference.
````

Before: `struct Expansion {`

## Line 316

````cpp
// Outward from the difference; the contact normal from A toward B is its negation.
````

Before: `D2 point_a, point_b;`

## Line 320

````cpp
// A triangle of the difference around the origin, counterclockwise, from GJK's last simplex; or
````

Before: `std::optional<std::array<Vertex, 3>> seed_triangle(CoreView a, CoreView b, const Simplex &s,`

## Line 321

````cpp
// none when the difference is flat, a point or a segment through the origin.
````

Before: `std::optional<std::array<Vertex, 3>> seed_triangle(CoreView a, CoreView b, const Simplex &s,`

## Line 335

````cpp
// A flat triangle: keep its two vertices farthest apart and grow across them.
````

Before: `std::size_t drop = 0;`

## Line 348

````cpp
// A simplex of one vertex (the origin itself) or two (an edge through the origin) grows by
````

Before: `if (count == 1) {`

## Line 349

````cpp
// supports across it until it spans an area.
````

Before: `if (count == 1) {`

## Line 381

````cpp
// EPA: grows the polytope toward the origin's nearest boundary edge of the difference.
````

Before: `std::optional<Expansion> expand(CoreView a, CoreView b, const Simplex &s, const Signs &signs) {`

## Line 392

````cpp
// The edge nearest the origin; the polytope is counterclockwise, so the outward normal of
````

Before: `std::size_t nearest = 0;`

## Line 393

````cpp
// edge p -> q is (e.y, -e.x).
````

Before: `std::size_t nearest = 0;`

## Line 412

````cpp
// The origin's projection on the edge, as weights of its ends, gives the witness points.
````

Before: `const D2 edge = q.w - p.w;`

## Line 425

````cpp
// The support may lie beyond the edges next to the nearest one too: every edge it sees goes,
````

Before: `auto sees = [&](std::size_t i) {`

## Line 426

````cpp
// as the faces it sees go in 3D, so the polytope stays convex. The edges it sees are those
````

Before: `auto sees = [&](std::size_t i) {`

## Line 427

````cpp
// it lies to the right of, contiguous around the nearest; whether it lies to the right is
````

Before: `auto sees = [&](std::size_t i) {`

## Line 428

````cpp
// the orientation sign, from `signs`.
````

Before: `auto sees = [&](std::size_t i) {`

## Line 437

````cpp
// The new loop: from the end of the last seen edge round to the start of the first, then
````

Before: `std::array<Vertex, polytope_capacity> grown{};`

## Line 438

````cpp
// the support, counterclockwise as before.
````

Before: `std::array<Vertex, polytope_capacity> grown{};`

## Line 457

````cpp
// The core distance of two shapes and what else distance() and penetration() need of GJK.
````

Before: `struct CoreDistance {`

## Line 460

````cpp
// Between the cores; zero when they touch or overlap.
````

Before: `D2 normal;`

## Line 461

````cpp
// Unit, from A's core toward B's; zero with the distance.
````

Before: `};`

## Line 493

````cpp
// As physics.cpp's hull(): one sine and cosine, every point turned and then placed.
````

Before: `const Rotation turn{angle};`

## Line 501

````cpp
// namespace
````

Before: `void validate(const ConvexShape &shape) {`

## Line 526

````cpp
// Andrew's monotone chain; orient2d() keeps only strict left turns, so collinear and equal
````

Before: `std::vector<Vec2> sorted(points.begin(), points.end());`

## Line 527

````cpp
// points drop out exactly.
````

Before: `std::vector<Vec2> sorted(points.begin(), points.end());`

## Line 539

````cpp
// Sorted by y then x, the chain from the lowest point to the highest turns left on the right
````

Before: `std::vector<Vec2> chain;`

## Line 540

````cpp
// side and back on the left side: one counterclockwise loop.
````

Before: `std::vector<Vec2> chain;`

## Line 551

````cpp
// The last point starts the other chain.
````

Before: `}`

## Line 606

````cpp
// Whether the cores meet is GJK's sign decision; a core distance that rounds to zero without it
````

Before: `if (core.gjk.contains_origin)`

## Line 607

````cpp
// is a distance of zero between cores that do not meet.
````

Before: `if (core.gjk.contains_origin)`

## Line 634

````cpp
// Only the rounded forms overlap: along the cores' separating direction.
````

Before: `return Penetration{float(radii - core.distance), narrow(core.normal),`

## Line 645

````cpp
// The difference's nearest boundary lies `depth` along its outward normal: moving B
````

Before: `normal = expansion->normal * -1.0;`

## Line 646

````cpp
// against that normal by `depth` puts the origin on it, so B leaves A along the negation.
````

Before: `normal = expansion->normal * -1.0;`

## Line 652

````cpp
// The difference is a point or a segment through the origin: the cores meet without
````

Before: `D2 extent{};`

## Line 653

````cpp
// area, so their depth is zero, and the normal is the segment's perpendicular, or
````

Before: `D2 extent{};`

## Line 654

````cpp
// collide()'s {1, 0} for two points.
````

Before: `D2 extent{};`

## Line 669

````cpp
// The deepest points: each core's witness pushed out by its radius into the other.
````

Before: `return Penetration{float(depth + radii), narrow(normal), narrow(point_a + normal * a.radius),`

## Line 680

````cpp
// A body's motion over a time of impact: where it is and how it turns at time `t`.
````

Before: `struct Moving {`

## Line 685

````cpp
// How far any point of the shape can move by turning, per radian: zero for a circle.
````

Before: `float reach;`

## Line 700

````cpp
// namespace
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 711

````cpp
// The touching distance, at least the rounding of the poses over the whole motion.
````

Before: `float magnitude = std::max(bounding_radius(a), bounding_radius(b));`

## Line 729

````cpp
// Overlapping (only at the start, as advancement never closes below half the
````

Before: `const auto contact = penetration(sa, sb, settings);`

## Line 730

````cpp
// touching distance): penetration()'s normal and deepest points.
````

Before: `const auto contact = penetration(sa, sb, settings);`

## Line 746

````cpp
// Half the touching distance is out of reach before the end, but the touching
````

Before: `step = (gap - touching) / closing;`

## Line 747

````cpp
// distance itself may not be: advance only as far as the bound keeps the pair beyond
````

Before: `step = (gap - touching) / closing;`

## Line 748

````cpp
// it, and report no contact only when that reaches past the end.
````

Before: `step = (gap - touching) / closing;`

## Line 757

````cpp
// namespace kinetra
````
