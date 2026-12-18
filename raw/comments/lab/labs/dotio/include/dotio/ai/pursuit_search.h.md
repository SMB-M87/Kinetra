# Comments of labs/dotio/include/dotio/ai/pursuit_search.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/ai/pursuit_search.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 20

````cpp
/// The pursuit search of #248
````

Before: `namespace dotio {`

## Line 21

````cpp
/// (https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-game-theory-tuning): the pursuers
````

Before: `namespace dotio {`

## Line 22

````cpp
/// near the player form a group that searches one kinetra::PursuitGame on the cells around the player,
````

Before: `namespace dotio {`

## Line 23

````cpp
/// against a player assumed to evade as well as it can, and each member pursues the player along a route
````

Before: `namespace dotio {`

## Line 24

````cpp
/// through its cell a few rounds down the line of best play. How well they think is EnemyTuning::strength, a
````

Before: `namespace dotio {`

## Line 25

````cpp
/// level of strength_levels.
````

Before: `namespace dotio {`

## Line 26

````cpp
///
````

Before: `namespace dotio {`

## Line 27

````cpp
/// The starting values here are step 8's measurements, not the design's: the design's
````

Before: `namespace dotio {`

## Line 28

````cpp
/// evaluation (territory and exits first), its noise drawn anew per search and its reaction
````

Before: `namespace dotio {`

## Line 29

````cpp
/// time each made the pursuers worse than the original game's in the capture game and in play,
````

Before: `namespace dotio {`

## Line 30

````cpp
/// and its budget and window cost twenty times a tick. The pull request of step 8 holds the
````

Before: `namespace dotio {`

## Line 31

````cpp
/// figures; step 11 tunes the weights.
````

Before: `namespace dotio {`

## Line 36

````cpp
/// How well the enemies think at one strength level (#248, D1, D5 and D6).
````

Before: `struct StrengthLevel {`

## Line 38

````cpp
/// Pursuers that search one game together, the nearest to the player; 0 at level 0, where
````

Before: `std::size_t group_size;`

## Line 39

````cpp
/// every enemy pursues along its own shortest route, as the original game did.
````

Before: `std::size_t group_size;`

## Line 41

````cpp
/// What one search may spend: positions visited by alpha-beta
````

Before: `std::uint64_t budget;`

## Line 42

````cpp
/// (kinetra::AlphaBetaSettings::node_budget), or iterations of Monte Carlo tree search
````

Before: `std::uint64_t budget;`

## Line 43

````cpp
/// (kinetra::MonteCarloSettings::iterations).
````

Before: `std::uint64_t budget;`

## Line 45

````cpp
/// The smallest group that searches by Monte Carlo tree search, where alpha-beta's tree is
````

Before: `std::size_t monte_carlo_from;`

## Line 46

````cpp
/// too wide (D1); a smaller group searches by alpha-beta. 0: every group by alpha-beta.
````

Before: `std::size_t monte_carlo_from;`

## Line 48

````cpp
/// The most a root move's value moves by, in evaluation units: the noise that makes a weaker
````

Before: `int noise;`

## Line 49

````cpp
/// group sometimes take the second-best move.
````

Before: `int noise;`

## Line 51

````cpp
/// How old the player's cell is that the search sees, in decision ticks (20 per second).
````

Before: `int reaction_decisions;`

## Line 57

````cpp
/// The levels 0 to max_strength, by EnemyTuning::strength. Level 1 searches the nearest pursuer
````

Before: `inline constexpr std::array<StrengthLevel, max_strength + 1> strength_levels{{`

## Line 58

````cpp
/// alone with a small budget, a little noise and a tenth of a second's reaction; level 2, the
````

Before: `inline constexpr std::array<StrengthLevel, max_strength + 1> strength_levels{{`

## Line 59

````cpp
/// default to be, the two nearest together without noise or delay, since both made every measure
````

Before: `inline constexpr std::array<StrengthLevel, max_strength + 1> strength_levels{{`

