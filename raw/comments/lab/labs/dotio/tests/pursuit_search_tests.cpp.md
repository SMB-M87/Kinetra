# Comments of labs/dotio/tests/pursuit_search_tests.cpp

Raw material, not published: the comments removed from `labs/dotio/tests/pursuit_search_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// The pursuit search of #248 (dotio/ai/pursuit_search.h): the window the search plays on, the
````

Before: `#include "dotio/ai/pursuit_search.h"`

## Line 2

````cpp
// search with its noise, alpha-beta and Monte Carlo tree search by group size and their rewards,
````

Before: `#include "dotio/ai/pursuit_search.h"`

## Line 3

````cpp
// the group and its goals, a level that overrides the strength's, and the enemies that cut the
````

Before: `#include "dotio/ai/pursuit_search.h"`

## Line 4

````cpp
// player off.
````

Before: `#include "dotio/ai/pursuit_search.h"`

## Line 30

````cpp
/// The corner of the loop arena in the grid.
````

Before: `constexpr int top = 140, left = 140;`

## Line 33

````cpp
/// A loop of corridors: a top row and a bottom row eleven cells long, joined at both ends by a
````

Before: `std::unique_ptr<Simulation> loop_world(int strength) {`

## Line 34

````cpp
/// column two cells high, around a wall. The player stands in the middle of the bottom row, so
````

Before: `std::unique_ptr<Simulation> loop_world(int strength) {`

## Line 35

````cpp
/// the loop's two ends are its two ways out; the top row is out of its sight. Returns the world
````

Before: `std::unique_ptr<Simulation> loop_world(int strength) {`

## Line 36

````cpp
/// at `strength` with the player there.
````

Before: `std::unique_ptr<Simulation> loop_world(int strength) {`

## Line 39

````cpp
// top row
````

Before: `carve(world->grid(), top + 2, left, top + 2, left + 10);`

## Line 40

````cpp
// bottom row
````

Before: `carve(world->grid(), top + 1, left, top + 1, left);`

## Line 41

````cpp
// left end
````

Before: `carve(world->grid(), top + 1, left + 10, top + 1, left + 10);`

## Line 43

````cpp
// walled_world()'s own cell, inside the search's window
````

Before: `world->get_player().body.position = cell_center(top + 2, left + 5);`

## Line 49

````cpp
/// Wakes `slot` at the center of cell (row, column), pursuing the player.
````

Before: `Enemy &pursuer(Simulation &world, std::size_t slot, int row, int column) {`

## Line 59

````cpp
/// The end of the loop each of the enemies in `slots` passes first on its way down to the
````

Before: `std::vector<int> ends_taken(Simulation &world, const std::vector<std::size_t> &slots, int updates) {`

## Line 60

````cpp
/// player, -1 for the left and +1 for the right, within `updates` updates; 0 for one that
````

Before: `std::vector<int> ends_taken(Simulation &world, const std::vector<std::size_t> &slots, int updates) {`

## Line 61

````cpp
/// passes neither.
````

Before: `std::vector<int> ends_taken(Simulation &world, const std::vector<std::size_t> &slots, int updates) {`

## Line 76

````cpp
// namespace
````

Before: `TEST_CASE("speeds count in quarters of the player's, within the pursuit game's range") {`

## Line 92

````cpp
// The loop: two rows of eleven cells and the two cells between them.
````

Before: `CHECK(window.vertex_count() == 24);`

## Line 98

````cpp
// A diagonal needs both cells beside it free: none links the end to the top row's second cell.
````

Before: `std::set<std::pair<std::size_t, std::size_t>> links;`

## Line 104

````cpp
// A ring of 24 cells.
````

Before: `CHECK(window.exits().empty());`

## Line 105

````cpp
// The window reaches window_reach cells around its center; the walled loop has no free
````

Before: `CHECK(window.exits().empty());`

## Line 106

````cpp
// cell on that border, so no exit.
````

Before: `CHECK(window.exits().empty());`

