# Comments of labs/shared/tests/include/kinetra_lab/testing/path_measure.h

Raw material, not published: the comments removed from `labs/shared/tests/include/kinetra_lab/testing/path_measure.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// How the paths of a run's movers look, for the bench columns of Optimization 5 (#247,
````

Before: `#include <kinetra/simulation/math.h>`

## Line 3

````cpp
// https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-paths-smoothing#acceptance):
````

Before: `#include <kinetra/simulation/math.h>`

## Line 4

````cpp
// turning per length, peak curvature and path length per leg. A lab's bench adapter feeds it
````

Before: `#include <kinetra/simulation/math.h>`

## Line 5

````cpp
// every mover's tick and every completed leg; it changes nothing it observes.
````

Before: `#include <kinetra/simulation/math.h>`

## Line 15

````cpp
/// The path shape of every mover of one run. Deterministic: angles come from kinetra::atan2,
````

Before: `class PathMeasure {`

## Line 16

````cpp
/// lengths from kinetra::length, and every sum is a double in the order of the calls.
````

Before: `class PathMeasure {`

## Line 19

````cpp
/// One tick of one mover: its velocity before and after the tick, its displacement in the
````

Before: `void tick(kinetra::Vec2 velocity_before, kinetra::Vec2 velocity, kinetra::Vec2 moved, float slowest) {`

## Line 20

````cpp
/// tick, and a tenth of its top speed in the velocity's units. The tick counts when both
````

Before: `void tick(kinetra::Vec2 velocity_before, kinetra::Vec2 velocity, kinetra::Vec2 moved, float slowest) {`

## Line 21

````cpp
/// velocities exceed `slowest` and the mover moved: it adds the absolute change of the
````

Before: `void tick(kinetra::Vec2 velocity_before, kinetra::Vec2 velocity, kinetra::Vec2 moved, float slowest) {`

## Line 22

````cpp
/// velocity's heading, in radians, to the turning, the displacement's length to the
````

Before: `void tick(kinetra::Vec2 velocity_before, kinetra::Vec2 velocity, kinetra::Vec2 moved, float slowest) {`

## Line 23

````cpp
/// distance, and their quotient to the curvature samples.
````

Before: `void tick(kinetra::Vec2 velocity_before, kinetra::Vec2 velocity, kinetra::Vec2 moved, float slowest) {`

## Line 29

````cpp
// The signed angle from the heading before to the heading after, in [-pi, pi].
````

Before: `const float turn = std::abs(kinetra::atan2(kinetra::cross(velocity_before, velocity),`

## Line 37

````cpp
/// A completed leg: the distance the mover travelled on it and the straight line from its
````

Before: `void leg(double travelled, double straight) {`

## Line 38

````cpp
/// start to its end. A leg whose straight line is zero (a slot the mover never left) adds
````

Before: `void leg(double travelled, double straight) {`

## Line 39

````cpp
/// nothing.
````

Before: `void leg(double travelled, double straight) {`

## Line 48

````cpp
/// Radians of heading change per unit travelled, over the counted ticks; zero without one.
````

Before: `double turning_per_length() const { return distance_ > 0 ? turning_ / distance_ : 0; }`

## Line 50

````cpp
/// The 95th percentile of the counted ticks' heading change per unit travelled, by nearest
````

Before: `double peak_curvature() const {`

## Line 51

````cpp
/// rank; zero without a counted tick.
````

Before: `double peak_curvature() const {`

## Line 60

````cpp
/// The distance travelled on the completed legs over their straight lines, one or more on
````

Before: `double path_length_ratio() const { return leg_straight_ > 0 ? leg_travelled_ / leg_straight_ : 0; }`

## Line 61

````cpp
/// a leg that ends where it aimed; zero without a measured leg.
````

Before: `double path_length_ratio() const { return leg_straight_ > 0 ? leg_travelled_ / leg_straight_ : 0; }`

## Line 63

````cpp
/// Completed legs with a straight line above zero.
````

Before: `std::uint64_t legs() const { return legs_; }`

## Line 72

````cpp
// namespace kinetra_lab::testing
````
