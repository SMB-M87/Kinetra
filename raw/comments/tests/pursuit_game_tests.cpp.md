# Comments of tests/pursuit_game_tests.cpp

Raw material, not published: the comments removed from `tests/pursuit_game_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for PursuitGame and retrograde_analysis: the cycle of moves by speed, the
````

Before: `#include <kinetra/simulation/game_search.h>`

## Line 2

````cpp
// evaluation's parts, retrograde values equal to minimax by layers on random numbered games and
````

Before: `#include <kinetra/simulation/game_search.h>`

## Line 3

````cpp
// small graphs, full-depth alpha-beta equal to the table, the classical facts of capture at
````

Before: `#include <kinetra/simulation/game_search.h>`

## Line 4

````cpp
// distance zero (trees and cycles), the same evaluation and values on an isomorphic graph, the
````

Before: `#include <kinetra/simulation/game_search.h>`

## Line 5

````cpp
// hash of interchangeable pursuers, the move order, the distance table against breadth-first
````

Before: `#include <kinetra/simulation/game_search.h>`

## Line 6

````cpp
// distances, a game with other rules, and invalid input.
````

Before: `#include <kinetra/simulation/game_search.h>`

## Line 46

````cpp
/// A random tree on `n` vertices: each vertex after the first links to an earlier one.
````

Before: `std::vector<DirectedEdge> random_tree(std::mt19937 &random, std::size_t n) {`

## Line 54

````cpp
/// A random connected graph on `n` vertices: a random tree plus `extra` random links.
````

Before: `std::vector<DirectedEdge> random_graph(std::mt19937 &random, std::size_t n, std::size_t extra) {`

## Line 62

````cpp
/// Fisher-Yates from the generator's raw draws, the same on every standard library, unlike
````

Before: `template <class T> void shuffle(std::vector<T> &items, std::mt19937 &random) {`

## Line 63

````cpp
/// std::shuffle.
````

Before: `template <class T> void shuffle(std::vector<T> &items, std::mt19937 &random) {`

## Line 75

````cpp
/// Minimax by layers, independent of successors() and predecessors(): layer d holds every
````

Before: `std::vector<std::uint32_t> minimax_by_layers(const PursuitGame &game) {`

## Line 76

````cpp
/// state's capture time when the pursuers capture within d moves, `infinite` otherwise, each
````

Before: `std::vector<std::uint32_t> minimax_by_layers(const PursuitGame &game) {`

## Line 77

````cpp
/// state's moves taken from moves() and apply(). Layers until one no longer changes.
````

Before: `std::vector<std::uint32_t> minimax_by_layers(const PursuitGame &game) {`

## Line 112

````cpp
/// A numbered game given by explicit successor lists, for retrograde_analysis() alone.
````

Before: `struct ListGame {`

## Line 138

````cpp
/// A random game with cycles and repeated moves: about one state in eight won, sides drawn
````

Before: `ListGame random_list_game(std::mt19937 &random, std::size_t n) {`

## Line 139

````cpp
/// per state, one to four moves each.
````

Before: `ListGame random_list_game(std::mt19937 &random, std::size_t n) {`

## Line 177

````cpp
// namespace
````

Before: `TEST_CASE("the cycle of moves spreads each speed evenly over the rounds") {`

## Line 205

````cpp
// 0 - 1 - 2 - 3 - 4 with exits at both ends; the pursuer on 0, the evader on 2.
````

Before: `const auto links = path_links(5);`

## Line 212

````cpp
// 2, 3, 4; vertex 1 is reached at the same time
````

Before: `CHECK(at_equal.exits == 1);`

## Line 218

````cpp
// Twice as fast, the pursuer reaches 4 when the evader does.
````

Before: `const PursuitGame fast(5, links, exits, rules_with({8}));`

## Line 225

````cpp
// A distance beyond the cap counts as the cap, and so does a pursuer that cannot reach.
````

Before: `PursuitRules capped;`

## Line 283

````cpp
// a capture test other than standing on the evader's vertex
````

Before: `rules.capture = [](std::size_t pursuer, std::size_t evader) {`

## Line 314

````cpp
// A capture in `longest` moves takes at most that many rounds; one more round shows
````

Before: `settings.max_depth = longest + 1u;`

## Line 315

````cpp
// that an escape survives past every capture there is.
````

Before: `settings.max_depth = longest + 1u;`

## Line 346

````cpp
// From one end of a path of L links to the other: the evader waits at its end, so the
````

