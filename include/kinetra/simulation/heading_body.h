#pragma once
#include <kinetra/simulation/math.h>

namespace kinetra {

/// The motion state of a body that points somewhere: a velocity, the direction it faces and
/// how fast that direction turns. Unlike Body, it has no shape, position or angle: the caller
/// keeps the position (for example with advance()) and moves it by `velocity` after each
/// step_heading_body(). A plain value type.
///
/// Units are the caller's, one length and one time unit throughout: velocity in length per
/// time unit, angular velocity in radians per time unit, positive counterclockwise.
struct HeadingBody {
    /// Velocity in world space; it need not point along the heading (the body slips).
    Vec2 velocity{};
    /// The direction the body faces, a unit vector up to rounding. step_heading_body() keeps it
    /// one, renormalizing it at every turn.
    Vec2 heading{1, 0};
    /// Radians per time unit, positive counterclockwise.
    float angular_velocity{};
};

/// The drag and turn limits of a HeadingBody: plain numbers in the caller's time unit. What
/// they come from (a size, an elongation, a mass) is the application's.
struct HeadingLimits {
    /// Linear drag along the heading and across it, per time unit, nonnegative. A constant
    /// thrust `a` along the heading ends at the speed `a / forward_drag` (zero drag has no top
    /// speed); a side drag above the forward one is a keel, so the body slips less in a turn.
    float forward_drag{1}, side_drag{1};
    /// Time constant, in the time unit, with which the angular velocity follows the asked turn;
    /// zero follows it at once. Nonnegative.
    float turn_time{};
    /// The largest angular velocity, in radians per time unit; finite and nonnegative.
    float turn_rate{1};
};

/// What a HeadingBody is asked to do for one step.
struct HeadingCommand {
    /// Acceleration along the heading, in length per time unit squared; negative pushes
    /// backward. Finite.
    float thrust{};
    /// The angular velocity asked for, in radians per time unit, clamped to
    /// HeadingLimits::turn_rate; either infinity asks for the full rate that way. Not NaN.
    float turn{};
};

/// `body` one step of `dt` later under `command` and `limits`. In this order:
///
/// 1. The angular velocity follows the asked turn `a`, clamped to ±turn_rate, implicitly:
///    `w' = (T w + dt a) / (T + dt)` with T = turn_time (`w' = a` when T is zero), then is
///    clamped to ±turn_rate itself. It never overshoots the asked turn, at any dt.
/// 2. The heading turns: `h' = normalized(h + perpendicular(h) w' dt)`, an angle of
///    `atan(w' dt)`, just under `w' dt` for a small step.
/// 3. The velocity, split into its parts along `h'` and across it, steps implicitly per part:
///    `f' = (f + thrust dt) / (1 + forward_drag dt)` and `s' = s / (1 + side_drag dt)`.
///    A drag only slows a part, never reverses it, and a constant thrust ends at `thrust /
///    forward_drag` with no clip and no overshoot, at any dt: in floats within `1 + 1 /
///    (forward_drag dt)` float steps of it, where a step's change falls under half a float
///    step.
///
/// Only `+ - * /` and std::sqrt, which IEEE rounds the same everywhere, so the result is the
/// same float on every conforming compiler and C library: no trigonometry, exp or pow. The
/// function is out of line, so Kinetra's own flags compile it (no fast-math, no FMA
/// contraction on the CI targets). A `dt` of zero returns `body` unchanged.
///
/// Throws std::invalid_argument for a nonfinite or negative `dt`; a nonfinite velocity or
/// angular velocity; a zero or nonfinite heading; a nonfinite thrust or a NaN turn; or limits
/// that are negative or not finite.
HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,
                              float dt);

} // namespace kinetra
