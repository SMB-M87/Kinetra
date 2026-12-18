# Comments of include/kinetra/simulation/game_search.h

Raw material, not published: the comments removed from `include/kinetra/simulation/game_search.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// Game search over a game the caller describes: minimax with alpha-beta pruning, iterative
````

Before: `namespace kinetra {`

## Line 16

````cpp
/// deepening, a transposition table and a node budget. The results depend only on the game and
````

Before: `namespace kinetra {`

## Line 17

````cpp
/// the settings, never on a clock or the platform: values are integers, moves are tried in the
````

Before: `namespace kinetra {`

## Line 18

````cpp
/// game's own order and ties go to the earliest move in it.
````

Before: `namespace kinetra {`

## Line 21

````cpp
/// The value of a game position: an integer, so the same on every platform. The side that
````

Before: `using GameValue = std::int64_t;`

## Line 22

````cpp
/// maximizes prefers higher values.
````

Before: `using GameValue = std::int64_t;`

## Line 25

````cpp
/// Every value a game reports, terminal or evaluated, lies strictly between
````

Before: `inline constexpr GameValue game_value_limit = GameValue{1} << 60;`

## Line 26

````cpp
/// `-game_value_limit` and `game_value_limit`; the search uses the limits as its infinities.
````

Before: `inline constexpr GameValue game_value_limit = GameValue{1} << 60;`

## Line 29

````cpp
/// The fixed seed of ZobristKeys, so a game's hashes are the same in every run and on every
````

Before: `inline constexpr std::uint64_t zobrist_seed = 0x4b696e6574726131ULL;`

## Line 30

````cpp
/// platform.
````

Before: `inline constexpr std::uint64_t zobrist_seed = 0x4b696e6574726131ULL;`

## Line 33

````cpp
/// Zobrist keys: one 64-bit random key per feature of a position (a piece on a cell, the side
````

Before: `class ZobristKeys {`

## Line 34

````cpp
/// to move, a phase), so a game hashes a position as the exclusive or of the keys of its
````

Before: `class ZobristKeys {`

## Line 35

````cpp
/// features, and a move updates the hash by the keys of the features it changes.
````

Before: `class ZobristKeys {`

## Line 36

````cpp
///
````

Before: `class ZobristKeys {`

## Line 37

````cpp
/// The keys are the raw draws of `std::mt19937_64` from `seed`, whose sequence the C++ standard
````

Before: `class ZobristKeys {`

## Line 38

````cpp
/// fixes, so the same seed gives the same keys on every platform. A copy is independent;
````

Before: `class ZobristKeys {`

## Line 39

````cpp
/// reading is thread-safe.
````

Before: `class ZobristKeys {`

## Line 42

````cpp
/// `count` keys from `seed`. The first `n` keys do not depend on `count`.
````

Before: `explicit ZobristKeys(std::size_t count, std::uint64_t seed = zobrist_seed) : keys_(count) {`

## Line 49

````cpp
/// Number of keys.
````

Before: `std::size_t size() const { return keys_.size(); }`

## Line 51

````cpp
/// The key of `feature`. Throws std::out_of_range for a feature at or past `size()`.
````

Before: `std::uint64_t operator[](std::size_t feature) const {`

## Line 63

````cpp
/// A game the search can play: positions of type `G::State`, moves of type `G::Move`, both
````

Before: `template <class G>`

## Line 64

````cpp
/// copyable values, and these const members:
````

Before: `template <class G>`

## Line 65

````cpp
///
````

Before: `template <class G>`

## Line 66

````cpp
/// - `maximizing(state)`: whether the side to move in `state` maximizes the value. Sides need
````

Before: `template <class G>`

## Line 67

````cpp
///   not alternate: several moves of one side in a row are allowed.
````

Before: `template <class G>`

## Line 68

````cpp
/// - `moves(state, out)`: appends the legal moves of `state` to `out`, which the search passes
````

Before: `template <class G>`

## Line 69

````cpp
///   empty, in the game's fixed order. Put the likely best moves first: the search prunes
````

Before: `template <class G>`

## Line 70

````cpp
///   more, and among moves of equal value the earliest wins. Called only for a state without
````

Before: `template <class G>`

## Line 71

````cpp
///   a terminal value, which must have at least one move.
````

Before: `template <class G>`

## Line 72

````cpp
/// - `apply(state, move)`: the position after `move`, one of the moves of `state`.
````

Before: `template <class G>`

## Line 73

````cpp
/// - `terminal_value(state)`: the value of a finished game, or nothing while it goes on.
````

Before: `template <class G>`

## Line 74

````cpp
/// - `evaluate(state)`: the estimated value of a position that goes on, where the search stops
````

Before: `template <class G>`

## Line 75

````cpp
///   looking deeper.
````

Before: `template <class G>`

## Line 76

````cpp
/// - `hash(state)`: a 64-bit key of the position, such as the exclusive or of its ZobristKeys.
````

Before: `template <class G>`

## Line 77

````cpp
///   Positions with the same key are treated as one, so the key must tell apart every two
````

Before: `template <class G>`

## Line 78

````cpp
///   positions whose values or moves differ, including the side to move.
````

Before: `template <class G>`

## Line 79

````cpp
///
````

Before: `template <class G>`

## Line 80

````cpp
/// All of them must be deterministic and depend only on their arguments: the value of a
````

Before: `template <class G>`

## Line 81

````cpp
/// position at a depth must not depend on the path to it, so a game that rewards an early end
````

Before: `template <class G>`

## Line 82

````cpp
/// keeps the move count in its state and its hash.
````

Before: `template <class G>`

## Line 96

````cpp
/// A SearchGame whose moves do not all count as a step of depth: `depth_cost(state, move)`
````

Before: `template <class G>`

## Line 97

````cpp
/// says how many steps `move` takes, such as 1 for the move that closes a round and 0 for the
````

Before: `template <class G>`

## Line 98

````cpp
/// others, so iterative deepening goes by whole rounds. A game without the member costs 1 per
````

Before: `template <class G>`

## Line 99

````cpp
/// move. Every sequence of moves of cost 0 must end: a cycle of them never reaches the horizon.
````

Before: `template <class G>`

## Line 106

````cpp
/// The limits of one alpha_beta_search(). The search never reads a clock: the budget counts
````

Before: `struct AlphaBetaSettings {`

## Line 107

````cpp
/// positions, so a result depends only on the game and these settings.
````

Before: `struct AlphaBetaSettings {`

## Line 109

````cpp
/// The deepest iteration, in steps of depth (moves, or what `depth_cost` counts). At least 1.
````

Before: `std::size_t max_depth = 64;`

## Line 111

````cpp
/// Positions the search may visit over all iterations. An iteration that would visit more
````

Before: `std::uint64_t node_budget = 20000;`

## Line 112

````cpp
/// is abandoned and the last complete one is the result; the first iteration always
````

Before: `std::uint64_t node_budget = 20000;`

## Line 113

````cpp
/// completes, so a result always has a move unless the root has ended.
````

Before: `std::uint64_t node_budget = 20000;`

## Line 115

````cpp
/// The transposition table holds `2^table_bits` entries; at most 24.
````

Before: `unsigned table_bits = 16;`

## Line 119

````cpp
/// What alpha_beta_search() found at the last depth it completed.
````

Before: `template <class Move> struct AlphaBetaResult {`

## Line 121

````cpp
/// The minimax value of the root, searched to `depth`.
````

Before: `GameValue value{};`

## Line 123

````cpp
/// The line of best play from the root: the best move first, then the best reply to it,
````

Before: `std::vector<Move> principal_variation;`

## Line 124

````cpp
/// and so on, with ties to the earliest move in the game's order at each position. Empty
````

Before: `std::vector<Move> principal_variation;`

## Line 125

````cpp
/// when the root has ended. It runs to the horizon or to where the game ends, except where
````

Before: `std::vector<Move> principal_variation;`

## Line 126

````cpp
/// the transposition table gave a position's value and an entry for the rest of the line
````

Before: `std::vector<Move> principal_variation;`

## Line 127

````cpp
/// was replaced since: there it stops early.
````

Before: `std::vector<Move> principal_variation;`

## Line 129

````cpp
/// The last depth searched completely; 0 when the root has ended.
````

Before: `std::size_t depth{};`

## Line 131

````cpp
/// Whether the value is the game's exact value: no line of the search reached the horizon,
````

Before: `bool solved{};`

## Line 132

````cpp
/// every one ended, so a deeper search gives the same value and move. Deepening stops then.
````

Before: `bool solved{};`

## Line 134

````cpp
/// Positions visited over all iterations, the abandoned one included.
````

Before: `std::uint64_t nodes{};`

## Line 138

````cpp
/// Minimax with alpha-beta pruning and iterative deepening, reusable for many searches of one
````

Before: `template <SearchGame Game> class AlphaBetaSearch {`

## Line 139

````cpp
/// game type: the transposition table is allocated once and cleared, in constant time, at the
````

Before: `template <SearchGame Game> class AlphaBetaSearch {`

## Line 140

````cpp
/// start of every search.
````

Before: `template <SearchGame Game> class AlphaBetaSearch {`

## Line 141

````cpp
///
````

Before: `template <SearchGame Game> class AlphaBetaSearch {`

## Line 142

````cpp
/// Each iteration searches the root one step deeper, from depth 1 to `max_depth`, until the
````

Before: `template <SearchGame Game> class AlphaBetaSearch {`

## Line 143

````cpp
/// node budget runs out or the game is solved. The transposition table keeps, per position and
````

Before: `template <SearchGame Game> class AlphaBetaSearch {`

## Line 144

````cpp
/// depth, a value or a bound and the best move; a value counts only at the same depth, so every
````

Before: `template <SearchGame Game> class AlphaBetaSearch {`

## Line 145

````cpp
/// iteration's result is exactly that of plain minimax to its depth. The table's move is tried
````

Before: `template <SearchGame Game> class AlphaBetaSearch {`

## Line 146

````cpp
/// first, then the game's order. Ties go to the earliest move in the game's order: at every
````

Before: `template <SearchGame Game> class AlphaBetaSearch {`

## Line 147

````cpp
/// position whose value lies inside the search window, the chosen move is the first one in
````

Before: `template <SearchGame Game> class AlphaBetaSearch {`

## Line 148

````cpp
/// the game's order that reaches the value, as plain minimax that keeps the first best move
````

Before: `template <SearchGame Game> class AlphaBetaSearch {`

## Line 149

````cpp
/// chooses.
````

Before: `template <SearchGame Game> class AlphaBetaSearch {`

## Line 150

````cpp
///
````

Before: `template <SearchGame Game> class AlphaBetaSearch {`

## Line 151

````cpp
/// Throws std::invalid_argument for settings out of range, and from search() for a position
````

Before: `template <SearchGame Game> class AlphaBetaSearch {`

## Line 152

````cpp
/// without a terminal value that has no moves and for a value outside `game_value_limit`.
````

Before: `template <SearchGame Game> class AlphaBetaSearch {`

## Line 153

````cpp
/// Exceptions from the game pass through. A copy is independent. Not thread-safe; use one
````

Before: `template <SearchGame Game> class AlphaBetaSearch {`

## Line 154

````cpp
/// object per thread.
````

Before: `template <SearchGame Game> class AlphaBetaSearch {`

## Line 172

````cpp
/// Searches `root` of `game`; see the class. `game` is only read during the call.
````

Before: `AlphaBetaResult<Move> search(const Game &game, const State &root);`

## Line 182

````cpp
/// One position's result at one depth. `generation` tells the current search's entries
````

Before: `struct Entry {`

## Line 183

````cpp
/// from older ones, which is how the table is cleared.
````

Before: `struct Entry {`

## Line 194

````cpp
/// The value a position returned and whether its search reached the horizon anywhere.
````

Before: `struct Outcome {`

## Line 200

````cpp
/// The buffers of one ply: its moves and the line of best play from its position.
````

Before: `struct Frame {`

## Line 221

````cpp
// A deque keeps each frame in place while deeper plies add frames, so a frame's moves stay
````

Before: `std::deque<Frame> frames_;`

## Line 222

````cpp
// valid through the recursion below it.
````

Before: `std::deque<Frame> frames_;`

## Line 230

````cpp
/// One search of `root` with a fresh AlphaBetaSearch; see there. A caller that searches often
````

Before: `template <SearchGame Game>`

## Line 231

````cpp
/// keeps an AlphaBetaSearch, so the table is allocated once.
````

Before: `template <SearchGame Game>`

## Line 243

````cpp
// A new generation clears the table; on wrap-around the old entries are erased for real.
````

Before: `if (++generation_ == 0) {`

## Line 257

````cpp
// The first iteration always completes, so the result has a move.
````

Before: `budget_applies_ = depth > 1;`

## Line 274

````cpp
/// Fail-soft alpha-beta: a value at or below `alpha` is an upper bound of the true value, one
````

Before: `template <SearchGame Game>`

## Line 275

````cpp
/// at or above `beta` a lower bound, and one between them exact. Leaves the line of best play
````

Before: `template <SearchGame Game>`

## Line 276

````cpp
/// in `frame(ply).line`.
````

Before: `template <SearchGame Game>`

## Line 294

````cpp
// A value counts only at its own depth, so each iteration equals plain minimax to its
````

Before: `if (const Entry *entry = find(key, depth)) {`

## Line 295

````cpp
// depth.
````

Before: `if (const Entry *entry = find(key, depth)) {`

## Line 307

````cpp
// The previous iteration met this position one step shallower: its best move is the
````

Before: `table_move = shallower->move;`

## Line 308

````cpp
// likely best now.
````

Before: `table_move = shallower->move;`

## Line 326

````cpp
// Another position with the same key can name a move this one lacks.
````

Before: `const std::size_t first = table_move < count ? table_move : count;`

## Line 336

````cpp
// The table's move first, then the game's order without it.
````

Before: `const std::size_t index = first == count ? step : step == 0 ? first : step <= first ? step - 1 : step;`

## Line 339

````cpp
// A move before the best in the game's order wins a tie, so it is searched with the
````

Before: `const bool earlier = best_index < count && index < best_index;`

## Line 340

````cpp
// window widened by one toward the best value: integers make "at least the best" the
````

Before: `const bool earlier = best_index < count && index < best_index;`

## Line 341

````cpp
// same as "above the best minus one".
````

Before: `const bool earlier = best_index < count && index < best_index;`

## Line 372

````cpp
/// The slot of a position at a depth. The depth is part of the slot, so one position met at
````

Before: `template <SearchGame Game>`

## Line 373

````cpp
/// several depths keeps an entry per depth and the lines that follow_table() walks stay whole.
````

Before: `template <SearchGame Game>`

## Line 376

````cpp
// 2^64 / golden ratio, odd
````

Before: `return static_cast<std::size_t>((key ^ (static_cast<std::uint64_t>(depth) * spread)) &`

## Line 388

````cpp
/// Always replaces: the newest result is the one the search is most likely to meet again.
````

Before: `template <SearchGame Game>`

## Line 395

````cpp
/// Extends `line` from `state` along the table's exact entries of the matching depths, which
````

Before: `template <SearchGame Game>`

## Line 396

````cpp
/// hold the same first best moves the search would have found. Stops at an entry that was
````

Before: `template <SearchGame Game>`

## Line 397

````cpp
/// replaced, at the horizon and where the game ends.
````

Before: `template <SearchGame Game>`

## Line 437

````cpp
// namespace kinetra
````
