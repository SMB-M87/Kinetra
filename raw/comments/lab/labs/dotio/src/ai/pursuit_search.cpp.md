# Comments of labs/dotio/src/ai/pursuit_search.cpp

Raw material, not published: the comments removed from `labs/dotio/src/ai/pursuit_search.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 18

````cpp
/// The first and the last cell of the window around `center`, clipped to the grid.
````

Before: `math::GridEntry first_cell(math::GridEntry center) {`

## Line 27

````cpp
/// The most decision ticks the ring keeps: the slowest reaction, and the tick itself.
````

Before: `constexpr std::size_t ring_size = [] {`

## Line 34

````cpp
// namespace
````

Before: `std::uint32_t speed_quarters(float pursuer_speed, float player_speed) {`

## Line 39

````cpp
// kinetra::PursuitRules counts speeds in whole quarters of the evader's.
````

Before: `const long quarters = std::lround(float(kinetra::pursuit_equal_speed) * pursuer_speed / player_speed);`

## Line 65

````cpp
// Each link once, from the lower vertex: east, then the three neighbors in the next row. A
````

Before: `constexpr std::array<std::pair<int, int>, 4> forward{{{0, 1}, {1, -1}, {1, 0}, {1, 1}}};`

## Line 66

````cpp
// diagonal needs both cells beside it free, as plan_route() asks.
````

Before: `constexpr std::array<std::pair<int, int>, 4> forward{{{0, 1}, {1, -1}, {1, 0}, {1, 1}}};`

## Line 104

````cpp
// The sight test is symmetric.
````

Before: `}`

## Line 140

````cpp
// Its first move: staying is the first of its moves, then its linked vertices ascending.
````

Before: `const std::size_t from = state.inner.pursuers[who - 1];`

## Line 157

````cpp
// A capture is worth -(C - p) plus the line's noise, far below every evaluation, which is at
````

Before: `const kinetra::GameValue capture = game_->rules().capture_value;`

## Line 158

````cpp
// least -most_noise; half of C tells the two apart whatever the noise.
````

Before: `const kinetra::GameValue capture = game_->rules().capture_value;`

## Line 166

````cpp
// The share first, then the step: (1 − r) × e / s could round past 1 where e = s.
````

Before: `const double share = double(evaluation) / double(reward_scale_);`

## Line 180

````cpp
// A fixed number of draws per search, in pursuer and move order, whatever the position.
````

Before: `std::vector<std::array<int, cell_moves>> offsets(game.pursuer_count());`

## Line 201

````cpp
// The rewards rank evaluations up to twice the root's: a playout that closes in ranks
````

Before: `const kinetra::GameValue scale = std::max<kinetra::GameValue>(1, 2 * game.evaluate(root));`

## Line 202

````cpp
// below one that falls behind, whatever the distances' size.
````

Before: `const kinetra::GameValue scale = std::max<kinetra::GameValue>(1, 2 * game.evaluate(root));`

## Line 210

````cpp
// The goal: where the line puts each pursuer after the rounds a member looks ahead, or as
````

Before: `const std::size_t rounds = std::min(std::max<std::size_t>(plan.depth, 1), goal_rounds);`

## Line 211

````cpp
// far as a shorter line reaches; the path: the vertices each stands on on its way there.
````

Before: `const std::size_t rounds = std::min(std::max<std::size_t>(plan.depth, 1), goal_rounds);`

## Line 253

````cpp
// The playouts are greedy (NoisyPursuitGame::playout_move()), so the search draws nothing.
````

Before: `const auto result = tree_->search(game, NoisyPursuitState{.inner = root}, random);`

## Line 259

````cpp
// The whole rounds of the most visited line: how far the tree looked ahead with confidence.
````

Before: `const kinetra::PursuitGame &inner = game.inner();`

## Line 312

````cpp
// The ring: the player's cell of every decision tick, in the unbounded world, so a window
````

Before: `auto &player = world.get_player();`

## Line 313

````cpp
// that streams keeps it.
````

Before: `auto &player = world.get_player();`

## Line 339

````cpp
// The window's graph with its distances, built once per window; each search's game
````

Before: `kinetra::PursuitRules rules;`

## Line 340

````cpp
// takes it with its own rules (kinetra::PursuitGame::with_rules()).
````

Before: `kinetra::PursuitRules rules;`

## Line 347

````cpp
// The candidates: pursuers without sight on a cell of the window that reaches the player's,
````

Before: `struct Candidate {`

## Line 348

````cpp
// by route distance in the window and then by slot.
````

Before: `struct Candidate {`

## Line 375

````cpp
// Each member at the speed where its state's push settles, against the player's.
````

Before: `const auto &tuning = world.enemy_tuning();`

## Line 381

````cpp
// slot, generation, speed
````

Before: `for (const auto &candidate : candidates) {`

## Line 393

````cpp
// The place of `slot` in the last search's order.
````

Before: `const auto planned = [&](std::size_t slot) {`

## Line 398

````cpp
// Members that keep to the last search's line need no new one: searching only when their
````

Before: `const bool on_line =`

## Line 399

````cpp
// cell leaves it, or the player's changes, spares most searches.
````

Before: `const bool on_line =`

## Line 422

````cpp
// A member already in sight of the player's cell has nothing to search: it pursues as
````

Before: `if (plan_.line.empty())`

## Line 423

````cpp
// today, and its sight soon ends the pursuit.
````

Before: `if (plan_.line.empty())`

## Line 433

````cpp
// namespace dotio
````
