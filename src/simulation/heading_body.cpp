#include <kinetra/simulation/heading_body.h>

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace kinetra {

namespace {
bool finite_nonnegative(float value) {
    return std::isfinite(value) && value >= 0;
}

void validate(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits, float dt) {
    if (!finite_nonnegative(dt))
        throw std::invalid_argument("A heading body steps by a finite nonnegative time");
    if (!finite(body.velocity) || !std::isfinite(body.angular_velocity) || !finite(body.heading) ||
        body.heading == Vec2{})
        throw std::invalid_argument(
            "A heading body needs a finite velocity and angular velocity and a unit heading");
    if (!std::isfinite(command.thrust) || std::isnan(command.turn))
        throw std::invalid_argument("A heading command needs a finite thrust and a turn that is not NaN");
    if (!finite_nonnegative(limits.forward_drag) || !finite_nonnegative(limits.side_drag) ||
        !finite_nonnegative(limits.turn_time) || !finite_nonnegative(limits.turn_rate))
        throw std::invalid_argument("Heading limits must be finite and nonnegative");
}
} // namespace

HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,
                              float dt) {
    validate(body, command, limits, dt);
    if (dt == 0)
        return body;
    const float rate = limits.turn_rate;
    // The implicit (backward Euler) form of a first-order lag: a weighted mean of the current
    // and the asked turn, so it lands between them at every dt, where the explicit form would
    // overshoot once dt exceeds the turn time. The clamp after it holds a body whose limits
    // shrank below its present spin.
    const float asked = std::clamp(command.turn, -rate, rate);
    const float turn_time = limits.turn_time;
    const float spin =
        turn_time == 0 ? asked : (turn_time * body.angular_velocity + dt * asked) / (turn_time + dt);
    HeadingBody next;
    next.angular_velocity = std::clamp(spin, -rate, rate);
    // A step along the tangent and back onto the unit circle: a square root instead of a sine
    // and cosine, so the heading rounds the same on every C library.
    next.heading = normalized(body.heading + perpendicular(body.heading) * (next.angular_velocity * dt));
    // Drag per axis of the new frame, implicitly: v' (1 + k dt) = v + a dt. Stable at every dt,
    // with thrust / forward_drag as its fixed point, and a part without thrust only shrinks,
    // where an exact decay would need an exponential. In floats a step stops changing v once
    // its change, k dt times the gap to the top speed, falls under half a float step of v: the
    // speed ends within 1 + 1 / (k dt) float steps of it (any form of the step does).
    const Vec2 side = perpendicular(next.heading);
    const float forward =
        (dot(body.velocity, next.heading) + command.thrust * dt) / (1 + limits.forward_drag * dt);
    const float across = dot(body.velocity, side) / (1 + limits.side_drag * dt);
    next.velocity = next.heading * forward + side * across;
    return next;
}

} // namespace kinetra
