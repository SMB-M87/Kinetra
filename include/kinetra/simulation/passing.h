#pragma once

#include <kinetra/simulation/physics.h>

#include <array>
#include <cstddef>
#include <optional>

namespace kinetra {
struct PassingApproach {
    Vec2 position, half_extents;
    Vec2 heading, destination;
};

std::optional<float> passing_conflict_time(const PassingApproach &first, const PassingApproach &second,
                                           float speed, float horizon, float gap);

struct PassingMargins {
    float gap;
    float exit_offset;
    float formation_room;
};

struct PassingLane {
    Vec2 entry, exit;
};

using PassingLanes = std::array<PassingLane, 2>;

std::array<std::optional<PassingLanes>, 6>
passing_lane_candidates(const PassingApproach &first, const PassingApproach &second, PassingMargins margins);

enum class PassingObstruction {
    clear,
    crossing,
    blocking,
};

enum class PassingPhase { approach, traverse };

struct PassingPrediction {
    float speed, acceleration;
    int horizon, sample_interval;
};

class PassingLaneGuard {
  public:
    PassingLaneGuard(const Body &participant, PassingLane lane, PassingPhase phase, Vec2 clearance,
                     PassingPrediction prediction);

    Aabb query_bounds(float margin) const;

    PassingObstruction inspect(const Body &neighbor, bool stationary) const;

    Vec2 braking_target() const;

  private:
    Vec2 position_, velocity_, extent_, axis_;
    PassingPrediction prediction_;
    std::array<Segment, 2> legs_{}, near_{};
    std::size_t leg_count_{}, near_count_{};
};
}
