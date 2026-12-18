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
struct ProgressWindowSettings {
    double window;
    float distance;
};

struct ProgressSample {
    Vec2 position;
    Vec2 destination;
    bool expects_progress{};
};

class ProgressWindows {
  public:
    explicit ProgressWindows(const ProgressWindowSettings &settings);

    void observe(std::span<const ProgressSample> agents, double now);

    std::uint64_t waiting_windows(std::size_t agent) const;
    std::uint64_t current_waiting_windows(std::size_t agent) const;
    std::uint64_t total_waiting_windows() const { return total_; }
    double waiting_seconds() const { return static_cast<double>(total_) * settings_.window; }
    std::size_t agents() const { return tracks_.size(); }
    const ProgressWindowSettings &settings() const { return settings_; }
    void clear();

    void store_state(StateWriter &out) const;
    void restore_state(StateReader &in);

  private:
    struct Track {
        Vec2 start{}, destination{};
        bool holds{};
        std::uint64_t waiting{}, current{};
    };
    std::int64_t window_of(double now) const;
    bool at_start(double now, std::int64_t index) const;
    static bool keeps_conditions(const Track &track, const ProgressSample &sample);
    void roll(Track &track, const ProgressSample &sample);

    ProgressWindowSettings settings_;
    std::vector<Track> tracks_;
    std::optional<std::int64_t> window_;
    double now_{};
    std::uint64_t total_{};
};
}
