#pragma once

#include <kinetra/simulation/game_search.h>
#include <kinetra/simulation/graph.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <span>
#include <vector>

/// A pursuit game on a graph: pursuers chase an evader from vertex to vertex in rounds, each
/// side at its speed, until a pursuer captures it. A SearchGame for AlphaBetaSearch and, on a
/// bounded graph, a RetrogradeGame for retrograde_analysis(). Everything counts in integers, so
/// the same graph and rules give the same values, moves and hashes on every platform.
namespace kinetra {

/// The most pursuers one PursuitGame holds.
inline constexpr std::size_t pursuit_max_pursuers = 4;
/// A pursuer's speed as fast as the evader's, in quarters of the evader's speed: one move per
/// round.
inline constexpr std::uint32_t pursuit_equal_speed = 4;
/// The fastest pursuer, in quarters of the evader's speed: four moves per round.
inline constexpr std::uint32_t pursuit_max_speed = 16;
/// The most vertices of a PursuitGame that keeps every pair's distance in a table (two bytes
/// per pair, 2 MiB at most), so evaluating and ordering moves read the table instead of
/// running a breadth-first search per piece. A larger graph searches as before.
inline constexpr std::size_t pursuit_table_vertices = 1024;

/// The weights of PursuitGame::evaluate(), in evaluation units per cell, per exit and per move
/// of distance. Not negative, so an evaluation is never below zero and a capture is worth less
/// than every position that goes on.
struct PursuitWeights {
    /// Per cell of the evader's territory.
    GameValue territory = 4;
    /// Per exit in the evader's territory.
    GameValue exits = 16;
    /// Per move of distance from a pursuer to the evader, capped at `PursuitRules::distance_cap`.
    GameValue distance = 1;
};

/// Whether a pursuer on vertex `pursuer` captures the evader on vertex `evader`, such as a
/// sight test between the cells they stand on. Must be deterministic.
using PursuitCapture = std::function<bool(std::size_t pursuer, std::size_t evader)>;

/// The rules of a PursuitGame beside its graph.
struct PursuitRules {
    /// One entry per pursuer, 1 to `pursuit_max_pursuers` of them: its speed in quarters of the
    /// evader's, from 1 to `pursuit_max_speed`. `pursuit_equal_speed` moves once per round, 5
    /// moves five times in four rounds, 2 once in two. Pursuers of equal speed are
    /// interchangeable.
    std::vector<std::uint32_t> pursuer_speeds{pursuit_equal_speed};
    /// The capture test; empty captures when a pursuer stands on the evader's vertex.
    PursuitCapture capture;
    /// The evaluation's weights.
    PursuitWeights weights;
    /// The largest distance, in moves, a pursuer adds to the evaluation; farther or unreachable
    /// pursuers count this much.
    std::size_t distance_cap = 8;
    /// C in a capture's value −(C − p) after p moves, so a sooner capture is worth less. Above
    /// zero and below `game_value_limit`; choose it above the longest line searched, since a
    /// capture after C moves or more is worth −1.
    GameValue capture_value = GameValue{1} << 32;
};

/// A position of a PursuitGame. A copy is independent.
struct PursuitState {
    /// The evader's vertex.
    std::size_t evader{};
    /// The pursuers' vertices, in the order of `PursuitRules::pursuer_speeds`; slots past the
    /// pursuer count are 0.
    std::array<std::size_t, pursuit_max_pursuers> pursuers{};
    /// The position in the cycle of moves (PursuitGame::mover), which holds who moves and the
    /// round's phase.
    std::size_t step{};
    /// Moves played since the start, by both sides; a capture's value depends on it.
    std::size_t moves{};

