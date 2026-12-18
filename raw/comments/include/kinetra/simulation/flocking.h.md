# Comments of include/kinetra/simulation/flocking.h

Raw material, not published: the comments removed from `include/kinetra/simulation/flocking.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// A neighbor of a flocking boid: where it is and how it moves, in the boid's units.
````

Before: `struct FlockMate {`

## Line 16

````cpp
/// Tuning of flock_forces(), in world units and seconds (or any one set of units). `radius`
````

Before: `struct FlockSettings {`

## Line 17

````cpp
/// must be positive, `separation_radius` within [0, `radius`], and the weights, `max_speed` and
````

Before: `struct FlockSettings {`

## Line 18

````cpp
/// `max_acceleration` nonnegative; every value finite.
````

Before: `struct FlockSettings {`

## Line 20

````cpp
/// The distance within which a mate counts at all (inclusive).
````

Before: `float radius{};`

## Line 22

````cpp
/// The distance within which a mate pushes the boid away (inclusive); zero turns
````

Before: `float separation_radius{};`

## Line 23

````cpp
/// separation off.
````

Before: `float separation_radius{};`

## Line 25

````cpp
/// Weights of the three rules in the sum.
````

Before: `float separation_weight{1.5f}, alignment_weight{1}, cohesion_weight{1};`

## Line 27

````cpp
/// Top speed the rules aim for, and the cap on each rule and on their weighted sum.
````

Before: `float max_speed{}, max_acceleration{};`

## Line 31

````cpp
/// The three rules of flock_forces(), each already capped at `max_acceleration` and before its
````

Before: `struct FlockForces {`

## Line 32

````cpp
/// weight, and `acceleration`, their weighted sum capped at `max_acceleration`.
````

Before: `struct FlockForces {`

## Line 37

````cpp
/// Reynolds' flocking (1987, 1999): separation, alignment and cohesion as steering forces,
````

Before: `inline FlockForces flock_forces(Vec2 position, Vec2 velocity, std::span<const FlockMate> mates,`

## Line 38

````cpp
/// each the desired velocity minus `velocity`, capped at `max_acceleration`.
````

Before: `inline FlockForces flock_forces(Vec2 position, Vec2 velocity, std::span<const FlockMate> mates,`

## Line 39

````cpp
///
````

Before: `inline FlockForces flock_forces(Vec2 position, Vec2 velocity, std::span<const FlockMate> mates,`

## Line 40

````cpp
/// A mate counts when its squared distance to `position` is positive and at most `radius`²; a
````

Before: `inline FlockForces flock_forces(Vec2 position, Vec2 velocity, std::span<const FlockMate> mates,`

## Line 41

````cpp
/// mate at the boid's position, such as the boid itself, is skipped by every rule.
````

Before: `inline FlockForces flock_forces(Vec2 position, Vec2 velocity, std::span<const FlockMate> mates,`

## Line 42

````cpp
/// - Separation: over the counted mates within `separation_radius`, S = Σ (p − m) / |p − m|²;
````

Before: `inline FlockForces flock_forces(Vec2 position, Vec2 velocity, std::span<const FlockMate> mates,`

## Line 43

````cpp
///   desired = normalized(S) · `max_speed`. Zero when no mate is that close, or S is zero.
````

Before: `inline FlockForces flock_forces(Vec2 position, Vec2 velocity, std::span<const FlockMate> mates,`

## Line 44

````cpp
/// - Alignment: desired = normalized(mean of the mates' velocities) · `max_speed`. Zero when the
````

Before: `inline FlockForces flock_forces(Vec2 position, Vec2 velocity, std::span<const FlockMate> mates,`

## Line 45

````cpp
///   mean is zero: there is no direction to align to, so alignment does not brake.
````

Before: `inline FlockForces flock_forces(Vec2 position, Vec2 velocity, std::span<const FlockMate> mates,`

## Line 46

````cpp
/// - Cohesion: arrival at the mates' centroid c, slowing linearly over `radius`:
````

Before: `inline FlockForces flock_forces(Vec2 position, Vec2 velocity, std::span<const FlockMate> mates,`

## Line 47

````cpp
///   desired = (c − p) · `max_speed` / `radius`, at most `max_speed` since c lies within it.
````

Before: `inline FlockForces flock_forces(Vec2 position, Vec2 velocity, std::span<const FlockMate> mates,`

## Line 48

````cpp
/// A rule with no mate in its range is zero. `acceleration` is limited(`separation_weight` S +
````

Before: `inline FlockForces flock_forces(Vec2 position, Vec2 velocity, std::span<const FlockMate> mates,`

## Line 49

````cpp
/// `alignment_weight` A + `cohesion_weight` C, `max_acceleration`), zero without mates. Only
````

Before: `inline FlockForces flock_forces(Vec2 position, Vec2 velocity, std::span<const FlockMate> mates,`

## Line 50

````cpp
/// +, −, ·, / and sqrt, in a fixed order over `mates` as given, so the same input gives the same
````

Before: `inline FlockForces flock_forces(Vec2 position, Vec2 velocity, std::span<const FlockMate> mates,`

## Line 51

````cpp
/// bits on every IEEE compiler; reordering `mates` can change the last bit of a sum.
````

Before: `inline FlockForces flock_forces(Vec2 position, Vec2 velocity, std::span<const FlockMate> mates,`

## Line 52

````cpp
/// Throws std::invalid_argument for a nonfinite position, velocity or mate, or settings outside
````

Before: `inline FlockForces flock_forces(Vec2 position, Vec2 velocity, std::span<const FlockMate> mates,`

## Line 53

````cpp
/// the ranges documented on FlockSettings.
````

Before: `inline FlockForces flock_forces(Vec2 position, Vec2 velocity, std::span<const FlockMate> mates,`

## Line 104

````cpp
/// A steering that keeps a body inside `bounds`. Per axis, where `position` lies within
````

Before: `inline Vec2 contain(Vec2 position, Vec2 velocity, Aabb bounds, float margin, float max_speed,`

## Line 105

````cpp
/// `margin` of the lower edge (or below it), the desired component is `max_speed` inward (+),
````

Before: `inline Vec2 contain(Vec2 position, Vec2 velocity, Aabb bounds, float margin, float max_speed,`

## Line 106

````cpp
/// and the steering component is max(0, `max_speed` − that velocity component); at the upper
````

Before: `inline Vec2 contain(Vec2 position, Vec2 velocity, Aabb bounds, float margin, float max_speed,`

## Line 107

````cpp
/// edge the same mirrored, min(0, −`max_speed` − v). An axis farther than `margin` from both
````

Before: `inline Vec2 contain(Vec2 position, Vec2 velocity, Aabb bounds, float margin, float max_speed,`

## Line 108

````cpp
/// edges gives zero; within `margin` of both (a box narrower than 2 `margin`), the lower edge
````

Before: `inline Vec2 contain(Vec2 position, Vec2 velocity, Aabb bounds, float margin, float max_speed,`

## Line 109

````cpp
/// wins. The result never pushes outward and never brakes a body that moves inward at
````

Before: `inline Vec2 contain(Vec2 position, Vec2 velocity, Aabb bounds, float margin, float max_speed,`

## Line 110

````cpp
/// `max_speed` or faster, and is limited to `max_acceleration` as a whole. Zero for a position
````

Before: `inline Vec2 contain(Vec2 position, Vec2 velocity, Aabb bounds, float margin, float max_speed,`

## Line 111

````cpp
/// at least `margin` from every edge.
````

Before: `inline Vec2 contain(Vec2 position, Vec2 velocity, Aabb bounds, float margin, float max_speed,`

## Line 112

````cpp
/// Throws std::invalid_argument for a nonfinite position or velocity, bounds that are not
````

Before: `inline Vec2 contain(Vec2 position, Vec2 velocity, Aabb bounds, float margin, float max_speed,`

## Line 113

````cpp
/// finite with `min` <= `max`, `margin` not positive and finite, or `max_speed` or
````

Before: `inline Vec2 contain(Vec2 position, Vec2 velocity, Aabb bounds, float margin, float max_speed,`

## Line 114

````cpp
/// `max_acceleration` negative or nonfinite.
````

Before: `inline Vec2 contain(Vec2 position, Vec2 velocity, Aabb bounds, float margin, float max_speed,`

## Line 134

````cpp
// namespace kinetra
````
