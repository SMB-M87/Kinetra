# Comments of tests/progress_windows_tests.cpp

Raw material, not published: the comments removed from `tests/progress_windows_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for ProgressWindows: waiting by net displacement over windows of simulated
````

Before: `#include <kinetra/simulation/progress_windows.h>`

## Line 2

````cpp
// time. Every case but the invalid-input ones runs in two world frames, the second at another
````

Before: `#include <kinetra/simulation/progress_windows.h>`

## Line 3

````cpp
// scale and away from the origin.
````

Before: `#include <kinetra/simulation/progress_windows.h>`

## Line 18

````cpp
/// A world frame: `origin` is where the scene's (0, 0) lies, `scale` world units per scene
````

Before: `struct Frame {`

## Line 19

````cpp
/// unit. The scene is in millimeters.
````

Before: `struct Frame {`

## Line 28

````cpp
/// i4sim's window (D7 of the design): 0.1 s and 1 mm, a speed of 10 mm/s.
````

Before: `ProgressWindowSettings settings(const Frame &frame) {`

## Line 33

````cpp
/// The rates of the design's convergence checks, in steps per second.
````

Before: `constexpr std::array<double, 5> rates{200, 400, 800, 1600, 3200};`

## Line 36

````cpp
/// One agent in scene units at tick `tick` and time `now`.
````

Before: `using Script = std::function<ProgressSample(std::uint64_t tick, double now)>;`

## Line 39

````cpp
/// Observes one agent from tick 0 through the tick at `seconds`, at `rate`.
````

Before: `ProgressWindows run(const Frame &frame, double rate, double seconds, const Script &script) {`

## Line 56

````cpp
/// Stands within 0.4 mm of the origin, jumping 0.8 mm every tick: at 200 steps per second a
````

Before: `ProgressSample oscillating(std::uint64_t tick, double) {`

## Line 57

````cpp
/// speed of 160 mm/s, sixteen times the window's speed, that a measure of one tick's speed
````

Before: `ProgressSample oscillating(std::uint64_t tick, double) {`

## Line 58

````cpp
/// never counts as waiting.
````

Before: `ProgressSample oscillating(std::uint64_t tick, double) {`

## Line 63

````cpp
/// Drives toward the goal at `speed` mm/s.
````

Before: `Script driving(float speed) {`

## Line 69

````cpp
// namespace
````

Before: `TEST_CASE("a body oscillating in place waits in every window at every rate") {`

## Line 92

````cpp
// At 144 steps per second a window holds 14 or 15 ticks: 0.97 to 1.04 window lengths, which
````

Before: `for (const auto &frame : frames) {`

## Line 93

````cpp
// keeps 9 and 11 mm/s on their sides of 10 mm/s.
````

Before: `for (const auto &frame : frames) {`

## Line 102

````cpp
// 60 / 200 s divided by 0.1 s is 2.9999999999999996: without the tolerance, the window
````

Before: `for (const auto &frame : frames)`

## Line 103

````cpp
// would close a tick late.
````

Before: `for (const auto &frame : frames)`

## Line 120

````cpp
// One tick per window, at 10 steps per second.
````

Before: `const float path[] = {0, 1, 2, 3.25f};`

## Line 135

````cpp
// The goal changes at 0.55 s, in the window [0.5, 0.6).
````

Before: `const auto windows = run(frame, rate, 10, [](std::uint64_t tick, double now) {`

## Line 150

````cpp
// At 200 steps per second, tick 120 closes [0.5, 0.6) and opens [0.6, 0.7).
````

Before: `const auto windows = run(frame, 200, 10, [](std::uint64_t tick, double now) {`

## Line 163

````cpp
// Tick 130 lies inside [0.6, 0.7); tick 160 opens [0.8, 0.9) and closes [0.7, 0.8).
````

Before: `for (const std::uint64_t held : {130u, 160u}) {`

## Line 197

````cpp
// The second agent is absent from 2.05 s until 3.05 s.
````

Before: `const bool both = now < 2.05 || now >= 3.05;`

## Line 206

````cpp
// [3.0, 3.1) was open when it came back, so it counts from 3.1 s: windows 31 to 99.
````

Before: `CHECK(windows.waiting_windows(1) == 69);`

## Line 208

````cpp
// Before it left, windows 0 to 19 counted; [2.0, 2.1) never closed.
````

Before: `CHECK(windows.total_waiting_windows() == 100 + 20 + 69);`

## Line 231

````cpp
// After clear the time may start over.
````

Before: `observe(copy, 0);`

## Line 263

````cpp
// The rejected calls left the open window as it was: it closes at 0.2 s and counts.
````

Before: `windows.observe(still, 0.2);`
