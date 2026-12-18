# Comments of tests/stall_detector_tests.cpp

Raw material, not published: the comments removed from `tests/stall_detector_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for the stall detector: episodes, their diagnosis and when they end. Every
````

Before: `#include <kinetra/simulation/stall_detector.h>`

## Line 2

````cpp
// case but the invalid-input one runs at two world scales, the second away from the origin.
````

Before: `#include <kinetra/simulation/stall_detector.h>`

## Line 17

````cpp
/// A world frame: `origin` is where the scene's (0, 0) lies, `scale` world units per scene unit.
````

Before: `struct Frame {`

## Line 26

````cpp
/// Tuning for movers of about one scene unit that drive at most 0.1 units per step.
````

Before: `StallObservation settings(const Frame &frame) {`

## Line 40

````cpp
/// A mover of half extent 0.5 at `position`, heading for `target`, with `velocity` in scene
````

Before: `StallMover mover(const Frame &frame, Vec2 position, Vec2 target, Vec2 velocity = {},`

## Line 41

````cpp
/// units per step.
````

Before: `StallMover mover(const Frame &frame, Vec2 position, Vec2 target, Vec2 velocity = {},`

## Line 58

````cpp
/// Observes `movers` for `steps` steps, each a step more without progress for every mover,
````

Before: `std::vector<StallEvent> observe(StallDetector &detector, std::vector<StallMover> &movers,`

## Line 59

````cpp
/// and returns the events of all of them.
````

Before: `std::vector<StallEvent> observe(StallDetector &detector, std::vector<StallMover> &movers,`

## Line 72

````cpp
// namespace
````

Before: `TEST_CASE("an episode starts after the threshold and ends when progress resumes") {`

## Line 155

````cpp
// Sideways motion is no headway: reciprocal avoidance can keep a pair sliding in place.
````

Before: `std::vector<StallMover> movers{mover(frame, {0, 0}, {5, 0}, {0, 0.02f}),`

## Line 205

````cpp
// The neighbor's route runs through the mover's place: both creep west, the mover
````

Before: `std::vector<StallMover> movers{mover(frame, {0, 0}, {0.3f, 0}, {-0.03f, 0}),`

## Line 206

````cpp
// away from its target in the east.
````

Before: `std::vector<StallMover> movers{mover(frame, {0, 0}, {0.3f, 0}, {-0.03f, 0}),`

## Line 261

````cpp
// North, back south past the start, north again: the axis forms, then two reversals.
````

Before: `const float offsets[] = {0, 0.03f, 0.03f, 0, -0.03f, -0.03f, 0, 0.03f, 0.03f, 0.03f};`

## Line 284

````cpp
// Only the change under test may end the episode: every other variant keeps the
````

Before: `if (change != 1)`

## Line 285

````cpp
// count growing.
````

Before: `if (change != 1)`

## Line 300

````cpp
// The new observation needs the whole threshold again; a step in which the mover
````

Before: `const std::uint64_t first = change <= 1 ? 1 : 0;`

## Line 301

````cpp
// is still observed is already its first.
````

Before: `const std::uint64_t first = change <= 1 ? 1 : 0;`

## Line 342

````cpp
// Back with the same goal and a larger count: a new observation, not the old episode.
````

Before: `movers[0] = shorter[0];`

## Line 352

````cpp
// A fresh track's goal and anchor are zero: with a goal at the world origin, it must not
````

Before: `const Frame frame{{0, 0}, 1};`

## Line 353

````cpp
// anchor there, or a mover creeping toward the goal reads as a reversal.
````

Before: `const Frame frame{{0, 0}, 1};`

## Line 404

````cpp
// Nothing changed: the next valid step completes the observation.
````

Before: `++movers[0].no_progress;`

## Line 412

````cpp
/// The progress of `movers`, as a caller that has them in full would pass it.
````

Before: `std::vector<StallProgress> progress_of(const std::vector<StallMover> &movers) {`

## Line 419

````cpp
// namespace
````

Before: `TEST_CASE("the progress overload asks for the movers only when an episode starts, as the full one decides") {`

## Line 438

````cpp
// A restart with an onset in the same step under a threshold of one, a new
````

Before: `if (step == 15)`

## Line 439

````cpp
// goal, a mover that comes under another control and back, and one that
````

Before: `if (step == 15)`

## Line 440

````cpp
// gets a count of its own.
````

Before: `if (step == 15)`

## Line 474

````cpp
// Every mover's episode started at least once, mover 0 against its blocker.
````

Before: `CHECK(onsets >= 3);`

## Line 520

````cpp
// Nothing changed: the next valid step completes both observations.
````

Before: `const auto events = detector.observe(progress, tuning, 1, given(movers));`

## Line 525

````cpp
// A step without an onset does not ask for the movers, so it cannot reject them.
````

Before: `for (auto &m : movers)`
