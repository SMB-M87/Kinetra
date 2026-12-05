// Contract tests for AlphaBetaSearch and ZobristKeys: values, best moves and lines equal to
// plain minimax on seeded random trees and on random graphs with transpositions and rounds,
// the known values of Nim and tic-tac-toe, the same result twice, a node budget that stops at
// the last complete depth, and invalid input.
#include <kinetra/simulation/game_search.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <set>
#include <stdexcept>
#include <vector>

using namespace kinetra;

namespace {
constexpr std::uint64_t unlimited = std::numeric_limits<std::uint64_t>::max();

/// A game on an explicit graph of positions: a position is a vertex, a move the vertex it
/// leads to. A vertex without successors has ended with its `value`; others are estimated as
/// `estimate`. Each side is drawn per vertex, so one side may move several times in a row.
/// Vertices only lead to higher vertices, so every line ends.
struct GraphGame {
    struct Vertex {
        std::vector<std::size_t> next;
        std::vector<std::size_t> costs; // depth cost of each move, aligned with `next`
        bool maximizing{};
        GameValue value{};
        GameValue estimate{};
    };
    using State = std::size_t;
    using Move = std::size_t;

    std::vector<Vertex> vertices;
    ZobristKeys keys{0};

    bool maximizing(State s) const { return vertices[s].maximizing; }
    void moves(State s, std::vector<Move> &out) const {
        out.insert(out.end(), vertices[s].next.begin(), vertices[s].next.end());
    }
    State apply(State, Move m) const { return m; }
    std::optional<GameValue> terminal_value(State s) const {
        return vertices[s].next.empty() ? std::optional<GameValue>(vertices[s].value) : std::nullopt;
    }
    GameValue evaluate(State s) const { return vertices[s].estimate; }
    std::uint64_t hash(State s) const { return keys[s]; }
};

/// The same graph where moves cost 0 or 1 steps of depth, as rounds of several moves do.
struct RoundGraphGame : GraphGame {
    std::size_t depth_cost(State s, Move m) const {
        const auto &v = vertices[s];
        return v.costs[static_cast<std::size_t>(std::find(v.next.begin(), v.next.end(), m) - v.next.begin())];
    }
};

/// Values from a small range, so many moves tie.
GameValue small_value(std::mt19937 &random) {
    return static_cast<GameValue>(random() % 11) - 5;
}

GraphGame::Vertex random_vertex(std::mt19937 &random) {
    GraphGame::Vertex v;
    v.maximizing = random() % 2 == 0;
    v.value = small_value(random);
    v.estimate = small_value(random);
    return v;
}

/// A tree of up to `levels` levels below the root, 1 to 4 moves per position, some ending
/// early: no position is reached twice.
GraphGame random_tree(std::mt19937 &random, std::size_t levels) {
    GraphGame game;
    game.vertices.push_back(random_vertex(random));
    std::vector<std::size_t> frontier{0};
    for (std::size_t level = 0; level < levels; ++level) {
        std::vector<std::size_t> next;
        for (std::size_t parent : frontier) {
            if (level > 0 && random() % 6 == 0)
                continue; // ends here
            const std::size_t children = 1 + random() % 4;
            for (std::size_t c = 0; c < children; ++c) {
                game.vertices[parent].next.push_back(game.vertices.size());
                game.vertices[parent].costs.push_back(1);
                next.push_back(game.vertices.size());
                game.vertices.push_back(random_vertex(random));
            }
        }
        frontier = next;
    }
    game.keys = ZobristKeys(game.vertices.size());
    return game;
}

/// A graph on `n` vertices where each leads to up to four higher ones: many positions are
/// reached along several lines of different lengths. Moves cost 1, or 0 with `rounds`.
RoundGraphGame random_dag(std::mt19937 &random, std::size_t n, bool rounds) {
    RoundGraphGame game;
    for (std::size_t i = 0; i < n; ++i)
        game.vertices.push_back(random_vertex(random));
    for (std::size_t i = 0; i + 1 < n; ++i) {
        const std::size_t count = i + 6 >= n ? random() % 2 : 1 + random() % 4;
        for (std::size_t c = 0; c < count; ++c) {
            const std::size_t to = i + 1 + random() % std::min<std::size_t>(n - i - 1, 6);
            if (std::find(game.vertices[i].next.begin(), game.vertices[i].next.end(), to) !=
                game.vertices[i].next.end())
                continue;
            game.vertices[i].next.push_back(to);
            game.vertices[i].costs.push_back(rounds ? random() % 2 : 1);
        }
    }
    game.keys = ZobristKeys(n);
    return game;
}

template <class Move> struct Line {
    GameValue value{};
    std::vector<Move> moves;
};

template <class Game>
std::size_t reference_cost(const Game &game, const typename Game::State &s, const typename Game::Move &m) {
    if constexpr (DepthCostGame<Game>)
        return game.depth_cost(s, m);
    else
        return 1;
}

/// Plain minimax to `depth`, keeping the first best move in the game's order.
template <class Game>
Line<typename Game::Move> minimax(const Game &game, const typename Game::State &state, std::size_t depth) {
    if (const auto end = game.terminal_value(state))
        return {*end, {}};
    if (depth == 0)
        return {game.evaluate(state), {}};
    std::vector<typename Game::Move> moves;
    game.moves(state, moves);
    const bool maximizing = game.maximizing(state);
    Line<typename Game::Move> best;
    bool first = true;
    for (const auto &move : moves) {
        const std::size_t remaining = depth - std::min(depth, reference_cost(game, state, move));
        Line<typename Game::Move> child = minimax(game, game.apply(state, move), remaining);
        if (first || (maximizing ? child.value > best.value : child.value < best.value)) {
            first = false;
            best.value = child.value;
            best.moves.assign(1, move);
            best.moves.insert(best.moves.end(), child.moves.begin(), child.moves.end());
        }
    }
    return best;
}

AlphaBetaSettings to_depth(std::size_t depth, unsigned table_bits = 16) {
    return AlphaBetaSettings{depth, unlimited, table_bits};
}

template <class Move> bool same(const AlphaBetaResult<Move> &a, const AlphaBetaResult<Move> &b) {
    return a.value == b.value && a.principal_variation == b.principal_variation && a.depth == b.depth &&
           a.solved == b.solved && a.nodes == b.nodes;
}

/// Nim with three heaps under normal play: who takes the last object wins. The maximizer wins
/// with +1, the minimizer with -1. A move takes `take` objects from heap `heap`.
struct Nim {
    struct State {
        std::array<int, 3> heaps{};
        bool maximizer_to_move = true;
    };
    struct Move {
        int heap;
        int take;
        bool operator==(const Move &) const = default;
    };
    static constexpr std::size_t heap_sizes = 9; // a heap holds 0 to 8 objects
    ZobristKeys keys{3 * heap_sizes + 1};

