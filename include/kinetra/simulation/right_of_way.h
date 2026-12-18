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
/// Tuning of a RightOfWay, in steps. There are no defaults.
struct RightOfWaySettings {
    /// Steps a mover keeps the right of way once it has it. Positive.
    std::uint64_t window_steps;
};

/// A right of way that a mover holds: the neighbor it stalled against, which avoids it alone
/// while it holds it, and why.
struct RightOfWayGrant {
    std::size_t neighbor;
    /// StallReason::pushed_back or StallReason::opposing_mover. For a head-on pair the caller
    /// can steer the neighbor along clearing_direction() until it has cleared the holder's leg.
    StallReason reason;
};

/// A change of one mover's right of way.
struct RightOfWayEvent {
    enum class Kind {
        /// The mover got the right of way; `neighbor` names the neighbor it stalls against.
        granted,
        /// Its window passed, or it was no longer observed.
        ended,
    };
    Kind kind;
    std::size_t mover;
    /// For `granted`, the neighbor that pushes the mover back or opposes it head-on.
    std::optional<std::size_t> neighbor;
    /// For `granted`, why: StallReason::pushed_back or StallReason::opposing_mover.
    std::optional<StallReason> reason;
};

/// A temporary motion fallback for a mover that a neighbor keeps from its goal: a stalled mover
/// that a neighbor drives back, or one of two that stand head-on, gets the right of way for a
/// fixed window. While it has it, the caller keeps steering it at its target and tells its other
/// movers not to count on it to make room, so the neighbor avoids it alone.
///
/// Each step the caller passes the movers as for StallDetector. An observed mover whose steps
/// without progress reach `StallObservation::threshold_steps` gets the right of way until
/// `window_steps` steps later when pushing_neighbor() finds it pushed back, or else when
/// opposing_neighbor() finds a neighbor opposing it head-on: of such a pair, the first to reach
/// the threshold, and the first in mover order when both do in one step. It loses it earlier
/// when its goal changes, or when it is no longer observed: it arrived, stopped, changed to
/// another control or is absent. After the window a pushed mover gets a new one at once if it is
/// still stalled and pushed back; a head-on pair takes turns, the holder getting none in the step
/// its window passes, so its neighbor can get the next. The neighbor a right of way names never
/// holds one itself: a mover gets none while the neighbor it stalls against holds one, or while
/// a right of way names it, so a holder and its neighbor never each wait for the other to make
/// room. clearing_direction() tells the caller how a head-on holder's neighbor makes room.
/// The fallback measures no progress itself and changes no motion; the caller applies it.
///
/// Mover indices are positions in the span of a step; a span shorter than the last step's ends
/// the right of way of the indices it leaves out. Results are deterministic for the same inputs.
/// Not thread-safe.
class RightOfWay {
  public:
    /// Ends the rights of way whose window passed, whose mover's goal changed or whose mover is
    /// no longer observed, then grants new ones, at the caller's clock value `now`; returns the
    /// events in that order, each part in mover order. Throws std::invalid_argument before changing anything
    /// for a zero window or for what validate() rejects.
    std::vector<RightOfWayEvent> step(std::span<const StallMover> movers, const StallObservation &observation,
                                      const RightOfWaySettings &settings, std::uint64_t now);
    /// The neighbor `mover`'s right of way names and why it was granted, if it has one after
    /// the last step.
    std::optional<RightOfWayGrant> grant(std::size_t mover) const;
    /// Whether `mover` has the right of way after the last step.
    bool granted(std::size_t mover) const { return mover < grants_.size() && grants_[mover].has_value(); }
    /// Ends every right of way without events, so a caller that renumbers its movers starts
    /// afresh.
    void clear() { grants_.clear(); }

    /// Writes the state that changes while running to `out` (state_text.h); the rules it was
    /// built with are not part of it.
    void store_state(StateWriter &out) const;
    /// Reads what store_state() wrote into an object built with the same rules, after which it
    /// behaves as the stored one did. `movers` is the size of the fleet it is restored into.
    /// Throws std::runtime_error for text it did not write and for more grants than
    /// `movers`: a table indexed by mover holds no mover past the fleet.
    void restore_state(StateReader &in, std::size_t movers = std::size_t{1} << 24);

  private:
    /// A right of way: the step at which it ends, the goal of the trip it was granted for, and
    /// the neighbor the mover stalled against with the reason.
    struct Grant {
        std::uint64_t until;
        Vec2 destination;
        RightOfWayGrant granted;
    };
    /// Per mover, its right of way, if it has one.
    std::vector<std::optional<Grant>> grants_;
};
} // namespace kinetra
