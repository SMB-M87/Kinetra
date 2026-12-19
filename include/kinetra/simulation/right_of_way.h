#pragma once
#include <kinetra/simulation/stall_detector.h>

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace kinetra {

class StateWriter;
class StateReader;
struct RightOfWaySettings {
    std::uint64_t window_steps;
};

struct RightOfWayGrant {
    std::size_t neighbor;
    StallReason reason;
};

struct RightOfWayEvent {
    enum class Kind {
        granted,
        ended,
    };
    Kind kind;
    std::size_t mover;
    std::optional<std::size_t> neighbor;
    std::optional<StallReason> reason;
};

class RightOfWay {
  public:
    std::vector<RightOfWayEvent> step(std::span<const StallMover> movers, const StallObservation &observation,
                                      const RightOfWaySettings &settings, std::uint64_t now);
    std::optional<RightOfWayGrant> grant(std::size_t mover) const;
    bool granted(std::size_t mover) const { return mover < grants_.size() && grants_[mover].has_value(); }
    void clear() { grants_.clear(); }

    void store_state(StateWriter &out) const;
    void restore_state(StateReader &in, std::size_t movers = std::size_t{1} << 24);

  private:
    struct Grant {
        std::uint64_t until;
        Vec2 destination;
        RightOfWayGrant granted;
    };
    std::vector<std::optional<Grant>> grants_;
};
}
