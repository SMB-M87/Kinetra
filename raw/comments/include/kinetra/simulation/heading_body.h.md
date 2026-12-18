# Comments of include/kinetra/simulation/heading_body.h

Raw material, not published: the comments removed from `include/kinetra/simulation/heading_body.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 6

````cpp
/// The motion state of a body that points somewhere: a velocity, the direction it faces and
````

Before: `struct HeadingBody {`

## Line 7

````cpp
/// how fast that direction turns. Unlike Body, it has no shape, position or angle: the caller
````

Before: `struct HeadingBody {`

## Line 8

````cpp
/// keeps the position (for example with advance()) and moves it by `velocity` after each
````

Before: `struct HeadingBody {`

## Line 9

````cpp
/// step_heading_body(). A plain value type.
````

Before: `struct HeadingBody {`

## Line 10

````cpp
///
````

Before: `struct HeadingBody {`

## Line 11

````cpp
/// Units are the caller's, one length and one time unit throughout: velocity in length per
````

Before: `struct HeadingBody {`

## Line 12

````cpp
/// time unit, angular velocity in radians per time unit, positive counterclockwise.
````

Before: `struct HeadingBody {`

## Line 14

````cpp
/// Velocity in world space; it need not point along the heading (the body slips).
````

Before: `Vec2 velocity{};`

## Line 16

````cpp
/// The direction the body faces, a unit vector up to rounding. step_heading_body() keeps it
````

Before: `Vec2 heading{1, 0};`

## Line 17

````cpp
/// one, renormalizing it at every turn.
````

Before: `Vec2 heading{1, 0};`

## Line 19

````cpp
/// Radians per time unit, positive counterclockwise.
````

Before: `float angular_velocity{};`

## Line 23

````cpp
/// The drag and turn limits of a HeadingBody: plain numbers in the caller's time unit. What
````

Before: `struct HeadingLimits {`

## Line 24

````cpp
/// they come from (a size, an elongation, a mass) is the application's.
````

Before: `struct HeadingLimits {`

## Line 26

````cpp
/// Linear drag along the heading and across it, per time unit, nonnegative. A constant
````

Before: `float forward_drag{1}, side_drag{1};`

## Line 27

````cpp
/// thrust `a` along the heading ends at the speed `a / forward_drag` (zero drag has no top
````

Before: `float forward_drag{1}, side_drag{1};`

## Line 28

````cpp
/// speed); a side drag above the forward one is a keel, so the body slips less in a turn.
````

Before: `float forward_drag{1}, side_drag{1};`

## Line 30

````cpp
/// Time constant, in the time unit, with which the angular velocity follows the asked turn;
````

Before: `float turn_time{};`

## Line 31

````cpp
/// zero follows it at once. Nonnegative.
````

Before: `float turn_time{};`

## Line 33

````cpp
/// The largest angular velocity, in radians per time unit; finite and nonnegative.
````

Before: `float turn_rate{1};`

## Line 37

````cpp
/// What a HeadingBody is asked to do for one step.
````

Before: `struct HeadingCommand {`

## Line 39

````cpp
/// Acceleration along the heading, in length per time unit squared; negative pushes
````

Before: `float thrust{};`

## Line 40

````cpp
/// backward. Finite.
````

Before: `float thrust{};`

## Line 42

````cpp
/// The angular velocity asked for, in radians per time unit, clamped to
````

Before: `float turn{};`

## Line 43

````cpp
/// HeadingLimits::turn_rate; either infinity asks for the full rate that way. Not NaN.
````

Before: `float turn{};`

## Line 47

````cpp
/// `body` one step of `dt` later under `command` and `limits`. In this order:
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 48

````cpp
///
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 49

````cpp
/// 1. The angular velocity follows the asked turn `a`, clamped to ±turn_rate, implicitly:
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 50

````cpp
///    `w' = (T w + dt a) / (T + dt)` with T = turn_time (`w' = a` when T is zero), then is
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 51

````cpp
///    clamped to ±turn_rate itself. It never overshoots the asked turn, at any dt.
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 52

````cpp
/// 2. The heading turns: `h' = normalized(h + perpendicular(h) w' dt)`, an angle of
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 53

````cpp
///    `atan(w' dt)`, just under `w' dt` for a small step.
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 54

````cpp
/// 3. The velocity, split into its parts along `h'` and across it, steps implicitly per part:
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 55

````cpp
///    `f' = (f + thrust dt) / (1 + forward_drag dt)` and `s' = s / (1 + side_drag dt)`.
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 56

````cpp
///    A drag only slows a part, never reverses it, and a constant thrust ends at `thrust /
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 57

````cpp
///    forward_drag` with no clip and no overshoot, at any dt: in floats within `1 + 1 /
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 58

````cpp
///    (forward_drag dt)` float steps of it, where a step's change falls under half a float
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 59

````cpp
///    step.
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 60

````cpp
///
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 61

````cpp
/// Only `+ - * /` and std::sqrt, which IEEE rounds the same everywhere, so the result is the
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 62

````cpp
/// same float on every conforming compiler and C library: no trigonometry, exp or pow. The
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 63

````cpp
/// function is out of line, so Kinetra's own flags compile it (no fast-math, no FMA
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 64

````cpp
/// contraction on the CI targets). A `dt` of zero returns `body` unchanged.
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 65

````cpp
///
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 66

````cpp
/// Throws std::invalid_argument for a nonfinite or negative `dt`; a nonfinite velocity or
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 67

````cpp
/// angular velocity; a zero or nonfinite heading; a nonfinite thrust or a NaN turn; or limits
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 68

````cpp
/// that are negative or not finite.
````

Before: `HeadingBody step_heading_body(const HeadingBody &body, HeadingCommand command, const HeadingLimits &limits,`

## Line 72

````cpp
// namespace kinetra
````
