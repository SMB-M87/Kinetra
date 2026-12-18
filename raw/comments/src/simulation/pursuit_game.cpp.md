# Comments of src/simulation/pursuit_game.cpp

Raw material, not published: the comments removed from `src/simulation/pursuit_game.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// Adds `weight × count` to `sum`, or returns false when that would reach `game_value_limit`.
````

Before: `bool add_term(GameValue weight, std::uint64_t count, GameValue &sum) {`

## Line 25

````cpp
/// splitmix64's finalizer: spreads a move count over all 64 bits of the hash.
````

Before: `std::uint64_t mix(std::uint64_t value) {`

## Line 34

````cpp
// One key per piece slot and vertex, and one per step of a cycle of at most four rounds.
````

Before: `return vertex_count * (pursuers + 1) + 4 * (1 + pursuers * pursuit_max_speed / pursuit_equal_speed);`

## Line 50

````cpp
// namespace
````

Before: `PursuitGame::PursuitGame(std::size_t vertex_count, std::span<const DirectedEdge> links,`

## Line 56

````cpp
// Links in both directions, sorted and without repeats or self-links, so the graph and
````

Before: `std::vector<std::pair<std::size_t, std::size_t>> arcs;`

## Line 57

````cpp
// every result depend only on the set of links.
````

Before: `std::vector<std::pair<std::size_t, std::size_t>> arcs;`

## Line 89

````cpp
// Every pair's distance once, so a search's evaluations and move orders run no breadth-first
````

Before: `if (n <= pursuit_table_vertices) {`

## Line 90

````cpp
// search of their own; a distance below pursuit_table_vertices fits in two bytes. The rows
````

Before: `if (n <= pursuit_table_vertices) {`

## Line 91

````cpp
// come from breadth-first searches while table_ is still empty, and move in whole.
````

Before: `if (n <= pursuit_table_vertices) {`

## Line 111

````cpp
/// Checks `rules` against the graph and builds what depends on them: the cycle of moves, the
````

Before: `void PursuitGame::adopt(PursuitRules rules) {`

## Line 112

````cpp
/// strides of the numbered states and the Zobrist keys.
````

Before: `void PursuitGame::adopt(PursuitRules rules) {`

## Line 137

````cpp
// The cycle: the rounds until every pursuer's pattern repeats, 4 / gcd(4, speeds) of them.
````

Before: `movers_.clear();`

## Line 156

````cpp
// An index is the step plus each piece's vertex times its stride: step fastest, then the
````

Before: `strides_.clear();`

## Line 157

````cpp
// evader, then the pursuers in order.
````

Before: `strides_.clear();`

## Line 223

````cpp
// A vertex stays the evader's while it arrives strictly first against every pursuer:
````

Before: `std::vector<std::uint8_t> first(n, 0);`

## Line 224

````cpp
// d_e rounds against d_i / (q_i / 4) rounds, compared as d_e × q_i < 4 × d_i.
````

Before: `std::vector<std::uint8_t> first(n, 0);`

## Line 246

````cpp
// The constructor checked that no evaluation reaches game_value_limit.
````

Before: `result.value = w.territory * static_cast<GameValue>(result.territory) +`

## Line 257

````cpp
// The distances alone: one lookup per pursuer, the same sum evaluation() weighs.
````

Before: `std::size_t distance = 0;`

## Line 270

````cpp
// A pursuer tries the vertices nearest the evader first, the evader those farthest from
````

Before: `std::vector<std::uint32_t> distance;`

## Line 271

````cpp
// its nearest pursuer: the likely best moves first, so alpha-beta prunes more. With the
````

Before: `std::vector<std::uint32_t> distance;`

## Line 272

````cpp
// table, a vertex's distance from the nearest of several pieces is the least of their rows,
````

Before: `std::vector<std::uint32_t> distance;`

## Line 273

````cpp
// as the breadth-first search from all of them gives it.
````

Before: `std::vector<std::uint32_t> distance;`

## Line 321

````cpp
// −(C − p); a capture past C moves stays below every evaluation, which is at least zero.
````

Before: `const auto played = static_cast<std::uint64_t>(state.moves);`

## Line 330

````cpp
// Where the evader moves, pursuers of equal speed are interchangeable: sort their vertices
````

Before: `if (movers_[state.step] == 0)`

## Line 331

````cpp
// within each speed (selection sort over the few pursuers).
````

Before: `if (movers_[state.step] == 0)`

## Line 351

````cpp
// throws when the states do not fit
````

Before: `if (state.step >= movers_.size())`

## Line 384

````cpp
// Links join both ways, so the mover came from a vertex it could now move to.
````

Before: `neighbor_indices(index - state.step + previous, previous, out);`

## Line 388

````cpp
/// Appends `index` with the piece that moves at `step` on its own vertex and on each linked
````

Before: `void PursuitGame::neighbor_indices(std::size_t index, std::size_t step, std::vector<std::size_t> &out) const {`

## Line 389

````cpp
/// vertex.
````

Before: `void PursuitGame::neighbor_indices(std::size_t index, std::size_t step, std::vector<std::size_t> &out) const {`

## Line 408

````cpp
/// Distances in moves from the nearest of `sources`; `unreached` where none leads. A single
````

Before: `void PursuitGame::distances(std::span<const std::size_t> sources, std::vector<std::uint32_t> &out) const {`

## Line 409

````cpp
/// source with the table copies its row; otherwise a breadth-first search.
````

Before: `void PursuitGame::distances(std::span<const std::size_t> sources, std::vector<std::uint32_t> &out) const {`

## Line 442

````cpp
// namespace kinetra
````
