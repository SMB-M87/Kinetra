# Comments of tools/capture/include/capture/tour/pointer_path.h

Raw material, not published: the comments removed from `tools/capture/include/capture/tour/pointer_path.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// How the tour's pointer gets from one point to another: the way a hand moves a mouse,
````

Before: `#include <kinetra/simulation/math.h>`

## Line 3

````cpp
// not the way a script sets a position.
````

Before: `#include <kinetra/simulation/math.h>`

## Line 9

````cpp
/// Progress along a move after the fraction `u` of its duration, both in [0, 1]: the
````

Before: `double minimum_jerk(double u);`

## Line 10

````cpp
/// minimum-jerk profile, which starts and ends at rest and is fastest halfway. Hands move
````

Before: `double minimum_jerk(double u);`

## Line 11

````cpp
/// like this; a constant speed is what makes a scripted pointer look scripted. Values
````

Before: `double minimum_jerk(double u);`

## Line 12

````cpp
/// outside [0, 1] are clamped.
````

Before: `double minimum_jerk(double u);`

## Line 15

````cpp
/// One move of the pointer along a slightly bent curve.
````

Before: `struct PointerPath {`

## Line 17

````cpp
/// Start and end of the move, and the control point of the quadratic curve between
````

Before: `kinetra::Vec2 from, to, control;`

## Line 18

````cpp
/// them, in logical window pixels.
````

Before: `kinetra::Vec2 from, to, control;`

## Line 20

````cpp
/// Seconds the move takes; zero when `from` equals `to`.
````

Before: `double duration{};`

## Line 22

````cpp
/// The pointer's position `time` seconds into the move: `from` before it starts, `to`
````

Before: `kinetra::Vec2 at(double time) const;`

## Line 23

````cpp
/// once it is over.
````

Before: `kinetra::Vec2 at(double time) const;`

## Line 27

````cpp
/// Largest sideways bend of a path, as a fraction of its length.
````

Before: `inline constexpr float largest_bend = 0.12f;`

## Line 29

````cpp
/// Shortest and longest move, in seconds.
````

Before: `inline constexpr double shortest_move = 0.18, longest_move = 1.3;`

## Line 32

````cpp
/// Plans the move from `from` to `to`. The duration grows with the logarithm of the distance
````

Before: `PointerPath plan_pointer_path(kinetra::Vec2 from, kinetra::Vec2 to, std::mt19937 &random);`

## Line 33

````cpp
/// (Fitts' law): about half a second for 100 pixels, 0.9 s across a 1080p window. The curve
````

Before: `PointerPath plan_pointer_path(kinetra::Vec2 from, kinetra::Vec2 to, std::mt19937 &random);`

## Line 34

````cpp
/// bends to one side by a random amount of at most largest_bend, drawn from `random`.
````

Before: `PointerPath plan_pointer_path(kinetra::Vec2 from, kinetra::Vec2 to, std::mt19937 &random);`

## Line 36

````cpp
// namespace capture
````
