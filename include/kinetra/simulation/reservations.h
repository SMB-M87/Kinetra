#pragma once
#include <kinetra/simulation/geometry.h>
#include <kinetra/simulation/math.h>
#include <kinetra/simulation/roadmap.h>
#include <kinetra/simulation/weighted_grid.h>

#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <unordered_map>
#include <vector>

namespace kinetra {
namespace detail {
struct QueryMemory;
struct Departures;
class SafeIntervalSearch;
}

inline constexpr float max_planning_coordinate = 1e38f;
inline constexpr double max_planning_time = 1e300;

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

struct ReservationFilter {
    std::span<const std::uint8_t> ignored_owners{};
    double ended_before{-std::numeric_limits<double>::infinity()};

    bool admits(const Reservation &reservation) const {
        return !(reservation.segment.end < ended_before) &&
               (reservation.owner >= ignored_owners.size() || ignored_owners[reservation.owner] == 0);
    }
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

    bool conflicts(const PlanningShape &shape, const TrajectorySegment &segment,
                   const ReservationFilter &filter = {}) const;
    std::vector<ReservationConflict> conflicts() const;
    std::vector<std::size_t> conflicting_owners(std::size_t owner,
                                                const ReservationFilter &filter = {}) const;

    std::vector<TimeInterval> safe_intervals(const PlanningShape &shape, Vec2 position,
                                             const ReservationFilter &filter = {}) const;
    std::vector<TimeInterval> blocked_departures(const PlanningShape &shape, Vec2 from, Vec2 to,
                                                 double duration, const ReservationFilter &filter = {}) const;

  private:
    friend class detail::SafeIntervalSearch;
    struct CellRange {
        std::int64_t min_x{}, min_y{}, max_x{-1}, max_y{-1};
        std::int64_t count() const { return (max_x - min_x + 1) * (max_y - min_y + 1); }
    };
    struct Entry {
        std::size_t shape, id;
        Aabb bounds;
        std::size_t level, place;
        CellRange cells;
    };
    struct Held {
        Aabb bounds;
        std::size_t id;
    };
    struct Level {
        double cells_per_length{};
        std::unordered_map<std::uint64_t, std::vector<Held>> cells;
        std::vector<Held> all;
    };
    struct SharedShape {
        PlanningShape shape;
        std::size_t users{};
    };
    struct Move {
        const ConvexShape &shape;
        float margin;
        Vec2 from, to;
        double duration;
    };
    void append_safe_intervals(const ConvexShape &shape, float margin, Vec2 position,
                               const ReservationFilter &filter, detail::QueryMemory &memory,
                               std::vector<TimeInterval> &safe) const;
    void find_blocked(const Move &move, const ReservationFilter &filter, detail::QueryMemory &memory) const;
    double first_departure(const Move &move, double departure, double last, const ReservationFilter &filter,
                           detail::Departures &known, detail::QueryMemory &memory) const;
    std::optional<TimeInterval> blocked_by(std::size_t index, const Move &move,
                                           detail::QueryMemory &memory) const;
    void candidates(const ConvexShape &shape, float margin, Vec2 from, Vec2 to,
                    const ReservationFilter &filter, std::vector<std::size_t> &result) const;
    bool in_conflict(std::size_t one, std::size_t other) const;
    void overlapping(Aabb area, const ReservationFilter &filter, std::vector<std::size_t> &result) const;
    std::size_t share(const PlanningShape &shape);
    std::size_t next_id();
    std::size_t level_for(Aabb bounds);
    static CellRange cells(double cells_per_length, Aabb bounds);
    void link(Entry &entry);
    void unlink(const Entry &entry);

    ReservationSettings settings_;
    std::vector<Reservation> reservations_;
    std::vector<Entry> entries_;
    std::vector<SharedShape> shapes_;
    std::vector<std::size_t> index_of_, free_ids_;
    std::vector<Level> levels_;
};

struct RouteRequest {
    std::size_t start{}, goal{};
    double start_time{};
    float speed{1};
    PlanningShape shape;
    std::size_t max_expansions{100000};
    std::span<const float> node_margins{};
    ReservationFilter filter{};
    RouteTies ties{RouteTies::index};
};

struct PlannedRoute {
    std::vector<TrajectorySegment> segments;
    std::vector<std::size_t> nodes;
    double arrival{};
};

std::optional<PlannedRoute> plan_route(const Roadmap &roadmap, const ReservationTable &table,
                                       const RouteRequest &request);
}
