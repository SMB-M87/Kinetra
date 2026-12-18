# Comments of tests/heading_body_tests.cpp

Raw material, not published: the comments removed from `tests/heading_body_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for step_heading_body: the top speed where thrust meets drag, a coast that
````

Before: `#include <kinetra/simulation/heading_body.h>`

## Line 2

````cpp
// slows and never reverses, the turn rate as a bound, a keel that slips less, the turn radius
````

Before: `#include <kinetra/simulation/heading_body.h>`

## Line 3

````cpp
// of speed over rate, a turn on the spot within a bounded time, recorded bits and invalid input.
````

Before: `#include <kinetra/simulation/heading_body.h>`

## Line 21

````cpp
/// `body` after `steps` steps of `dt` under one command.
````

Before: `HeadingBody run(HeadingBody body, HeadingCommand command, const HeadingLimits &limits, float dt, int steps) {`

## Line 28

````cpp
/// The path of a body in its steady turn: its speed, and the diameter across X of the circle
````

Before: `struct TurnCircle {`

## Line 29

````cpp
/// it drives.
````

Before: `struct TurnCircle {`

## Line 34

````cpp
/// The TurnCircle a body drives while it circles under `command` for `steps` steps after `settle`
````

Before: `TurnCircle circle(HeadingLimits limits, HeadingCommand command, float dt, int settle, int steps) {`

## Line 35

````cpp
/// steps that bring it to its steady turn.
````

Before: `TurnCircle circle(HeadingLimits limits, HeadingCommand command, float dt, int settle, int steps) {`

## Line 50

````cpp
/// The sideways speed of a body in its steady turn: the part of its velocity across its heading.
````

Before: `float slip(HeadingLimits limits, HeadingCommand command, float dt, int steps) {`

## Line 59

````cpp
// namespace
````

Before: `TEST_CASE("Full thrust ends at the thrust over the forward drag") {`

## Line 62

````cpp
// A body at the top speed stays there exactly: 1 + 0.5 * 0.25 = 1.125 and (4 + 2 * 0.25) /
````

Before: `const HeadingLimits limits{.forward_drag = 0.5f, .side_drag = 3, .turn_time = 0, .turn_rate = 1};`

## Line 63

````cpp
// 1.125 = 4, all exact in floats.
````

Before: `const HeadingLimits limits{.forward_drag = 0.5f, .side_drag = 3, .turn_time = 0, .turn_rate = 1};`

## Line 67

````cpp
// From rest and from above, it ends within 1 + 1 / (k dt) float steps of it, without
````

Before: `const auto within = [](float speed, float expected, float drag_per_step) {`

## Line 68

````cpp
// overshoot: a step stops changing the speed once its change, k dt times the gap, is under
````

Before: `const auto within = [](float speed, float expected, float drag_per_step) {`

## Line 69

````cpp
// half a float step, and the step itself rounds.
````

Before: `const auto within = [](float speed, float expected, float drag_per_step) {`

## Line 120

````cpp
// A weighted mean of the present spin and the clamped ask: never past the ask.
````

Before: `const float asked = std::clamp(turn, -limits.turn_rate, limits.turn_rate);`

## Line 126

````cpp
// A body spinning faster than limits that shrank is brought within them in one step.
````

Before: `const HeadingBody spinning{.velocity = {}, .heading = {0, 1}, .angular_velocity = 9};`

## Line 129

````cpp
// A zero turn time follows the ask at once; time constant T reaches 1 - 1/e of it near T.
````

Before: `CHECK(step_heading_body({}, {.turn = 0.7f}, {.turn_time = 0, .turn_rate = 2}, 0.1f).angular_velocity ==`

## Line 148

````cpp
// In the steady turn the side drag holds what the turn moves across: s k_s = f w.
````

Before: `CHECK(carving == doctest::Approx(4 * 0.8f / 20).epsilon(0.02));`

## Line 153

````cpp
// A keel keeps the slip small, so the body drives where it points: radius = f / w.
````

Before: `const float dt = 1.f / 120;`

## Line 165

````cpp
// The little slip there is costs speed: the turn moves it from forward to across.
````

Before: `CHECK(path.speed < thrust / limits.forward_drag);`

## Line 170

````cpp
// A faster body at the same rate curves wider, in proportion.
````

Before: `const HeadingLimits limits{.forward_drag = 0.5f, .side_drag = 200, .turn_time = 0.1f, .turn_rate = 1};`

## Line 179

````cpp
// The spin approaches the rate as 1 - exp(-t / T), so the turned angle passes
````

Before: `for (const float turn_time : {0.f, 0.25f, 1.f}) {`

## Line 180

````cpp
// rate (t - T): half a turn by pi / rate + T, with a margin for the step's atan.
````

Before: `for (const float turn_time : {0.f, 0.25f, 1.f}) {`

## Line 206

````cpp
// Recorded on GCC and Clang (Linux, MSYS2) and held on CI's three compilers: only + - * /
````

Before: `const HeadingLimits limits{`

## Line 207

````cpp
// and sqrt enter a step, which IEEE rounds the same everywhere.
````

Before: `const HeadingLimits limits{`
