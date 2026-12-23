#pragma once
#include <kinetra/simulation/geometry.h>
#include <kinetra/simulation/math.h>
#include <kinetra/simulation/roadmap.h>
#include <kinetra/simulation/spatial_grid.h>

#include <cstddef>
#include <optional>
#include <span>
#include <vector>

namespace kinetra {
namespace detail {
struct GrownShape;
class SafeIntervalSearch;
}

struct PlanningShape {
    ConvexShape shape;
    float margin{};
    static constexpr std::size_t max_points = 64;
};

void validate(const PlanningShape &shape);

struct TrajectorySegment {
    Vec2 from, to;
    double start{}, end{};
};

void validate(const TrajectorySegment &segment);

Vec2 position_at(const TrajectorySegment &segment, double time);

struct TimeInterval {
    double begin{}, end{};
};

struct ReservationSettings {
    float clearance{};
    double time_tolerance{0.001};
    GeometrySettings geometry{};
};

void validate(const ReservationSettings &settings);

struct Reservation {
    std::size_t owner{};
    TrajectorySegment segment;
};

struct ReservationConflict {
    std::size_t first{}, second{};
};

class ReservationTable {
  public:
    explicit ReservationTable(const ReservationSettings &settings = {});

    const ReservationSettings &settings() const { return settings_; }
    void reserve(std::size_t owner, const PlanningShape &shape, std::span<const TrajectorySegment> segments);
    void release(std::size_t owner);
    void clear();

    std::span<const Reservation> reservations() const { return reservations_; }
    const PlanningShape &shape(std::size_t index) const;

    bool conflicts(const PlanningShape &shape, const TrajectorySegment &segment) const;
    std::vector<ReservationConflict> conflicts() const;

    std::vector<TimeInterval> safe_intervals(const PlanningShape &shape, Vec2 position) const;
    std::vector<TimeInterval> blocked_departures(const PlanningShape &shape, Vec2 from, Vec2 to,
                                                 double duration) const;

  private:
    friend class detail::SafeIntervalSearch;
    struct Entry {
        std::size_t shape;
        Aabb bounds;
    };
    void rebuild();
    std::vector<TimeInterval> safe_intervals(const ConvexShape &shape, float margin, Vec2 position,
                                             std::vector<detail::GrownShape> &grown) const;
    std::vector<TimeInterval> blocked_departures(const ConvexShape &shape, float margin, Vec2 from, Vec2 to,
                                                 double duration,
                                                 std::vector<detail::GrownShape> &grown) const;
    void candidates(const ConvexShape &shape, float margin, Vec2 from, Vec2 to,
                    std::vector<std::size_t> &result) const;

    ReservationSettings settings_;
    std::vector<Reservation> reservations_;
    std::vector<Entry> entries_;
    std::vector<PlanningShape> shapes_;
    std::vector<std::size_t> shape_owner_;
    float cell_size_{1};
    SpatialGrid index_;
};

struct RouteRequest {
    std::size_t start{}, goal{};
    double start_time{};
    float speed{1};
    PlanningShape shape;
    std::size_t max_expansions{100000};
    std::span<const float> node_margins{};
};

struct PlannedRoute {
    std::vector<TrajectorySegment> segments;
    std::vector<std::size_t> nodes;
    double arrival{};
};

std::optional<PlannedRoute> plan_route(const Roadmap &roadmap, const ReservationTable &table,
                                       const RouteRequest &request);
}