## Line 60

````cpp
/// worse, with half the design's budget: the capture game gains with every node, while a game
````

Before: `inline constexpr std::array<StrengthLevel, max_strength + 1> strength_levels{{`

## Line 61

````cpp
/// on Hard keeps at least half of level 0's updates per second (tests/strength_speed.cpp). The
````

Before: `inline constexpr std::array<StrengthLevel, max_strength + 1> strength_levels{{`

## Line 62

````cpp
/// levels 3 and 4 (#248's step 9) search the three and four nearest, a group of three or four by
````

Before: `inline constexpr std::array<StrengthLevel, max_strength + 1> strength_levels{{`

## Line 63

````cpp
/// Monte Carlo tree search, a smaller one by alpha-beta with the same budget.
````

Before: `inline constexpr std::array<StrengthLevel, max_strength + 1> strength_levels{{`

## Line 72

````cpp
/// UCT's exploration constant for the group's Monte Carlo tree search
````

Before: `inline constexpr double monte_carlo_exploration = 0.1;`

## Line 73

````cpp
/// (kinetra::MonteCarloSettings::exploration), against the rewards of NoisyPursuitGame::reward().
````

Before: `inline constexpr double monte_carlo_exploration = 0.1;`

## Line 74

````cpp
/// Measured in step 9 with three pursuers (capture-3): 0.05 to 0.25 capture alike, 0.5 and
````

Before: `inline constexpr double monte_carlo_exploration = 0.1;`

## Line 75

````cpp
/// above later.
````

Before: `inline constexpr double monte_carlo_exploration = 0.1;`

## Line 77

````cpp
/// Rounds a Monte Carlo playout plays greedily from a new position before it evaluates: none,
````

Before: `inline constexpr std::size_t playout_rounds = 0;`

## Line 78

````cpp
/// a new position is evaluated where it stands. The design's two greedy rounds (D1) captured
````

Before: `inline constexpr std::size_t playout_rounds = 0;`

## Line 79

````cpp
/// later in step 9's measurement, since a greedy playout sends every pursuer down the same
````

Before: `inline constexpr std::size_t playout_rounds = 0;`

## Line 80

````cpp
/// shortest route and blurs the moves apart.
````

Before: `inline constexpr std::size_t playout_rounds = 0;`

## Line 83

````cpp
/// The weights of the pursuers' evaluation (kinetra::PursuitWeights): the distances alone. The
````

Before: `inline constexpr kinetra::PursuitWeights pursuit_weights{.territory = 0, .exits = 0, .distance = 8};`

## Line 84

````cpp
/// design's territory and exits (4 and 16, the distance 1) left a pursuer beyond the horizon
````

Before: `inline constexpr kinetra::PursuitWeights pursuit_weights{.territory = 0, .exits = 0, .distance = 8};`

## Line 85

````cpp
/// without a way to tell its moves apart, and lengthened the capture gap; step 11 tunes them.
````

Before: `inline constexpr kinetra::PursuitWeights pursuit_weights{.territory = 0, .exits = 0, .distance = 8};`

## Line 87

````cpp
/// The largest distance in moves a pursuer adds to the evaluation; beyond the window's farthest
````

Before: `inline constexpr std::size_t pursuit_distance_cap = 64;`

## Line 88

````cpp
/// cells, so it never flattens a pursuer's way to the player.
````

Before: `inline constexpr std::size_t pursuit_distance_cap = 64;`

## Line 91

````cpp
/// The rules of the pursuers' game: `speeds` in quarters of the player's (speed_quarters()),
````

Before: `kinetra::PursuitRules pursuit_rules(std::vector<std::uint32_t> speeds, kinetra::PursuitCapture capture);`

## Line 92

````cpp
/// `capture` the sight test, and the evaluation of pursuit_weights and pursuit_distance_cap.
````

Before: `kinetra::PursuitRules pursuit_rules(std::vector<std::uint32_t> speeds, kinetra::PursuitCapture capture);`

