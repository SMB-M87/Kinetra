#pragma once
#include <kinetra/simulation/math.h>

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace kinetra {

class StateWriter;
class StateReader;
struct MakeWaySettings {
    std::uint64_t timeout_steps;
    std::uint64_t retry_steps;
    unsigned max_searches;
    float home_tolerance;
};

enum class MakeWayMotion { idle, moving, held, unreachable };

struct MakeWayMover {
    Vec2 position;
    Vec2 destination;
    Vec2 home;
    MakeWayMotion motion;
    bool yielding;
};

struct MakeWayBlocker {
    std::size_t mover;
    bool can_yield;
};

struct MakeWayRelocation {
    std::size_t mover;
    Vec2 position;
};

enum class MakeWayRoute { beneficiary, yielding };
enum class MakeWayEnd {
    cleared,
    cancelled,
    timed_out,
    obstructed,
};

struct MakeWayEvent {
    enum class Kind { started, unavailable, ended };
    Kind kind;
    std::size_t beneficiary;
    std::size_t blocker;
    std::optional<MakeWayEnd> outcome;
};

class MakeWayWorld {
  public:
    virtual ~MakeWayWorld() = default;

    virtual MakeWayMover mover(std::size_t index) const = 0;
    virtual std::optional<std::uint64_t> stall(std::size_t beneficiary) const = 0;
    virtual std::optional<MakeWayBlocker> blocker(std::size_t beneficiary) const = 0;
    virtual std::vector<Vec2> refuges(std::size_t blocker) const = 0;
    virtual std::vector<Vec2> route(std::size_t mover, Vec2 target, MakeWayRoute purpose,
                                    std::optional<MakeWayRelocation> relocated = {}) const = 0;
    virtual bool needs_home(std::size_t beneficiary, std::size_t blocker) const = 0;
    virtual bool route_forbidden(std::size_t blocker) const = 0;
    virtual bool route_obstructed(std::size_t blocker) const = 0;
    virtual void assign(std::size_t mover, std::vector<Vec2> route, MakeWayRoute purpose) = 0;
    virtual void brake(std::size_t blocker) = 0;
    virtual void returned(std::size_t blocker) = 0;
    virtual void event(MakeWayEvent event) = 0;
};

class MakeWay {
  public:
    void step(MakeWayWorld &world, std::size_t count, std::uint64_t now, bool enabled,
              const MakeWaySettings &settings);
    void clear();

    void store_state(StateWriter &out) const;
    void restore_state(StateReader &in, std::size_t movers = std::size_t{1} << 24);

  private:
    enum class Phase { outbound, waiting, returning };

    struct Trip {
        std::size_t beneficiary;
        Vec2 destination;
        std::uint64_t deadline;
        Phase phase{Phase::outbound};
        std::optional<MakeWayEnd> outcome{};
        bool route_invalidated{};
    };

    struct Attempt {
        std::uint64_t episode{};
        std::uint64_t retry_at{};
        unsigned searches{};
    };

    void advance_trip(MakeWayWorld &world, std::size_t index, std::size_t count, std::uint64_t now,
                      bool enabled, float home_tolerance);
    void start_request(MakeWayWorld &world, std::size_t beneficiary, std::uint64_t now,
                       const MakeWaySettings &settings);
    static void finish(MakeWayWorld &world, Trip &trip, std::size_t blocker, MakeWayEnd outcome);
    static bool return_home(MakeWayWorld &world, Trip &trip, std::size_t blocker, Vec2 home);

    std::vector<std::optional<Trip>> trips_;
    std::vector<Attempt> attempts_;
};
}
