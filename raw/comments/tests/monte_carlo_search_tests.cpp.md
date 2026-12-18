# Comments of tests/monte_carlo_search_tests.cpp

Raw material, not published: the comments removed from `tests/monte_carlo_search_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for MonteCarloSearch: the minimax move on seeded random trees, on a tree
````

Before: `#include <kinetra/simulation/monte_carlo_search.h>`

## Line 2

````cpp
// where the mean reward misleads and in Nim with enough iterations; the same result and the
````

Before: `#include <kinetra/simulation/monte_carlo_search.h>`

## Line 3

````cpp
// same generator state per seed; playouts by depth, by the game's own policy and by its own
````

Before: `#include <kinetra/simulation/monte_carlo_search.h>`

## Line 4

````cpp
// rewards; the budget; and invalid input.
````

Before: `#include <kinetra/simulation/monte_carlo_search.h>`

## Line 22

````cpp
/// A game on an explicit tree of positions: a position is a vertex, a move the vertex it leads
````

Before: `struct TreeGame {`

## Line 23

````cpp
/// to. A vertex without children has ended with its `value`; others are estimated as
````

Before: `struct TreeGame {`

## Line 24

````cpp
/// `estimate`. Each side is drawn per vertex, so one side may move several times in a row.
````

Before: `struct TreeGame {`

## Line 48

````cpp
/// Adds a vertex and returns its index.
````

Before: `std::size_t add(bool maximizing, GameValue value = 0) {`

## Line 53

````cpp
/// Adds a terminal child of `parent` with `value`.
````

Before: `void leaf(std::size_t parent, GameValue value) {`

## Line 60

````cpp
/// Values from a small range, so many moves tie.
````

Before: `GameValue small_value(std::mt19937 &random) {`

## Line 65

````cpp
/// A tree of up to `levels` levels below the root, 2 to 4 moves at the root and 1 to 4 below,
````

Before: `TreeGame random_tree(std::mt19937 &random, std::size_t levels) {`

## Line 66

````cpp
/// some lines ending early.
````

Before: `TreeGame random_tree(std::mt19937 &random, std::size_t levels) {`

## Line 79

````cpp
// ends here
````

Before: `const std::size_t children = (level == 0 ? 2 : 1) + random() % (level == 0 ? 3 : 4);`

## Line 92

````cpp
/// The exact value of a position, by alpha-beta searched to the end.
````

Before: `template <class Game> GameValue exact_value(const Game &game, const typename Game::State &state) {`

## Line 100

````cpp
/// Whether the move the search chose has the root's minimax value: the minimax move, or one
````

Before: `template <class Game>`

## Line 101

````cpp
/// that ties with it.
````

Before: `template <class Game>`

## Line 110

````cpp
/// Nim with three heaps under normal play: who takes the last object wins. The maximizer wins
````

Before: `struct Nim {`

## Line 111

````cpp
/// with +1, the minimizer with -1. A move takes `take` objects from heap `heap`.
````

Before: `struct Nim {`

## Line 137

````cpp
// the side to move has nothing left to take
````

Before: `}`

## Line 146

````cpp
/// A line of positions counting the moves played: one move each, never ending, evaluated as
````

Before: `struct CountingLine {`

## Line 147

````cpp
/// the count. Moves from an odd count cost a step of depth, from an even count none.
````

Before: `struct CountingLine {`

## Line 162

````cpp
/// A tree game whose playouts always take the last move, and so never draw.
````

Before: `struct LastMoveTree : TreeGame {`

## Line 167

````cpp
/// A tree game with its own rewards: the value's square over 25, so only extremes count.
````

Before: `struct SquaredRewardTree : TreeGame {`

## Line 193

````cpp
// namespace
````

Before: `TEST_CASE("the most visited move is the minimax move on random trees") {`

## Line 200

````cpp
// Evaluated where they are added, and played out at random to the end.
````

Before: `for (const std::size_t playout_depth : {std::size_t{0}, std::size_t{8}}) {`

## Line 213

````cpp
// A: four replies win 5 for the maximizer, one loses 5. B: both replies give 1. The mean
````

Before: `TreeGame game;`

## Line 214

````cpp
// reward of A's replies is 3, its minimax value -5; B's is 1 either way.
````

Before: `TreeGame game;`

## Line 230

````cpp
// Through A the search settled on the minimizer's refutation.
````

Before: `const auto through_a = monte_carlo_search(game, a, random, with(5000, 0));`

## Line 238

````cpp
// From heaps 1, 2 and 4 the only winning move takes one from the third heap.
````

Before: `const Nim::State root{{1, 2, 4}, true};`

## Line 248

````cpp
// The minimizer to move from the same heaps wins with the same move.
````

Before: `const auto reply = monte_carlo_search(nim, Nim::State{{1, 2, 4}, false}, random, settings);`

## Line 266

````cpp
// The same object searches the same again, from the same seed.
````

Before: `std::mt19937 third(42);`

## Line 270

````cpp
// Another seed plays other playouts.
````

Before: `std::mt19937 other(43);`

## Line 291

````cpp
// The first iteration's playout takes the last move at each step, from the root's first
````

Before: `std::size_t s = tree.vertices[0].next.front();`

## Line 292

````cpp
// child, so its reward is that of the line it reaches.
````

Before: `std::size_t s = tree.vertices[0].next.front();`

## Line 304

````cpp
// One iteration: the root's child is at count 1, the playout plays three moves of cost 1.
````

Before: `const auto plain = monte_carlo_search(CountingLine{}, 0, random, with(1, 3, 0, 100));`

## Line 307

````cpp
// From odd counts a move costs 1, from even ones 0: counts 1 to 5 cost 1, 0, 1, 0, 1.
````

Before: `const auto rounds = monte_carlo_search(RoundLine{}, 0, random, with(1, 3, 0, 100));`

## Line 310

````cpp
// Without a playout the new position is evaluated where it stands.
````

Before: `const auto none = monte_carlo_search(RoundLine{}, 0, random, with(1, 0, 0, 100));`

## Line 313

````cpp
// Values beyond the bounds clamp.
````

Before: `CHECK(monte_carlo_search(CountingLine{}, 0, random, with(1, 3, -10, 2)).root_moves[0].reward == 1.0);`

## Line 324

````cpp
// -5 maps to reward 1 here, so the maximizer prefers it.
````

Before: `CHECK(result.root_moves[result.best].move == game.vertices[root].next[0]);`

## Line 345

````cpp
// One iteration tries the first move only; untried moves have no visits and reward 0.
````

Before: `std::mt19937 random(2);`

## Line 360

````cpp
// Three iterations try each move once; the fourth meets three equal scores.
````

Before: `const auto four = monte_carlo_search(game, root, random, with(4, 0));`

## Line 365

````cpp
// Six iterations visit each move twice: equal visits, the first is played.
````

Before: `const auto six = monte_carlo_search(game, root, random, with(6, 0));`

## Line 404

````cpp
// A position that goes on without moves: vertex 1 of a game that says it goes on.
````

Before: `struct NoMoves : TreeGame {`