    bool operator==(const PursuitState &) const = default;
};

/// The parts of PursuitGame::evaluate(), for tests and inspection.
struct PursuitEvaluation {
    /// Vertices the evader reaches strictly before every pursuer, its own included.
    std::size_t territory{};
    /// Exits among them.
    std::size_t exits{};
    /// The pursuers' distances to the evader in moves, each capped at `distance_cap`, summed.
    std::size_t distance{};
    /// The weighted sum, the value evaluate() returns.
    GameValue value{};
};

/// The pursuit game on an undirected graph of vertices `0 .. vertex_count() - 1`.
///
/// **Rounds.** In each round the evader makes one move, then each pursuer in turn, in the order
/// of the rules, makes the moves its speed gives it in that round; a move goes to a linked
/// vertex or stays. A pursuer of speed q quarters makes ⌊(r + 1)q/4⌋ − ⌊rq/4⌋ moves in round r,
/// so its extra or missing moves are spread evenly (Bresenham). The moves of the rounds until
/// the pattern repeats form a cycle of `cycle_length()` steps; a state's `step` is its place
/// in it.
///
/// **Value.** The pursuers minimize, the evader maximizes. The game ends when a pursuer captures
/// the evader, by the rules' test, worth −(C − p) after p moves. A position that goes on is
/// evaluated, in integers, as w_t × territory + w_e × exits + w_d × distance
/// (PursuitEvaluation): the territory is the vertices the evader reaches strictly before every
/// pursuer, by breadth-first distance in rounds, each side at its speed; the exits are the
/// caller's (a window's border cells, say) in that territory. A pursuer lowers the territory by
/// closing an exit or a loop, which a short search cannot see otherwise.
///
/// **Search.** A SearchGame and a DepthCostGame: the move that closes a round costs one step of
/// depth, so iterative deepening goes by whole rounds. Moves come in the order the search
/// tries them: a pursuer's nearest to the evader first, the evader's farthest from the nearest
/// pursuer first, ties by ascending vertex; the evader's and a pursuer's staying is the move to
/// its own vertex. The hash sorts the vertices of pursuers of equal speed where the evader
/// moves, since there they are interchangeable.
///
/// **Retrograde analysis.** A RetrogradeGame with the pursuers as the attacker: states are
/// numbered by `index()`, every placement of the pieces (pursuers not sorted) at every step, so
/// `state_count()` is `cycle_length() × vertex_count()^(pursuers + 1)`; the move count is not
/// part of a numbered state.
///
/// **Cost.** A game of at most `pursuit_table_vertices` vertices builds the distance of every
/// pair of vertices once, a breadth-first search per vertex, when it is constructed, and
/// with_rules() keeps it; then evaluate() costs a lookup per pursuer when the territory's and the exits'
/// weights are zero, and evaluation() a pass over the vertices per piece, and moves() a lookup per move and
/// piece. A larger game runs a breadth-first search over the graph per piece instead. The values, moves and
/// their order are the same either way. Copies are independent; const members are thread-safe if the capture
/// test is.
class PursuitGame {
  public:
    using State = PursuitState;
    /// The vertex the mover goes to; its own vertex to stay.
    using Move = std::size_t;

    /// The game on vertices `0 .. vertex_count - 1` joined by `links`, each joining both ways,
    /// with `exits` marked. Self-links and repeated links change nothing. Throws
    /// std::invalid_argument for no vertices, a link or exit at or past `vertex_count`, a
    /// pursuer count or speed out of range, a negative weight, a capture value out of range and
    /// weights that could carry an evaluation past `game_value_limit`.
    PursuitGame(std::size_t vertex_count, std::span<const DirectedEdge> links,
                std::span<const std::size_t> exits, PursuitRules rules = {});

    /// The same graph and exits under `rules`, without building the distances again: for
    /// searches on one graph whose pieces or speeds change. Throws as the constructor for rules
    /// out of range.
    PursuitGame with_rules(PursuitRules rules) const;

    std::size_t vertex_count() const { return offsets_.size() - 1; }
    std::size_t pursuer_count() const { return speeds_.size(); }
    const PursuitRules &rules() const { return rules_; }
    /// The vertices linked to `vertex`, ascending, without itself. Throws std::invalid_argument
    /// for a vertex out of range.
    std::span<const std::size_t> neighbors(std::size_t vertex) const;
    /// Whether `vertex` is an exit. Throws std::invalid_argument for a vertex out of range.
    bool exit(std::size_t vertex) const;

