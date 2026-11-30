#pragma once

#include <kinetra/simulation/math.h>

#include <cstddef>

namespace kinetra {

/// A first contact between an agent and one of its neighbors that a solver predicts: the
/// neighbor its avoidance answers, for diagnostics and debug drawing. Positions in world
/// units; `time` in the caller's time unit, the one its velocities use.
struct Encounter {
    /// Index of the neighbor in the span the caller passed to the solver.
    std::size_t neighbor{};
    /// Time until the predicted contact, from now; zero for a pair that touches already.
    float time{};
    /// Where the agent and the neighbor are predicted to be at that contact, as the solver
    /// that names it predicts them (see each solver's contract).
    Vec2 agent{}, other{};
};

} // namespace kinetra