## Line 95

````cpp
/// Cells from the player's cell to the edge of the search window: 13 × 13 cells. A position's
````

Before: `inline constexpr int window_reach = 6;`

## Line 96

````cpp
/// evaluation and its moves' order are breadth-first searches over the window, so its size sets
````

Before: `inline constexpr int window_reach = 6;`

## Line 97

````cpp
/// the cost of every node: the design's 25 × 25 cost four times a 13 × 13's per node, and
````

Before: `inline constexpr int window_reach = 6;`

## Line 98

````cpp
/// pursuers farther than six cells pursue as at level 0.
````

Before: `inline constexpr int window_reach = 6;`

## Line 100

````cpp
/// Rounds of the line of best play a member's goal lies ahead, at most (D4).
````

Before: `inline constexpr std::size_t goal_rounds = 3;`

## Line 103

````cpp
/// A pursuer's speed in quarters of the player's, as kinetra::PursuitRules takes it: the ratio of
````

Before: `std::uint32_t speed_quarters(float pursuer_speed, float player_speed);`

## Line 104

````cpp
/// the speeds where their pushes settle under friction, rounded to quarters and kept within
````

Before: `std::uint32_t speed_quarters(float pursuer_speed, float player_speed);`

## Line 105

````cpp
/// 1 and kinetra::pursuit_max_speed. Equal speeds when the player's is not above zero.
````

Before: `std::uint32_t speed_quarters(float pursuer_speed, float player_speed);`

## Line 108

````cpp
/// The free cells of the grid within window_reach of a cell, as the graph the search plays on:
````

Before: `class SearchWindow {`

## Line 109

````cpp
/// linked as plan_route() links them (eight neighbors, a diagonal only where both cells beside
````

Before: `class SearchWindow {`

## Line 110

````cpp
/// it are free), the cells on the window's border the exits to the rest of the maze. A pursuer
````

Before: `class SearchWindow {`

## Line 111

````cpp
/// captures the player when its cell center sees the player's cell center by the grid's own
````

Before: `class SearchWindow {`

## Line 112

````cpp
/// sight test (Grid::is_intersecting_any_cell), the event that ends a pursuit; each pair's
````

Before: `class SearchWindow {`

## Line 113

````cpp
/// answer is computed the first time the search asks and kept while the window lives.
````

Before: `class SearchWindow {`

## Line 114

````cpp
///
````

Before: `class SearchWindow {`

## Line 115

````cpp
/// It borrows the grid, which must outlive it and stay unchanged: matches() tells when the
````

Before: `class SearchWindow {`

## Line 116

````cpp
/// walls or the center moved and a new window is due. Not thread-safe, sight is cached.
````

Before: `class SearchWindow {`

## Line 119

````cpp
/// The window around `center`, a cell of `grid`, clipped to the grid.
````

Before: `SearchWindow(const Grid &grid, math::GridEntry center);`

## Line 122

````cpp
/// Whether this window is the one `grid` gives around `center` now: the same grid, the
````

Before: `bool matches(const Grid &grid, math::GridEntry center) const;`

## Line 123

````cpp
/// same corner and size, and no wall written since (Grid::revision()).
````

Before: `bool matches(const Grid &grid, math::GridEntry center) const;`

## Line 127

````cpp
/// The vertex of grid cell `cell`, or none when it is a wall or outside the window.
````

Before: `std::optional<std::size_t> vertex(math::GridEntry cell) const;`

## Line 129

````cpp
/// The grid cell of `vertex`, which must be below vertex_count().
````

Before: `math::GridEntry cell(std::size_t vertex) const { return cells_.at(vertex); }`

## Line 132

````cpp
/// The vertices on the window's border.
````

Before: `std::span<const std::size_t> exits() const { return exits_; }`

## Line 134

````cpp
/// Whether the center of `a`'s cell sees the center of `b`'s; both below vertex_count().
````

Before: `bool sees(std::size_t a, std::size_t b) const;`