Before: `for (std::size_t length = 1; length <= 9; ++length) {`

## Line 347

````cpp
// capture comes with the pursuer's L-th move, in round L, after 2L moves.
````

Before: `for (std::size_t length = 1; length <= 9; ++length) {`

## Line 365

````cpp
// A pursuer twice as fast gains a vertex per round and catches from everywhere.
````

Before: `const PursuitGame fast(n, cycle_links(n), {}, rules_with({8}));`

## Line 370

````cpp
// On a cycle of three the pursuer is always next to the evader.
````

Before: `const PursuitGame triangle(3, cycle_links(3), {});`

## Line 432

````cpp
// The pursuer of another speed is not interchangeable with them.
````

Before: `CHECK(game.hash(a) != game.hash(game.start(2, std::vector<std::size_t>{0, 3, 5})));`

## Line 434

````cpp
// Within the round, pursuer 0 has moved and pursuer 1 not: no longer interchangeable.
````

Before: `a.step = b.step = 2;`

## Line 438

````cpp
// The move count is part of the position, since a capture's value depends on it.
````

Before: `PursuitState later = game.start(2, std::vector<std::size_t>{0, 5, 3});`

## Line 442

````cpp
// The same in every run: keys from the fixed seed.
````

Before: `const PursuitGame again(6, path_links(6), {}, rules_with({4, 4, 5}));`

## Line 448

````cpp
// 0 - 1 - 2 - 3 - 4 and 2 - 5: the evader on 2, the pursuer on 4.
````

Before: `std::vector<DirectedEdge> links = path_links(5);`

## Line 455

````cpp
// distances 3, 3, 2, 1 from the pursuer
````

Before: `const PursuitState after = game.apply(state, 1);`

## Line 462

````cpp
// distances 2, 3 to the evader
````

Before: `CHECK(game.depth_cost(state, 1) == 0);`

## Line 469

````cpp
/// Breadth-first distances in moves from `source` over `links`, independent of PursuitGame.
````

Before: `std::vector<std::uint32_t> reference_distances(std::size_t n, const std::vector<DirectedEdge> &links,`

## Line 489

````cpp
/// Checks evaluate(), the evaluation's distance and the move order of `state` against
````

Before: `void check_against_reference(const PursuitGame &game, const std::vector<DirectedEdge> &links,`

## Line 490

````cpp
/// reference_distances(), for a game with the distances alone in its evaluation.
````

Before: `void check_against_reference(const PursuitGame &game, const std::vector<DirectedEdge> &links,`

## Line 529

````cpp
// namespace
````

Before: `TEST_CASE("the evaluation and the move order follow breadth-first distances with and without the table") {`

## Line 536

````cpp
// Small graphs keep a table of every pair; a larger one searches by breadth.
````

Before: `for (const std::size_t n : {std::size_t{2}, std::size_t{9}, std::size_t{40}, pursuit_table_vertices,`

## Line 546

````cpp
// Two components: an unreached pursuer counts the cap, and the order still holds.
````

Before: `const std::vector<DirectedEdge> split{{0, 1}, {1, 2}, {3, 4}};`

## Line 579

````cpp
// The base game keeps its own rules, and rules out of range throw as in the constructor.
````

Before: `CHECK(base.pursuer_count() == 1);`

## Line 597

````cpp
// From one end of a path of three, the search sees the capture after four moves, in the
````

Before: `AlphaBetaSettings settings;`

## Line 598

````cpp
// second round.
````

Before: `AlphaBetaSettings settings;`

## Line 625

````cpp
// The cap alone carries the evaluation past the limit, with a 32-bit size_t (WebAssembly)
````

Before: `PursuitRules far;`

## Line 626

````cpp
// as with a 64-bit one; the same weight with the default cap fits.
````

Before: `PursuitRules far;`

## Line 652

````cpp
// Self-links and repeated links change nothing.
````

Before: `const std::vector<DirectedEdge> noisy{{0, 1}, {1, 0}, {1, 1}, {2, 1}, {1, 2}};`

## Line 658

````cpp
// A graph whose states overflow std::size_t.
````

Before: `const PursuitGame huge(std::size_t{1} << 14, {}, {}, rules_with({4, 4, 4, 4}));`

## Line 682

````cpp
// A chain of 65,536 attacker states: the last takes 65,535 moves, which two bytes cannot
````

Before: `ListGame chain;`

## Line 683

````cpp
// hold apart from `retrograde_never`.
````

Before: `ListGame chain;`
