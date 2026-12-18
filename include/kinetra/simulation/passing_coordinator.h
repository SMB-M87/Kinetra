#pragma once

#include <kinetra/simulation/passing.h>
#include <kinetra/simulation/physics.h>
#include <kinetra/simulation/spatial_grid.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <vector>

namespace kinetra {

class StateWriter;
class StateReader;
enum class PassingMoverState {
    free,
    busy,
    standing,
    absent,
};

struct PassingMover {
    Body body;
    Vec2 heading;
    Vec2 destination;
    PassingMoverState state{PassingMoverState::free};
};

struct PassingCoordination {
    PassingMargins margins;
    PassingPrediction prediction;
    Vec2 clearance;
    float arrival_distance;
    float stop_speed;
    std::uint64_t resume_steps;
    std::uint64_t timeout_steps;
    std::uint64_t retry_steps;
    float progress_distance;
};

enum class PassingOutcome {
    completed,
    unavailable,
    obstructed,
    no_progress,
    cancelled,
};

enum class PassingEventKind {
    formed,
    crossing,
    ended,
};

struct PassingEvent {
    PassingEventKind kind;
    std::uint64_t plan;
    std::array<std::size_t, 2> movers;
    PassingLanes lanes;
    std::optional<PassingOutcome> outcome;
};

struct PassingTarget {
    Vec2 point;
    bool waiting;
};

struct PassingPlanState {
    std::uint64_t id;
    std::array<std::size_t, 2> movers;
    PassingLanes lanes;
    bool crossing;
    std::array<bool, 2> waiting;
};

using PassingLaneCheck = std::function<bool(std::size_t mover, Vec2 from, Vec2 to, Vec2 half_extents)>;

class PassingCoordinator {
  public:
    std::vector<PassingEvent> step(std::span<const PassingMover> movers, const PassingCoordination &settings,
                                   const PassingLaneCheck &lanes_clear);
    std::vector<PassingEvent> cancel(std::size_t mover);
    std::vector<PassingEvent> clear();
    void translate(Vec2 offset);

    std::optional<PassingTarget> target(std::size_t mover) const;
    std::vector<PassingPlanState> plans() const;
    std::size_t size() const { return plans_.size(); }

    void store_state(StateWriter &out) const;
    void restore_state(StateReader &in);

  private:
    struct Neighbors {
        SpatialGrid grid;
        float cell;
        std::vector<Aabb> boxes;
        std::vector<std::size_t> ids;
        bool use_grid;
        bool within_grid(Aabb area) const;
        std::vector<std::size_t> query(Aabb area) const;
    };
    struct Plan {
        std::uint64_t id{};
        std::array<std::size_t, 2> movers{};
        PassingLanes lanes{};
        std::vector<Aabb> space;
        bool crossing{};
        float best_remaining{};
        std::uint64_t progress_at{};
        std::array<bool, 2> waiting{};
        std::array<std::uint64_t, 2> waiting_since{}, intruded_at{};
        std::array<Vec2, 2> hold{};
    };
    std::vector<Plan> plans_;
    std::vector<std::uint64_t> retry_;
    std::uint64_t next_plan_{1};
    std::uint64_t step_{};

    void advance(std::span<const Body> footprints, std::span<const PassingMover> movers,
                 const PassingCoordination &settings, const Neighbors &index, Vec2 largest_half,
                 std::vector<PassingEvent> &events);
    std::optional<PassingOutcome> guard(Plan &plan, std::span<const Body> footprints,
                                        std::span<const PassingMover> movers,
                                        const PassingCoordination &settings, const Neighbors &index,
                                        float margin) const;
    bool stalled(Plan &plan, std::span<const Body> footprints, const PassingCoordination &settings);
    bool yields_to(const Plan &plan, std::size_t other) const;
    void form(std::span<const Body> footprints, std::span<const PassingMover> movers,
              const PassingCoordination &settings, const PassingLaneCheck &lanes_clear,
              const Neighbors &index, Vec2 largest_half, std::vector<PassingEvent> &events);
    bool reserve(Plan &plan, std::span<const Body> footprints, const PassingCoordination &settings,
                 const PassingLaneCheck &lanes_clear, const Neighbors &index) const;
    void end(std::size_t index, PassingOutcome outcome, std::uint64_t retry_steps,
             std::vector<PassingEvent> &events);
};
}