## Line 136

````cpp
/// sees() as the capture test of a kinetra::PursuitGame; valid while this window lives
````

Before: `kinetra::PursuitCapture capture() const;`

## Line 137

````cpp
/// at its address.
````

Before: `kinetra::PursuitCapture capture() const;`

## Line 145

````cpp
/// The vertex of each cell of the window, row by row; -1 for a wall.
````

Before: `std::vector<int> vertex_;`

## Line 150

````cpp
/// Per pair of vertices: 0 not asked yet, 1 in sight, 2 hidden.
````

Before: `mutable std::vector<std::uint8_t> sight_;`

## Line 154

````cpp
/// The most moves of one piece in the pursuit game on cells: staying and eight neighbors.
````

Before: `inline constexpr std::size_t cell_moves = 9;`

## Line 157

````cpp
/// A position of NoisyPursuitGame: the game's position, the noise its line drew so far and
````

Before: `struct NoisyPursuitState {`

## Line 158

````cpp
/// which pursuers made their first move.
````

Before: `struct NoisyPursuitState {`

## Line 162

````cpp
/// Bit i: pursuer i made its first move, which drew its noise.
````

Before: `std::uint8_t moved{};`

## Line 166

````cpp
/// A kinetra::PursuitGame whose value carries noise on each pursuer's first move from the root,
````

Before: `class NoisyPursuitGame {`

## Line 167

````cpp
/// a kinetra::SearchGame and kinetra::DepthCostGame for kinetra::AlphaBetaSearch. Pursuer i's
````

Before: `class NoisyPursuitGame {`

## Line 168

````cpp
/// first move to the k-th of its moves in the fixed order (staying, then its linked vertices
````

Before: `class NoisyPursuitGame {`

## Line 169

````cpp
/// ascending) adds `offsets[i][k]` to every value below it, terminal or evaluated, so the
````

Before: `class NoisyPursuitGame {`

## Line 170

````cpp
/// pursuers choose among the root's joint moves by their values plus the sum of their members'
````

Before: `class NoisyPursuitGame {`

## Line 171

````cpp
/// offsets. The moves, their order, the rounds and the capture are the game's. Borrows the game,
````

Before: `class NoisyPursuitGame {`

## Line 172

````cpp
/// which must outlive it.
````

Before: `class NoisyPursuitGame {`

## Line 173

````cpp
///
````

Before: `class NoisyPursuitGame {`

## Line 174

````cpp
/// It is also a kinetra::PlayoutGame and kinetra::RewardGame for kinetra::MonteCarloSearch: a
````

Before: `class NoisyPursuitGame {`

## Line 175

````cpp
/// playout plays the first move in the game's order, a pursuer's step nearest the evader and the
````

Before: `class NoisyPursuitGame {`

## Line 176

````cpp
/// evader's farthest from the nearest pursuer, the greedy playout of D1; and reward() ranks a
````

Before: `class NoisyPursuitGame {`

## Line 177

````cpp
/// value between the capture and the evaluation's bounds.
````

Before: `class NoisyPursuitGame {`

## Line 183

````cpp
/// The largest offset, by size: the noise of level 1.
````

Before: `static constexpr int most_offset = 8;`

## Line 185

````cpp
/// The moves after which a capture's reward stops growing: a capture this late ranks as
````

Before: `static constexpr std::size_t capture_horizon = 64;`

## Line 186

````cpp
/// the best capture for the evader, still below every position that goes on.
````

Before: `static constexpr std::size_t capture_horizon = 64;`

## Line 188

````cpp
/// The reward of the latest capture; positions that go on rank above it.
````

Before: `static constexpr double capture_reward = 0.1;`

## Line 190

````cpp
/// The reward of an evaluation of zero; the highest, 1, is reached at `reward_scale`.
````

Before: `static constexpr double evaluation_reward = 0.2;`

## Line 193

````cpp
/// `offsets` holds one row per pursuer of `game`, each offset within ±most_offset;
````

