# Comments of labs/dotio/tests/passing_tests.cpp

Raw material, not published: the comments removed from `labs/dotio/tests/passing_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Dotio enemies passing under pressure, with PASSING on.
````

Before: `#include "dotio/simulation.h"`

## Line 2

````cpp
//
````

Before: `#include "dotio/simulation.h"`

## Line 3

````cpp
// Each case wakes path-wandering enemies on a grid of walls with an open room or corridor
````

Before: `#include "dotio/simulation.h"`

## Line 4

````cpp
// carved into it, gives each a route to its goal and runs the world update by update, as
````

Before: `#include "dotio/simulation.h"`

## Line 5

````cpp
// the application does. It first checks that the situation the case is about occurs (a
````

Before: `#include "dotio/simulation.h"`

## Line 6

````cpp
// plan forms, ends as obstructed, or cannot form), then requires the outcome: every enemy
````

Before: `#include "dotio/simulation.h"`

## Line 7

````cpp
// reaches its goal, and where a plan holds, no two enemies touch. The cases assert outcomes, not a
````

Before: `#include "dotio/simulation.h"`

## Line 8

````cpp
// recorded fingerprint, so they hold on every toolchain.
````

Before: `#include "dotio/simulation.h"`

## Line 28

````cpp
/// A route enemy's distance from its goal, in legacy pixels, within which it has arrived:
````

Before: `constexpr float arrival = 70;`

## Line 29

````cpp
/// a path wanderer passes a waypoint within two thirds of a cell and sways around it, so it
````

Before: `constexpr float arrival = 70;`

## Line 30

````cpp
/// may never come closer.
````

Before: `constexpr float arrival = 70;`

## Line 33

````cpp
/// One trip of an enemy: start and goal cells.
````

Before: `struct Trip {`

## Line 38

````cpp
/// What passing did, and whether every enemy arrived.
````

Before: `struct Run : kinetra_lab::testing::PassingTally {`

## Line 40

````cpp
/// Updates after which two of the enemies touched. Contact resolution separates bodies
````

Before: `std::size_t contact_updates{};`

## Line 41

````cpp
/// within the update, so enemies that ran into each other end it touching.
````

Before: `std::size_t contact_updates{};`

## Line 49

````cpp
/// A Medium world whose grid is all wall except the cells a case opens, with the player
````

Before: `struct Arena {`

## Line 50

````cpp
/// sealed in a cell far away, so the enemies see no one and keep wandering along their
````

Before: `struct Arena {`

## Line 51

````cpp
/// routes. Enemy `i` takes pool slot `i`.
````

Before: `struct Arena {`

## Line 61

````cpp
/// Opens the cells from (row, column) through (last_row, last_column).
````

Before: `void carve(int row, int column, int last_row, int last_column) {`

## Line 66

````cpp
/// Wakes the enemies at their starts, at rest, each with a route to its goal.
````

Before: `void wake() {`

## Line 76

````cpp
/// Runs `updates` 60 Hz updates, with the 20 Hz decision tick before every third one;
````

Before: `template <typename Each> Run run(int updates, Each each) {`

## Line 77

````cpp
/// `each` sees the world after every update.
````

Before: `template <typename Each> Run run(int updates, Each each) {`

## Line 115

````cpp
// namespace
````

Before: `TEST_CASE("two enemies head-on in an open room pass in agreed lanes and both arrive without contact") {`

## Line 145

````cpp
// The trailing enemy of the column drives into the lane of the first plan, which the
````

Before: `CHECK(run.formed >= 1);`

## Line 146

````cpp
// guard may end as obstructed; the enemies then pass by contact alone.
````

Before: `CHECK(run.formed >= 1);`

## Line 160

````cpp
// A third enemy stands on the first participant's exit, frozen as outside the
````

Before: `auto &parked = world.get_enemies()[2];`

## Line 161

````cpp
// activity window.
````

Before: `auto &parked = world.get_enemies()[2];`

## Line 186

````cpp
// The slowest and fastest MOVE SPEED, with every route force at its smallest step and at
````

Before: `for (const float movement : {0.25f, dotio::max_movement_multiplier})`

## Line 187

````cpp
// its largest value: the speed and acceleration the coordinator is given span their range.
````

Before: `for (const float movement : {0.25f, dotio::max_movement_multiplier})`

