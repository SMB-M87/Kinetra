# Comments of src/simulation/reservations.cpp

Raw material, not published: the comments removed from `src/simulation/reservations.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
// A query area of more cells than this scans every reservation instead of the index: the scan
````

Before: `constexpr double max_query_cells = 50000;`

## Line 17

````cpp
// returns the same ids, and SpatialGrid rejects areas of too many cells.
````

Before: `constexpr double max_query_cells = 50000;`

## Line 20

````cpp
/// A point in double, for positions and offsets computed from float inputs.
````

Before: `struct Point {`

## Line 36

````cpp
/// A segment as a reference position moving at constant velocity over [start, end].
````

Before: `struct SegmentMotion {`

## Line 40

````cpp
/// The position at `time`, which lies in [start, end]; a standing motion has zero velocity,
````

Before: `Point at(double time) const { return from + velocity * (time - start); }`

## Line 41

````cpp
/// so a time far past its start adds nothing.
````

Before: `Point at(double time) const { return from + velocity * (time - start); }`

## Line 62

````cpp
/// The bounds of `shape` swept from `from` to `to`, grown by `grow` on every side.
````

Before: `Aabb swept_bounds(const ConvexShape &shape, Vec2 from, Vec2 to, float grow) {`

## Line 70

````cpp
/// The distance between `a` moved along every offset from `first` to `second` and `b` at the
````

Before: `float swept_distance(const ConvexShape &a, Point first, Point second, const ConvexShape &b,`

## Line 71

````cpp
/// origin: the least distance of the two shapes while their relative offset sweeps that segment.
````

Before: `float swept_distance(const ConvexShape &a, Point first, Point second, const ConvexShape &b,`

## Line 81

````cpp
/// The least distance of two reserved segments over the time both cover, infinity when they
````

Before: `double pair_distance(const PlanningShape &a, const SegmentMotion &ma, const PlanningShape &b,`

## Line 82

````cpp
/// share no time.
````

Before: `double pair_distance(const PlanningShape &a, const SegmentMotion &ma, const PlanningShape &b,`

## Line 89

````cpp
// Only two standing segments share an infinite end, and their offset is then constant.
````

Before: `if (!std::isfinite(high))`

## Line 95

````cpp
/// The departure times at which `a`, leaving `from` at `velocity` for `duration` seconds,
````

Before: `std::optional<TimeInterval> blocked_interval(const PlanningShape &a, Point from, Point velocity,`

## Line 96

````cpp
/// comes closer than `gap` to `b` on `mb`: one open interval, or none.
````

Before: `std::optional<TimeInterval> blocked_interval(const PlanningShape &a, Point from, Point velocity,`

## Line 97

````cpp
///
````

Before: `std::optional<TimeInterval> blocked_interval(const PlanningShape &a, Point from, Point velocity,`

## Line 98

````cpp
/// For a departure `delta` the distance f(delta) is the least distance over the time both
````

Before: `std::optional<TimeInterval> blocked_interval(const PlanningShape &a, Point from, Point velocity,`

## Line 99

````cpp
/// cover. Both offsets are affine in the departure and the time, so f is the distance of a
````

Before: `std::optional<TimeInterval> blocked_interval(const PlanningShape &a, Point from, Point velocity,`

## Line 100

````cpp
/// convex set minimized over a slice of a parallelogram, convex in `delta`: the conflicting
````

Before: `std::optional<TimeInterval> blocked_interval(const PlanningShape &a, Point from, Point velocity,`

## Line 101

````cpp
/// departures form one interval. A golden-section search finds f's least value to within
````

Before: `std::optional<TimeInterval> blocked_interval(const PlanningShape &a, Point from, Point velocity,`

## Line 102

````cpp
/// `tolerance` of its minimizer, where f is at most `slope * tolerance / 2` above its least
````

Before: `std::optional<TimeInterval> blocked_interval(const PlanningShape &a, Point from, Point velocity,`

## Line 103

````cpp
/// value (f changes by at most `slope` per second of departure); bisections then find where f
````

Before: `std::optional<TimeInterval> blocked_interval(const PlanningShape &a, Point from, Point velocity,`

## Line 104

````cpp
/// crosses the raised threshold, each end kept on the side where f stays above it.
````

Before: `std::optional<TimeInterval> blocked_interval(const PlanningShape &a, Point from, Point velocity,`

## Line 109

````cpp
// One sweep over every departure first: the parallelogram of every offset either takes.
````

Before: `const double reach = std::isfinite(s1) ? s1 - s0 : 0;`

## Line 125

````cpp
// Departures with a common time; past `s0` a reservation that stands forever adds nothing.
````

Before: `const double first = s0 - duration, last = std::isfinite(s1) ? s1 : s0;`

## Line 153

````cpp
// Moves from `outside` (f at or above the threshold) toward `inside` (below it) until they
````

Before: `const auto boundary = [&](double outside, double inside) {`

## Line 154

````cpp
// are within the tolerance, and returns the outside end: a safe departure.
````

Before: `const auto boundary = [&](double outside, double inside) {`

## Line 162

````cpp
// Before `first` and after `last` the two share no time, so every such departure is safe.
````

Before: `const double begin = f(first) < threshold ? first - tolerance : boundary(first, middle);`

## Line 169

````cpp
/// Sorts `intervals` and joins those that overlap or touch.
````

Before: `std::vector<TimeInterval> merged(std::vector<TimeInterval> intervals) {`

## Line 183

````cpp
// namespace
````

Before: `void validate(const PlanningShape &shape) {`

## Line 280

````cpp
// Cells as large as the largest bounds, so that each lies in at most four of them.
````

Before: `float cell = 0;`

## Line 384

````cpp
/// SIPP over one roadmap and one table, with the safe intervals of each node and the blocked
````

Before: `class SafeIntervalSearch {`

## Line 385

````cpp
/// departures of each edge computed when the search first needs them.
````

Before: `class SafeIntervalSearch {`

## Line 395

````cpp
/// A state reached: a node, one of its safe intervals, the earliest arrival in it, and how.
````

Before: `struct Record {`

## Line 402

````cpp
/// An entry of the open list: lowest estimate first, then the smaller node, then the
````

Before: `struct Open {`

## Line 403

````cpp
/// earlier interval, then the earlier record.
````

Before: `struct Open {`

## Line 428

````cpp
// The record of the earliest arrival found so far in each interval of each node.
````

Before: `std::vector<std::vector<std::size_t>> best_;`

## Line 466

````cpp
// The mover may wait at its node until its interval ends.
````

Before: `const double latest = intervals(record.node)[record.interval].end;`

## Line 478

````cpp
// The earliest departure outside every blocked (open) interval.
````

Before: `for (const TimeInterval &blocked : no_departure)`

## Line 525

````cpp
// a later arrival in an interval reached earlier since
````

Before: `const Record record = records_[top.record];`

## Line 535

````cpp
// namespace
````

Before: `std::optional<PlannedRoute> plan_route(const Roadmap &roadmap, const ReservationTable &table,`

## Line 548

````cpp
// namespace kinetra
````