Before: `NoisyPursuitGame(const kinetra::PursuitGame &game, std::span<const std::array<int, cell_moves>> offsets,`

## Line 194

````cpp
/// `reward_scale` is the evaluation that reward() maps to 1, such as twice the root's, at
````

Before: `NoisyPursuitGame(const kinetra::PursuitGame &game, std::span<const std::array<int, cell_moves>> offsets,`

## Line 195

````cpp
/// least 1. Throws std::invalid_argument for another number of rows, an offset out of that
````

Before: `NoisyPursuitGame(const kinetra::PursuitGame &game, std::span<const std::array<int, cell_moves>> offsets,`

## Line 196

````cpp
/// range or a scale below 1.
````

Before: `NoisyPursuitGame(const kinetra::PursuitGame &game, std::span<const std::array<int, cell_moves>> offsets,`

## Line 211

````cpp
/// The game it adds the noise to.
````

Before: `const kinetra::PursuitGame &inner() const { return *game_; }`

## Line 213

````cpp
/// The playout's move: the first in the game's order (kinetra::PursuitGame::moves()).
````

Before: `std::size_t playout_move(const State &, const std::vector<Move> &) const { return 0; }`

## Line 215

````cpp
/// A value's reward in [0, 1], non-decreasing, 1 best for the evader: a capture after p
````

Before: `double reward(kinetra::GameValue value) const;`

## Line 216

````cpp
/// moves ranks p / capture_horizon of the way up to capture_reward, an evaluation v at
````

Before: `double reward(kinetra::GameValue value) const;`

## Line 217

````cpp
/// evaluation_reward + (1 − evaluation_reward) × v / reward_scale, both clamped.
````

Before: `double reward(kinetra::GameValue value) const;`

## Line 221

````cpp
/// The most noise one line draws: four pursuers at the largest offset.
````

Before: `static constexpr int most_noise = int(kinetra::pursuit_max_pursuers) * most_offset;`

## Line 227

````cpp
/// One key per noise from -most_noise to most_noise, then one per mask of moved pursuers.
````

Before: `kinetra::ZobristKeys keys_;`

## Line 231

````cpp
/// What one group search found.
````

Before: `struct PursuitPlan {`

## Line 233

````cpp
/// Each pursuer's vertex after min(depth, goal_rounds) rounds of the line of best play, or
````

Before: `std::vector<std::size_t> goals;`

## Line 234

````cpp
/// where the line ends sooner, in the order of the game's pursuers.
````

Before: `std::vector<std::size_t> goals;`

## Line 236

````cpp
/// Each pursuer's vertices along the line up to its goal, its root vertex first.
````

Before: `std::vector<std::vector<std::size_t>> paths;`

## Line 238

````cpp
/// The line of best play from the root: the vertices the movers go to.
````

Before: `std::vector<std::size_t> line;`

## Line 240

````cpp
/// The rounds searched completely by alpha-beta, or the whole rounds of the most visited
````

Before: `std::size_t depth{};`

## Line 241

````cpp
/// line of Monte Carlo tree search; the line's value with the noise (alpha-beta only); and
````

Before: `std::size_t depth{};`

## Line 242

````cpp
/// the positions visited (alpha-beta) or kept in the tree (Monte Carlo).
````

Before: `std::size_t depth{};`

## Line 246

````cpp
/// Whether Monte Carlo tree search found the line.
````

Before: `bool monte_carlo{};`

## Line 250

````cpp
/// The group search of the strength levels, reusable for many searches: it keeps one
````

Before: `class PursuitSearch {`

## Line 251

````cpp
/// kinetra::AlphaBetaSearch, whose transposition table of 2^16 entries is allocated once per
````

Before: `class PursuitSearch {`

## Line 252

````cpp
/// budget, and one kinetra::MonteCarloSearch.
````

Before: `class PursuitSearch {`

## Line 253

````cpp
///
````

Before: `class PursuitSearch {`

## Line 254

