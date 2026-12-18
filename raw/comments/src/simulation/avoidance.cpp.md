# Comments of src/simulation/avoidance.cpp

Raw material, not published: the comments removed from `src/simulation/avoidance.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 25

````cpp
// A share along an edge within which first_hit() still counts a path through the edge's end:
````

Before: `constexpr double edge_share_tolerance = 0.000001;`

## Line 26

````cpp
// unitless, so it is not one of AvoidanceSettings' tolerances in velocity units.
````

Before: `constexpr double edge_share_tolerance = 0.000001;`

## Line 39

````cpp
// The nearest point in a two-disc intersection is either a valid radial projection
````

Before: `Vec2 nearest_in_discs(Vec2 preferred, const Disc &speed, const Disc &reachable, double tolerance) {`

## Line 40

````cpp
// or a circle-circle intersection. This also handles zero acceleration and overspeed.
````

Before: `Vec2 nearest_in_discs(Vec2 preferred, const Disc &speed, const Disc &reachable, double tolerance) {`

## Line 71

````cpp
// The caller expands the speed disc to include current velocity, so it is
````

Before: `return best.value_or(reachable.center);`

## Line 72

````cpp
// always a valid fallback despite roundoff in nearly tangent intersections.
````

Before: `return best.value_or(reachable.center);`

## Line 76

````cpp
// Whether `candidate` lies on the allowed side of `plane` relaxed by `relaxation`, within
````

Before: `bool allowed(const Plane &plane, Vec2 candidate, double relaxation, double tolerance, Predicates predicates) {`

## Line 77

````cpp
// `tolerance`: n . candidate >= minimum - relaxation - tolerance. With Predicates::filtered as
````

Before: `bool allowed(const Plane &plane, Vec2 candidate, double relaxation, double tolerance, Predicates predicates) {`

## Line 78

````cpp
// the doubles round it; with Predicates::exact as real arithmetic decides it for those doubles:
````

Before: `bool allowed(const Plane &plane, Vec2 candidate, double relaxation, double tolerance, Predicates predicates) {`

## Line 79

````cpp
// the rounded comparison where it is farther from zero than its rounding error can reach, else
````

Before: `bool allowed(const Plane &plane, Vec2 candidate, double relaxation, double tolerance, Predicates predicates) {`

## Line 80

````cpp
// the exact sum of its five terms (each product of floats is exact in double).
````

Before: `bool allowed(const Plane &plane, Vec2 candidate, double relaxation, double tolerance, Predicates predicates) {`

## Line 86

````cpp
// Each of the four roundings that give the margin errs by at most half a double epsilon u
````

Before: `const double margin = product - threshold;`

## Line 87

````cpp
// of its own result: the sum of the products, the boundary, the threshold and the margin.
````

Before: `const double margin = product - threshold;`

## Line 88

````cpp
// The product is at most |threshold| + |margin| and the boundary |threshold| + tolerance,
````

Before: `const double margin = product - threshold;`

## Line 89

````cpp
// to first order, so the error stays below u (3 |threshold| + 2 |margin| + tolerance), and a
````

Before: `const double margin = product - threshold;`

## Line 90

````cpp
// margin beyond 4 u (|threshold| + tolerance) has the sign of the exact one.
````

Before: `const double margin = product - threshold;`

## Line 101

````cpp
// The velocity nearest `preferred` within both discs and every plane, each plane from index
````

Before: `std::optional<Vec2> solve(std::span<const Plane> planes, Vec2 preferred, const Disc &speed,`

## Line 102

````cpp
// `fixed` on moved back by `relaxation` (the first `fixed` never), or nothing when none lies
````

Before: `std::optional<Vec2> solve(std::span<const Plane> planes, Vec2 preferred, const Disc &speed,`

## Line 103

````cpp
// within them. Projects onto each violated plane in turn, as Van den Berg's incremental program.
````

Before: `std::optional<Vec2> solve(std::span<const Plane> planes, Vec2 preferred, const Disc &speed,`

## Line 129

````cpp
// The rate's sign needs no exact predicate: each product of floats is exact in
````

Before: `const double rate = dot_precise(planes[j].normal, tangent);`

## Line 130

````cpp
// double, so their sum rounds once and keeps its exact sign, as orient2d() of the
````

Before: `const double rate = dot_precise(planes[j].normal, tangent);`

## Line 131

````cpp
// origin and both normals gives it. Its parallel test is a tolerance, not a sign.
````

Before: `const double rate = dot_precise(planes[j].normal, tangent);`

## Line 151

````cpp
/// The time an overlapping pair divides its overlap by for its escape velocity: the time
````

Before: `float overlap_horizon(float dt, const AvoidanceSettings &settings) {`

## Line 152

````cpp
/// constant, the caller's or one update, itself when linear, or its exact relaxation over `dt`.
````

Before: `float overlap_horizon(float dt, const AvoidanceSettings &settings) {`

## Line 158

````cpp
// For fixed axis-aligned rectangles the Minkowski obstacle is another rectangle.
````

Before: `Plane rectangle_constraint(const AvoidanceAgent &a, const AvoidanceAgent &b, float dt,`

## Line 159

````cpp
// Its finite-horizon velocity obstacle consists of origin-facing cutoff edges
````

Before: `Plane rectangle_constraint(const AvoidanceAgent &a, const AvoidanceAgent &b, float dt,`

## Line 160

````cpp
// and the two tangent rays. Project onto that boundary, never onto internal rays.
````

Before: `Plane rectangle_constraint(const AvoidanceAgent &a, const AvoidanceAgent &b, float dt,`

## Line 176

````cpp
// Slab test of the relative travel segment against the Minkowski box.
````

Before: `double enter = 0, leave = 1;`

## Line 194

````cpp
// Squared distances within the square of the velocity tolerance are equal.
````

Before: `const double tie_cost = settings.velocity_tolerance * settings.velocity_tolerance;`

## Line 196

````cpp
// Equal-distance escape faces must choose opposite sides for reciprocal
````

Before: `const Vec2 tie_direction = (length(position) > 0 ? -normalized(position) : Vec2{}) +`

## Line 197

````cpp
// calls, including coincident centers and thin boxes overlapping sideways.
````

Before: `const Vec2 tie_direction = (length(position) > 0 ? -normalized(position) : Vec2{}) +`

## Line 235

````cpp
/// A point or direction in double precision, for the shape geometry below, which subtracts
````

Before: `struct Point {`

## Line 236

````cpp
/// and squares values that would lose their low bits in float.
````

Before: `struct Point {`

## Line 255

````cpp
/// `a` turned a quarter counterclockwise, as kinetra::perpendicular().
````

Before: `Point perpendicular(Point a) {`

## Line 269

````cpp
/// A convex polygon with its corners rounded by `radius`: the set of points within `radius` of
````

Before: `struct RoundedPolygon {`

## Line 270

````cpp
/// the polygon. The envelope of a pair as seen from its first agent, centered on the origin and
````

Before: `struct RoundedPolygon {`

## Line 271

````cpp
/// symmetric about it. At most eight corners: the Minkowski sum of two rectangles.
````

Before: `struct RoundedPolygon {`

## Line 273

````cpp
/// Distinct corners of a convex polygon in counterclockwise order; `count` of them.
````

Before: `std::array<Point, 8> corners{};`

## Line 275

````cpp
/// The outward unit normal of each edge, from its corner to the next.
````

Before: `std::array<Point, 8> normals{};`

## Line 278

````cpp
/// Nonnegative rounding radius.
````

Before: `double radius{};`

## Line 282

````cpp
/// The corners of the rectangle `half` grown by `grow` on every side and turned by `angle`,
````

Before: `std::array<Point, 4> rectangle_corners(Vec2 half, float angle, double grow) {`

## Line 283

````cpp
/// counterclockwise, around the origin.
````

Before: `std::array<Point, 4> rectangle_corners(Vec2 half, float angle, double grow) {`

## Line 285

````cpp
// Rotation's cosine and sine round alike on every C library, as std::cos would not.
````

Before: `const Rotation turn{angle};`

## Line 293

````cpp
/// Fills in the edge normals of `shape` from its corners.
````

Before: `RoundedPolygon with_normals(RoundedPolygon shape) {`

## Line 297

````cpp
// Counterclockwise corners keep the inside on the left; the right is outward.
````

Before: `shape.normals[i] = Point{edge.y, -edge.x} * (1 / length(edge));`

## Line 303

````cpp
/// The index of the lowest corner of `corners`, the leftmost of two.
````

Before: `std::size_t lowest(const std::array<Point, 4> &corners) {`

## Line 313

````cpp
/// The Minkowski sum of two counterclockwise rectangles: their edges merged in the order of
````

Before: `RoundedPolygon minkowski_sum(const std::array<Point, 4> &first, const std::array<Point, 4> &second) {`

## Line 314

````cpp
/// their directions, from the sum of both lowest corners; a pair of parallel edges is taken at
````

Before: `RoundedPolygon minkowski_sum(const std::array<Point, 4> &first, const std::array<Point, 4> &second) {`

## Line 315

````cpp
/// once. An octagon for rectangles turned apart, a rectangle for two turned alike, where a
````

Before: `RoundedPolygon minkowski_sum(const std::array<Point, 4> &first, const std::array<Point, 4> &second) {`

## Line 316

````cpp
/// rounding can leave a corner on the line of its neighbors: harmless below, since every edge
````

Before: `RoundedPolygon minkowski_sum(const std::array<Point, 4> &first, const std::array<Point, 4> &second) {`

## Line 317

````cpp
/// keeps a length and a direction.
````

Before: `RoundedPolygon minkowski_sum(const std::array<Point, 4> &first, const std::array<Point, 4> &second) {`

## Line 325

````cpp
// Positive: the second edge turns counterclockwise from the first, which comes first.
````

Before: `const double turn = cross(along_first, along_second);`

## Line 341

````cpp
/// The envelope that `b` is to `a` when one of them is a turned rectangle, or a circle and a
````

Before: `RoundedPolygon pair_shape(const AvoidanceAgent &a, const AvoidanceAgent &b, float clearance) {`

## Line 342

````cpp
/// rectangle meet as shapes: the Minkowski sum of both shapes, each grown by half the clearance
````

Before: `RoundedPolygon pair_shape(const AvoidanceAgent &a, const AvoidanceAgent &b, float clearance) {`

## Line 343

````cpp
/// for two rectangles (as the axis-aligned path does), or the rectangle rounded by the circle's
````

Before: `RoundedPolygon pair_shape(const AvoidanceAgent &a, const AvoidanceAgent &b, float clearance) {`

## Line 344

````cpp
/// radius and the clearance.
````

Before: `RoundedPolygon pair_shape(const AvoidanceAgent &a, const AvoidanceAgent &b, float clearance) {`

## Line 360

````cpp
/// The distance from `p` to the polygon of `shape` translated by `center`, without its rounding:
````

Before: `double polygon_distance(Point p, const RoundedPolygon &shape, Point center) {`

## Line 361

````cpp
/// zero inside.
````

Before: `double polygon_distance(Point p, const RoundedPolygon &shape, Point center) {`

## Line 375

````cpp
/// The first time in [0, `limit`] at which `from` + `velocity` t lies in `shape` translated by
````

Before: `std::optional<double> first_hit(Point from, Point velocity, const RoundedPolygon &shape, Point center,`

## Line 376

````cpp
/// `center`, or nothing. A start inside meets at zero.
````

Before: `std::optional<double> first_hit(Point from, Point velocity, const RoundedPolygon &shape, Point center,`

## Line 381

````cpp
// Starting outside, the path first meets the boundary, which lies on the edges moved out by
````

Before: `double first = std::numeric_limits<double>::max();`

## Line 382

````cpp
// the radius and the circles around the corners; both lie inside the shape, so the earliest
````

Before: `double first = std::numeric_limits<double>::max();`

## Line 383

````cpp
// meeting with any of them is the first.
````

Before: `double first = std::numeric_limits<double>::max();`

## Line 394

````cpp
// A path through a corner of an unrounded polygon meets both edges at their ends.
````

Before: `if (time >= 0 && along >= -edge_share_tolerance && along <= 1 + edge_share_tolerance)`

## Line 399

````cpp
// The smaller root of |from - corner + velocity t| = radius.
````

Before: `const Point offset = from - corner;`

## Line 413

````cpp
/// The boundary point of a velocity obstacle nearest to a relative velocity among the candidates
````

Before: `class NearestBoundary {`

## Line 414

````cpp
/// offered, with the outward normal of the ORCA plane there, as rectangle_constraint() chooses
````

Before: `class NearestBoundary {`

## Line 415

````cpp
/// them.
````

Before: `class NearestBoundary {`

## Line 418

````cpp
/// `velocity` is the relative velocity, `inside` whether it lies in the obstacle, and
````

Before: `NearestBoundary(Point velocity, bool inside, Point tie_direction, double tie_cost)`

## Line 419

````cpp
/// `tie_direction` breaks equal distances, and squared distances within `tie_cost`, the
````

Before: `NearestBoundary(Point velocity, bool inside, Point tie_direction, double tie_cost)`

## Line 420

````cpp
/// square of the velocity tolerance, are equal.
````

Before: `NearestBoundary(Point velocity, bool inside, Point tie_direction, double tie_cost)`

## Line 424

````cpp
/// Offers `candidate` on the boundary, where the boundary's outward normal is `outward`.
````

Before: `void consider(Point candidate, Point outward) {`

## Line 428

````cpp
// Away from the velocity, or toward it from inside; the boundary's own normal when the
````

Before: `const Point normal = cost > tie_cost_ ? delta * ((inside_ ? 1 : -1) / std::sqrt(cost)) : outward;`

## Line 429

````cpp
// velocity lies on it.
````

Before: `const Point normal = cost > tie_cost_ ? delta * ((inside_ ? 1 : -1) / std::sqrt(cost)) : outward;`

## Line 450

````cpp
/// The points where the two rays from the origin that touch `shape`, with its corners at
````

Before: `std::array<Point, 2> touching_points(const std::array<Point, 8> &corners, std::size_t count, double radius) {`

## Line 451

````cpp
/// `corners` and its rounding `radius`, meet it, counterclockwise first: the outermost tangent
````

Before: `std::array<Point, 2> touching_points(const std::array<Point, 8> &corners, std::size_t count, double radius) {`

## Line 452

````cpp
/// points of the circles around the corners (the corners themselves without rounding). The
````

Before: `std::array<Point, 2> touching_points(const std::array<Point, 8> &corners, std::size_t count, double radius) {`

## Line 453

````cpp
/// origin lies outside the shape, so the shape lies on one side of a line through it and a cross
````

Before: `std::array<Point, 2> touching_points(const std::array<Point, 8> &corners, std::size_t count, double radius) {`

## Line 454

````cpp
/// product orders the directions.
````

Before: `std::array<Point, 2> touching_points(const std::array<Point, 8> &corners, std::size_t count, double radius) {`

## Line 472

````cpp
/// The ORCA plane of `a` against `b` when they meet as `shape`, a rounded convex polygon: the
````

Before: `Plane shape_constraint(const AvoidanceAgent &a, const AvoidanceAgent &b, const RoundedPolygon &shape,`

## Line 473

````cpp
/// nearest boundary of the truncated velocity obstacle, as rectangle_constraint() finds it for
````

Before: `Plane shape_constraint(const AvoidanceAgent &a, const AvoidanceAgent &b, const RoundedPolygon &shape,`

## Line 474

````cpp
/// an axis-aligned box. The obstacle is the shape at the relative position scaled by one over
````

Before: `Plane shape_constraint(const AvoidanceAgent &a, const AvoidanceAgent &b, const RoundedPolygon &shape,`

## Line 475

````cpp
/// the horizon, joined by the two rays from the origin that touch it. The near side of the
````

Before: `Plane shape_constraint(const AvoidanceAgent &a, const AvoidanceAgent &b, const RoundedPolygon &shape,`

## Line 476

````cpp
/// scaled shape (its edges and rounded corners that face the origin) and those rays are the
````

Before: `Plane shape_constraint(const AvoidanceAgent &a, const AvoidanceAgent &b, const RoundedPolygon &shape,`

## Line 477

````cpp
/// boundary; an overlapping pair escapes through any side of the shape scaled by the overlap
````

Before: `Plane shape_constraint(const AvoidanceAgent &a, const AvoidanceAgent &b, const RoundedPolygon &shape,`

## Line 478

````cpp
/// horizon, as the other paths do.
````

Before: `Plane shape_constraint(const AvoidanceAgent &a, const AvoidanceAgent &b, const RoundedPolygon &shape,`

## Line 490

````cpp
// Inside: some time within the horizon at which the relative velocity reaches the shape.
````

Before: `const bool inside = overlapping ? polygon_distance(velocity * horizon, shape, center) <= shape.radius`

## Line 491

````cpp
// An overlapping pair asks for the time of the overlap horizon itself.
````

Before: `const bool inside = overlapping ? polygon_distance(velocity * horizon, shape, center) <= shape.radius`

## Line 494

````cpp
// Equal-distance escapes must choose opposite sides for reciprocal calls, as in
````

Before: `const Point tie_direction = (length(center) > 0 ? center * (-1 / length(center)) : Point{}) +`

## Line 495

````cpp
// rectangle_constraint(); the shape is symmetric, so the other agent sees every candidate
````

Before: `const Point tie_direction = (length(center) > 0 ? center * (-1 / length(center)) : Point{}) +`

## Line 496

````cpp
// negated.
````

Before: `const Point tie_direction = (length(center) > 0 ? center * (-1 / length(center)) : Point{}) +`

## Line 504

````cpp
// Edge i moved out by the radius; it faces the origin as a whole or not at all.
````

Before: `const Point from = corners[i] + edge_out * radius,`

## Line 512

````cpp
// The rounded corner i spans the normals from the edge before to the edge after. Its
````

Before: `const Point offset = velocity - corners[i];`

## Line 513

````cpp
// point nearest the velocity is the one in the velocity's direction; where that lies
````

Before: `const Point offset = velocity - corners[i];`

## Line 514

````cpp
// outside the corner or on its far side, the nearest point is an end, which an edge or
````

Before: `const Point offset = velocity - corners[i];`

## Line 515

````cpp
// a ray already offers.
````

Before: `const Point offset = velocity - corners[i];`

## Line 540

````cpp
/// How a pair meets: as circles, as axis-aligned rectangles (the path from before rectangles
````

Before: `enum class Envelope { circles, axis_rectangles, shape };`

## Line 541

````cpp
/// could turn, kept bit for bit), or as a rounded polygon.
````

Before: `enum class Envelope { circles, axis_rectangles, shape };`

## Line 557

````cpp
// Construct the nearest boundary of the truncated relative-velocity obstacle:
````

Before: `Plane constraint(const AvoidanceAgent &a, const AvoidanceAgent &b, float dt,`

## Line 558

````cpp
// its cutoff circle or one of the two tangent rays. The separating plane shares
````

Before: `Plane constraint(const AvoidanceAgent &a, const AvoidanceAgent &b, float dt,`

## Line 559

````cpp
// the required correction between cooperating agents (Van den Berg et al., ORCA).
````

Before: `Plane constraint(const AvoidanceAgent &a, const AvoidanceAgent &b, float dt,`

## Line 598

````cpp
// namespace
````

Before: `namespace {`

## Line 601

````cpp
/// Float epsilons of AvoidanceSettings' rounding guards in ToleranceMode::relative, times the
````

Before: `constexpr float velocity_epsilons = 4, disc_line_epsilons = 0.5f, feasibility_epsilons = 16;`

## Line 602

````cpp
/// solver's speed (or its square for the disc line). The disc line's and feasibility's are the
````

Before: `constexpr float velocity_epsilons = 4, disc_line_epsilons = 0.5f, feasibility_epsilons = 16;`

## Line 603

````cpp
/// largest power of two whose guard at the default `max_speed` of 4 stays within the absolute
````

Before: `constexpr float velocity_epsilons = 4, disc_line_epsilons = 0.5f, feasibility_epsilons = 16;`

## Line 604

````cpp
/// default (0.52 and 21 epsilons there), so a scene of about a unit decides as before. The
````

Before: `constexpr float velocity_epsilons = 4, disc_line_epsilons = 0.5f, feasibility_epsilons = 16;`

## Line 605

````cpp
/// velocity tolerance's is 4, about the absolute default at i4sim's default step (2 mm per step,
````

Before: `constexpr float velocity_epsilons = 4, disc_line_epsilons = 0.5f, feasibility_epsilons = 16;`

## Line 606

````cpp
/// 4.2 epsilons there; 2.1 at `max_speed` 4): it does not only decide ties but widens the
````

Before: `constexpr float velocity_epsilons = 4, disc_line_epsilons = 0.5f, feasibility_epsilons = 16;`

## Line 607

````cpp
/// discs, the half-plane test and the start of the infeasible bisection, so the solver's result
````

Before: `constexpr float velocity_epsilons = 4, disc_line_epsilons = 0.5f, feasibility_epsilons = 16;`

## Line 608

````cpp
/// depends on its size, and at 2 epsilons i4sim's Reciprocal made 18 % more cuts than with the
````

Before: `constexpr float velocity_epsilons = 4, disc_line_epsilons = 0.5f, feasibility_epsilons = 16;`

## Line 609

````cpp
/// absolute default (Kinetra-Lab #394). The contract cases need at least half an epsilon for
````

Before: `constexpr float velocity_epsilons = 4, disc_line_epsilons = 0.5f, feasibility_epsilons = 16;`

## Line 610

````cpp
/// the velocity and feasibility tolerances and none for the disc line.
````

Before: `constexpr float velocity_epsilons = 4, disc_line_epsilons = 0.5f, feasibility_epsilons = 16;`

## Line 613

````cpp
/// `settings` with its rounding guards sized for this call: unchanged in
````

Before: `AvoidanceSettings resolved(const AvoidanceSettings &settings, const AvoidanceAgent &agent, Vec2 preferred,`

## Line 614

````cpp
/// ToleranceMode::absolute, relative to the solver's speed in ToleranceMode::relative.
````

Before: `AvoidanceSettings resolved(const AvoidanceSettings &settings, const AvoidanceAgent &agent, Vec2 preferred,`

## Line 627

````cpp
// namespace
````

Before: `namespace {`

## Line 630

````cpp
/// Throws std::invalid_argument for what avoid_collisions() rejects in its arguments other than
````

Before: `AvoidanceSettings checked_settings(const AvoidanceAgent &agent, Vec2 preferred, float dt,`

## Line 631

````cpp
/// the neighbors, and returns the settings with their rounding guards resolved.
````

Before: `AvoidanceSettings checked_settings(const AvoidanceAgent &agent, Vec2 preferred, float dt,`

## Line 662

````cpp
/// The ORCA planes of `agent` against `neighbors`, in the order of their ids, and the preferred
````

Before: `struct SoftConstraints {`

## Line 663

````cpp
/// velocity turned by the passing preference where a neighbor lies ahead.
````

Before: `struct SoftConstraints {`

## Line 681

````cpp
// A passing convention must start before a perfectly symmetric crowd
````

Before: `const Vec2 offset = neighbor.position - agent.position;`

## Line 682

````cpp
// reaches a packed standstill, where local velocity planes can lock it.
````

Before: `const Vec2 offset = neighbor.position - agent.position;`

## Line 712

````cpp
/// The result of moving from `agent`'s velocity toward `solution` within the acceleration cap,
````

Before: `AvoidanceResult finished(const AvoidanceAgent &agent, Vec2 solution, std::span<const Plane> planes, float dt,`

## Line 713

````cpp
/// with its largest violation of `planes`.
````

Before: `AvoidanceResult finished(const AvoidanceAgent &agent, Vec2 solution, std::span<const Plane> planes, float dt,`

## Line 719

````cpp
// Not std::hypot, whose last bit differs between C libraries, since this length is compared
````

Before: `const double magnitude = std::sqrt(ax * ax + ay * ay);`

## Line 720

````cpp
// against a limit. Each part is a difference of floats over a float, so its square neither
````

Before: `const double magnitude = std::sqrt(ax * ax + ay * ay);`

## Line 721

````cpp
// overflows nor underflows.
````

Before: `const double magnitude = std::sqrt(ax * ax + ay * ay);`

## Line 735

````cpp
/// The velocity problem of one call: the discs, the preferred velocity and the solver's guards.
````

Before: `struct Problem {`

## Line 743

````cpp
/// The velocity nearest the preferred one within the discs and `planes`, or where none lies
````

Before: `Vec2 solved(std::span<const Plane> planes, std::size_t fixed, Vec2 fallback, const Problem &problem) {`

## Line 744

````cpp
/// within them, the one that minimizes the largest violation of the planes from index `fixed`
````

Before: `Vec2 solved(std::span<const Plane> planes, std::size_t fixed, Vec2 fallback, const Problem &problem) {`

## Line 745

````cpp
/// on, never relaxing the first `fixed` nor the discs: a bisection over the relaxation, from
````

Before: `Vec2 solved(std::span<const Plane> planes, std::size_t fixed, Vec2 fallback, const Problem &problem) {`

## Line 746

````cpp
/// `fallback`, which satisfies the first `fixed` planes.
````

Before: `Vec2 solved(std::span<const Plane> planes, std::size_t fixed, Vec2 fallback, const Problem &problem) {`

## Line 752

````cpp
// Minimize the largest half-plane violation without relaxing physical limits.
````

Before: `double lower = 0, upper = 0;`

## Line 771

````cpp
/// The velocity that brakes `velocity` toward a stop at `braking` over `dt`: its speed less
````

Before: `Vec2 braking_target(Vec2 velocity, float dt, double braking) {`

## Line 772

````cpp
/// `braking × dt` along it, or zero.
````

Before: `Vec2 braking_target(Vec2 velocity, float dt, double braking) {`

## Line 780

````cpp
/// A plane for the velocity solver that stands in for `hard`: detail::hard_plane_bound(), which
````

Before: `Plane hard_plane(const detail::HardConstraint &hard, Vec2 current, Vec2 stop, double fastest,`

## Line 781

````cpp
/// is no exact image of the constraint, as the constraint is no half-plane. The result is checked
````

Before: `Plane hard_plane(const detail::HardConstraint &hard, Vec2 current, Vec2 stop, double fastest,`

## Line 782

````cpp
/// against the constraint itself after.
````

Before: `Plane hard_plane(const detail::HardConstraint &hard, Vec2 current, Vec2 stop, double fastest,`

## Line 789

````cpp
/// Whether `result` satisfies every hard constraint of `agent`.
````

Before: `bool within(std::span<const detail::HardConstraint> hard, const AvoidanceAgent &agent,`

## Line 797

````cpp
/// The result nearest `solution` along the line from the braking result `stop` whose own
````

Before: `AvoidanceResult within_hard(const AvoidanceAgent &agent, Vec2 solution, Vec2 stop,`

## Line 798

````cpp
/// float velocity satisfies every hard constraint: `solution`'s result where it does, else the
````

Before: `AvoidanceResult within_hard(const AvoidanceAgent &agent, Vec2 solution, Vec2 stop,`

## Line 799

````cpp
/// farthest point a bisection finds, else the braking result.
````

Before: `AvoidanceResult within_hard(const AvoidanceAgent &agent, Vec2 solution, Vec2 stop,`

## Line 806

````cpp
// The hard planes stand in for the constraints only near the braking velocity: keep the
````

Before: `result = finished(agent, stop, soft, dt, settings);`

## Line 807

````cpp
// farthest point toward the solution that satisfies the constraints themselves, as the
````

Before: `result = finished(agent, stop, soft, dt, settings);`

## Line 808

````cpp
// result's own float velocity does. Braking satisfies them, so the braking result is the
````

Before: `result = finished(agent, stop, soft, dt, settings);`

## Line 809

````cpp
// fallback.
````

Before: `result = finished(agent, stop, soft, dt, settings);`

## Line 826

````cpp
/// avoid_collisions() with AvoidanceGuarantee::hard: the hard constraints' planes come first and
````

Before: `AvoidanceResult guaranteed(const AvoidanceAgent &agent, Vec2 preferred,`

## Line 827

````cpp
/// are never relaxed; the minimax relaxation relaxes the ORCA planes only, from the braking
````

Before: `AvoidanceResult guaranteed(const AvoidanceAgent &agent, Vec2 preferred,`

## Line 828

````cpp
/// velocity, which satisfies every hard constraint; and the result is checked against the hard
````

Before: `AvoidanceResult guaranteed(const AvoidanceAgent &agent, Vec2 preferred,`

## Line 829

````cpp
/// constraints themselves, falling back along the line toward the braking result where it
````

Before: `AvoidanceResult guaranteed(const AvoidanceAgent &agent, Vec2 preferred,`

## Line 830

````cpp
/// violates one. Braking satisfies them all, so the fallback always ends within them.
````

Before: `AvoidanceResult guaranteed(const AvoidanceAgent &agent, Vec2 preferred,`

## Line 838

````cpp
// A mutant for the gates' check: the tightest constraint left out, the first on a tie.
````

Before: `hard.erase(std::min_element(hard.begin(), hard.end(),`

## Line 855

````cpp
// A mutant for the gates' check: AvoidanceGuarantee::off's solve over every plane, the
````

Before: `AvoidanceResult result =`

## Line 856

````cpp
// hard ones relaxed as the ORCA planes are, and no check against the constraints.
````

Before: `AvoidanceResult result =`

## Line 865

````cpp
// The hard constraint that holds the result back: its own slack over `dt`, or its plane's,
````

Before: `double least = settings.velocity_tolerance;`

## Line 866

````cpp
// in velocity units, the least within the velocity tolerance.
````

Before: `double least = settings.velocity_tolerance;`

## Line 880

````cpp
// namespace
````

Before: `AvoidanceResult avoid_collisions(const AvoidanceAgent &agent, Vec2 preferred,`

## Line 899

````cpp
/// The first time in [0, horizon] at which `a` and `b`, moving at their velocities, touch
````

Before: `std::optional<double> contact_time(const AvoidanceAgent &a, const AvoidanceAgent &b, float horizon,`

## Line 900

````cpp
/// with `clearance` between them, or nothing.
````

Before: `std::optional<double> contact_time(const AvoidanceAgent &a, const AvoidanceAgent &b, float horizon,`

## Line 907

````cpp
// The shape is symmetric, so `b` meets it around `a` when `a` meets it around `b`.
````

Before: `return first_hit(point(position), point(velocity), pair_shape(a, b, clearance), {}, horizon);`

## Line 910

````cpp
// Two rectangles: the times at which the center offset lies within the summed half
````

Before: `const Vec2 extent = a.half_extents + b.half_extents + Vec2{clearance, clearance};`

## Line 911

````cpp
// extents along each axis, intersected.
````

Before: `const Vec2 extent = a.half_extents + b.half_extents + Vec2{clearance, clearance};`

## Line 932

````cpp
// Circles: the smaller root of |position + velocity t| = radius.
````

Before: `const double radius = double(a.radius) + b.radius + clearance;`

## Line 939

````cpp
// Moving apart or alongside, or a closest approach outside the envelope.
````

Before: `if (half_b >= 0 || square == 0 || discriminant < 0)`

## Line 947

````cpp
// namespace
````

Before: `std::optional<Encounter> first_contact(const AvoidanceAgent &agent, std::span<const AvoidanceAgent> neighbors,`

## Line 975

````cpp
// namespace kinetra
````
