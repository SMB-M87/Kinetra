#include <kinetra/simulation/detail/footprint.h>
#include <kinetra/simulation/stall_detector.h>

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace kinetra {
namespace {
bool nonnegative(float value) {
    return std::isfinite(value) && value >= 0;
}

bool positive(float value) {
    return std::isfinite(value) && value > 0;
}

bool valid_state(StallMoverState state) {
    return state == StallMoverState::observed || state == StallMoverState::busy ||
           state == StallMoverState::standing || state == StallMoverState::absent;
}

/// Whether the detector watches the mover in this step: it follows its own route and has
/// gone at least a step without progress.
bool watched(const StallProgress &mover) {
    return mover.state == StallMoverState::observed && mover.no_progress > 0;
}

/// Throws unless `movers` are the movers of `progress` in full.
void check_movers(std::span<const StallMover> movers, std::span<const StallProgress> progress) {
    bool match = movers.size() == progress.size();
    for (std::size_t i = 0; match && i < movers.size(); ++i) {
        const auto &mover = movers[i];
        const auto &step = progress[i];
        match = mover.body.body().position == step.position && mover.destination == step.destination &&
                mover.no_progress == step.no_progress && mover.state == step.state;
    }
    if (!match)
        throw std::invalid_argument("Stall movers must match their progress: as many, each with its "
                                    "position, destination, progress count and state");
}

void validate_settings(const StallObservation &settings) {
    if (settings.threshold_steps == 0 || !positive(settings.excursion) ||
        settings.oscillation_reversals == 0 || !nonnegative(settings.lookahead) ||
        !nonnegative(settings.clearance.x) || !nonnegative(settings.clearance.y) ||
        !positive(settings.stop_speed) || !std::isfinite(settings.opposing_cosine) ||
        settings.opposing_cosine <= -1 || settings.opposing_cosine >= 0 ||
        !positive(settings.pushing_reach) || !std::isfinite(settings.ahead_cosine) ||
        settings.ahead_cosine < 0 || settings.ahead_cosine >= 1)
        throw std::invalid_argument(
            "Stall observation requires a positive threshold, excursion, reversal count, "
            "stop speed and pushing reach, a nonnegative lookahead and clearance, an "
            "opposing cosine in (-1, 0) and an ahead cosine in [0, 1)");
}

/// A mover's footprint with its leg and heading, for the diagnosis.
struct Leg {
    Body body;
    Vec2 target, heading;
};

/// Whether `other` lies ahead of `mover` on the part of its leg it can cover before it
/// reacts and stops. A neighbor on a later leg may have left by the time the mover gets
/// there, so only the leg within reach counts.
bool blocks_leg(const Leg &mover, const Body &other, const StallObservation &settings) {
    const auto start = mover.body.position;
    const auto delta = mover.target - start;
    if (dot(other.position - start, delta) <= 0)
        return false;
    const float reach = length(mover.body.half_extents) * 2 + settings.lookahead;
    return swept_box_overlaps(start, start + limited(delta, reach),
                              mover.body.half_extents + settings.clearance, other);
}

/// The first neighbor, in mover order, pushing `movers[index]` back. A mover near its goal
/// can be pushed away from it by a neighbor whose route runs through its place: both creep
/// along, so neither stands nor opposes the other.
std::optional<std::size_t> pushing(std::span<const Leg> legs, std::span<const StallMover> movers,
                                   std::size_t index, const StallObservation &settings) {
    const auto &mover = legs[index];
    if (dot(mover.body.velocity, mover.heading) >= -settings.stop_speed)
        return std::nullopt;
    for (std::size_t i = 0; i < legs.size(); ++i) {
        const auto state = movers[i].state;
        if (i == index || state == StallMoverState::absent || state == StallMoverState::standing)
            continue;
        const auto &other = legs[i].body;
        const auto offset = other.position - mover.body.position;
        const float apart = length(offset);
        if (apart <= 0 ||
            apart > settings.pushing_reach * length(mover.body.half_extents + other.half_extents))
            continue;
        const auto direction = offset / apart;
        if (dot(direction, mover.heading) > settings.ahead_cosine &&
            dot(other.velocity, -direction) > settings.stop_speed)
            return i;
    }
    return std::nullopt;
}

/// Footprints, legs and headings of `movers`, which validate() accepted.
std::vector<Leg> legs_of(std::span<const StallMover> movers) {
    std::vector<Leg> legs;
    legs.reserve(movers.size());
    for (const auto &mover : movers) {
        const auto body = detail::footprint(mover.body);
        legs.push_back({body, mover.target, normalized(mover.target - body.position)});
    }
    return legs;
}

/// Whether `mover` and `other` oppose each other head-on: each blocks the other's leg, their
/// legs point against each other, and neither makes headway along its own.
bool opposes(const Leg &mover, const Leg &other, const StallObservation &settings) {
    // Reciprocal avoidance can keep a pair moving sideways in place. Judge speed along
    // each leg to tell that from making headway.
    return std::abs(dot(mover.body.velocity, mover.heading)) <= settings.stop_speed &&
           std::abs(dot(other.body.velocity, other.heading)) <= settings.stop_speed &&
           dot(mover.heading, other.heading) < settings.opposing_cosine &&
           blocks_leg(mover, other.body, settings) && blocks_leg(other, mover.body, settings);
}

/// The first observed neighbor, in mover order, opposing `movers[index]` head-on.
std::optional<std::size_t> opposing(std::span<const Leg> legs, std::span<const StallMover> movers,
                                    std::size_t index, const StallObservation &settings) {
    for (std::size_t i = 0; i < legs.size(); ++i)
        if (i != index && movers[i].state == StallMoverState::observed &&
            opposes(legs[index], legs[i], settings))
            return i;
    return std::nullopt;
}

StallDiagnosis diagnose(std::span<const Leg> legs, std::span<const StallMover> movers, std::size_t index,
                        unsigned reversals, const StallObservation &settings, std::uint64_t now) {
    const auto &mover = legs[index];
    // A standing blocker on the leg comes first, wherever it lies in mover order.
    for (std::size_t i = 0; i < legs.size(); ++i)
        if (i != index && movers[i].state == StallMoverState::standing &&
            blocks_leg(mover, legs[i].body, settings))
            return {now, StallReason::stationary_blocker, i};
    if (const auto other = opposing(legs, movers, index, settings))
        return {now, StallReason::opposing_mover, other};
    if (const auto pusher = pushing(legs, movers, index, settings))
        return {now, StallReason::pushed_back, pusher};
    return {now,
            reversals >= settings.oscillation_reversals ? StallReason::oscillating : StallReason::unknown,
            std::nullopt};
}
} // namespace

void validate(const StallObservation &settings, std::span<const StallMover> movers) {
    validate_settings(settings);
    // The bodies are ValidBody values: validated when they were made or moved, so a step
    // checks only what a mover adds to its body.
    for (const auto &mover : movers) {
        if (!finite(mover.target) || !finite(mover.destination))
            throw std::invalid_argument("Stall movers require a finite target and destination");
        if (!valid_state(mover.state))
            throw std::invalid_argument("Stall movers require a valid state");
    }
}

std::optional<std::size_t> pushing_neighbor(std::span<const StallMover> movers, std::size_t index,
                                            const StallObservation &settings) {
    validate(settings, movers);
    if (index >= movers.size())
        throw std::out_of_range("Stall mover index out of range");
    return pushing(legs_of(movers), movers, index, settings);
}

std::optional<std::size_t> opposing_neighbor(std::span<const StallMover> movers, std::size_t index,
                                             const StallObservation &settings) {
    validate(settings, movers);
    if (index >= movers.size())
        throw std::out_of_range("Stall mover index out of range");
    return opposing(legs_of(movers), movers, index, settings);
}

std::optional<Vec2> clearing_direction(std::span<const StallMover> movers, std::size_t holder,
                                       std::size_t yielder, const StallObservation &settings) {
    validate(settings, movers);
    if (holder >= movers.size() || yielder >= movers.size())
        throw std::out_of_range("Stall mover index out of range");
    if (holder == yielder)
        return std::nullopt;
    const auto h = detail::footprint(movers[holder].body);
    const auto y = detail::footprint(movers[yielder].body);
    const Leg leg{h, movers[holder].target, normalized(movers[holder].target - h.position)};
    if (leg.heading == Vec2{} || !blocks_leg(leg, y, settings))
        return std::nullopt;
    // On the leg's axis the yielder steps to its right as it faces the holder: the side on
    // which avoid_collisions() passes. Backing off as well gives it room to turn aside, where a
    // step straight across stopped against a third mover or a wall more often (design:
    // Kinetra-Lab's head-on standstills).
    const auto across = perpendicular(leg.heading);
    const auto aside = dot(y.position - h.position, across) < 0 ? -across : across;
    return normalized(aside + leg.heading);
}

std::vector<std::optional<std::size_t>> pushing_neighbors(std::span<const StallMover> movers,
                                                          const StallObservation &settings) {
    validate(settings, movers);
    const auto legs = legs_of(movers);
    std::vector<std::optional<std::size_t>> pushers(movers.size());
    for (std::size_t i = 0; i < movers.size(); ++i)
        pushers[i] = pushing(legs, movers, i, settings);
    return pushers;
}

bool StallDetector::Track::restarts(const StallProgress &mover) const {
    // A caller can restart its progress count and count the next step at once, with the
    // goal unchanged; a count that does not grow is a new observation.
    return !started || goal != mover.destination || mover.no_progress <= last_no_progress;
}

bool StallDetector::Track::starts_episode(const StallProgress &mover, std::uint64_t threshold_steps) const {
    if (!watched(mover))
        return false;
    // A restarted observation counts this step as its first.
    if (restarts(mover))
        return threshold_steps <= 1;
    return !episode && observations + 1 >= threshold_steps;
}

void StallDetector::Track::observe_position(Vec2 position, float excursion) {
    const auto delta = position - anchor;
    const float excursion_squared = excursion * excursion;
    if (axis == Vec2{}) {
        const float squared = dot(delta, delta);
        if (squared >= excursion_squared) {
            forward_peak = std::sqrt(squared);
            axis = delta / forward_peak;
        }
        return;
    }
    const float forward = dot(delta, axis);
    forward_peak = std::max(forward_peak, forward);
    // Measure backtracking from the turning point, including motion that straddles the
    // anchor without getting far from it on either side.
    if (forward_peak - forward >= excursion) {
        ++reversals;
        anchor = position;
        axis = -axis;
        forward_peak = 0;
        return;
    }
    // Keep the sideways reference independent of small advances along the axis, so a
    // sustained sideways excursion can set a new axis.
    const auto sideways = delta - axis * forward;
    if (dot(sideways, sideways) >= excursion_squared) {
        anchor = position;
        axis = normalized(sideways);
        forward_peak = 0;
    }
}

std::vector<StallEvent> StallDetector::observe(std::span<const StallProgress> progress,
                                               const StallObservation &settings, std::uint64_t now,
                                               const StallMovers &movers) {
    validate_settings(settings);
    // One pass checks the progress and looks for a mover whose episode starts in this step.
    // Only a new episode reads the movers in full, and almost every step starts none: ask for
    // them only in a step that does, and before any track changes, so that a rejected or
    // failing call leaves the detector as it was.
    bool finite_values = true, states = true, onset = false;
    const Track fresh;
    for (std::size_t i = 0; i < progress.size(); ++i) {
        const auto &mover = progress[i];
        finite_values = finite_values && finite(mover.position) && finite(mover.destination);
        states = states && valid_state(mover.state);
        const auto &track = i < tracks_.size() ? tracks_[i] : fresh;
        onset = onset || track.starts_episode(mover, settings.threshold_steps);
    }
    if (!finite_values)
        throw std::invalid_argument("Stall progress requires a finite position and destination");
    if (!states)
        throw std::invalid_argument("Stall progress requires a valid state");
    if (!movers)
        throw std::invalid_argument("Stall progress requires a function for the movers in full");
    std::span<const StallMover> full;
    if (onset) {
        full = movers();
        check_movers(full, progress);
        validate(settings, full);
    }
    return advance(progress, full, settings, now);
}

std::vector<StallEvent> StallDetector::observe(std::span<const StallMover> movers,
                                               const StallObservation &settings, std::uint64_t now) {
    validate(settings, movers);
    progress_.resize(movers.size());
    for (std::size_t i = 0; i < movers.size(); ++i) {
        const auto &mover = movers[i];
        progress_[i] = {mover.body.body().position, mover.destination, mover.no_progress, mover.state};
    }
    // The movers are at hand and valid: no search for an onset, and no check against them.
    return advance(progress_, movers, settings, now);
}

std::vector<StallEvent> StallDetector::advance(std::span<const StallProgress> progress,
                                               std::span<const StallMover> movers,
                                               const StallObservation &settings, std::uint64_t now) {
    // Computing every mover's footprint is most of the cost of a diagnosis, so the legs wait
    // until the first one.
    std::vector<Leg> legs;
    std::vector<StallEvent> events;
    // Movers beyond the span are gone: their episodes end, and an index that comes back
    // starts afresh.
    for (std::size_t i = progress.size(); i < tracks_.size(); ++i)
        if (tracks_[i].episode)
            events.push_back({StallEvent::Kind::ended, i, *tracks_[i].episode});
    tracks_.resize(progress.size());
    for (std::size_t i = 0; i < progress.size(); ++i) {
        const auto &mover = progress[i];
        auto &track = tracks_[i];
        const bool watching = watched(mover);
        // A track that never started holds no episode and nothing a later step reads: the
        // step that next watches the mover starts it afresh.
        if (!watching && !track.started)
            continue;
        if (!watching || track.restarts(mover)) {
            if (track.episode)
                events.push_back({StallEvent::Kind::ended, i, *track.episode});
            track = Track{};
            // A step without observation leaves the track unstarted, so the next observed
            // step anchors it at the mover, whatever its goal.
            track.started = watching;
            track.goal = mover.destination;
            track.anchor = mover.position;
        }
        track.last_no_progress = mover.no_progress;
        if (!watching || track.episode)
            continue;
        track.observe_position(mover.position, settings.excursion);
        if (++track.observations >= settings.threshold_steps) {
            // observe() asked for the movers because Track::starts_episode() found this
            // onset; a rule changed in one place and not the other would index past them.
            if (movers.size() != progress.size())
                throw std::logic_error("Stall detector started an episode its search did not find");
            if (legs.empty())
                legs = legs_of(movers);
            track.episode = diagnose(legs, movers, i, track.reversals, settings, now);
            events.push_back({StallEvent::Kind::started, i, *track.episode});
        }
    }
    return events;
}

std::optional<StallDiagnosis> StallDetector::episode(std::size_t mover) const {
    if (mover < tracks_.size())
        return tracks_[mover].episode;
    return std::nullopt;
}
} // namespace kinetra