````cpp
/// A group smaller than the level's StrengthLevel::monte_carlo_from searches by minimax with
````

Before: `class PursuitSearch {`

## Line 255

````cpp
/// alpha-beta and iterative deepening by whole rounds within the level's budget of nodes; a
````

Before: `class PursuitSearch {`

## Line 256

````cpp
/// larger one by Monte Carlo tree search (UCT) within its budget of iterations, each pursuer's
````

Before: `class PursuitSearch {`

## Line 257

````cpp
/// move a level of the tree, a playout of playout_rounds greedy rounds, the most visited line
````

Before: `class PursuitSearch {`

## Line 258

````cpp
/// its line (D1). Never a clock (D2), and on NoisyPursuitGame: before the group chooses, each
````

Before: `class PursuitSearch {`

## Line 259

````cpp
/// pursuer's first move gets the level's noise, per pursuer and per move the sum of two uniform
````

Before: `class PursuitSearch {`

## Line 260

````cpp
/// integers within half the level's amount (kinetra::uniform_index), drawn from `noise`. So a
````

Before: `class PursuitSearch {`

## Line 261

````cpp
/// joint move's value moves by the sum of its members' draws, and a weaker group sometimes takes
````

Before: `class PursuitSearch {`

## Line 262

````cpp
/// the second-best way without moving erratically (D6). The draws are a fixed number per search:
````

Before: `class PursuitSearch {`

## Line 263

````cpp
/// two per pursuer and move, none at a level without noise; the tree search draws nothing, its
````

Before: `class PursuitSearch {`

## Line 264

````cpp
/// playouts being greedy. Not thread-safe; one object per thread.
````

Before: `class PursuitSearch {`

## Line 267

````cpp
/// Searches `root` of `game` at `level`, drawing the noise from `noise`. A root that has
````

Before: `PursuitPlan search(const kinetra::PursuitGame &game, const kinetra::PursuitState &root,`

## Line 268

````cpp
/// ended gives a plan of depth 0 with the root's pursuers as the goals. Throws
````

Before: `PursuitPlan search(const kinetra::PursuitGame &game, const kinetra::PursuitState &root,`

## Line 269

````cpp
/// std::invalid_argument for a level without a group.
````

Before: `PursuitPlan search(const kinetra::PursuitGame &game, const kinetra::PursuitState &root,`

## Line 283

````cpp
/// The group of one decision tick and what it searched, as the inspector shows it.
````

Before: `struct PursuitGroup {`

## Line 285

````cpp
/// The members' pool slots, nearest to the player first.
````

Before: `std::vector<std::size_t> slots;`

## Line 287

````cpp
/// The player's cell the search saw, a reaction time ago.
````

Before: `math::GridEntry player_cell;`

## Line 289

````cpp
/// The members' goals, legacy pixels of the resident window, in the order of `slots`.
````

Before: `std::vector<kinetra::Vec2> goals;`

## Line 291

````cpp
/// The search's depth in rounds, the positions it visited or kept, and whether it searched
````

Before: `std::size_t depth{};`

## Line 292

````cpp
/// by Monte Carlo tree search (PursuitPlan).
````

Before: `std::size_t depth{};`

## Line 298

````cpp
/// Forms the group of each decision tick and gives its members their pursuit goals (D4).
````

Before: `class PursuitPlanner {`

## Line 299

````cpp
///
````

Before: `class PursuitPlanner {`

## Line 300

````cpp
/// At level 0 it does nothing. Above, each decision tick before the enemies decide: the
````

Before: `class PursuitPlanner {`

## Line 301

````cpp
/// player's cell goes into a ring, and the search sees the one the level's reaction time ago.
````

Before: `class PursuitPlanner {`

## Line 302

````cpp
/// The group is the enemies in Pursue, and in Kamikaze without sight, on a cell of the window
````

Before: `class PursuitPlanner {`

## Line 303

````cpp
/// around that cell, the nearest `group_size` by route distance to it in the window, ties by
````

