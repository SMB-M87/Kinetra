# Comments of include/kinetra/view/trail.h

Raw material, not published: the comments removed from `include/kinetra/view/trail.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// Where a body was during the last `seconds` of a time that the caller supplies: the points
````

Before: `class Trail {`

## Line 14

````cpp
/// of a debug trail, without a window. The caller adds a point per frame or per update with
````

Before: `class Trail {`

## Line 15

````cpp
/// its own clock, so a paused simulation adds none and its trail stands still. Points are in
````

Before: `class Trail {`

## Line 16

````cpp
/// the caller's world units, oldest first. Not thread-safe.
````

Before: `class Trail {`

## Line 19

````cpp
/// A trail that keeps `seconds` of points. Throws std::invalid_argument unless `seconds`
````

Before: `explicit Trail(double seconds = 3) : seconds_(seconds) {`

## Line 20

````cpp
/// is finite and positive.
````

Before: `explicit Trail(double seconds = 3) : seconds_(seconds) {`

## Line 26

````cpp
/// Adds `point` at `time` and drops the points older than `time - seconds()`. A time before
````

Before: `void add(double time, Vec2 point) {`

## Line 27

````cpp
/// the newest point's, as after a restart, starts the trail again; the time of the newest
````

Before: `void add(double time, Vec2 point) {`

## Line 28

````cpp
/// point replaces that point, so a caller that adds once per frame keeps one point per
````

Before: `void add(double time, Vec2 point) {`

## Line 29

````cpp
/// update while its clock stands still. Throws std::invalid_argument for a nonfinite time
````

Before: `void add(double time, Vec2 point) {`

## Line 30

````cpp
/// or point, changing nothing.
````

Before: `void add(double time, Vec2 point) {`

## Line 48

````cpp
/// Forgets every point, as when another body is followed.
````

Before: `void clear() {`

## Line 54

````cpp
/// The kept points, oldest first.
````

Before: `std::span<const Vec2> points() const { return points_; }`

## Line 56

````cpp
/// The time of each point in points(), in the same order.
````

Before: `std::span<const double> times() const { return times_; }`

## Line 58

````cpp
/// How long the trail is, in the caller's seconds.
````

Before: `double seconds() const { return seconds_; }`

## Line 67

````cpp
// namespace kinetra
````
