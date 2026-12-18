# Comments of include/kinetra/simulation/reservations.h

Raw material, not published: the comments removed from `include/kinetra/simulation/reservations.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// Planning in continuous space and time: movers that do not turn reserve the volume their
````

Before: `namespace kinetra {`

## Line 13

````cpp
/// shape sweeps over time, and safe-interval path planning (SIPP) finds the earliest route on a
````

Before: `namespace kinetra {`

## Line 14

````cpp
/// Roadmap that keeps clear of every reservation.
````

Before: `namespace kinetra {`

## Line 15

````cpp
///
````

Before: `namespace kinetra {`

## Line 16

````cpp
/// Times are in seconds on the caller's clock, as double so that a long run keeps its precision;
````

Before: `namespace kinetra {`

## Line 17

````cpp
/// lengths are in the caller's world units. Nothing here reads a clock or a World: the caller
````

Before: `namespace kinetra {`

## Line 18

````cpp
/// says what is reserved, plans, and reserves the plan, as a prioritized planner does mover by
````

Before: `namespace kinetra {`

## Line 19

````cpp
/// mover in priority order.
````

Before: `namespace kinetra {`

## Line 22

````cpp
/// The shape a mover reserves: `shape` around its reference position, which a trajectory moves
````

Before: `struct PlanningShape {`

## Line 23

````cpp
/// without turning it, grown by `margin` (a braking distance, say). Two reserved shapes conflict
````

Before: `struct PlanningShape {`

## Line 24

````cpp
/// when they come closer than the table's clearance plus both margins.
````

Before: `struct PlanningShape {`

## Line 26

````cpp
/// Core points relative to the reference position, in world units, and a rounding radius:
````

Before: `ConvexShape shape;`

## Line 27

````cpp
/// a box is its four corners about its center. At most max_points core points.
````

Before: `ConvexShape shape;`

## Line 29

````cpp
/// Extra distance in world units, zero or more, kept around `shape` by every reservation.
````

Before: `float margin{};`

## Line 31

````cpp
/// The most core points a planning shape holds, so that the shape swept along a motion
````

Before: `static constexpr std::size_t max_points = 64;`

## Line 32

````cpp
/// stays within ConvexShape::capacity.
````

Before: `static constexpr std::size_t max_points = 64;`

## Line 36

````cpp
/// Throws std::invalid_argument for a shape that validate() rejects or with more than
````

Before: `void validate(const PlanningShape &shape);`

## Line 37

````cpp
/// PlanningShape::max_points core points, or for a negative or nonfinite margin.
````

Before: `void validate(const PlanningShape &shape);`

## Line 40

````cpp
/// A piece of a trajectory: the reference position moves at constant velocity from `from` at
````

Before: `struct TrajectorySegment {`

## Line 41

````cpp
/// time `start` to `to` at time `end`, or stands at `from` when the two are equal. A standing
````

Before: `struct TrajectorySegment {`

## Line 42

````cpp
/// segment may last forever (`end` infinite), as a parked mover does. The segment includes
````

Before: `struct TrajectorySegment {`

## Line 43

````cpp
/// both ends.
````

Before: `struct TrajectorySegment {`

## Line 49

````cpp
/// Throws std::invalid_argument unless both points are finite, `start` is finite and `end` is
````

Before: `void validate(const TrajectorySegment &segment);`

## Line 50

````cpp
/// at least `start`, finite or, for a standing segment only, positive infinity.
````

Before: `void validate(const TrajectorySegment &segment);`

## Line 53

````cpp
/// The reference position of `segment` at `time`, which it clamps to the segment's interval.
````

Before: `Vec2 position_at(const TrajectorySegment &segment, double time);`

## Line 56

````cpp
/// A closed interval of time in seconds, `begin <= end`; either end may be infinite.
````

Before: `struct TimeInterval {`

## Line 61

````cpp
/// Settings of a ReservationTable.
````

Before: `struct ReservationSettings {`

## Line 63

````cpp
/// Least distance in world units between any two reserved shapes, on top of their margins.
````

Before: `float clearance{};`

## Line 65

````cpp
/// How finely, in seconds, the table resolves the times at which a motion conflicts. The
````

Before: `double time_tolerance{0.001};`

## Line 66

````cpp
/// times it reports blocked cover every conflicting time and exceed them by about this
````

Before: `double time_tolerance{0.001};`

## Line 67

````cpp
/// much; a smaller value costs a few more distance queries per conflicting pair.
````

Before: `double time_tolerance{0.001};`

## Line 69

````cpp
/// Settings of the distance queries. Its touching distance is also the distance by which a
````

Before: `GeometrySettings geometry{};`

## Line 70

````cpp
/// planned motion keeps clear of the reservations beyond the clearance, against rounding.
````

Before: `GeometrySettings geometry{};`

## Line 74

````cpp
/// Throws std::invalid_argument for a negative or nonfinite clearance, a time tolerance that is
````

Before: `void validate(const ReservationSettings &settings);`

## Line 75

````cpp
/// not finite and positive, and invalid geometry settings.
````

Before: `void validate(const ReservationSettings &settings);`

## Line 78

````cpp
/// One reserved segment and who reserved it.
````

Before: `struct Reservation {`

## Line 84

````cpp
/// Two reservations of different owners that conflict, by their indices in reservations(),
````

Before: `struct ReservationConflict {`

## Line 85

````cpp
/// `first < second`.
````

Before: `struct ReservationConflict {`

## Line 90

````cpp
/// The reservations of a set of movers: segments of trajectories, each with the shape that
````

Before: `class ReservationTable {`

## Line 91

````cpp
/// sweeps it, and the queries a planner needs against them.
````

Before: `class ReservationTable {`

## Line 92

````cpp
///
````

Before: `class ReservationTable {`

## Line 93

````cpp
/// Conflicts are tested on the exact shapes: two segments conflict when, at some time both
````

Before: `class ReservationTable {`

## Line 94

````cpp
/// cover, their shapes are closer than the clearance plus both margins, which GJK's distance()
````

Before: `class ReservationTable {`

## Line 95

````cpp
/// decides for the shape of one swept along their relative motion against the other. A broad
````

Before: `class ReservationTable {`

## Line 96

````cpp
/// phase over the segments' swept bounds (a SpatialGrid with cells as large as the largest
````

Before: `class ReservationTable {`

## Line 97

````cpp
/// bounds, rebuilt on every change) picks the segments that can come that close.
````

Before: `class ReservationTable {`

## Line 98

````cpp
///
````

Before: `class ReservationTable {`

## Line 99

````cpp
/// A copy is independent. The queries are const and may run concurrently; reserve() and
````

Before: `class ReservationTable {`

## Line 100

````cpp
/// release() may not run alongside anything else.
````

Before: `class ReservationTable {`

## Line 103

````cpp
/// An empty table. Validates `settings` (std::invalid_argument).
````

Before: `explicit ReservationTable(const ReservationSettings &settings = {});`

## Line 107

````cpp
/// Reserves `segments` for `owner`, swept by `shape`, keeping the owner's earlier
````

Before: `void reserve(std::size_t owner, const PlanningShape &shape, std::span<const TrajectorySegment> segments);`

## Line 108

````cpp
/// reservations. The table does not check them against the others: plan with
````

Before: `void reserve(std::size_t owner, const PlanningShape &shape, std::span<const TrajectorySegment> segments);`

## Line 109

````cpp
/// plan_route() first, or test with conflicts(). Validates the shape and every segment
````

Before: `void reserve(std::size_t owner, const PlanningShape &shape, std::span<const TrajectorySegment> segments);`

## Line 110

````cpp
/// before changing anything (std::invalid_argument).
````

Before: `void reserve(std::size_t owner, const PlanningShape &shape, std::span<const TrajectorySegment> segments);`

## Line 112

````cpp
/// Removes every reservation of `owner`; the others keep their order.
````

Before: `void release(std::size_t owner);`

## Line 114

````cpp
/// Removes every reservation.
````

Before: `void clear();`

## Line 117

````cpp
/// Every reservation, in the order reserved.
````

Before: `std::span<const Reservation> reservations() const { return reservations_; }`

## Line 119

````cpp
/// The shape of reservation `index`; throws std::out_of_range past reservations().
````

Before: `const PlanningShape &shape(std::size_t index) const;`

## Line 122

````cpp
/// Whether `segment`, swept by `shape`, conflicts with a reservation. Validates both
````

Before: `bool conflicts(const PlanningShape &shape, const TrajectorySegment &segment) const;`

## Line 123

````cpp
/// (std::invalid_argument).
````

Before: `bool conflicts(const PlanningShape &shape, const TrajectorySegment &segment) const;`

## Line 125

````cpp
/// Every pair of reservations of different owners that conflict, ascending by `first` and
````

Before: `std::vector<ReservationConflict> conflicts() const;`

## Line 126

````cpp
/// then `second`; a sweep over the swept bounds (OverlapSweep) finds the candidates.
````

Before: `std::vector<ReservationConflict> conflicts() const;`

## Line 129

````cpp
/// The times at which `shape` standing at `position` conflicts with no reservation:
````

Before: `std::vector<TimeInterval> safe_intervals(const PlanningShape &shape, Vec2 position) const;`

## Line 130

````cpp
/// closed intervals, ascending and apart, the first starting at negative infinity and the
````

Before: `std::vector<TimeInterval> safe_intervals(const PlanningShape &shape, Vec2 position) const;`

## Line 131

````cpp
/// last ending at positive infinity when nothing is reserved there then. Each blocked time
````

Before: `std::vector<TimeInterval> safe_intervals(const PlanningShape &shape, Vec2 position) const;`

## Line 132

````cpp
/// is widened by up to the time tolerance. Validates the shape and the position
````

Before: `std::vector<TimeInterval> safe_intervals(const PlanningShape &shape, Vec2 position) const;`

## Line 133

````cpp
/// (std::invalid_argument).
````

Before: `std::vector<TimeInterval> safe_intervals(const PlanningShape &shape, Vec2 position) const;`

## Line 135

````cpp
/// The departure times at which `shape`, moving at constant velocity from `from` to `to`
````

Before: `std::vector<TimeInterval> blocked_departures(const PlanningShape &shape, Vec2 from, Vec2 to,`

## Line 136

````cpp
/// over `duration` seconds, conflicts with a reservation: open intervals, ascending and
````

Before: `std::vector<TimeInterval> blocked_departures(const PlanningShape &shape, Vec2 from, Vec2 to,`

## Line 137

````cpp
/// apart, so that their ends are safe departures. They cover every conflicting departure
````

Before: `std::vector<TimeInterval> blocked_departures(const PlanningShape &shape, Vec2 from, Vec2 to,`

## Line 138

````cpp
/// and exceed it by up to the time tolerance. For each reservation the conflicting
````

Before: `std::vector<TimeInterval> blocked_departures(const PlanningShape &shape, Vec2 from, Vec2 to,`

## Line 139

````cpp
/// departures form one interval, as both positions are affine in the departure and the
````

Before: `std::vector<TimeInterval> blocked_departures(const PlanningShape &shape, Vec2 from, Vec2 to,`

## Line 140

````cpp
/// time, so the distance minimized over the common time is convex in the departure.
````

Before: `std::vector<TimeInterval> blocked_departures(const PlanningShape &shape, Vec2 from, Vec2 to,`

## Line 141

````cpp
/// Validates the shape, the points and a duration that must be finite and nonnegative, and
````

Before: `std::vector<TimeInterval> blocked_departures(const PlanningShape &shape, Vec2 from, Vec2 to,`

## Line 142

````cpp
/// positive unless `from == to` (std::invalid_argument).
````

Before: `std::vector<TimeInterval> blocked_departures(const PlanningShape &shape, Vec2 from, Vec2 to,`

## Line 163

````cpp
/// What plan_route() plans.
````

Before: `struct RouteRequest {`

## Line 165

````cpp
/// Roadmap nodes to start at and to reach.
````

Before: `std::size_t start{}, goal{};`

## Line 167

````cpp
/// Time in seconds at which the mover stands at `start`.
````

Before: `double start_time{};`

## Line 169

````cpp
/// Speed in world units per second along every edge; the mover waits at nodes at no cost.
````

Before: `float speed{1};`

## Line 171

````cpp
/// The shape the mover reserves.
````

Before: `PlanningShape shape;`

## Line 173

````cpp
/// The most states the search expands before it gives up.
````

Before: `std::size_t max_expansions{100000};`

## Line 177

````cpp
/// A route through space and time.
````

Before: `struct PlannedRoute {`

## Line 179

````cpp
/// Waits and moves from `start_time` to `arrival`, each starting where and when the one
````

Before: `std::vector<TrajectorySegment> segments;`

## Line 180

````cpp
/// before ends: a wait stands at a node, a move follows one roadmap edge at the requested
````

Before: `std::vector<TrajectorySegment> segments;`

## Line 181

````cpp
/// speed. Reserve them, and a standing segment at the goal from `arrival` (to infinity,
````

Before: `std::vector<TrajectorySegment> segments;`

## Line 182

````cpp
/// say) for a mover that stays.
````

Before: `std::vector<TrajectorySegment> segments;`

## Line 184

````cpp
/// The nodes passed, from start to goal.
````

Before: `std::vector<std::size_t> nodes;`

## Line 186

````cpp
/// Time in seconds at which the mover reaches the goal.
````

Before: `double arrival{};`

## Line 190

````cpp
/// The route on `roadmap` that reaches `request.goal` earliest without conflicting with a
````

Before: `std::optional<PlannedRoute> plan_route(const Roadmap &roadmap, const ReservationTable &table,`

## Line 191

````cpp
/// reservation of `table`, and from where the mover can stand at the goal for good: SIPP
````

Before: `std::optional<PlannedRoute> plan_route(const Roadmap &roadmap, const ReservationTable &table,`

## Line 192

````cpp
/// (safe-interval path planning, Phillips and Likhachev). It searches states of a node and one
````

Before: `std::optional<PlannedRoute> plan_route(const Roadmap &roadmap, const ReservationTable &table,`

## Line 193

````cpp
/// of its safe intervals (ReservationTable::safe_intervals), from each taking every edge at the
````

Before: `std::optional<PlannedRoute> plan_route(const Roadmap &roadmap, const ReservationTable &table,`

## Line 194

````cpp
/// earliest departure the edge's blocked departures and the next node's intervals allow, by A*
````

Before: `std::optional<PlannedRoute> plan_route(const Roadmap &roadmap, const ReservationTable &table,`

## Line 195

````cpp
/// on arrival time with the straight-line time to the goal as heuristic. Optimal up to the
````

Before: `std::optional<PlannedRoute> plan_route(const Roadmap &roadmap, const ReservationTable &table,`

## Line 196

````cpp
/// table's time tolerance, since waiting is free and the earliest arrival in an interval
````

Before: `std::optional<PlannedRoute> plan_route(const Roadmap &roadmap, const ReservationTable &table,`

## Line 197

````cpp
/// dominates every later one.
````

Before: `std::optional<PlannedRoute> plan_route(const Roadmap &roadmap, const ReservationTable &table,`

## Line 198

````cpp
///
````

Before: `std::optional<PlannedRoute> plan_route(const Roadmap &roadmap, const ReservationTable &table,`

## Line 199

````cpp
/// Returns std::nullopt when the mover is not safe at the start at `start_time`, when no route
````

Before: `std::optional<PlannedRoute> plan_route(const Roadmap &roadmap, const ReservationTable &table,`

## Line 200

````cpp
/// exists, and after `max_expansions` states. The mover's own reservations count like any
````

Before: `std::optional<PlannedRoute> plan_route(const Roadmap &roadmap, const ReservationTable &table,`

## Line 201

````cpp
/// other: release them before replanning. Deterministic: ties go to the smaller node, then the
````

Before: `std::optional<PlannedRoute> plan_route(const Roadmap &roadmap, const ReservationTable &table,`

## Line 202

````cpp
/// earlier interval. Throws std::invalid_argument for a node out of range, a speed that is not
````

Before: `std::optional<PlannedRoute> plan_route(const Roadmap &roadmap, const ReservationTable &table,`

## Line 203

````cpp
/// finite and positive, a nonfinite start time and an invalid shape.
````

Before: `std::optional<PlannedRoute> plan_route(const Roadmap &roadmap, const ReservationTable &table,`

## Line 206

````cpp
// namespace kinetra
````