Before: `class PursuitPlanner {`

## Line 304

````cpp
/// pool slot. The group keeps its last search while the window, the player's cell it sees and
````

Before: `class PursuitPlanner {`

## Line 305

````cpp
/// its members (slots, lifetimes and speeds) are the same and each member still stands on its
````

Before: `class PursuitPlanner {`

## Line 306

````cpp
/// way along that search's line; otherwise it searches again. Each member's Enemy::pursuit_goal
````

Before: `class PursuitPlanner {`

## Line 307

````cpp
/// becomes the center of its goal cell; every other enemy's is cleared, and pursues as today.
````

Before: `class PursuitPlanner {`

## Line 308

````cpp
/// Everything counts in cells and integers, in pool order, and the noise draws from the
````

Before: `class PursuitPlanner {`

## Line 309

````cpp
/// world's own stream for it (Simulation::search_random()), so a run depends only on its seed
````

Before: `class PursuitPlanner {`

## Line 310

````cpp
/// and commands.
````

Before: `class PursuitPlanner {`

## Line 313

````cpp
/// The step of one decision tick on `world`; see the class.
````

Before: `void plan(Simulation &world);`

## Line 315

````cpp
/// Forgets the ring, the window and the last search, and clears every enemy's goal: for a
````

Before: `void forget(Simulation &world);`

## Line 316

````cpp
/// new world and after a respawn.
````

Before: `void forget(Simulation &world);`

## Line 318

````cpp
/// Forgets the window and the last search, and clears every enemy's goal, whose cells move
````

Before: `void shift(Simulation &world);`

## Line 319

````cpp
/// when the window streams; the ring, in the unbounded world's cells, stays.
````

Before: `void shift(Simulation &world);`

## Line 321

````cpp
/// The group of the last decision tick, none when there was none.
````

Before: `const std::optional<PursuitGroup> &group() const { return group_; }`

## Line 323

````cpp
/// The level the planner plays instead of strength_levels[EnemyTuning::strength], or none
````

Before: `void override_level(std::optional<StrengthLevel> level) { override_ = level; }`

## Line 324

````cpp
/// for that one again (Simulation::override_strength_level()). Takes effect at the next
````

Before: `void override_level(std::optional<StrengthLevel> level) { override_ = level; }`

## Line 325

````cpp
/// decision tick; forget() keeps it.
````

Before: `void override_level(std::optional<StrengthLevel> level) { override_ = level; }`

## Line 329

````cpp
/// What a search depended on beside the window, whose change forgets it: equal keys give
````

Before: `struct Key {`

## Line 330

````cpp
/// the same search.
````

Before: `struct Key {`

## Line 332

````cpp
/// The player's vertex the search saw.
````

Before: `std::size_t player{};`

## Line 334

````cpp
/// Per member, by slot: its slot, generation and speed.
````

Before: `std::vector<std::size_t> members;`

## Line 340

````cpp
/// The player's cell the search sees, from the ring.
````

Before: `std::optional<math::GridEntry> seen_cell(const Simulation &world, int reaction) const;`

## Line 343

````cpp
/// The player's cells of the last decision ticks in the unbounded world (the window's cell
````

Before: `std::vector<std::optional<math::GridEntry>> ring_;`

## Line 344

````cpp
/// plus its offset), the newest last; none for a tick it stood outside the grid.
````

Before: `std::vector<std::optional<math::GridEntry>> ring_;`

## Line 347

````cpp
/// One pursuer with the distance uncapped: its evaluation's distance is the route distance
````

Before: `std::optional<kinetra::PursuitGame> ranking_;`

## Line 348

````cpp
/// in the window (kinetra::PursuitEvaluation::distance).
````

Before: `std::optional<kinetra::PursuitGame> ranking_;`

## Line 351

````cpp
/// The last search, what it depended on, and its members' slots in its order.
````

Before: `std::optional<Key> key_;`

## Line 359

````cpp
// namespace dotio
````