    bool maximizing(const State &s) const { return s.maximizer_to_move; }
    void moves(const State &s, std::vector<Move> &out) const {
        for (int h = 0; h < 3; ++h)
            for (int t = 1; t <= s.heaps[static_cast<std::size_t>(h)]; ++t)
                out.push_back({h, t});
    }
    State apply(State s, const Move &m) const {
        s.heaps[static_cast<std::size_t>(m.heap)] -= m.take;
        s.maximizer_to_move = !s.maximizer_to_move;
        return s;
    }
    std::optional<GameValue> terminal_value(const State &s) const {
        if (s.heaps[0] + s.heaps[1] + s.heaps[2] != 0)
            return std::nullopt;
        return s.maximizer_to_move ? -1 : 1; // the side to move has nothing left to take
    }
    GameValue evaluate(const State &) const { return 0; }
    std::uint64_t hash(const State &s) const {
        std::uint64_t h = s.maximizer_to_move ? keys[3 * heap_sizes] : 0;
        for (std::size_t i = 0; i < 3; ++i)
            h ^= keys[i * heap_sizes + static_cast<std::size_t>(s.heaps[i])];
        return h;
    }
};

/// Tic-tac-toe: X maximizes, a win is worth +1 to X and -1 to O, a draw 0. Cells 0 to 8 row
/// by row; a move is the cell taken.
struct TicTacToe {
    struct State {
        std::array<char, 9> cells{' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '};
        bool x_to_move = true;
    };
    using Move = int;
    ZobristKeys keys{2 * 9 + 1};

