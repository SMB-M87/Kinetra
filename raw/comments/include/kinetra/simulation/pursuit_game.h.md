# Comments of include/kinetra/simulation/pursuit_game.h

Raw material, not published: the comments removed from `include/kinetra/simulation/pursuit_game.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// A pursuit game on a graph: pursuers chase an evader from vertex to vertex in rounds, each
````

Before: `namespace kinetra {`

## Line 16

````cpp
/// side at its speed, until a pursuer captures it. A SearchGame for AlphaBetaSearch and, on a
````

Before: `namespace kinetra {`

## Line 17

````cpp
/// bounded graph, a RetrogradeGame for retrograde_analysis(). Everything counts in integers, so
````

Before: `namespace kinetra {`

## Line 18

````cpp
/// the same graph and rules give the same values, moves and hashes on every platform.
````

Before: `namespace kinetra {`

## Line 21

````cpp
/// The most pursuers one PursuitGame holds.
````

Before: `inline constexpr std::size_t pursuit_max_pursuers = 4;`

## Line 23

````cpp
/// A pursuer's speed as fast as the evader's, in quarters of the evader's speed: one move per
````

Before: `inline constexpr std::uint32_t pursuit_equal_speed = 4;`

## Line 24

````cpp
/// round.
````

Before: `inline constexpr std::uint32_t pursuit_equal_speed = 4;`

## Line 26

````cpp
/// The fastest pursuer, in quarters of the evader's speed: four moves per round.
````

Before: `inline constexpr std::uint32_t pursuit_max_speed = 16;`

## Line 28

````cpp
/// The most vertices of a PursuitGame that keeps every pair's distance in a table (two bytes
````

Before: `inline constexpr std::size_t pursuit_table_vertices = 1024;`

## Line 29

````cpp
/// per pair, 2 MiB at most), so evaluating and ordering moves read the table instead of
````

Before: `inline constexpr std::size_t pursuit_table_vertices = 1024;`

## Line 30

````cpp
/// running a breadth-first search per piece. A larger graph searches as before.
````

Before: `inline constexpr std::size_t pursuit_table_vertices = 1024;`

## Line 33

````cpp
/// The weights of PursuitGame::evaluate(), in evaluation units per cell, per exit and per move
````

Before: `struct PursuitWeights {`

## Line 34

````cpp
/// of distance. Not negative, so an evaluation is never below zero and a capture is worth less
````

Before: `struct PursuitWeights {`

## Line 35

````cpp
/// than every position that goes on.
````

Before: `struct PursuitWeights {`

## Line 37

````cpp
/// Per cell of the evader's territory.
````

Before: `GameValue territory = 4;`

## Line 39

````cpp
/// Per exit in the evader's territory.
````

Before: `GameValue exits = 16;`

## Line 41

````cpp
/// Per move of distance from a pursuer to the evader, capped at `PursuitRules::distance_cap`.
````

Before: `GameValue distance = 1;`

## Line 45

````cpp
/// Whether a pursuer on vertex `pursuer` captures the evader on vertex `evader`, such as a
````

Before: `using PursuitCapture = std::function<bool(std::size_t pursuer, std::size_t evader)>;`

## Line 46

````cpp
/// sight test between the cells they stand on. Must be deterministic.
````

Before: `using PursuitCapture = std::function<bool(std::size_t pursuer, std::size_t evader)>;`

## Line 49

````cpp
/// The rules of a PursuitGame beside its graph.
````

Before: `struct PursuitRules {`

## Line 51

````cpp
/// One entry per pursuer, 1 to `pursuit_max_pursuers` of them: its speed in quarters of the
````

Before: `std::vector<std::uint32_t> pursuer_speeds{pursuit_equal_speed};`

## Line 52

````cpp
/// evader's, from 1 to `pursuit_max_speed`. `pursuit_equal_speed` moves once per round, 5
````

Before: `std::vector<std::uint32_t> pursuer_speeds{pursuit_equal_speed};`

## Line 53

````cpp
/// moves five times in four rounds, 2 once in two. Pursuers of equal speed are
````

Before: `std::vector<std::uint32_t> pursuer_speeds{pursuit_equal_speed};`

## Line 54

````cpp
/// interchangeable.
````

Before: `std::vector<std::uint32_t> pursuer_speeds{pursuit_equal_speed};`

## Line 56

````cpp
/// The capture test; empty captures when a pursuer stands on the evader's vertex.
````

Before: `PursuitCapture capture;`

## Line 58

````cpp
/// The evaluation's weights.
````

Before: `PursuitWeights weights;`

## Line 60

````cpp
/// The largest distance, in moves, a pursuer adds to the evaluation; farther or unreachable
````

Before: `std::size_t distance_cap = 8;`

## Line 61

````cpp
/// pursuers count this much.
````

Before: `std::size_t distance_cap = 8;`

## Line 63

````cpp
/// C in a capture's value −(C − p) after p moves, so a sooner capture is worth less. Above
````

Before: `GameValue capture_value = GameValue{1} << 32;`

## Line 64

````cpp
/// zero and below `game_value_limit`; choose it above the longest line searched, since a
````

Before: `GameValue capture_value = GameValue{1} << 32;`

## Line 65

````cpp
/// capture after C moves or more is worth −1.
````

Before: `GameValue capture_value = GameValue{1} << 32;`

## Line 69

````cpp
/// A position of a PursuitGame. A copy is independent.
````

Before: `struct PursuitState {`

## Line 71

````cpp
/// The evader's vertex.
````

Before: `std::size_t evader{};`

## Line 73

````cpp
/// The pursuers' vertices, in the order of `PursuitRules::pursuer_speeds`; slots past the
````

Before: `std::array<std::size_t, pursuit_max_pursuers> pursuers{};`

## Line 74

````cpp
/// pursuer count are 0.
````

Before: `std::array<std::size_t, pursuit_max_pursuers> pursuers{};`

## Line 76

````cpp
/// The position in the cycle of moves (PursuitGame::mover), which holds who moves and the
````

Before: `std::size_t step{};`

## Line 77

````cpp
/// round's phase.
````

Before: `std::size_t step{};`

## Line 79

````cpp
/// Moves played since the start, by both sides; a capture's value depends on it.
````

Before: `std::size_t moves{};`

## Line 85

````cpp
/// The parts of PursuitGame::evaluate(), for tests and inspection.
````

Before: `struct PursuitEvaluation {`

## Line 87

````cpp
/// Vertices the evader reaches strictly before every pursuer, its own included.
````

Before: `std::size_t territory{};`

## Line 89

````cpp
/// Exits among them.
````

Before: `std::size_t exits{};`

## Line 91

````cpp
/// The pursuers' distances to the evader in moves, each capped at `distance_cap`, summed.
````

Before: `std::size_t distance{};`

## Line 93

````cpp
/// The weighted sum, the value evaluate() returns.
````

Before: `GameValue value{};`

## Line 97

````cpp
/// The pursuit game on an undirected graph of vertices `0 .. vertex_count() - 1`.
````

Before: `class PursuitGame {`

## Line 98

````cpp
///
````

Before: `class PursuitGame {`

## Line 99

````cpp
/// **Rounds.** In each round the evader makes one move, then each pursuer in turn, in the order
````

Before: `class PursuitGame {`

## Line 100

````cpp
/// of the rules, makes the moves its speed gives it in that round; a move goes to a linked
````

Before: `class PursuitGame {`

## Line 101

````cpp
/// vertex or stays. A pursuer of speed q quarters makes ⌊(r + 1)q/4⌋ − ⌊rq/4⌋ moves in round r,
````

Before: `class PursuitGame {`

## Line 102

````cpp
/// so its extra or missing moves are spread evenly (Bresenham). The moves of the rounds until
````

Before: `class PursuitGame {`

## Line 103

````cpp
/// the pattern repeats form a cycle of `cycle_length()` steps; a state's `step` is its place
````

Before: `class PursuitGame {`

## Line 104

````cpp
/// in it.
````

Before: `class PursuitGame {`

## Line 105

````cpp
///
````

Before: `class PursuitGame {`

## Line 106

````cpp
/// **Value.** The pursuers minimize, the evader maximizes. The game ends when a pursuer captures
````

Before: `class PursuitGame {`

## Line 107

````cpp
/// the evader, by the rules' test, worth −(C − p) after p moves. A position that goes on is
````

Before: `class PursuitGame {`

## Line 108

````cpp
/// evaluated, in integers, as w_t × territory + w_e × exits + w_d × distance
````

Before: `class PursuitGame {`

## Line 109

````cpp
/// (PursuitEvaluation): the territory is the vertices the evader reaches strictly before every
````

Before: `class PursuitGame {`

## Line 110

````cpp
/// pursuer, by breadth-first distance in rounds, each side at its speed; the exits are the
````

Before: `class PursuitGame {`

## Line 111

````cpp
/// caller's (a window's border cells, say) in that territory. A pursuer lowers the territory by
````

Before: `class PursuitGame {`

## Line 112

````cpp
/// closing an exit or a loop, which a short search cannot see otherwise.
````

Before: `class PursuitGame {`

## Line 113

````cpp
///
````

Before: `class PursuitGame {`

## Line 114

````cpp
/// **Search.** A SearchGame and a DepthCostGame: the move that closes a round costs one step of
````

Before: `class PursuitGame {`

## Line 115

````cpp
/// depth, so iterative deepening goes by whole rounds. Moves come in the order the search
````

Before: `class PursuitGame {`

## Line 116

````cpp
/// tries them: a pursuer's nearest to the evader first, the evader's farthest from the nearest
````

Before: `class PursuitGame {`

## Line 117

````cpp
/// pursuer first, ties by ascending vertex; the evader's and a pursuer's staying is the move to
````

Before: `class PursuitGame {`

## Line 118

````cpp
/// its own vertex. The hash sorts the vertices of pursuers of equal speed where the evader
````

Before: `class PursuitGame {`

## Line 119

````cpp
/// moves, since there they are interchangeable.
````

Before: `class PursuitGame {`

## Line 120

````cpp
///
````

Before: `class PursuitGame {`

## Line 121

````cpp
/// **Retrograde analysis.** A RetrogradeGame with the pursuers as the attacker: states are
````

Before: `class PursuitGame {`

## Line 122

````cpp
/// numbered by `index()`, every placement of the pieces (pursuers not sorted) at every step, so
````

Before: `class PursuitGame {`

## Line 123

````cpp
/// `state_count()` is `cycle_length() × vertex_count()^(pursuers + 1)`; the move count is not
````

Before: `class PursuitGame {`

## Line 124

````cpp
/// part of a numbered state.
````

Before: `class PursuitGame {`

## Line 125

````cpp
///
````

Before: `class PursuitGame {`

## Line 126

````cpp
/// **Cost.** A game of at most `pursuit_table_vertices` vertices builds the distance of every
````

Before: `class PursuitGame {`

## Line 127

````cpp
/// pair of vertices once, a breadth-first search per vertex, when it is constructed, and
````

Before: `class PursuitGame {`

## Line 128

````cpp
/// with_rules() keeps it; then evaluate() costs a lookup per pursuer when the territory's and the exits'
````

Before: `class PursuitGame {`

## Line 129

````cpp
/// weights are zero, and evaluation() a pass over the vertices per piece, and moves() a lookup per move and
````

Before: `class PursuitGame {`

## Line 130

````cpp
/// piece. A larger game runs a breadth-first search over the graph per piece instead. The values, moves and
````

Before: `class PursuitGame {`

## Line 131

````cpp
/// their order are the same either way. Copies are independent; const members are thread-safe if the capture
````

Before: `class PursuitGame {`

## Line 132

````cpp
/// test is.
````

Before: `class PursuitGame {`

## Line 136

````cpp
/// The vertex the mover goes to; its own vertex to stay.
````

Before: `using Move = std::size_t;`

## Line 139

````cpp
/// The game on vertices `0 .. vertex_count - 1` joined by `links`, each joining both ways,
````

Before: `PursuitGame(std::size_t vertex_count, std::span<const DirectedEdge> links,`

## Line 140

````cpp
/// with `exits` marked. Self-links and repeated links change nothing. Throws
````

Before: `PursuitGame(std::size_t vertex_count, std::span<const DirectedEdge> links,`

## Line 141

````cpp
/// std::invalid_argument for no vertices, a link or exit at or past `vertex_count`, a
````

Before: `PursuitGame(std::size_t vertex_count, std::span<const DirectedEdge> links,`

## Line 142

````cpp
/// pursuer count or speed out of range, a negative weight, a capture value out of range and
````

Before: `PursuitGame(std::size_t vertex_count, std::span<const DirectedEdge> links,`

## Line 143

````cpp
/// weights that could carry an evaluation past `game_value_limit`.
````

Before: `PursuitGame(std::size_t vertex_count, std::span<const DirectedEdge> links,`

## Line 147

````cpp
/// The same graph and exits under `rules`, without building the distances again: for
````

Before: `PursuitGame with_rules(PursuitRules rules) const;`

## Line 148

````cpp
/// searches on one graph whose pieces or speeds change. Throws as the constructor for rules
````

Before: `PursuitGame with_rules(PursuitRules rules) const;`

## Line 149

````cpp
/// out of range.
````

Before: `PursuitGame with_rules(PursuitRules rules) const;`

## Line 155

````cpp
/// The vertices linked to `vertex`, ascending, without itself. Throws std::invalid_argument
````

Before: `std::span<const std::size_t> neighbors(std::size_t vertex) const;`

## Line 156

````cpp
/// for a vertex out of range.
````

Before: `std::span<const std::size_t> neighbors(std::size_t vertex) const;`

## Line 158

````cpp
/// Whether `vertex` is an exit. Throws std::invalid_argument for a vertex out of range.
````

Before: `bool exit(std::size_t vertex) const;`

## Line 161

````cpp
/// Steps in the cycle of moves: one per move of each piece over the rounds until the
````

Before: `std::size_t cycle_length() const { return movers_.size(); }`

## Line 162

````cpp
/// pattern repeats (one round when every speed is a multiple of four, at most four).
````

Before: `std::size_t cycle_length() const { return movers_.size(); }`

## Line 164

````cpp
/// The piece that moves at `step`: 0 for the evader, `i + 1` for pursuer `i`. Throws
````

Before: `std::size_t mover(std::size_t step) const;`

## Line 165

````cpp
/// std::invalid_argument for a step at or past `cycle_length()`.
````

Before: `std::size_t mover(std::size_t step) const;`

## Line 167

````cpp
/// Whether the move at `step` is the last of its round. Throws as mover().
````

Before: `bool closes_round(std::size_t step) const;`

## Line 170

````cpp
/// The position at the start of a round, the evader to move, after no moves. Throws
````

Before: `State start(std::size_t evader, std::span<const std::size_t> pursuers) const;`

## Line 171

````cpp
/// std::invalid_argument for a vertex out of range or a pursuer count other than
````

Before: `State start(std::size_t evader, std::span<const std::size_t> pursuers) const;`

## Line 172

````cpp
/// pursuer_count().
````

Before: `State start(std::size_t evader, std::span<const std::size_t> pursuers) const;`

## Line 174

````cpp
/// Whether a pursuer captures the evader in `state`.
````

Before: `bool captured(const State &state) const;`

## Line 176

````cpp
/// The parts of the evaluation of `state`, captured or not.
````

Before: `PursuitEvaluation evaluation(const State &state) const;`

## Line 179

````cpp
// SearchGame. A state must come from start(), apply() or state_at(): these do not check it.
````

Before: `bool maximizing(const State &state) const { return movers_[state.step] == 0; }`

## Line 183

````cpp
/// Throws std::invalid_argument for a move that is not to the mover's vertex or a linked one.
````

Before: `State apply(const State &state, Move move) const;`

## Line 186

````cpp
/// evaluation()'s value; see the class for its cost.
````

Before: `GameValue evaluate(const State &state) const;`

## Line 191

````cpp
// RetrogradeGame; the pursuers are the attacker.
````

Before: `std::size_t state_count() const;`

## Line 193

````cpp
/// `cycle_length() × vertex_count()^(pursuer_count() + 1)`. Throws std::overflow_error when
````

Before: `std::size_t state_count() const;`

## Line 194

````cpp
/// that does not fit in std::size_t.
````

Before: `std::size_t state_count() const;`

## Line 196

````cpp
/// The number of `state`, its move count ignored. Throws std::invalid_argument for a vertex
````

Before: `std::size_t index(const State &state) const;`

## Line 197

````cpp
/// or step out of range, and as state_count().
````

Before: `std::size_t index(const State &state) const;`

## Line 199

````cpp
/// The state numbered `index`, after no moves. Throws std::invalid_argument for an index at
````

Before: `State state_at(std::size_t index) const;`

## Line 200

````cpp
/// or past state_count(), and as state_count().
````

Before: `State state_at(std::size_t index) const;`

## Line 215

````cpp
/// The distance in moves from `from` to `to` by the table, `unreached` where none leads;
````

Before: `std::uint32_t table_distance(std::size_t from, std::size_t to) const {`

## Line 216

````cpp
/// only with a table.
````

Before: `std::uint32_t table_distance(std::size_t from, std::size_t to) const {`

## Line 226

````cpp
// CSR: vertex v's neighbors are [offsets_[v], offsets_[v + 1])
````

Before: `std::vector<std::size_t> adjacent_;`

## Line 227

````cpp
// ascending per vertex
````

Before: `std::vector<std::uint8_t> is_exit_;`

## Line 229

````cpp
// per step: 0 the evader, i + 1 pursuer i
````

Before: `std::vector<std::uint8_t> closes_;`

## Line 230

````cpp
// per step: the last move of its round
````

Before: `std::vector<std::size_t> strides_;`

## Line 231

````cpp
// per piece: its vertex's place value in an index
````

Before: `std::optional<std::size_t> state_count_;`

## Line 232

````cpp
// empty when it overflows
````

Before: `std::vector<std::uint16_t> table_;`

## Line 233

````cpp
// Per pair (from, to), row by row: the distance in moves, table_unreached where none leads.
````

Before: `std::vector<std::uint16_t> table_;`

## Line 234

````cpp
// Empty above pursuit_table_vertices.
````

Before: `std::vector<std::uint16_t> table_;`

## Line 238

````cpp
// namespace kinetra
````
