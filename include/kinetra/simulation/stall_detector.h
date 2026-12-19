#pragma once
#include <kinetra/simulation/physics.h>

#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <vector>

namespace kinetra {

class StateWriter;
class StateReader;
enum class StallMoverState {
    observed,
    busy,
    standing,
    absent,
};

struct StallMover {
    ValidBody body;
    Vec2 target;
    Vec2 destination;
    std::uint64_t no_progress{};
    StallMoverState state{StallMoverState::observed};
};

struct StallProgress {
    Vec2 position;
    Vec2 destination;
    std::uint64_t no_progress{};
    StallMoverState state{StallMoverState::observed};
};

using StallMovers = std::function<std::span<const StallMover>()>;

struct StallObservation {
    std::uint64_t threshold_steps;
    float excursion;
    unsigned oscillation_reversals;
    float lookahead;
    Vec2 clearance;
    float stop_speed;
    float opposing_cosine;
    float pushing_reach;
    float ahead_cosine;
};

enum class StallReason {
    stationary_blocker,
    opposing_mover,
    pushed_back,
    oscillating,
    unknown,
};

struct StallDiagnosis {
    std::uint64_t detected_at{};
    StallReason reason{StallReason::unknown};
    std::optional<std::size_t> blocker{};
};

struct StallEvent {
    enum class Kind {
        started,
        ended,
    };
    Kind kind;
    std::size_t mover;
    StallDiagnosis diagnosis;
};

void validate(const StallObservation &settings, std::span<const StallMover> movers);

std::optional<std::size_t> pushing_neighbor(std::span<const StallMover> movers, std::size_t index,
                                            const StallObservation &settings);

std::optional<std::size_t> opposing_neighbor(std::span<const StallMover> movers, std::size_t index,
                                             const StallObservation &settings);

std::optional<Vec2> clearing_direction(std::span<const StallMover> movers, std::size_t holder,
                                       std::size_t yielder, const StallObservation &settings);

std::vector<std::optional<std::size_t>> pushing_neighbors(std::span<const StallMover> movers,
                                                          const StallObservation &settings);

class StallDetector {
  public:
    std::vector<StallEvent> observe(std::span<const StallProgress> progress, const StallObservation &settings,
                                    std::uint64_t now, const StallMovers &movers);
    std::vector<StallEvent> observe(std::span<const StallMover> movers, const StallObservation &settings,
                                    std::uint64_t now);
    std::optional<StallDiagnosis> episode(std::size_t mover) const;
    void clear() { tracks_.clear(); }

    void store_state(StateWriter &out) const;
    void restore_state(StateReader &in, std::size_t movers = std::size_t{1} << 24);

  private:
    std::vector<StallEvent> advance(std::span<const StallProgress> progress,
                                    std::span<const StallMover> movers, const StallObservation &settings,
                                    std::uint64_t now);
    struct Track {
        bool started{};
        Vec2 goal{};
        Vec2 anchor{}, axis{};
        float forward_peak{};
        unsigned reversals{};
        std::uint64_t observations{}, last_no_progress{};
        std::optional<StallDiagnosis> episode;
        bool restarts(const StallProgress &mover) const;
        bool starts_episode(const StallProgress &mover, std::uint64_t threshold_steps) const;
        void observe_position(Vec2 position, float excursion);
    };
    std::vector<Track> tracks_;
    std::vector<StallProgress> progress_;
};
}
