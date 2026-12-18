#include <kinetra/simulation/right_of_way.h>

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace kinetra {
std::optional<RightOfWayGrant> RightOfWay::grant(std::size_t mover) const {
    if (!granted(mover))
        return std::nullopt;
    return grants_[mover]->granted;
}

std::vector<RightOfWayEvent> RightOfWay::step(std::span<const StallMover> movers,
                                              const StallObservation &observation,
                                              const RightOfWaySettings &settings, std::uint64_t now) {
    if (settings.window_steps == 0)
        throw std::invalid_argument("Right of way requires a positive window");
    const auto pushers = pushing_neighbors(movers, observation);
    std::vector<RightOfWayEvent> events;
    std::vector<bool> named(movers.size());
    for (std::size_t i = 0; i < std::min(movers.size(), grants_.size()); ++i) {
        const auto &grant = grants_[i];
        if (grant && (now >= grant->until || movers[i].destination != grant->destination ||
                      movers[i].state != StallMoverState::observed)) {
            if (now >= grant->until && grant->granted.reason == StallReason::opposing_mover)
                named[i] = true;
            grants_[i].reset();
            events.push_back({RightOfWayEvent::Kind::ended, i, std::nullopt, std::nullopt});
        }
    }
    for (std::size_t i = movers.size(); i < grants_.size(); ++i)
        if (grants_[i])
            events.push_back({RightOfWayEvent::Kind::ended, i, std::nullopt, std::nullopt});
    grants_.resize(movers.size());
    const auto end = now > std::numeric_limits<std::uint64_t>::max() - settings.window_steps
                         ? std::numeric_limits<std::uint64_t>::max()
                         : now + settings.window_steps;
    for (const auto &grant : grants_)
        if (grant && grant->granted.neighbor < named.size())
            named[grant->granted.neighbor] = true;
    for (std::size_t i = 0; i < movers.size(); ++i) {
        const auto &mover = movers[i];
        if (grants_[i] || mover.state != StallMoverState::observed ||
            mover.no_progress < observation.threshold_steps || named[i])
            continue;
        auto reason = StallReason::pushed_back;
        auto neighbor = pushers[i];
        if (!neighbor) {
            neighbor = opposing_neighbor(movers, i, observation);
            reason = StallReason::opposing_mover;
        }
        if (!neighbor || grants_[*neighbor])
            continue;
        grants_[i] = Grant{end, mover.destination, {*neighbor, reason}};
        named[*neighbor] = true;
        events.push_back({RightOfWayEvent::Kind::granted, i, neighbor, reason});
    }
    return events;
}
}