    bool maximizing(const State &s) const { return s.x_to_move; }
    void moves(const State &s, std::vector<Move> &out) const {
        for (int c = 0; c < 9; ++c)
            if (s.cells[static_cast<std::size_t>(c)] == ' ')
                out.push_back(c);
    }
    State apply(State s, Move m) const {
        s.cells[static_cast<std::size_t>(m)] = s.x_to_move ? 'X' : 'O';
        s.x_to_move = !s.x_to_move;
        return s;
    }
    std::optional<GameValue> terminal_value(const State &s) const {
        static constexpr int lines[8][3] = {{0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6},
                                            {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}};
        for (const auto &l : lines) {
            const char a = s.cells[static_cast<std::size_t>(l[0])];
            if (a != ' ' && a == s.cells[static_cast<std::size_t>(l[1])] &&
                a == s.cells[static_cast<std::size_t>(l[2])])
                return a == 'X' ? 1 : -1;
        }
        if (std::find(s.cells.begin(), s.cells.end(), ' ') == s.cells.end())
            return 0;
        return std::nullopt;
    }
    GameValue evaluate(const State &) const { return 0; }
    std::uint64_t hash(const State &s) const {
        std::uint64_t h = s.x_to_move ? keys[18] : 0;
        for (std::size_t c = 0; c < 9; ++c)
            if (s.cells[c] != ' ')
                h ^= keys[2 * c + (s.cells[c] == 'X' ? 0 : 1)];
        return h;
    }
};

TicTacToe::State board(const char *cells, bool x_to_move) {
    TicTacToe::State s;
    std::copy(cells, cells + 9, s.cells.begin());
    s.x_to_move = x_to_move;
    return s;
}
} // namespace

TEST_CASE("alpha-beta equals plain minimax in value and line on random trees") {
    std::mt19937 random(20261205);
    int compared = 0;
    for (int trial = 0; trial < 300; ++trial) {
        const GraphGame game = random_tree(random, 2 + random() % 6);
        for (std::size_t depth = 1; depth <= 7; ++depth) {
            const auto expected = minimax(game, std::size_t{0}, depth);
            const auto result = alpha_beta_search(game, std::size_t{0}, to_depth(depth));
            CHECK(result.value == expected.value);
            CHECK(result.principal_variation == expected.moves);
            CHECK((result.depth == depth || (result.solved && result.depth < depth)));
            ++compared;
        }
    }
    CHECK(compared == 2100);
}

TEST_CASE("alpha-beta equals plain minimax with transpositions and rounds") {
    std::mt19937 random(4242);
    for (int trial = 0; trial < 200; ++trial) {
        const bool rounds = trial % 2 == 1;
        const RoundGraphGame game = random_dag(random, 10 + random() % 30, rounds);
        for (std::size_t depth = 1; depth <= 6; ++depth) {
            const auto expected = minimax(game, std::size_t{0}, depth);
            const auto result = alpha_beta_search(game, std::size_t{0}, to_depth(depth));
            CHECK(result.value == expected.value);
            CHECK(result.principal_variation == expected.moves);

            // A table of two entries keeps replacing results: the value and the move stay,
            // the line may end early but never leaves the best line.
            const auto crowded = alpha_beta_search(game, std::size_t{0}, to_depth(depth, 1));
            CHECK(crowded.value == expected.value);
            REQUIRE_FALSE(crowded.principal_variation.empty());
            CHECK(crowded.principal_variation.front() == expected.moves.front());
            CHECK(crowded.principal_variation.size() <= expected.moves.size());
            CHECK(std::equal(crowded.principal_variation.begin(), crowded.principal_variation.end(),
                             expected.moves.begin()));
        }
    }
}

TEST_CASE("depth counts what depth_cost counts") {
    // Rounds of two moves: the first costs nothing, the second closes the round.
    struct Rounds {
        using State = int; // moves made
        using Move = int;
        bool maximizing(State s) const { return s % 2 == 0; }
        void moves(State, std::vector<Move> &out) const { out.insert(out.end(), {0, 1}); }
        State apply(State s, Move) const { return s + 1; }
        std::optional<GameValue> terminal_value(State s) const {
            return s == 20 ? std::optional<GameValue>(0) : std::nullopt;
        }
        GameValue evaluate(State s) const { return s; }
        std::uint64_t hash(State s) const { return ZobristKeys(21)[static_cast<std::size_t>(s)]; }
        std::size_t depth_cost(State s, Move) const { return s % 2 == 1 ? 1 : 0; }
    };
    const auto result = alpha_beta_search(Rounds{}, 0, to_depth(3));
    CHECK(result.depth == 3);
    CHECK(result.principal_variation.size() == 6);
    CHECK(result.value == 6);
}

