#pragma once
#include <kinetra/simulation/geometry.h>
#include <kinetra/simulation/math.h>
#include <kinetra/simulation/roadmap.h>
#include <kinetra/simulation/spatial_grid.h>

#include <cstddef>
#include <optional>
#include <span>
#include <vector>

/// Planning in continuous space and time: movers that do not turn reserve the volume their
/// shape sweeps over time, and safe-interval path planning (SIPP) finds the earliest route on a
/// Roadmap that keeps clear of every reservation.
///
/// Times are in seconds on the caller's clock, as double so that a long run keeps its precision;
/// lengths are in the caller's world units. Nothing here reads a clock or a World: the caller
/// says what is reserved, plans, and reserves the plan, as a prioritized planner does mover by
/// mover in priority order.
namespace kinetra {

/// The shape a mover reserves: `shape` around its reference position, which a trajectory moves
/// without turning it, grown by `margin` (a braking distance, say). Two reserved shapes conflict
/// when they come closer than the table's clearance plus both margins.
struct PlanningShape {
    /// Core points relative to the reference position, in world units, and a rounding radius:
    /// a box is its four corners about its center. At most max_points core points.
    ConvexShape shape;
    /// Extra distance in world units, zero or more, kept around `shape` by every reservation.
    float margin{};
    /// The most core points a planning shape holds, so that the shape swept along a motion
    /// stays within ConvexShape::capacity.
    static constexpr std::size_t max_points = 64;
};

/// Throws std::invalid_argument for a shape that validate() rejects or with more than
/// PlanningShape::max_points core points, or for a negative or nonfinite margin.
void validate(const PlanningShape &shape);

/// A piece of a trajectory: the reference position moves at constant velocity from `from` at
/// time `start` to `to` at time `end`, or stands at `from` when the two are equal. A standing
/// segment may last forever (`end` infinite), as a parked mover does. The segment includes
/// both ends.
struct TrajectorySegment {
    Vec2 from, to;
    double start{}, end{};
};

/// Throws std::invalid_argument unless both points are finite, `start` is finite and `end` is
/// at least `start`, finite or, for a standing segment only, positive infinity.
void validate(const TrajectorySegment &segment);

/// The reference position of `segment` at `time`, which it clamps to the segment's interval.
Vec2 position_at(const TrajectorySegment &segment, double time);

/// A closed interval of time in seconds, `begin <= end`; either end may be infinite.
struct TimeInterval {
    double begin{}, end{};
};

/// Settings of a ReservationTable.
struct ReservationSettings {
    /// Least distance in world units between any two reserved shapes, on top of their margins.
    float clearance{};
    /// How finely, in seconds, the table resolves the times at which a motion conflicts. The
    /// times it reports blocked cover every conflicting time and exceed them by about this
    /// much; a smaller value costs a few more distance queries per conflicting pair.
    double time_tolerance{0.001};
    /// Settings of the distance queries. Its touching distance is also the distance by which a
    /// planned motion keeps clear of the reservations beyond the clearance, against rounding.
    GeometrySettings geometry{};
};

/// Throws std::invalid_argument for a negative or nonfinite clearance, a time tolerance that is
/// not finite and positive, and invalid geometry settings.
void validate(const ReservationSettings &settings);

/// One reserved segment and who reserved it.
struct Reservation {
    std::size_t owner{};
    TrajectorySegment segment;
};

/// Two reservations of different owners that conflict, by their indices in reservations(),
/// `first < second`.
struct ReservationConflict {
    std::size_t first{}, second{};
};

/// The reservations of a set of movers: segments of trajectories, each with the shape that
/// sweeps it, and the queries a planner needs against them.
///
/// Conflicts are tested on the exact shapes: two segments conflict when, at some time both
/// cover, their shapes are closer than the clearance plus both margins, which GJK's distance()
/// decides for the shape of one swept along their relative motion against the other. A broad
/// phase over the segments' swept bounds (a SpatialGrid with cells as large as the largest
/// bounds, rebuilt on every change) picks the segments that can come that close.
///
/// A copy is independent. The queries are const and may run concurrently; reserve() and
/// release() may not run alongside anything else.
class ReservationTable {
  public:
    /// An empty table. Validates `settings` (std::invalid_argument).
    explicit ReservationTable(const ReservationSettings &settings = {});

    const ReservationSettings &settings() const { return settings_; }
    /// Reserves `segments` for `owner`, swept by `shape`, keeping the owner's earlier
    /// reservations. The table does not check them against the others: plan with
    /// plan_route() first, or test with conflicts(). Validates the shape and every segment
    /// before changing anything (std::invalid_argument).
    void reserve(std::size_t owner, const PlanningShape &shape, std::span<const TrajectorySegment> segments);
    /// Removes every reservation of `owner`; the others keep their order.
    void release(std::size_t owner);
    /// Removes every reservation.
    void clear();

