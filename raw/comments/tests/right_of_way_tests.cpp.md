# Comments of tests/right_of_way_tests.cpp

Raw material, not published: the comments removed from `tests/right_of_way_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for the right-of-way fallback, the push and head-on tests it shares with the
````

Before: `#include <kinetra/simulation/right_of_way.h>`

## Line 2

````cpp
// stall detector, and the direction in which a head-on holder's neighbor clears its leg. Every case but the
````

Before: `#include <kinetra/simulation/right_of_way.h>`

## Line 3

````cpp
// invalid-input and clock-end ones runs at two world scales, the second away from the origin.
````

Before: `#include <kinetra/simulation/right_of_way.h>`

## Line 18

````cpp
/// A world frame: `origin` is where the scene's (0, 0) lies, `scale` world units per scene unit.
````

Before: `struct Frame {`

## Line 27

````cpp
/// Tuning for movers of about one scene unit that drive at most 0.1 units per step.
````

Before: `StallObservation observation(const Frame &frame) {`

## Line 60

````cpp
/// Mover 0 backs away west from its target, 0.3 east, while mover 1 drives west at it.
````

Before: `std::vector<StallMover> pushed_pair(const Frame &frame, std::uint64_t no_progress) {`

## Line 66

````cpp
/// Mover 0, bound east, and mover 1, bound west, stand nose to nose, `offset` apart across the
````

Before: `std::vector<StallMover> head_on_pair(const Frame &frame, std::uint64_t first, std::uint64_t second,`

## Line 67

````cpp
/// leg, each heading for the place behind the other.
````

Before: `std::vector<StallMover> head_on_pair(const Frame &frame, std::uint64_t first, std::uint64_t second,`

## Line 72

````cpp
// namespace
````

Before: `TEST_CASE("a stalled mover pushed back gets the right of way for the window") {`

## Line 91

````cpp
// It keeps the right of way through the window, whatever it does, then loses it.
````

Before: `movers[0].body.move_to(movers[0].body.body().position, {}, {});`

## Line 204

````cpp
// Two pushed pairs, far apart: movers 0 and 2 get the right of way.
````

Before: `auto movers = pushed_pair(frame, tuning.threshold_steps);`

## Line 231

````cpp
// Holding the right of way, mover 0 drives east at its goal; mover 1, bound west, now
````

Before: `movers[0].body.move_to(movers[0].body.body().position, Vec2{0.03f, 0} * frame.scale, {});`

## Line 232

````cpp
// backs off east before it: pushed back by mover 0 in turn, and stalled too.
````

Before: `movers[0].body.move_to(movers[0].body.body().position, Vec2{0.03f, 0} * frame.scale, {});`

## Line 247

````cpp
// Mover 1 backs away from its goal before mover 2, which drives west through its place;
````

Before: `std::vector<StallMover> movers{mover(frame, {0, 1.3f}, {0, 5}, {0, 0}, 0),`

## Line 248

````cpp
// mover 0 waits to the north-west.
````

Before: `std::vector<StallMover> movers{mover(frame, {0, 1.3f}, {0, 5}, {0, 0}, 0),`

## Line 255

````cpp
// Mover 1 now drives east at its goal, and mover 2 backs off east before it, stalled too.
````

Before: `movers[0].body.move_to(movers[0].body.body().position, Vec2{0.03f, -0.03f} * frame.scale, {});`

## Line 256

````cpp
// Mover 0 closes in on mover 2 as well and, lower in mover order, is its first pusher.
````

Before: `movers[0].body.move_to(movers[0].body.body().position, Vec2{0.03f, -0.03f} * frame.scale, {});`

## Line 272

````cpp
// Mover 0 backs away from its goal before mover 2, which drives west through its place;
````

Before: `std::vector<StallMover> movers{mover(frame, {0, 0}, {0.3f, 0}, {-0.03f, 0}, tuning.threshold_steps),`

## Line 273

````cpp
// mover 1, behind mover 0, has a goal to the east.
````

Before: `std::vector<StallMover> movers{mover(frame, {0, 0}, {0.3f, 0}, {-0.03f, 0}, tuning.threshold_steps),`

## Line 281

````cpp
// Mover 0, still backing west, now pushes mover 1 back from its goal, stalled too. A right
````

Before: `movers[1].body.move_to(movers[1].body.body().position, Vec2{-0.03f, 0} * frame.scale, {});`

## Line 282

````cpp
// of way for mover 1 would make each a fixed body to the other.
````

Before: `movers[1].body.move_to(movers[1].body.body().position, Vec2{-0.03f, 0} * frame.scale, {});`

## Line 299

````cpp
// The mover stays observed and pushed; only its trip changes.
````

Before: `movers[0].destination = frame.at({0, 5});`

## Line 304

````cpp
// Still stalled and pushed back on the new trip, it gets a new right of way for it.
````

Before: `CHECK(events[1].kind == RightOfWayEvent::Kind::granted);`

## Line 343

````cpp
// A right of way exists before the invalid calls, and each comes at a step that would end
````

Before: `REQUIRE(fallback.step(movers, tuning, window, 0).size() == 1);`

## Line 344

````cpp
// it, its window passed or its mover busy, so that one ending it before it throws shows.
````

Before: `REQUIRE(fallback.step(movers, tuning, window, 0).size() == 1);`

## Line 360

````cpp
// Nothing changed: the right of way holds until a valid step ends it.
````

Before: `CHECK(fallback.granted(0));`

## Line 384

````cpp
// The neighbor it names gets none, however long it stays stalled.
````

Before: `movers[1].no_progress = 5 * tuning.threshold_steps;`

## Line 404

````cpp
// After the window, still head-on, the pair takes turns: the neighbor gets the next one,
````

Before: `events = fallback.step(movers, tuning, window, window.window_steps);`

## Line 405

````cpp
// whatever the mover order, and the holder gets the one after.
````

Before: `events = fallback.step(movers, tuning, window, window.window_steps);`

## Line 454

````cpp
// Mover 0, pushed back by mover 1, also stands head-on with mover 2 behind it.
````

Before: `auto movers = pushed_pair(frame, tuning.threshold_steps);`

## Line 488

````cpp
// A neighbor that is not observed opposes nothing.
````

Before: `movers[1].state = StallMoverState::busy;`

## Line 500

````cpp
// Holder 0 heads east; its neighbor, a little south of the axis, steps south and east.
````

Before: `auto movers = head_on_pair(frame, 0, 0, 0.1f);`

## Line 506

````cpp
// North of the axis, it steps north.
````

Before: `movers = head_on_pair(frame, 0, 0, -0.1f);`

## Line 511

````cpp
// On the axis it steps to its right as it faces the holder: across the leg by
````

Before: `movers = head_on_pair(frame, 0, 0);`

## Line 512

````cpp
// perpendicular(), as avoid_collisions() passes.
````

Before: `movers = head_on_pair(frame, 0, 0);`

## Line 518

````cpp
// Holder 1, heading west, sends mover 0 west and to its own side.
````

Before: `direction = clearing_direction(movers, 1, 0, tuning);`

## Line 523

````cpp
// Once off the leg, or with the holder at its target, it needs to clear nothing.
````

Before: `CHECK_FALSE(clearing_direction(head_on_pair(frame, 0, 0, 1.2f), 0, 1, tuning));`