TEST_CASE("Nim's values follow the exclusive or of its heaps") {
    const Nim nim;
    for (int a = 0; a <= 3; ++a)
        for (int b = 0; b <= 4; ++b)
            for (int c = 0; c <= 5; ++c) {
                CAPTURE(a);
                CAPTURE(b);
                CAPTURE(c);
                const Nim::State root{{a, b, c}, true};
                const auto result = alpha_beta_search(nim, root, to_depth(64));
                CHECK(result.solved);
                if (a + b + c == 0)
                    CHECK(result.value == -1);
                else
                    CHECK(result.value == ((a ^ b ^ c) != 0 ? 1 : -1));
            }
    // From heaps 1, 2 and 4 the only winning move takes one from the third heap.
    const auto win = alpha_beta_search(nim, Nim::State{{1, 2, 4}, true}, to_depth(64));
    REQUIRE_FALSE(win.principal_variation.empty());
    CHECK(win.principal_variation.front() == Nim::Move{2, 1});
    // The minimizer to move in a won position for it.
    CHECK(alpha_beta_search(nim, Nim::State{{1, 2, 4}, false}, to_depth(64)).value == -1);
}

TEST_CASE("tic-tac-toe is a draw, and its known wins are found") {
    const TicTacToe game;
    const auto empty = alpha_beta_search(game, TicTacToe::State{}, to_depth(9));
    CHECK(empty.value == 0);
    CHECK(empty.solved);
    // Plain minimax visits all 549,946 positions of the game tree; pruning and the table cut
    // that to some nine thousand over all nine iterations.
    CHECK(empty.nodes < 20000);
    // Every first move draws, so the tie goes to the first cell.
    REQUIRE_FALSE(empty.principal_variation.empty());
    CHECK(empty.principal_variation.front() == 0);

    // X wins at once by completing the top row.
    const auto at_once = alpha_beta_search(game, board("XX OO    ", true), to_depth(9));
    CHECK(at_once.value == 1);
    REQUIRE_FALSE(at_once.principal_variation.empty());
    CHECK(at_once.principal_variation.front() == 2);
    // Against opposite corners O must take an edge to draw; the first edge in order is cell 1.
    const auto edge = alpha_beta_search(game, board("X   O   X", false), to_depth(9));
    CHECK(edge.value == 0);
    REQUIRE_FALSE(edge.principal_variation.empty());
    CHECK(edge.principal_variation.front() == 1);
    // A corner there loses for O.
    CHECK(alpha_beta_search(game, board("X O O   X", true), to_depth(9)).value == 1);
    // A corner answered on an adjacent edge loses for O.
    CHECK(alpha_beta_search(game, board("XO       ", true), to_depth(9)).value == 1);
    // A corner answered in the center draws.
    CHECK(alpha_beta_search(game, board("X   O    ", true), to_depth(9)).value == 0);
}

TEST_CASE("the same search gives the same result twice") {
    std::mt19937 random(77);
    const RoundGraphGame game = random_dag(random, 60, true);
    const TicTacToe tic;
    for (const std::uint64_t budget : {std::uint64_t{50}, std::uint64_t{400}, unlimited}) {
        const AlphaBetaSettings settings{12, budget, 6};
        AlphaBetaSearch<RoundGraphGame> search(settings);
        const auto first = search.search(game, 0);
        CHECK(same(first, search.search(game, 0)));                            // the same object again
        CHECK(same(first, alpha_beta_search(game, std::size_t{0}, settings))); // a fresh one
        AlphaBetaSearch<TicTacToe> tic_search(settings);
        const auto tic_first = tic_search.search(tic, TicTacToe::State{});
        CHECK(same(tic_first, tic_search.search(tic, TicTacToe::State{})));
        CHECK(same(tic_first, alpha_beta_search(tic, TicTacToe::State{}, settings)));
    }
}