## Line 206

````cpp
// Cooldowns that outlast the run keep both in their states: the recovering enemy does not
````

Before: `arena.world->settings().fire_interval_multiplier = 1000;`

## Line 207

````cpp
// finish reloading, and the pursuer counts no pursuit cycle. The sealed player is out of
````

Before: `arena.world->settings().fire_interval_multiplier = 1000;`

## Line 208

````cpp
// reach, so the pursuer's replanning fails and it keeps its route, as the original did.
````

Before: `arena.world->settings().fire_interval_multiplier = 1000;`

## Line 236

````cpp
// A kill empties the first participant's slot after the passing step, and a spawn fills
````

Before: `auto &slot = arena.world->get_enemies()[0];`

## Line 237

````cpp
// it again before the next one, as streaming does in the next frame.
````

Before: `auto &slot = arena.world->get_enemies()[0];`

## Line 263

````cpp
// The update in which the plan formed reports it, and the next one starts empty.
````

Before: `const auto formed = arena.world->passing_events();`

## Line 269

````cpp
// Switching passing off between two updates reports the plan it ended, until the next.
````

Before: `arena.world->set_passing(false);`

## Line 281

````cpp
// Head-on with PASSING: the pair never touches, so nothing but steering and friction
````

Before: `Arena arena({{23, 14, 23, 46}, {23, 46, 23, 14}}, true);`

## Line 282

````cpp
// changes a velocity, and the records must account for all of it.
````

Before: `Arena arena({{23, 14, 23, 46}, {23, 46, 23, 14}}, true);`

## Line 292

````cpp
// No neighbor pushed it, and its steering stays within the limit of its state.
````

Before: `CHECK(enemy.separation() == Vec2{});`

## Line 295

````cpp
// The update adds the steering and then friction takes its share of the speed.
````

Before: `const Vec2 expected = (before[i] + enemy.steering()) * (1 - enemy.get_friction());`

## Line 299

````cpp
// The passing approach replaces the state's movement while a target is set.
````

Before: `CHECK(enemy.steered_passing() == enemy.passing_target.has_value());`

## Line 309

````cpp
// The limit of a velocity arrow: the speed the steering limit settles at under friction,
````

Before: `auto &enemy = arena.world->get_enemies()[0];`

## Line 310

````cpp
// which a wandering enemy reaches on a straight stretch and never passes.
````

Before: `auto &enemy = arena.world->get_enemies()[0];`

## Line 318

````cpp
// MOVE SPEED scales the limit with the force it scales.
````

Before: `arena.world->settings().movement_multiplier = 2.5f;`

## Line 324

````cpp
// The same pair without PASSING runs into each other.
````

Before: `Arena arena({{23, 14, 23, 46}, {23, 46, 23, 14}}, false);`

## Line 340

````cpp
// A push is a contact: the pair ends the update touching, and it points away
````

Before: `CHECK(touching);`

## Line 341

````cpp
// from the neighbor.
````

Before: `CHECK(touching);`

## Line 348

````cpp
// A new lifetime starts without the records of the old one.
````

Before: `auto &enemy = arena.world->get_enemies()[0];`

## Line 357

````cpp
// The head-on pair, with and without PASSING, run twice: once aided and once not. Every
````

Before: `for (const bool passing : {false, true}) {`

## Line 358

````cpp
// enemy records its aids, aided or not, so a view can show them for any enemy it chooses
````

Before: `for (const bool passing : {false, true}) {`

## Line 359

````cpp
// later; being aided changes neither motion nor record, bit for bit.
````

Before: `for (const bool passing : {false, true}) {`

## Line 392

````cpp
// The cells searched hold the one the enemy moved into, or lie next to it.
````

Before: `REQUIRE_FALSE(enemy.sensed_cells().empty());`

## Line 400

````cpp
// A push comes from a neighbor it touched.
````

Before: `if (enemy.separation() != Vec2{}) {`

## Line 409

````cpp
// The approach wants at most the speed its push settles at, toward the target.
````

Before: `CHECK(kinetra::length(enemy.wanted()) <=`

## Line 413

````cpp
// A state pushes toward where it wants to go, at the speed its push settles at.
````

Before: `CHECK(kinetra::length(enemy.wanted()) ==`
