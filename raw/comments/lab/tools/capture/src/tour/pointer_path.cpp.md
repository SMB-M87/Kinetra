# Comments of tools/capture/src/tour/pointer_path.cpp

Raw material, not published: the comments removed from `tools/capture/src/tour/pointer_path.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// Fitts' law for a hand on a mouse: seconds before the move starts to count, seconds per
````

Before: `constexpr double reaction = 0.2, per_doubling = 0.11, unit_distance = 24;`

## Line 13

````cpp
/// doubling of the distance, and the distance in pixels that counts as one unit.
````

Before: `constexpr double reaction = 0.2, per_doubling = 0.11, unit_distance = 24;`

## Line 15

````cpp
// namespace
````

Before: `double minimum_jerk(double u) {`

## Line 28

````cpp
// Quadratic Bezier curve through the control point.
````

Before: `return from * ((1 - s) * (1 - s)) + control * (2 * s * (1 - s)) + to * (s * s);`

## Line 35

````cpp
// The bend is drawn even for a move of no length, so the moves after it do not depend
````

Before: `const float bend = kinetra::uniform_signed_unit(random) * largest_bend;`

## Line 36

````cpp
// on whether an earlier one was needed.
````

Before: `const float bend = kinetra::uniform_signed_unit(random) * largest_bend;`

## Line 45

````cpp
// namespace capture
````