TEST_CASE("a node budget stops at the last complete depth") {
    std::mt19937 random(9);
    int checked = 0;
    for (int trial = 0; trial < 40; ++trial) {
        const GraphGame game = random_tree(random, 7);
        // Nodes of every depth from unlimited searches that stop there.
        std::vector<AlphaBetaResult<std::size_t>> to;
        for (std::size_t depth = 1; depth <= 7; ++depth) {
            to.push_back(alpha_beta_search(game, std::size_t{0}, to_depth(depth)));
            if (to.back().solved)
                break;
        }
        for (std::size_t d = 1; d < to.size(); ++d) {
            const auto &complete = to[d - 1];
            // A budget that covers depth d exactly, and one a node short of depth d + 1.
            for (const std::uint64_t budget : {complete.nodes, to[d].nodes - 1}) {
                const auto result = alpha_beta_search(game, std::size_t{0}, AlphaBetaSettings{7, budget, 16});
                CHECK(result.depth == d);
                CHECK(result.value == complete.value);
                CHECK(result.principal_variation == complete.principal_variation);
                CHECK(result.nodes == budget);
                ++checked;
            }
        }
        // No budget at all still completes the first depth.
        const auto least = alpha_beta_search(game, std::size_t{0}, AlphaBetaSettings{7, 0, 16});
        CHECK(least.depth == 1);
        CHECK(least.value == to[0].value);
        CHECK(least.principal_variation == to[0].principal_variation);
    }
    CHECK(checked > 100);
}

TEST_CASE("a root that has ended has no moves and is solved") {
    const TicTacToe game;
    const auto result = alpha_beta_search(game, board("XXXOO    ", false), to_depth(9));
    CHECK(result.value == 1);
    CHECK(result.depth == 0);
    CHECK(result.solved);
    CHECK(result.principal_variation.empty());
}

TEST_CASE("invalid settings and games are rejected") {
    CHECK_THROWS_AS(AlphaBetaSearch<TicTacToe>(AlphaBetaSettings{0, 100, 16}), std::invalid_argument);
    CHECK_THROWS_AS(AlphaBetaSearch<TicTacToe>(AlphaBetaSettings{9, 100, 25}), std::invalid_argument);
    CHECK_NOTHROW(AlphaBetaSearch<TicTacToe>(AlphaBetaSettings{9, 100, 0}));

    GraphGame stuck;
    stuck.vertices.resize(2);
    stuck.vertices[0].next = {1};
    stuck.vertices[0].costs = {1};
    stuck.keys = ZobristKeys(2);
    // Vertex 1 has no moves; once it claims to go on, the search cannot continue.
    struct GoesOn : GraphGame {
        std::optional<GameValue> terminal_value(State) const { return std::nullopt; }
    };
    GoesOn goes_on;
    static_cast<GraphGame &>(goes_on) = stuck;
    CHECK_THROWS_AS(alpha_beta_search(goes_on, std::size_t{0}, to_depth(2)), std::invalid_argument);

    stuck.vertices[1].value = game_value_limit;
    CHECK_THROWS_AS(alpha_beta_search(stuck, std::size_t{0}, to_depth(2)), std::invalid_argument);
    stuck.vertices[1].value = -game_value_limit + 1;
    CHECK(alpha_beta_search(stuck, std::size_t{0}, to_depth(2)).value == -game_value_limit + 1);
}

TEST_CASE("Zobrist keys are fixed by their seed") {
    const ZobristKeys keys(4096);
    std::set<std::uint64_t> distinct;
    for (std::size_t i = 0; i < keys.size(); ++i)
        distinct.insert(keys[i]);
    CHECK(distinct.size() == 4096);
    const ZobristKeys fewer(4);
    for (std::size_t i = 0; i < fewer.size(); ++i)
        CHECK(fewer[i] == keys[i]);
    CHECK(ZobristKeys(1, 1)[0] != keys[0]);
    // std::mt19937_64's sequence is fixed by the standard: its 10000th draw from the default
    // seed is 9981545732273789042.
    const ZobristKeys standard(10000, std::mt19937_64::default_seed);
    CHECK(standard[9999] == 9981545732273789042ULL);
    CHECK_THROWS_AS(keys[4096], std::out_of_range);
}
