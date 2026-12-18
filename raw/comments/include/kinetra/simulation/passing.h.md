# Comments of include/kinetra/simulation/passing.h

Raw material, not published: the comments removed from `include/kinetra/simulation/passing.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// An axis-aligned footprint, route heading and final goal in world coordinates.
````

Before: `struct PassingApproach {`

## Line 12

````cpp
/// Center and positive half extents in world units.
````

Before: `Vec2 position, half_extents;`

## Line 14

````cpp
/// Route direction, normalized or zero, and final goal in world coordinates.
````

Before: `Vec2 heading, destination;`

## Line 18

````cpp
/// Predict the time of closest approach for opposing headings at the same speed.
````

Before: `std::optional<float> passing_conflict_time(const PassingApproach &first, const PassingApproach &second,`

## Line 19

````cpp
/// Headings must be normalized or zero. Returns a time in the caller's time unit
````

Before: `std::optional<float> passing_conflict_time(const PassingApproach &first, const PassingApproach &second,`

## Line 20

````cpp
/// when the footprints would overlap with the given gap within the horizon.
````

Before: `std::optional<float> passing_conflict_time(const PassingApproach &first, const PassingApproach &second,`

## Line 21

````cpp
/// Supply finite positive speed and finite nonnegative horizon and gap.
````

Before: `std::optional<float> passing_conflict_time(const PassingApproach &first, const PassingApproach &second,`

## Line 25

````cpp
/// Geometry margins in world units. All three values must be finite and nonnegative.
````

Before: `struct PassingMargins {`

## Line 27

````cpp
/// Extra space per side of the lane divider and beyond each exit before the destination.
````

Before: `float gap;`

## Line 29

````cpp
/// Extra distance beyond the midpoint and the two bodies at each exit.
````

Before: `float exit_offset;`

## Line 31

````cpp
/// Extra longitudinal distance required between the participants at formation.
````

Before: `float formation_room;`

## Line 35

````cpp
/// Targets for one participant. Reach entry before starting the leg to exit.
````

Before: `struct PassingLane {`

## Line 40

````cpp
/// Lane targets in the order in which the participants were supplied.
````

Before: `using PassingLanes = std::array<PassingLane, 2>;`

## Line 43

````cpp
/// For a conflicting pair, try each side, then shifts in either direction. Empty entries
````

Before: `std::array<std::optional<PassingLanes>, 6>`

## Line 44

````cpp
/// lack formation room or run past a destination. Headings must be normalized or zero.
````

Before: `std::array<std::optional<PassingLanes>, 6>`

## Line 45

````cpp
/// Callers check the two legs of each lane against terrain, obstacles and reservations.
````

Before: `std::array<std::optional<PassingLanes>, 6>`

## Line 49

````cpp
/// Result of looking at one neighbor from a participant's current position.
````

Before: `enum class PassingObstruction {`

## Line 52

````cpp
/// A moving neighbor is predicted to occupy a reachable part of the lane.
````

Before: `crossing,`

## Line 54

````cpp
/// A stationary neighbor occupies a remaining leg, or an oncoming one is predicted in it.
````

Before: `blocking,`

## Line 58

````cpp
/// Passing has an approach stage followed by travel from entry to exit.
````

Before: `enum class PassingPhase { approach, traverse };`

## Line 61

````cpp
/// Prediction parameters in consistent caller-selected time units.
````

Before: `struct PassingPrediction {`

## Line 63

````cpp
/// Positive finite speed and acceleration limits.
````

Before: `float speed, acceleration;`

## Line 65

````cpp
/// Nonnegative horizon and positive sample interval in whole time units.
````

Before: `int horizon, sample_interval;`

## Line 69

````cpp
/// Classifies neighbors ahead of one participant on its remaining legs. The guard holds
````

Before: `class PassingLaneGuard {`

## Line 70

````cpp
/// a snapshot and borrows no objects. The caller excludes the partner and decides which
````

Before: `class PassingLaneGuard {`

## Line 71

````cpp
/// moving neighbors have priority before checking them. It owns the response and its timing.
````

Before: `class PassingLaneGuard {`

## Line 74

````cpp
/// `participant` must be an axis-aligned box with finite position, velocity and extent.
````

Before: `PassingLaneGuard(const Body &participant, PassingLane lane, PassingPhase phase, Vec2 clearance,`

## Line 75

````cpp
/// `clearance` adds to its half extents. Throws std::invalid_argument for invalid prediction.
````

Before: `PassingLaneGuard(const Body &participant, PassingLane lane, PassingPhase phase, Vec2 clearance,`

## Line 79

````cpp
/// Bounds of the remaining legs, with the inflated footprint and extra search margin.
````

Before: `Aabb query_bounds(float margin) const;`

## Line 82

````cpp
/// Classify a neighbor with an axis-aligned footprint whose center is ahead along the
````

Before: `PassingObstruction inspect(const Body &neighbor, bool stationary) const;`

## Line 83

````cpp
/// entry-to-exit axis. Stationary neighbors ahead are checked against all remaining legs.
````

Before: `PassingObstruction inspect(const Body &neighbor, bool stationary) const;`

## Line 84

````cpp
/// Moving neighbors ahead are sampled up to the prediction horizon.
````

Before: `PassingObstruction inspect(const Body &neighbor, bool stationary) const;`

## Line 87

````cpp
/// Stop target along current velocity, using a conservative speed²/acceleration distance.
````

Before: `Vec2 braking_target() const;`

## Line 96

````cpp
// namespace kinetra
````
