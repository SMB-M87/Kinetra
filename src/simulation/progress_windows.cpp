#include <kinetra/simulation/progress_windows.h>

#include <cmath>
#include <stdexcept>

namespace kinetra {
namespace {
/// A time within this many windows of a boundary counts as on it. `tick / rate` rounds to the
/// nearest double, and dividing it by the window can land a hair below a whole number (0.3 /
/// 0.1 is 2.9999999999999996), which would move the boundary to the next tick. Far below one
/// tick at any rate a simulation runs, and far above the rounding of a run of 10^6 windows.
constexpr double boundary_tolerance = 1e-9;
} // namespace

ProgressWindows::ProgressWindows(const ProgressWindowSettings &settings) : settings_(settings) {
    if (!std::isfinite(settings.window) || settings.window <= 0)
        throw std::invalid_argument("A progress window must be positive and finite");
    if (!std::isfinite(settings.distance) || settings.distance < 0)
        throw std::invalid_argument("A progress window's distance must be finite and not negative");
}

void ProgressWindows::observe(std::span<const ProgressSample> agents, double now) {
    if (!std::isfinite(now))
        throw std::invalid_argument("The time of an observation must be finite");
    if (window_ && now < now_)
        throw std::invalid_argument("The time of an observation must not decrease");
    for (const auto &agent : agents)
        if (!finite(agent.position) || !finite(agent.destination))
            throw std::invalid_argument("An agent's position and destination must be finite");

    const std::int64_t window = window_of(now);
    // The first observation opens a window only at its start; before that, every agent's
    // window was already open when its observation began.
    const bool boundary = window_ ? window != *window_ : at_start(now, window);
    for (std::size_t i = 0; i < agents.size(); ++i) {
        const auto &sample = agents[i];
        if (i == tracks_.size()) {
            tracks_.push_back(
                {sample.position, sample.destination, boundary && sample.expects_progress, 0, 0});
            continue;
        }
        auto &track = tracks_[i];
        if (boundary)
            roll(track, sample);
        else
            track.holds = track.holds && keeps_conditions(track, sample);
    }
    if (agents.size() < tracks_.size())
        tracks_.resize(agents.size());
    window_ = window;
    now_ = now;
}

std::uint64_t ProgressWindows::waiting_windows(std::size_t agent) const {
    return tracks_.at(agent).waiting;
}

std::uint64_t ProgressWindows::current_waiting_windows(std::size_t agent) const {
    return tracks_.at(agent).current;
}

void ProgressWindows::clear() {
    tracks_.clear();
    window_.reset();
    now_ = 0;
    total_ = 0;
}

std::int64_t ProgressWindows::window_of(double now) const {
    return static_cast<std::int64_t>(std::floor(now / settings_.window + boundary_tolerance));
}

bool ProgressWindows::at_start(double now, std::int64_t index) const {
    return now / settings_.window - static_cast<double>(index) < boundary_tolerance;
}

bool ProgressWindows::keeps_conditions(const Track &track, const ProgressSample &sample) {
    return sample.expects_progress && sample.destination == track.destination;
}

void ProgressWindows::roll(Track &track, const ProgressSample &sample) {
    // The close reads only the position: the motion up to it happened under the window's
    // conditions, and what the agent expects from now on belongs to the next window.
    if (track.holds && distance(sample.position, track.start) <= settings_.distance) {
        ++track.waiting;
        ++track.current;
        ++total_;
    } else {
        track.current = 0;
    }
    track.start = sample.position;
    track.destination = sample.destination;
    track.holds = sample.expects_progress;
}
} // namespace kinetra
