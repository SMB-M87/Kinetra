# Comments of labs/dotio/tests/game_over_tests.cpp

Raw material, not published: the comments removed from `labs/dotio/tests/game_over_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// The round's end of #476 step 1, tested by a session that did not write it: what one round's
````

Before: `#include "dotio/frame/tick.h"`

## Line 2

````cpp
// end must not carry into the next, the dying ticks that must change nothing, the restart mode's
````

Before: `#include "dotio/frame/tick.h"`

## Line 3

````cpp
// own round end and the edges of Simulation::end_round(). The cases of the change itself are in
````

Before: `#include "dotio/frame/tick.h"`

## Line 4

````cpp
// round_tests.cpp.
````

Before: `#include "dotio/frame/tick.h"`

## Line 23

````cpp
/// An easy world on an open arena, the player at rest in the middle of the resident window and
````

Before: `std::unique_ptr<Simulation> arena(AfterDeath mode) {`

## Line 24

````cpp
/// four dormant enemies far away, ending rounds by `mode`.
````

Before: `std::unique_ptr<Simulation> arena(AfterDeath mode) {`

## Line 42

````cpp
/// Runs `ticks` game ticks with `input`.
````

Before: `void run_ticks(Simulation &world, const dotio::TickInput &input, int ticks) {`

## Line 52

````cpp
/// Kills the enemy of slot 0, woken to the player's right, with one bolt of speed `speed`.
````

Before: `void kill_with_bolt(Simulation &world, float speed) {`

## Line 63

````cpp
/// Kills the player with an arrow from its right; returns the round's end.
````

Before: `dotio::RoundEnd die_to_arrow(Simulation &world) {`

## Line 73

````cpp
/// Starts the next round in either mode: continue_round() in AfterDeath::wait, nothing in
````

Before: `void next_round(Simulation &world) {`

## Line 74

````cpp
/// AfterDeath::restart, which has started it at the death.
````

Before: `void next_round(Simulation &world) {`

## Line 82

````cpp
// namespace
````

Before: `TEST_CASE("each round counts its own kills, fastest bolt and INVULNERABLE, in both modes") {`

## Line 107

````cpp
// A round without a bolt has no fastest bolt.
````

Before: `next_round(*world);`

## Line 125

````cpp
// While the round is over: INVULNERABLE on, a balance changed and restored, a bolt that
````

Before: `run_ticks(*world, {.shoot = true, .invulnerable = true}, 30);`

## Line 126

````cpp
// kills, and the shoot key held.
````

Before: `run_ticks(*world, {.shoot = true, .invulnerable = true}, 30);`

## Line 141

````cpp
// No regeneration of mana either.
````

Before: `CHECK(player.mana == doctest::Approx(50));`

## Line 144

````cpp
// The next round starts clean: none of the dying ticks count for it.
````

Before: `world->continue_round();`

## Line 180

````cpp
// A second death while the round is over changes nothing.
````

Before: `world->end_round(DeathCause::arrow, {1, 0});`

## Line 210

````cpp
// reset() keeps the mode as well.
````

Before: `world->reset();`
