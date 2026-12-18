# Comments of include/kinetra/simulation/random.h

Raw material, not published: the comments removed from `include/kinetra/simulation/random.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 9

````cpp
/// Uniform and normal values from a seeded generator that the caller owns, the same on every
````

Before: `namespace kinetra {`

## Line 10

````cpp
/// platform.
````

Before: `namespace kinetra {`

## Line 11

````cpp
///
````

Before: `namespace kinetra {`

## Line 12

````cpp
/// Every value comes from the raw bits of std::mt19937, whose sequence the C++ standard
````

Before: `namespace kinetra {`

## Line 13

````cpp
/// fixes. The standard distributions are not fixed and differ between standard libraries, so
````

Before: `namespace kinetra {`

## Line 14

````cpp
/// with them one seed would give different runs on Linux and Windows. Each uniform function
````

Before: `namespace kinetra {`

## Line 15

````cpp
/// takes exactly one draw, so the number of calls decides where a generator stands;
````

Before: `namespace kinetra {`

## Line 16

````cpp
/// standard_normal() takes a number of draws that its generator's state decides. The functions
````

Before: `namespace kinetra {`

## Line 17

````cpp
/// keep no state of their own; a generator shared between threads needs the caller's lock.
````

Before: `namespace kinetra {`

## Line 20

````cpp
/// Uniform value in [0, 1), from the top 24 bits of one draw: every value is exact in a
````

Before: `[[nodiscard]] inline float uniform_unit(std::mt19937 &random) {`

## Line 21

````cpp
/// float, and 1 is never returned.
````

Before: `[[nodiscard]] inline float uniform_unit(std::mt19937 &random) {`

## Line 23

````cpp
// 2^24
````

Before: `return static_cast<float>(random() >> 8) / range;`

## Line 27

````cpp
/// Uniform value in [-1, 1), from one draw.
````

Before: `[[nodiscard]] inline float uniform_signed_unit(std::mt19937 &random) {`

## Line 32

````cpp
/// Uniform value from `low` up to `high`, from one draw: `low + (high - low) * u` with `u`
````

Before: `[[nodiscard]] inline float uniform_between(std::mt19937 &random, float low, float high) {`

## Line 33

````cpp
/// from uniform_unit(). It stays below `high`, except where the sum rounds up to it, which
````

Before: `[[nodiscard]] inline float uniform_between(std::mt19937 &random, float low, float high) {`

## Line 34

````cpp
/// needs bounds far larger than their difference. With `high` below `low` the value runs
````

Before: `[[nodiscard]] inline float uniform_between(std::mt19937 &random, float low, float high) {`

## Line 35

````cpp
/// from `low` down to `high`. The bounds are not checked: a non-finite bound gives a
````

Before: `[[nodiscard]] inline float uniform_between(std::mt19937 &random, float low, float high) {`

## Line 36

````cpp
/// non-finite value.
````

Before: `[[nodiscard]] inline float uniform_between(std::mt19937 &random, float low, float high) {`

## Line 41

````cpp
/// Uniform index in [0, count), from one draw. Every index can come up while `count` is at
````

Before: `[[nodiscard]] inline int uniform_index(std::mt19937 &random, int count) {`

## Line 42

````cpp
/// most 2^24, the number of values uniform_unit() has. Throws std::invalid_argument, before
````

Before: `[[nodiscard]] inline int uniform_index(std::mt19937 &random, int count) {`

## Line 43

````cpp
/// it draws, unless `count` is positive.
````

Before: `[[nodiscard]] inline int uniform_index(std::mt19937 &random, int count) {`

## Line 48

````cpp
// The product can round up to `count` when `count` is no float.
````

Before: `return drawn < count ? drawn : count - 1;`

## Line 52

````cpp
/// A value of the standard normal distribution (mean 0, standard deviation 1), in double
````

Before: `[[nodiscard]] inline double standard_normal(std::mt19937 &random) {`

## Line 53

````cpp
/// precision, by Marsaglia's polar method.
````

Before: `[[nodiscard]] inline double standard_normal(std::mt19937 &random) {`

## Line 54

````cpp
///
````

Before: `[[nodiscard]] inline double standard_normal(std::mt19937 &random) {`

## Line 55

````cpp
/// Each attempt takes two draws, each a uniform value in (-1, 1) with 32 bits, exact in a
````

Before: `[[nodiscard]] inline double standard_normal(std::mt19937 &random) {`

## Line 56

````cpp
/// double and never zero, and is accepted when the point lies inside the unit circle, with
````

Before: `[[nodiscard]] inline double standard_normal(std::mt19937 &random) {`

## Line 57

````cpp
/// probability pi / 4; the second normal value an attempt yields is dropped, so the function
````

Before: `[[nodiscard]] inline double standard_normal(std::mt19937 &random) {`

## Line 58

````cpp
/// keeps no state. The number of draws is therefore even and at least two, and decided by the
````

Before: `[[nodiscard]] inline double standard_normal(std::mt19937 &random) {`

## Line 59

````cpp
/// generator's state. The logarithm is detail::portable_log(), so a seed gives the same values
````

Before: `[[nodiscard]] inline double standard_normal(std::mt19937 &random) {`

## Line 60

````cpp
/// on every platform. Values lie within about 9.4 of zero, which the 32-bit draws bound.
````

Before: `[[nodiscard]] inline double standard_normal(std::mt19937 &random) {`

## Line 62

````cpp
// 2^31
````

Before: `for (;;) {`

## Line 64

````cpp
// (draw + 1/2) / 2^31 - 1 is exact, lies in (-1, 1) and is never zero, so a point
````

Before: `const double u = (static_cast<double>(random()) + 0.5) / half_range - 1.0;`

## Line 65

````cpp
// inside the circle has a positive squared radius and a finite logarithm.
````

Before: `const double u = (static_cast<double>(random()) + 0.5) / half_range - 1.0;`

## Line 74

````cpp
// namespace kinetra
````
