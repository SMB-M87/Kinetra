# Comments of tests/scaling.h

Raw material, not published: the comments removed from `tests/scaling.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Helpers of the power-of-two scaling tests (scaling_bodies_tests.cpp, scaling_motion_tests.cpp):
````

Before: `#pragma once`

## Line 2

````cpp
// the factors, a body scaled by one, and checks that a value is another times a factor bit for bit.
````

Before: `#pragma once`

## Line 3

````cpp
// Both suites build twice: as kinetra_scaling_bodies and kinetra_scaling_motion with the rounding
````

Before: `#pragma once`

## Line 4

````cpp
// guards in ToleranceMode::absolute, scaled with the scene, and as kinetra_scaling_bodies_relative
````

Before: `#pragma once`

## Line 5

````cpp
// and kinetra_scaling_motion_relative (KINETRA_SCALING_RELATIVE_GUARDS) in ToleranceMode::relative,
````

Before: `#pragma once`

## Line 6

````cpp
// left as they are: the relation then holds without anyone scaling a guard.
````

Before: `#pragma once`

## Line 23

````cpp
/// The ToleranceMode of every settings struct with rounding guards in this build of the suites.
````

Before: `#ifdef KINETRA_SCALING_RELATIVE_GUARDS`

## Line 30

````cpp
/// Contact settings at their defaults, in this build's ToleranceMode.
````

Before: `inline ContactSettings contact_settings() {`

## Line 37

````cpp
/// `value`, read back through a volatile, so that the compiler cannot compute at compile time
````

Before: `inline float opaque(float value) {`

## Line 38

````cpp
/// what depends on it. A base run from literals could be folded into a constant, and Clang folds
````

Before: `inline float opaque(float value) {`

## Line 39

````cpp
/// a product and a sum that it may fuse (`-ffp-contract=on`) with one rounding, where the scaled
````

Before: `inline float opaque(float value) {`

## Line 40

````cpp
/// run at run time rounds twice: base and scaled run must both run.
````

Before: `inline float opaque(float value) {`

## Line 46

````cpp
/// The factors each relation runs at: down two octaves, up three and up ten. Multiplying by a
````

Before: `inline std::array<float, 3> factors() {`

## Line 47

````cpp
/// power of two is exact for every float of the scenes below, which stay far from overflow and
````

Before: `inline std::array<float, 3> factors() {`

## Line 48

````cpp
/// from the subnormals, so a mechanism without an absolute constant in world units gives the
````

Before: `inline std::array<float, 3> factors() {`

## Line 49

````cpp
/// scaled result bit for bit. Each is read through opaque(), as the base runs' 1 is.
````

Before: `inline std::array<float, 3> factors() {`

## Line 54

````cpp
/// Whether `a` and `b` have the same bits: unlike ==, it tells -0 from +0.
````

Before: `inline bool same_bits(float a, float b) {`

## Line 59

````cpp
/// `value` and `base * factor` as text, for a failure message.
````

Before: `inline std::string pair_text(float value, float expected) {`

## Line 64

````cpp
/// Checks that `value` is `base` times `factor`, bit for bit. Pass 1 for a quantity that does
````

Before: `inline void check_scaled(float value, float base, float factor) {`

## Line 65

````cpp
/// not scale, such as a time, a fraction or a unit normal.
````

Before: `inline void check_scaled(float value, float base, float factor) {`

## Line 76

````cpp
/// Checks a route, waypoint by waypoint.
````

Before: `inline void check_scaled(std::span<const Vec2> value, std::span<const Vec2> base, float factor) {`

## Line 85

````cpp
/// Checks a contact: the normal unchanged, the point and the penetration scaled.
````

Before: `inline void check_scaled(const std::optional<Contact> &value, const std::optional<Contact> &base,`

## Line 96

````cpp
/// `body` with every length and speed times `factor`: position, velocity, acceleration, half
````

Before: `inline Body scaled(Body body, float factor) {`

## Line 97

````cpp
/// extents, radius and vertices. Angle, angular velocity, mass and the materials stay; a body's
````

Before: `inline Body scaled(Body body, float factor) {`

## Line 98

````cpp
/// angular velocity does not scale, since time does not.
````

Before: `inline Body scaled(Body body, float factor) {`

## Line 110

````cpp
/// Every body of `bodies` scaled.
````

Before: `inline std::vector<Body> scaled(std::span<const Body> bodies, float factor) {`

## Line 118

````cpp
/// `settings` with every length and speed times `factor`: the model thresholds always, the
````

Before: `inline ContactSettings scaled(ContactSettings settings, float factor) {`

## Line 119

````cpp
/// rounding guards only in ToleranceMode::absolute, as relative guards scale by themselves.
````

Before: `inline ContactSettings scaled(ContactSettings settings, float factor) {`

## Line 132

````cpp
/// Checks a whole body: lengths and speeds scaled, angle and angular velocity unchanged.
````

Before: `inline void check_scaled(const Body &value, const Body &base, float factor) {`

## Line 140

````cpp
// namespace kinetra::scaling
````
