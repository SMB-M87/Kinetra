# Comments of labs/i4sim/include/i4sim/simulation/detail/geometry.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/geometry.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Geometry helpers shared by the i4sim simulation components. All positions and extents
````

Before: `#include <kinetra/simulation/math.h>`

## Line 3

````cpp
// are in millimeters in blueprint coordinates.
````

Before: `#include <kinetra/simulation/math.h>`

## Line 13

````cpp
/// The side of `area` that faces `body`, as a stop line: the side across the axis on which
````

Before: `kinetra::Segment stop_before(const kinetra::Body &body, kinetra::Aabb area);`

## Line 14

````cpp
/// the body is farther from the area.
````

Before: `kinetra::Segment stop_before(const kinetra::Body &body, kinetra::Aabb area);`

## Line 17

````cpp
/// The fields of kinetra::Body: one it gains changes its size, which the helpers below that
````

Before: `struct BodyFields {`

## Line 18

````cpp
/// visit every field check.
````

Before: `struct BodyFields {`

## Line 27

````cpp
/// `to = from`. A mover is a box, whose `vertices` are empty, and assigning an empty vector
````

Before: `inline void assign_body(kinetra::Body &to, const kinetra::Body &from) {`

## Line 28

````cpp
/// costs as much as all the other fields, so between two bodies without vertices only the
````

Before: `inline void assign_body(kinetra::Body &to, const kinetra::Body &from) {`

## Line 29

````cpp
/// fields are assigned. The tick's snapshot copies every body every tick this way.
````

Before: `inline void assign_body(kinetra::Body &to, const kinetra::Body &from) {`

## Line 51

````cpp
/// Makes `to` hold `from`, bit for bit; throws as kinetra::validate() does for an invalid
````

Before: `inline void assign_valid(kinetra::ValidBody &to, const kinetra::Body &from) {`

## Line 52

````cpp
/// `from`, leaving `to` unchanged. From tick to tick a mover's body changes in its position,
````

Before: `inline void assign_valid(kinetra::ValidBody &to, const kinetra::Body &from) {`

## Line 53

````cpp
/// velocity and acceleration only, so when every other field of `from` has the bits of
````

Before: `inline void assign_valid(kinetra::ValidBody &to, const kinetra::Body &from) {`

## Line 54

````cpp
/// `to`'s, which validate() accepted, only those three are checked, by
````

Before: `inline void assign_valid(kinetra::ValidBody &to, const kinetra::Body &from) {`

## Line 55

````cpp
/// kinetra::ValidBody::move_to(); any other body, one with vertices included, is validated
````

Before: `inline void assign_valid(kinetra::ValidBody &to, const kinetra::Body &from) {`

## Line 56

````cpp
/// in full. RIGHT OF WAY's movers take every body every tick this way, the stall observation
````

Before: `inline void assign_valid(kinetra::ValidBody &to, const kinetra::Body &from) {`

## Line 57

````cpp
/// every body in a tick in which an episode starts, and the motion step each neighbor of its
````

Before: `inline void assign_valid(kinetra::ValidBody &to, const kinetra::Body &from) {`

## Line 58

````cpp
/// snapshot and each mover it steers.
````

Before: `inline void assign_valid(kinetra::ValidBody &to, const kinetra::Body &from) {`

## Line 62

````cpp
// The eight floats from `half_extents` to `friction` follow each other without padding,
````

Before: `constexpr auto first = offsetof(kinetra::Body, half_extents), last = offsetof(kinetra::Body, vertices);`

## Line 63

````cpp
// so one comparison of their bytes tells whether they are the same bit for bit: bits, not
````

Before: `constexpr auto first = offsetof(kinetra::Body, half_extents), last = offsetof(kinetra::Body, vertices);`

## Line 64

````cpp
// values, as -0 equals 0.
````

Before: `constexpr auto first = offsetof(kinetra::Body, half_extents), last = offsetof(kinetra::Body, vertices);`

## Line 82

````cpp
// namespace i4sim::detail
````