    /// Every reservation, in the order reserved.
    std::span<const Reservation> reservations() const { return reservations_; }
    /// The shape of reservation `index`; throws std::out_of_range past reservations().
    const PlanningShape &shape(std::size_t index) const;

    /// Whether `segment`, swept by `shape`, conflicts with a reservation. Validates both
    /// (std::invalid_argument).
    bool conflicts(const PlanningShape &shape, const TrajectorySegment &segment) const;
    /// Every pair of reservations of different owners that conflict, ascending by `first` and
    /// then `second`; a sweep over the swept bounds (OverlapSweep) finds the candidates.
    std::vector<ReservationConflict> conflicts() const;

    /// The times at which `shape` standing at `position` conflicts with no reservation:
    /// closed intervals, ascending and apart, the first starting at negative infinity and the
    /// last ending at positive infinity when nothing is reserved there then. Each blocked time
    /// is widened by up to the time tolerance. Validates the shape and the position
    /// (std::invalid_argument).
    std::vector<TimeInterval> safe_intervals(const PlanningShape &shape, Vec2 position) const;
    /// The departure times at which `shape`, moving at constant velocity from `from` to `to`
    /// over `duration` seconds, conflicts with a reservation: open intervals, ascending and
    /// apart, so that their ends are safe departures. They cover every conflicting departure
    /// and exceed it by up to the time tolerance. For each reservation the conflicting
    /// departures form one interval, as both positions are affine in the departure and the
    /// time, so the distance minimized over the common time is convex in the departure.
    /// Validates the shape, the points and a duration that must be finite and nonnegative, and
    /// positive unless `from == to` (std::invalid_argument).
    std::vector<TimeInterval> blocked_departures(const PlanningShape &shape, Vec2 from, Vec2 to,
                                                 double duration) const;

  private:
    struct Entry {
        std::size_t shape;
        Aabb bounds;
    };
    void rebuild();
    void candidates(const PlanningShape &shape, Vec2 from, Vec2 to, std::vector<std::size_t> &result) const;

    ReservationSettings settings_;
    std::vector<Reservation> reservations_;
    std::vector<Entry> entries_;
    std::vector<PlanningShape> shapes_;
    std::vector<std::size_t> shape_owner_;
    float cell_size_{1};
    SpatialGrid index_;
};

/// What plan_route() plans.
struct RouteRequest {
    /// Roadmap nodes to start at and to reach.
    std::size_t start{}, goal{};
    /// Time in seconds at which the mover stands at `start`.
    double start_time{};
    /// Speed in world units per second along every edge; the mover waits at nodes at no cost.
    float speed{1};
    /// The shape the mover reserves.
    PlanningShape shape;
    /// The most states the search expands before it gives up.
    std::size_t max_expansions{100000};
};

/// A route through space and time.
struct PlannedRoute {
    /// Waits and moves from `start_time` to `arrival`, each starting where and when the one
    /// before ends: a wait stands at a node, a move follows one roadmap edge at the requested
    /// speed. Reserve them, and a standing segment at the goal from `arrival` (to infinity,
    /// say) for a mover that stays.
    std::vector<TrajectorySegment> segments;
    /// The nodes passed, from start to goal.
    std::vector<std::size_t> nodes;
    /// Time in seconds at which the mover reaches the goal.
    double arrival{};
};

/// The route on `roadmap` that reaches `request.goal` earliest without conflicting with a
/// reservation of `table`, and from where the mover can stand at the goal for good: SIPP
/// (safe-interval path planning, Phillips and Likhachev). It searches states of a node and one
/// of its safe intervals (ReservationTable::safe_intervals), from each taking every edge at the
/// earliest departure the edge's blocked departures and the next node's intervals allow, by A*
/// on arrival time with the straight-line time to the goal as heuristic. Optimal up to the
/// table's time tolerance, since waiting is free and the earliest arrival in an interval
/// dominates every later one.
///
/// Returns std::nullopt when the mover is not safe at the start at `start_time`, when no route
/// exists, and after `max_expansions` states. The mover's own reservations count like any
/// other: release them before replanning. Deterministic: ties go to the smaller node, then the
/// earlier interval. Throws std::invalid_argument for a node out of range, a speed that is not
/// finite and positive, a nonfinite start time and an invalid shape.
std::optional<PlannedRoute> plan_route(const Roadmap &roadmap, const ReservationTable &table,
                                       const RouteRequest &request);
} // namespace kinetra
