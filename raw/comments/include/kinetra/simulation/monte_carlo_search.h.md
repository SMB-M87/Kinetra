# Comments of include/kinetra/simulation/monte_carlo_search.h

Raw material, not published: the comments removed from `include/kinetra/simulation/monte_carlo_search.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 19

````cpp
/// Monte Carlo tree search (UCT) over a SearchGame, for games whose tree is too wide for
````

Before: `namespace kinetra {`

## Line 20

````cpp
/// alpha-beta to search deep enough. The search spends a budget of iterations, never a clock,
````

Before: `namespace kinetra {`

## Line 21

````cpp
/// draws only from a generator the caller owns, and breaks every tie by the game's move order,
````

Before: `namespace kinetra {`

## Line 22

````cpp
/// so a result depends only on the game, the settings and the generator's state.
````

Before: `namespace kinetra {`

## Line 25

````cpp
/// A SearchGame with its own playout policy: `playout_move(state, moves)` returns the index in
````

Before: `template <class G>`

## Line 26

````cpp
/// `moves`, the legal moves of `state` in the game's order, of the move a playout plays there.
````

Before: `template <class G>`

## Line 27

````cpp
/// It must be deterministic, such as a greedy step with ties by the order. Without it a
````

Before: `template <class G>`

## Line 28

````cpp
/// playout draws each move uniformly from the search's generator.
````

Before: `template <class G>`

## Line 35

````cpp
/// A SearchGame that maps its own values to rewards: `reward(value)` returns the reward in
````

Before: `template <class G>`

## Line 36

````cpp
/// [0, 1] of a terminal or evaluated value, non-decreasing in the value, 1 being best for the
````

Before: `template <class G>`

## Line 37

````cpp
/// side that maximizes. Without it the search maps values linearly between the settings'
````

Before: `template <class G>`

## Line 38

````cpp
/// `reward_low` and `reward_high`.
````

Before: `template <class G>`

## Line 44

````cpp
/// The limits and constants of one MonteCarloSearch::search().
````

Before: `struct MonteCarloSettings {`

## Line 46

````cpp
/// Iterations to spend, each one selection, expansion, playout and backup. At least 1.
````

Before: `std::uint64_t iterations = 5000;`

## Line 48

````cpp
/// Steps of depth a playout plays from a new position before it evaluates the position it
````

Before: `std::size_t playout_depth = 0;`

## Line 49

````cpp
/// reached: moves, or what the game's `depth_cost` counts, as for AlphaBetaSettings. With 0
````

Before: `std::size_t playout_depth = 0;`

## Line 50

````cpp
/// a new position is evaluated where it stands. A playout that reaches the end of the game
````

Before: `std::size_t playout_depth = 0;`

## Line 51

````cpp
/// takes its terminal value.
````

Before: `std::size_t playout_depth = 0;`

## Line 53

````cpp
/// The exploration constant c of UCT: a child's score is its mean reward for the side to
````

Before: `double exploration = 1.4142135623730951;`

## Line 54

````cpp
/// move plus c √(ln N / n), with N the visits of the position and n those of the child.
````

Before: `double exploration = 1.4142135623730951;`

## Line 55

````cpp
/// Finite and not negative; √2 is the constant of UCB1 for rewards in [0, 1].
````

Before: `double exploration = 1.4142135623730951;`

## Line 57

````cpp
/// The values mapped to rewards 0 and 1 when the game has no `reward`; values in between
````

Before: `GameValue reward_low = -1;`

## Line 58

````cpp
/// map linearly, values beyond clamp. `reward_low` below `reward_high`, both strictly
````

Before: `GameValue reward_low = -1;`

## Line 59

````cpp
/// inside `game_value_limit`.
````

Before: `GameValue reward_low = -1;`

## Line 64

````cpp
/// One legal move of the root and what the search learned about it.
````

Before: `template <class Move> struct MonteCarloMove {`

## Line 67

````cpp
/// Iterations that went through the move; 0 when the budget ran out before it was tried.
````

Before: `std::uint64_t visits{};`

## Line 69

````cpp
/// The mean reward of those iterations in [0, 1], 1 being best for the side that
````

Before: `double reward{};`

## Line 70

````cpp
/// maximizes, whichever side moves at the root; 0 when `visits` is 0.
````

Before: `double reward{};`

## Line 74

````cpp
/// What MonteCarloSearch::search() found.
````

Before: `template <class Move> struct MonteCarloResult {`

## Line 76

````cpp
/// Every legal move of the root in the game's order; empty when the root has ended.
````

Before: `std::vector<MonteCarloMove<Move>> root_moves;`

## Line 78

````cpp
/// The index in `root_moves` of the move to play: the most visited, ties to the earliest
````

Before: `std::size_t best{};`

## Line 79

````cpp
/// in the game's order. 0 when `root_moves` is empty.
````

Before: `std::size_t best{};`

## Line 81

````cpp
/// The most visited line from the root: the best move, then the most visited reply to it,
````

Before: `std::vector<Move> principal_variation;`

## Line 82

````cpp
/// and so on, with ties to the earliest move, as far as the tree reaches. Empty when the
````

Before: `std::vector<Move> principal_variation;`

## Line 83

````cpp
/// root has ended.
````

Before: `std::vector<Move> principal_variation;`

## Line 85

````cpp
/// The mean reward of all iterations at the root; the reward of its terminal value when
````

Before: `double reward{};`

## Line 86

````cpp
/// the root has ended.
````

Before: `double reward{};`

## Line 88

````cpp
/// Iterations spent: the settings' budget, or 0 when the root has ended.
````

Before: `std::uint64_t iterations{};`

## Line 90

````cpp
/// Positions in the tree, the root included: at most one more than `iterations`.
````

Before: `std::size_t nodes{};`

## Line 95

````cpp
/// The natural logarithm of `count`, at least 1, from IEEE addition, multiplication and
````

Before: `inline double visit_log(std::uint64_t count) {`

## Line 96

````cpp
/// division alone, in a fixed order: `ln(m) + e ln 2` with `count = m 2^e`, m in [√½, √2), and
````

Before: `inline double visit_log(std::uint64_t count) {`

## Line 97

````cpp
/// `ln(m) = 2 atanh((m - 1) / (m + 1))` summed as a series. No C library function is called,
````

Before: `inline double visit_log(std::uint64_t count) {`

## Line 98

````cpp
/// so the value is the same bits on every platform, where `std::log` may differ in the last
````

Before: `inline double visit_log(std::uint64_t count) {`

## Line 99

````cpp
/// bit and so tip a comparison of two scores. Exactly 0 for 1; otherwise within a few units in
````

Before: `inline double visit_log(std::uint64_t count) {`

## Line 100

````cpp
/// the last place of the exact value.
````

Before: `inline double visit_log(std::uint64_t count) {`

## Line 104

````cpp
// Below 2^53 the conversion is exact; above it, it still rounds the same everywhere.
````

Before: `int exponent = 0;`

## Line 106

````cpp
// in [0.5, 1), exact
````

Before: `if (mantissa < sqrt_half) {`

## Line 108

````cpp
// exact
````

Before: `--exponent;`

## Line 111

````cpp
// |s| < 0.172
````

Before: `const double s2 = s * s;`

## Line 113

````cpp
// The 16th term is below 2^-80 of the first: past double precision.
````

Before: `constexpr int terms = 16;`

## Line 125

````cpp
// namespace detail
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 127

````cpp
/// Monte Carlo tree search with the UCT rule, reusable for many searches of one game type: the
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 128

````cpp
/// tree's storage is kept between searches and cleared at the start of each.
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 129

````cpp
///
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 130

````cpp
/// Each iteration walks from the root through positions whose moves have all been tried,
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 131

````cpp
/// taking at each the child with the highest UCT score (see MonteCarloSettings::exploration),
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 132

````cpp
/// for the side to move there: the mean reward where it maximizes, one minus it where it
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 133

````cpp
/// minimizes. Sides need not alternate. At the first position with an untried move it tries
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 134

````cpp
/// the next one in the game's order, adds the position it leads to, plays out from there
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 135

````cpp
/// (MonteCarloSettings::playout_depth) and adds the playout's reward to every position on the
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 136

````cpp
/// path. A position that has ended adds its terminal reward instead and is not expanded. As
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 137

````cpp
/// the iterations grow, the most visited root move tends to the minimax move.
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 138

````cpp
///
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 139

````cpp
/// Determinism: ties of scores and of visits go to the earliest move in the game's order;
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 140

````cpp
/// rewards are summed in iteration order; the scores use only IEEE arithmetic, `std::sqrt`
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 141

````cpp
/// and detail::visit_log(), which round the same on every C library. The search draws from
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 142

````cpp
/// `random` exactly one uniform_index() per playout move when the game is no PlayoutGame and
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 143

````cpp
/// never otherwise, so with one seed the result and the generator's state afterwards are the
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 144

````cpp
/// same on every platform. `hash` is not used: the tree has no transpositions.
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 145

````cpp
///
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 146

````cpp
/// Throws std::invalid_argument for settings out of range, and from search() for a position
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 147

````cpp
/// without a terminal value that has no moves, a value outside `game_value_limit`, a playout
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 148

````cpp
/// index out of range and a reward outside [0, 1]. Exceptions from the game pass through. A
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 149

````cpp
/// copy is independent. Not thread-safe; use one object per thread.
````

Before: `template <SearchGame Game> class MonteCarloSearch {`

## Line 168

````cpp
/// Searches `root` of `game` with `random` for the playouts; see the class. `game` is only
````

Before: `MonteCarloResult<Move> search(const Game &game, const State &root, std::mt19937 &random);`

## Line 169

````cpp
/// read during the call.
````

Before: `MonteCarloResult<Move> search(const Game &game, const State &root, std::mt19937 &random);`

## Line 174

````cpp
// uniform_index() reaches every index only up to 2^24.
````

Before: `static constexpr std::size_t max_drawn_moves = std::size_t{1} << 24;`

## Line 177

````cpp
/// A position of the tree. Its legal moves are `moves_[first_move, first_move +
````

Before: `struct Node {`

## Line 178

````cpp
/// move_count)`, and the child each one leads to sits at the same index of `children_`
````

Before: `struct Node {`

## Line 179

````cpp
/// once tried; moves are tried in the game's order, so the first `tried` have children.
````

Before: `struct Node {`

## Line 186

````cpp
/// Rewards from the maximizing side's view, summed in iteration order.
````

Before: `double reward_sum{};`

## Line 213

````cpp
/// One search of `root` with a fresh MonteCarloSearch; see there. A caller that searches often
````

Before: `template <SearchGame Game>`

## Line 214

````cpp
/// keeps a MonteCarloSearch, so the tree's storage is allocated once.
````

Before: `template <SearchGame Game>`

## Line 244

````cpp
/// One iteration: selection through fully tried positions, expansion of the next untried
````

Before: `template <SearchGame Game> void MonteCarloSearch<Game>::iterate(std::mt19937 &random) {`

## Line 245

````cpp
/// move, a playout from the new position and the backup of its reward along the path.
````

Before: `template <SearchGame Game> void MonteCarloSearch<Game>::iterate(std::mt19937 &random) {`

## Line 258

````cpp
// add_node() may move the nodes, so the slot is taken before and nothing holds a
````

Before: `const std::size_t slot = nodes_[current].first_move + nodes_[current].tried;`

## Line 259

````cpp
// reference across it.
````

Before: `const std::size_t slot = nodes_[current].first_move + nodes_[current].tried;`

## Line 274

````cpp
/// Adds a position with its terminal value or its legal moves, and returns its index.
````

Before: `template <SearchGame Game> std::size_t MonteCarloSearch<Game>::add_node(State state) {`

## Line 295

````cpp
/// The child with the highest UCT score, ties to the earliest move. Every child has a visit:
````

Before: `template <SearchGame Game> std::size_t MonteCarloSearch<Game>::select(const Node &node) const {`

## Line 296

````cpp
/// it was added and backed up in the same iteration.
````

Before: `template <SearchGame Game> std::size_t MonteCarloSearch<Game>::select(const Node &node) const {`

## Line 316

````cpp
/// The most visited tried move of `node`, ties to the earliest; `node.tried` must be positive.
````

Before: `template <SearchGame Game> std::size_t MonteCarloSearch<Game>::most_visited(const Node &node) const {`

## Line 325

````cpp
/// Plays `playout_depth` steps of depth from `state`, then returns the reward of where it
````

Before: `template <SearchGame Game> double MonteCarloSearch<Game>::playout(State state, std::mt19937 &random) {`

## Line 326

````cpp
/// stands: its terminal value, or its evaluation.
````

Before: `template <SearchGame Game> double MonteCarloSearch<Game>::playout(State state, std::mt19937 &random) {`

## Line 345

````cpp
/// The index in `scratch_`, the moves of `state`, of the move a playout plays.
````

Before: `template <SearchGame Game>`

## Line 374

````cpp
// Both bounds lie inside ±2^60, so the differences cannot overflow.
````

Before: `return static_cast<double>(value - settings_.reward_low) /`

## Line 417

````cpp
// namespace kinetra
````