## Line 108

````cpp
// Sight between cell centers, as the grid's own test, both ways.
````

Before: `const auto player = *window.vertex({top + 2, left + 5});`

## Line 116

````cpp
// A wall written anywhere asks for a new window, as a center elsewhere does.
````

Before: `CHECK(window.matches(grid, {top + 2, left + 5}));`

## Line 137

````cpp
// Plain alpha-beta to the same depth: the same value and the same best move.
````

Before: `REQUIRE(plan.depth >= 1);`

## Line 146

````cpp
// The same search again gives the same plan; a noisy level draws two values per pursuer and
````

Before: `CHECK(PursuitSearch{}.search(game, root, level, noise).line == plan.line);`

## Line 147

````cpp
// move, whatever the position.
````

Before: `CHECK(PursuitSearch{}.search(game, root, level, noise).line == plan.line);`

## Line 151

````cpp
// Two pursuers, two draws per move.
````

Before: `CHECK(noisy == counted);`

## Line 182

````cpp
// Each path starts on its pursuer's cell and ends on its goal, one move at a time.
````

Before: `for (std::size_t i = 0; i < 3; ++i) {`

## Line 187

````cpp
// The same search again, in a fresh object, gives the same plan.
````

Before: `const auto again = PursuitSearch{}.search(group, root, level, random);`

## Line 193

````cpp
// Two pursuers at level 3 search by alpha-beta with the level's budget.
````

Before: `const auto pair = game_of(2);`

## Line 199

````cpp
// A level without a tree searches three by alpha-beta too.
````

Before: `auto alpha_beta = level;`

## Line 214

````cpp
// Captures: sooner is lower, capped at the horizon, all below an evaluation of zero.
````

Before: `CHECK(noisy.reward(-capture) == 0);`

## Line 221

````cpp
// Evaluations: from evaluation_reward at zero up to exactly 1 at the scale and beyond, where
````

Before: `CHECK(noisy.reward(0) == NoisyPursuitGame::evaluation_reward);`

## Line 222

````cpp
// the arithmetic in another order rounded past 1.
````

Before: `CHECK(noisy.reward(0) == NoisyPursuitGame::evaluation_reward);`

## Line 248

````cpp
// The evader stays, then the pursuer steps to its first linked vertex: offset 1 - 4.
````

Before: `auto state = noisy.apply(NoisyPursuitState{.inner = root}, root.evader);`

## Line 254

````cpp
// Its second move draws nothing more.
````

Before: `state = noisy.apply(noisy.apply(state, state.inner.evader), at[0]);`

## Line 284

````cpp
// Route distances to (top + 2, left + 5): slots 1 and 2 ten moves, by the left end and by
````

Before: `CHECK(group->slots == std::vector<std::size_t>{1, 2});`

## Line 285

````cpp
// the right one, slot 0 twelve; the wanderer is no candidate.
````

Before: `CHECK(group->slots == std::vector<std::size_t>{1, 2});`

## Line 293

````cpp
// A kamikaze without sight joins; one in sight does not.
````

Before: `enter(far, AiState::kamikaze);`

## Line 301

````cpp
// Back to level 0, and after a respawn, no enemy keeps a goal.
````

Before: `world->enemy_tuning().strength = 0;`

## Line 322

````cpp
// Level 1 sees the player two decision ticks late.
````

Before: `REQUIRE(strength_levels[1].reaction_decisions == 2);`

## Line 347

````cpp
// An experiment's level replaces the strength's: here level 3 by alpha-beta alone.
````

Before: `auto alpha_beta = strength_levels[3];`

## Line 355

````cpp
// A level without a group plans nothing, whatever the strength.
````

Before: `world->override_strength_level(strength_levels[0]);`

## Line 366

````cpp
// Both start on the top row left of the middle, out of the player's sight: the left end is
````

Before: `const auto ends = [](int strength) {`

## Line 367

````cpp
// the shorter way down for both.
````

Before: `const auto ends = [](int strength) {`
