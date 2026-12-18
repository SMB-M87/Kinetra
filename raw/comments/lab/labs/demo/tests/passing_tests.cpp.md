# Comments of labs/demo/tests/passing_tests.cpp

Raw material, not published: the comments removed from `labs/demo/tests/passing_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Demo agents passing under pressure, with PASSING on.
````

Before: `#include "demo/application.h"`

## Line 2

````cpp
//
````

Before: `#include "demo/application.h"`

## Line 3

````cpp
// Each case arranges agents on commanded travel in an open arena or a doorway and runs
````

Before: `#include "demo/application.h"`

## Line 4

````cpp
// the scene tick by tick, under reciprocal avoidance and under legacy steering. It first
````

Before: `#include "demo/application.h"`

## Line 5

````cpp
// checks that the situation the case is about occurs (a plan forms, ends as obstructed,
````

Before: `#include "demo/application.h"`

## Line 6

````cpp
// and so on), then requires the outcome: every agent reaches its goal and no two moving
````

Before: `#include "demo/application.h"`

## Line 7

````cpp
// bodies overlap by more than contact correction leaves. The cases assert outcomes, not a
````

Before: `#include "demo/application.h"`

## Line 8

````cpp
// recorded fingerprint, so they hold on every toolchain (see the roadmap item *Golden
````

Before: `#include "demo/application.h"`

## Line 9

````cpp
// tests on Windows*).
````

Before: `#include "demo/application.h"`

## Line 29

````cpp
/// Distance from its goal within which an agent has arrived; the agent's own threshold.
````

Before: `constexpr float arrival = 0.6f;`

## Line 32

````cpp
/// One trip: an agent's start and goal.
````

Before: `struct Trip {`

## Line 37

````cpp
/// Outcome of a run: what passing did and whether every agent arrived without contact.
````

Before: `struct Run : kinetra_lab::testing::PassingTally {`

## Line 39

````cpp
/// Ticks in which some pair of moving bodies overlapped by more than max_penetration.
````

Before: `std::size_t contact_ticks{};`

## Line 47

````cpp
/// The starts of `trips`, in order.
````

Before: `std::vector<Vec2> starts(const std::vector<Trip> &trips) {`

## Line 55

````cpp
/// A Demo scene in the authored arena (demo::testing::arena()) with `inner` walls inside
````

Before: `struct Arena {`

## Line 56

````cpp
/// it, a player of radius 0.4 in a corner, and one agent per trip with PASSING on.
````

Before: `struct Arena {`

## Line 69

````cpp
/// Runs `ticks` ticks; `each` sees the scene and the run after every tick.
````

Before: `template <typename Each> Run run(int ticks, Each each) {`

## Line 89

````cpp
/// Runs ticks until a passing plan is active; the agents start too far apart for one.
````

Before: `void form() {`

## Line 102

````cpp
// namespace
````

Before: `TEST_CASE("two agents head-on in the open pass in agreed lanes and both arrive without contact") {`

## Line 123

````cpp
// The trailing agent of the column drives into the lane of the first plan, which
````

Before: `CHECK(run.formed >= 1);`

## Line 124

````cpp
// the guard may end as obstructed; the agents then pass by avoidance alone.
````

Before: `CHECK(run.formed >= 1);`

## Line 140

````cpp
// The player appears on the first participant's exit and stands there.
````

Before: `auto &player = scene.moving_body(scene.bodies().player());`

## Line 166

````cpp
// Pairs agree on lanes before the doorway; the other agents of the streams soon
````

Before: `CHECK(run.formed >= 1);`

## Line 167

````cpp
// stand or drive in them, so most plans end as obstructed.
````

Before: `CHECK(run.formed >= 1);`

## Line 175

````cpp
// The fastest top speed with the weakest acceleration brakes over the longest distance,
````

Before: `for (const float horizon : {0.25f, 1.5f, 4.f}) {`

## Line 176

````cpp
// which widens the coordinator's formation range most; every horizon the menu offers.
````

Before: `for (const float horizon : {0.25f, 1.5f, 4.f}) {`

## Line 192

````cpp
// A new goal for one participant cancels the plan; both still reach their goals.
````

Before: `arena.trips[0].to = {-12, 8};`

## Line 213

````cpp
// New agents on the same bodies: the old plan's ids would name other agents.
````

Before: `const std::vector bodies{arena.scene.bodies().movers()[2], arena.scene.bodies().movers()[1]};`
