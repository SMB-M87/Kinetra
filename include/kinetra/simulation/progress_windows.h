#pragma once
#include <kinetra/simulation/math.h>

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace kinetra {

class StateWriter;
class StateReader;
/// Tuning of ProgressWindows. There are no defaults: they are the caller's rule of what
/// counts as waiting (i4sim's are 0.1 s and 1 mm).
struct ProgressWindowSettings {
    /// Length T of a window, in seconds of simulated time. Positive and finite.
    double window;
    /// Net displacement over a window at or below which the window counts as waiting, in
    /// world units: a speed of `distance / window`. Nonnegative and finite.
    float distance;
};

/// One agent as ProgressWindows sees it after a tick.
struct ProgressSample {
    /// The agent's position, in world units. Finite.
    Vec2 position;
    /// The goal it heads for. A window in which it changes does not count. Finite.
    Vec2 destination;
    /// Whether the caller expects the agent to progress toward `destination` in this tick: by
    /// i4sim's rule, it has an active goal, is not held and is farther than the arrival
    /// distance from it. A window with a tick in which it is false does not count.
    bool expects_progress{};
};

/// Measures waiting by net displacement over fixed windows of simulated time, so that the
/// measure holds at every step: it reads positions at fixed times, never a tick's velocity.
///
/// Time is cut into windows `[k * window, (k + 1) * window)`. A window opens at the first
/// observation at or after its start and closes at the first observation at or after its end;
/// a step that does not divide the window gives windows one tick longer or shorter, and a
/// time within a billionth of a window of a boundary counts as on it, so that `tick / rate`
/// rounded below a boundary does not move it by a tick. A window counts as waiting for an
/// agent when, at every observation from its opening to before its close, the agent expected
/// progress and kept the destination it had at the opening, and its position at the close
/// lies within `distance` of its position at the opening. Net displacement, not path length:
/// an oscillation in place counts as waiting. A window whose conditions break partway does
/// not count, so a wait shorter than a window is not seen, and neither is a window that was
/// already open when the agent's observation began.
///
/// Agent indices are positions in the span of an observation; a span shorter than the last
/// one ends the observation of the indices it leaves out, and an index that comes back starts
/// afresh. The counts per index restart with it; the totals keep every window counted.
/// Results are deterministic for the same inputs. A copy observes on independently. Not
/// thread-safe.
class ProgressWindows {
  public:
    /// Throws std::invalid_argument for settings outside their documented ranges.
    explicit ProgressWindows(const ProgressWindowSettings &settings);

    /// Observes the agents after a tick at simulated time `now`, in seconds, which must not
    /// decrease between calls; computed as `tick / rate`, not summed step by step, so that
    /// a boundary falls on the tick it should. Throws std::invalid_argument before changing
    /// anything for a nonfinite or decreasing `now` and for a sample with a nonfinite
    /// position or destination.
    void observe(std::span<const ProgressSample> agents, double now);

    /// Windows of `agent` that counted as waiting since its observation began.
    std::uint64_t waiting_windows(std::size_t agent) const;
    /// Consecutive windows of `agent` that counted as waiting, up to the last that closed:
    /// zero when that one did not count. Its current wait is this times the window.
    std::uint64_t current_waiting_windows(std::size_t agent) const;
    /// Windows that counted as waiting, over every agent ever observed.
    std::uint64_t total_waiting_windows() const { return total_; }
    /// The total in agent-seconds: `total_waiting_windows() * window`.
    double waiting_seconds() const { return static_cast<double>(total_) * settings_.window; }
    /// Agents observed in the last observation.
    std::size_t agents() const { return tracks_.size(); }
    const ProgressWindowSettings &settings() const { return settings_; }
    /// Ends every observation and resets the counts and the total, as a new instance.
    void clear();

    /// Writes the state that changes while running to `out` (state_text.h); the rules it was
    /// built with are not part of it.
    void store_state(StateWriter &out) const;
    /// Reads what store_state() wrote into an object built with the same rules, after which it
    /// behaves as the stored one did. Throws std::runtime_error for text it did not write.
    void restore_state(StateReader &in);

  private:
    /// The window of one agent that is open now.
    struct Track {
        Vec2 start{}, destination{};
        /// Whether every observation of the window so far met its conditions; false for a
        /// window that opened before the agent's observation began.
        bool holds{};
        std::uint64_t waiting{}, current{};
    };
    /// The index of the window that holds time `now`.
    std::int64_t window_of(double now) const;
    /// Whether `now`, in window `index`, is at that window's start.
    bool at_start(double now, std::int64_t index) const;
    /// Checks a track's agent at an observation within its open window.
    static bool keeps_conditions(const Track &track, const ProgressSample &sample);
    /// Closes the agent's open window with the observation at `sample`, counting it when it
    /// held, and opens the next one there.
    void roll(Track &track, const ProgressSample &sample);

    ProgressWindowSettings settings_;
    std::vector<Track> tracks_;
    /// The window and time of the last observation; nothing before the first.
    std::optional<std::int64_t> window_;
    double now_{};
    std::uint64_t total_{};
};
} // namespace kinetra
