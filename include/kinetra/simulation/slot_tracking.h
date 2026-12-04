#pragma once
#include <kinetra/simulation/math.h>

namespace kinetra {
/// Gains and limits of track_slot().
struct SlotTracking {
    /// Rate, per second, at which the offset from the slot closes while the speed stays below
    /// the cap: the offset decays as exp(-gain t) for a slot of steady velocity.
    float gain{2};
    /// Top speed of the agent; the commanded velocity is capped at it.
    float max_speed{1};
};

/// Velocity for an agent at `position` that holds a slot of a moving formation: the slot's own
/// velocity, plus `settings.gain` times the offset from `position` to `slot`, capped at
/// `settings.max_speed`. It replaces a leg to a point ahead of the slot, which lags behind a
/// turning formation: where the slot moves slower than the cap, the offset closes at the gain's
/// rate and the agent then moves with the slot. Which agent holds which slot is the caller's,
/// for example by min_cost_assignment() on squared distances. Throws std::invalid_argument for
/// nonfinite input, a negative gain or a negative top speed.
Vec2 track_slot(Vec2 position, Vec2 slot, Vec2 slot_velocity, const SlotTracking &settings = {});
} // namespace kinetra