    /// Steps in the cycle of moves: one per move of each piece over the rounds until the
    /// pattern repeats (one round when every speed is a multiple of four, at most four).
    std::size_t cycle_length() const { return movers_.size(); }
    /// The piece that moves at `step`: 0 for the evader, `i + 1` for pursuer `i`. Throws
    /// std::invalid_argument for a step at or past `cycle_length()`.
    std::size_t mover(std::size_t step) const;
    /// Whether the move at `step` is the last of its round. Throws as mover().
    bool closes_round(std::size_t step) const;

    /// The position at the start of a round, the evader to move, after no moves. Throws
    /// std::invalid_argument for a vertex out of range or a pursuer count other than
    /// pursuer_count().
    State start(std::size_t evader, std::span<const std::size_t> pursuers) const;
    /// Whether a pursuer captures the evader in `state`.
    bool captured(const State &state) const;
    /// The parts of the evaluation of `state`, captured or not.
    PursuitEvaluation evaluation(const State &state) const;

    // SearchGame. A state must come from start(), apply() or state_at(): these do not check it.

    bool maximizing(const State &state) const { return movers_[state.step] == 0; }
    void moves(const State &state, std::vector<Move> &out) const;
    /// Throws std::invalid_argument for a move that is not to the mover's vertex or a linked one.
    State apply(const State &state, Move move) const;
    std::optional<GameValue> terminal_value(const State &state) const;
    /// evaluation()'s value; see the class for its cost.
    GameValue evaluate(const State &state) const;
    std::uint64_t hash(const State &state) const;
    std::size_t depth_cost(const State &state, Move) const { return closes_[state.step] ? 1 : 0; }

    // RetrogradeGame; the pursuers are the attacker.

    /// `cycle_length() × vertex_count()^(pursuer_count() + 1)`. Throws std::overflow_error when
    /// that does not fit in std::size_t.
    std::size_t state_count() const;
    /// The number of `state`, its move count ignored. Throws std::invalid_argument for a vertex
    /// or step out of range, and as state_count().
    std::size_t index(const State &state) const;
    /// The state numbered `index`, after no moves. Throws std::invalid_argument for an index at
    /// or past state_count(), and as state_count().
    State state_at(std::size_t index) const;
    bool attacker_won(std::size_t index) const { return captured(state_at(index)); }
    bool attacker_to_move(std::size_t index) const { return !maximizing(state_at(index)); }
    void successors(std::size_t index, std::vector<std::size_t> &out) const;
    void predecessors(std::size_t index, std::vector<std::size_t> &out) const;

  private:
    static constexpr std::uint32_t unreached = std::numeric_limits<std::uint32_t>::max();
    static constexpr std::uint16_t table_unreached = std::numeric_limits<std::uint16_t>::max();

    void adopt(PursuitRules rules);
    std::size_t &piece(State &state, std::size_t which) const;
    std::size_t piece(const State &state, std::size_t which) const;
    void distances(std::span<const std::size_t> sources, std::vector<std::uint32_t> &out) const;
    /// The distance in moves from `from` to `to` by the table, `unreached` where none leads;
    /// only with a table.
    std::uint32_t table_distance(std::size_t from, std::size_t to) const {
        const std::uint16_t d = table_[from * vertex_count() + to];
        return d == table_unreached ? unreached : d;
    }
    void check_vertex(std::size_t vertex, const char *what) const;
    void neighbor_indices(std::size_t index, std::size_t step, std::vector<std::size_t> &out) const;

    PursuitRules rules_;
    std::vector<std::uint32_t> speeds_;
    std::vector<std::size_t> offsets_;  // CSR: vertex v's neighbors are [offsets_[v], offsets_[v + 1])
    std::vector<std::size_t> adjacent_; // ascending per vertex
    std::vector<std::uint8_t> is_exit_;
    std::vector<std::uint8_t> movers_;       // per step: 0 the evader, i + 1 pursuer i
    std::vector<std::uint8_t> closes_;       // per step: the last move of its round
    std::vector<std::size_t> strides_;       // per piece: its vertex's place value in an index
    std::optional<std::size_t> state_count_; // empty when it overflows
    // Per pair (from, to), row by row: the distance in moves, table_unreached where none leads.
    // Empty above pursuit_table_vertices.
    std::vector<std::uint16_t> table_;
    ZobristKeys keys_;
};
} // namespace kinetra
