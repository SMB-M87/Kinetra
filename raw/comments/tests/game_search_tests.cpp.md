# Comments of tests/game_search_tests.cpp

Raw material, not published: the comments removed from `tests/game_search_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for AlphaBetaSearch and ZobristKeys: values, best moves and lines equal to
````

Before: `#include <kinetra/simulation/game_search.h>`

## Line 2

````cpp
// plain minimax on seeded random trees and on random graphs with transpositions and rounds,
````

Before: `#include <kinetra/simulation/game_search.h>`

## Line 3

````cpp
// the known values of Nim and tic-tac-toe, the same result twice, a node budget that stops at
````

Before: `#include <kinetra/simulation/game_search.h>`

## Line 4

````cpp
// the last complete depth, and invalid input.
````

Before: `#include <kinetra/simulation/game_search.h>`

## Line 25

````cpp
/// A game on an explicit graph of positions: a position is a vertex, a move the vertex it
````

Before: `struct GraphGame {`

## Line 26

````cpp
/// leads to. A vertex without successors has ended with its `value`; others are estimated as
````

Before: `struct GraphGame {`

## Line 27

````cpp
/// `estimate`. Each side is drawn per vertex, so one side may move several times in a row.
````

Before: `struct GraphGame {`

## Line 28

````cpp
/// Vertices only lead to higher vertices, so every line ends.
````

Before: `struct GraphGame {`

## Line 32

````cpp
// depth cost of each move, aligned with `next`
````

Before: `bool maximizing{};`

## Line 55

````cpp
/// The same graph where moves cost 0 or 1 steps of depth, as rounds of several moves do.
````

Before: `struct RoundGraphGame : GraphGame {`

## Line 63

````cpp
/// Values from a small range, so many moves tie.
````

Before: `GameValue small_value(std::mt19937 &random) {`

## Line 76

````cpp
/// A tree of up to `levels` levels below the root, 1 to 4 moves per position, some ending
````

Before: `GraphGame random_tree(std::mt19937 &random, std::size_t levels) {`

## Line 77

````cpp
/// early: no position is reached twice.
````

Before: `GraphGame random_tree(std::mt19937 &random, std::size_t levels) {`

## Line 86

````cpp
// ends here
````

Before: `const std::size_t children = 1 + random() % 4;`

## Line 101

````cpp
/// A graph on `n` vertices where each leads to up to four higher ones: many positions are
````

Before: `RoundGraphGame random_dag(std::mt19937 &random, std::size_t n, bool rounds) {`

## Line 102

````cpp
/// reached along several lines of different lengths. Moves cost 1, or 0 with `rounds`.
````

Before: `RoundGraphGame random_dag(std::mt19937 &random, std::size_t n, bool rounds) {`

## Line 135

````cpp
/// Plain minimax to `depth`, keeping the first best move in the game's order.
````

Before: `template <class Game>`

## Line 169

````cpp
/// Nim with three heaps under normal play: who takes the last object wins. The maximizer wins
````

Before: `struct Nim {`

## Line 170

````cpp
/// with +1, the minimizer with -1. A move takes `take` objects from heap `heap`.
````

Before: `struct Nim {`

## Line 181

````cpp
// a heap holds 0 to 8 objects
````

Before: `ZobristKeys keys{3 * heap_sizes + 1};`

## Line 198

````cpp
// the side to move has nothing left to take
````

Before: `}`

## Line 209

````cpp
/// Tic-tac-toe: X maximizes, a win is worth +1 to X and -1 to O, a draw 0. Cells 0 to 8 row
````

Before: `struct TicTacToe {`

## Line 210

````cpp
/// by row; a move is the cell taken.
````

Before: `struct TicTacToe {`

## Line 259

````cpp
// namespace
````

Before: `TEST_CASE("alpha-beta equals plain minimax in value and line on random trees") {`

## Line 289

````cpp
// A table of two entries keeps replacing results: the value and the move stay,
````

Before: `const auto crowded = alpha_beta_search(game, std::size_t{0}, to_depth(depth, 1));`

## Line 290

````cpp
// the line may end early but never leaves the best line.
````

Before: `const auto crowded = alpha_beta_search(game, std::size_t{0}, to_depth(depth, 1));`

## Line 303

````cpp
// Rounds of two moves: the first costs nothing, the second closes the round.
````

Before: `struct Rounds {`

## Line 305

````cpp
// moves made
````

Before: `using Move = int;`

## Line 339

````cpp
// From heaps 1, 2 and 4 the only winning move takes one from the third heap.
````

Before: `const auto win = alpha_beta_search(nim, Nim::State{{1, 2, 4}, true}, to_depth(64));`

## Line 343

````cpp
// The minimizer to move in a won position for it.
````

Before: `CHECK(alpha_beta_search(nim, Nim::State{{1, 2, 4}, false}, to_depth(64)).value == -1);`

## Line 352

````cpp
// Plain minimax visits all 549,946 positions of the game tree; pruning and the table cut
````

Before: `CHECK(empty.nodes < 20000);`

## Line 353

````cpp
// that to some nine thousand over all nine iterations.
````

Before: `CHECK(empty.nodes < 20000);`

## Line 355

````cpp
// Every first move draws, so the tie goes to the first cell.
````

Before: `REQUIRE_FALSE(empty.principal_variation.empty());`

## Line 359

````cpp
// X wins at once by completing the top row.
````

Before: `const auto at_once = alpha_beta_search(game, board("XX OO    ", true), to_depth(9));`

## Line 364

````cpp
// Against opposite corners O must take an edge to draw; the first edge in order is cell 1.
````

Before: `const auto edge = alpha_beta_search(game, board("X   O   X", false), to_depth(9));`

## Line 369

````cpp
// A corner there loses for O.
````

Before: `CHECK(alpha_beta_search(game, board("X O O   X", true), to_depth(9)).value == 1);`

## Line 371

````cpp
// A corner answered on an adjacent edge loses for O.
````

Before: `CHECK(alpha_beta_search(game, board("XO       ", true), to_depth(9)).value == 1);`

## Line 373

````cpp
// A corner answered in the center draws.
````

Before: `CHECK(alpha_beta_search(game, board("X   O    ", true), to_depth(9)).value == 0);`

## Line 385

````cpp
// the same object again
````

Before: `CHECK(same(first, alpha_beta_search(game, std::size_t{0}, settings)));`

## Line 386

````cpp
// a fresh one
````

Before: `AlphaBetaSearch<TicTacToe> tic_search(settings);`

## Line 399

````cpp
// Nodes of every depth from unlimited searches that stop there.
````

Before: `std::vector<AlphaBetaResult<std::size_t>> to;`

## Line 408

````cpp
// A budget that covers depth d exactly, and one a node short of depth d + 1.
````

Before: `for (const std::uint64_t budget : {complete.nodes, to[d].nodes - 1}) {`

## Line 418

````cpp
// No budget at all still completes the first depth.
````

Before: `const auto least = alpha_beta_search(game, std::size_t{0}, AlphaBetaSettings{7, 0, 16});`

## Line 446

````cpp
// Vertex 1 has no moves; once it claims to go on, the search cannot continue.
````

Before: `struct GoesOn : GraphGame {`

## Line 470

````cpp
// std::mt19937_64's sequence is fixed by the standard: its 10000th draw from the default
````

Before: `const ZobristKeys standard(10000, std::mt19937_64::default_seed);`

## Line 471

````cpp
// seed is 9981545732273789042.
````

Before: `const ZobristKeys standard(10000, std::mt19937_64::default_seed);`
