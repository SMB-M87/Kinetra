# Comments of src/simulation/priority_steering.cpp

Raw material, not published: the comments removed from `src/simulation/priority_steering.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// constrain_borders() for an agent, acceleration and settings it accepts: a valid
````

Before: `Vec2 constrain_valid(const Body &a, Vec2 acceleration, std::span<const Segment> borders,`

## Line 11

````cpp
/// unrotated box, a finite acceleration and positive settings. Throws only for borders.
````

Before: `Vec2 constrain_valid(const Body &a, Vec2 acceleration, std::span<const Segment> borders,`

## Line 21

````cpp
// Minkowski expansion includes the rectangular footprint and finite end caps.
````

Before: `const Vec2 center = (edge.start + edge.end) / 2;`

## Line 29

````cpp
// Beside a corner of the expanded segment, the face the body would reach last at
````

Before: `const float infinity = std::numeric_limits<float>::infinity();`

## Line 30

````cpp
// its current velocity is the one it can hit, as in a swept-box test. The larger
````

Before: `const float infinity = std::numeric_limits<float>::infinity();`

## Line 31

````cpp
// gap alone picks the wrong face for a body that slides flush along one wall past
````

Before: `const float infinity = std::numeric_limits<float>::infinity();`

## Line 32

````cpp
// the end of another: with both gaps zero it braked the slide and stuck there.
````

Before: `const float infinity = std::numeric_limits<float>::infinity();`

## Line 36

````cpp
// A face reached only after the body could brake from full speed, plus the
````

Before: `const float horizon = s.max_speed / s.max_acceleration + s.border_lookahead;`

## Line 37

````cpp
// lookahead, needs no braking now and decides nothing. Without this horizon a
````

Before: `const float horizon = s.max_speed / s.max_acceleration + s.border_lookahead;`

## Line 38

````cpp
// residual drift picked a face far away: at rest beside the end of a floor, a
````

Before: `const float horizon = s.max_speed / s.max_acceleration + s.border_lookahead;`

## Line 39

````cpp
// 3e-5 drift toward the side 3 units off chose the floor and braked the move
````

Before: `const float horizon = s.max_speed / s.max_acceleration + s.border_lookahead;`

## Line 40

````cpp
// up along the side for good, since the drift itself was too small to move.
````

Before: `const float horizon = s.max_speed / s.max_acceleration + s.border_lookahead;`

## Line 54

````cpp
// Brake before contact. At rest a touching parking goal stays valid; only
````

Before: `const float clearance = std::max(0.f, d);`

## Line 55

````cpp
// actual penetration requests an outward velocity, continuously at d=0.
````

Before: `const float clearance = std::max(0.f, d);`

## Line 72

````cpp
// Opposing constraints can be infeasible in an overlap; choose their midpoint
````

Before: `auto constrain = [](float value, float lo, float hi) {`

## Line 73

````cpp
// rather than depending on segment order or summing unbounded reactions.
````

Before: `auto constrain = [](float value, float lo, float hi) {`

## Line 84

````cpp
// Spend the remaining acceleration budget on tangent/goal steering without
````

Before: `const Vec2 extra = constrained - required;`

## Line 85

````cpp
// scaling away a feasible normal braking constraint.
````

Before: `const Vec2 extra = constrained - required;`

## Line 97

````cpp
// namespace
````

Before: `namespace {`

## Line 100

````cpp
/// constrain_borders() after the agent's validation.
````

Before: `Vec2 constrain_validated(const Body &a, Vec2 acceleration, std::span<const Segment> borders,`

## Line 120

````cpp
/// The push out of `other` that priority_steer() adds to its collision force, if `a`
````

Before: `std::optional<Vec2> overlap_push(const Body &a, const Body &other, float push_acceleration, float push_range,`

## Line 121

````cpp
/// penetrates it. Both are unrotated boxes, so collide() would compute each axis's
````

Before: `std::optional<Vec2> overlap_push(const Body &a, const Body &other, float push_acceleration, float push_range,`

## Line 122

````cpp
/// overlap as below and find no contact, or one without penetration, unless both are
````

Before: `std::optional<Vec2> overlap_push(const Body &a, const Body &other, float push_acceleration, float push_range,`

## Line 123

````cpp
/// positive. The same expressions skip it, with its validation of both bodies and its
````

Before: `std::optional<Vec2> overlap_push(const Body &a, const Body &other, float push_acceleration, float push_range,`

## Line 124

````cpp
/// rotation of their axes, for the many neighbors that do not touch.
````

Before: `std::optional<Vec2> overlap_push(const Body &a, const Body &other, float push_acceleration, float push_range,`

## Line 135

````cpp
// Times 1, the default, changes no bit of either push.
````

Before: `return (length(diff) > push_normal_distance`

## Line 149

````cpp
/// priority_steer() after the agent's validation; validates each neighbor when `Validate`.
````

Before: `template <bool Validate, class Neighbor>`

## Line 163

````cpp
// The smallest first step of the agent at which a neighbor's predicted box overlaps.
````

Before: `int soonest = std::numeric_limits<int>::max();`

## Line 178

````cpp
// The first pair of steps (i, j), in that order, whose predicted boxes overlap. For a
````

Before: `const int steps = s.prediction_steps;`

## Line 179

````cpp
// step i of the mover, the gap to the neighbor's step j is linear in j, so only the
````

Before: `const int steps = s.prediction_steps;`

## Line 180

````cpp
// steps j of an interval can overlap: where the exact gap is below the extent plus
````

Before: `const int steps = s.prediction_steps;`

## Line 181

````cpp
// `slack`, a generous bound on the rounding of the float expression. Testing that
````

Before: `const int steps = s.prediction_steps;`

## Line 182

````cpp
// interval in ascending order with the same expression finds the same first pair as
````

Before: `const int steps = s.prediction_steps;`

## Line 183

````cpp
// testing every j, and the same `diff`.
````

Before: `const int steps = s.prediction_steps;`

## Line 186

````cpp
// Narrows [lo, hi] to the steps j whose exact gap along one axis is below the extent
````

Before: `auto narrow = [&](float mover, float position, float velocity, float half, double &lo, double &hi) {`

## Line 187

````cpp
// plus `slack`, rounded outward to whole steps. A bound that is NaN, from a predicted
````

Before: `auto narrow = [&](float mover, float position, float velocity, float half, double &lo, double &hi) {`

## Line 188

````cpp
// position that overflowed, narrows nothing: std::max and std::min return `lo` and `hi`.
````

Before: `auto narrow = [&](float mover, float position, float velocity, float half, double &lo, double &hi) {`

## Line 192

````cpp
// Relative to the magnitudes involved, about 40 times the float error, plus the
````

Before: `const double slack = 1e-5 * (std::abs(double(mover)) + std::abs(double(position)) +`

## Line 193

````cpp
// smallest normal float for the absolute error of subnormal results.
````

Before: `const double slack = 1e-5 * (std::abs(double(mover)) + std::abs(double(position)) +`

## Line 209

````cpp
// The steps i of the mover for which narrow() can leave any step j, as a superset: the
````

Before: `double first_i = 0, last_i = steps;`

## Line 210

````cpp
// mover's predicted position must lie within the neighbor's whole predicted path,
````

Before: `double first_i = 0, last_i = steps;`

## Line 211

````cpp
// widened by the extent, the largest `slack` of any i, one step of the neighbor for
````

Before: `double first_i = 0, last_i = steps;`

## Line 212

````cpp
// the outward rounding to whole steps, and a bound on the rounding of the mover's
````

Before: `double first_i = 0, last_i = steps;`

## Line 213

````cpp
// float position. Every other i is one the loop below would skip, so starting and
````

Before: `double first_i = 0, last_i = steps;`

## Line 214

````cpp
// ending the loop at these bounds finds the same first pair; most neighbors that pass
````

Before: `double first_i = 0, last_i = steps;`

## Line 215

````cpp
// the distance test above need no step at all.
````

Before: `double first_i = 0, last_i = steps;`

## Line 236

````cpp
// NaN from an overflowed position narrows nothing, as in narrow().
````

Before: `first_i = std::max(first_i, std::floor(from));`

## Line 242

````cpp
// Converted only when the range is not empty, so that both bounds lie in [0, steps].
````

Before: `const bool none = !(first_i <= last_i);`

## Line 251

````cpp
// Also keeps a far-off bound from reaching the conversion to int.
````

Before: `continue;`

## Line 254

````cpp
// `mover` is the same expression the loop over every pair used, so the value
````

Before: `const Vec2 diff =`

## Line 255

````cpp
// narrowed and the value tested are one.
````

Before: `const Vec2 diff =`

## Line 283

````cpp
// priority_steer() checked the agent and every setting constrain_borders() checks.
````

Before: `check_acceleration(acceleration);`

## Line 289

````cpp
// namespace
````

Before: `Vec2 constrain_borders(const Body &a, Vec2 acceleration, std::span<const Segment> borders,`

## Line 330

````cpp
// namespace kinetra
````

Before: `namespace kinetra {`

## Line 344

````cpp
// A neighbor's center, or the tangent point, within a few roundings of the agent's center
````

Before: `constexpr float degenerate_epsilons = 64;`

## Line 345

````cpp
// gives no direction. In ToleranceMode::relative the guard is relative to the coordinates
````

Before: `constexpr float degenerate_epsilons = 64;`

## Line 346

````cpp
// and radii the offsets are computed from: 64 epsilons, the largest power of two within the
````

Before: `constexpr float degenerate_epsilons = 64;`

## Line 347

````cpp
// absolute default (84 epsilons) in a scene of about a unit; a distance at or below it is
````

Before: `constexpr float degenerate_epsilons = 64;`

## Line 348

````cpp
// coincident.
````

Before: `constexpr float degenerate_epsilons = 64;`

## Line 386

````cpp
// namespace kinetra
````
