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

struct GraphGame {
    struct Vertex {
        std::vector<std::size_t> next;
        std::vector<std::size_t> costs;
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

struct RoundGraphGame : GraphGame {
    std::size_t depth_cost(State s, Move m) const {
        const auto &v = vertices[s];
        return v.costs[static_cast<std::size_t>(std::find(v.next.begin(), v.next.end(), m) - v.next.begin())];
    }
};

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

GraphGame random_tree(std::mt19937 &random, std::size_t levels) {
    GraphGame game;
    game.vertices.push_back(random_vertex(random));
    std::vector<std::size_t> frontier{0};
    for (std::size_t level = 0; level < levels; ++level) {
        std::vector<std::size_t> next;
        for (std::size_t parent : frontier) {
            if (level > 0 && random() % 6 == 0)
                continue;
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
           a.solved == b.solved && a.nodes == b.nodes && a.cut_branches == b.cut_branches &&
           a.table_hits == b.table_hits;
}

template <class Move> bool same_root_values(const AlphaBetaResult<Move> &a, const AlphaBetaResult<Move> &b) {
    return std::equal(a.root_values.begin(), a.root_values.end(), b.root_values.begin(), b.root_values.end(),
                      [](const RootValue<Move> &x, const RootValue<Move> &y) {
                          return x.move == y.move && x.value == y.value;
                      });
}

template <class Move> bool same_in_full(const AlphaBetaResult<Move> &a, const AlphaBetaResult<Move> &b) {
    return same(a, b) && same_root_values(a, b);
}

std::vector<AlphaBetaSettings> every_way(std::size_t max_depth, std::uint64_t node_budget) {
    std::vector<AlphaBetaSettings> ways;
    for (const bool prune : {true, false})
        for (const bool root_values : {false, true})
            ways.push_back(AlphaBetaSettings{max_depth, node_budget, 6, prune, root_values});
    return ways;
}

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
    static constexpr std::size_t heap_sizes = 9;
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
        return s.maximizer_to_move ? -1 : 1;
    }
    GameValue evaluate(const State &) const { return 0; }
    std::uint64_t hash(const State &s) const {
        std::uint64_t h = s.maximizer_to_move ? keys[3 * heap_sizes] : 0;
        for (std::size_t i = 0; i < 3; ++i)
            h ^= keys[i * heap_sizes + static_cast<std::size_t>(s.heaps[i])];
        return h;
    }
};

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

struct RankedGraphGame : RoundGraphGame {
    std::vector<std::int64_t> ranks;
    std::int64_t move_rank(State, Move m) const { return ranks[m]; }
};

struct RankedTicTacToe : TicTacToe {
    std::int64_t move_rank(const State &, Move m) const { return m == 4 ? 2 : m % 2 == 0 ? 1 : 0; }
};

static_assert(!RankedGame<RoundGraphGame> && !RankedGame<TicTacToe>);
static_assert(RankedGame<RankedGraphGame> && RankedGame<RankedTicTacToe>);

template <class Game>
concept StartsOnTemporary =
    requires(AlphaBetaSearch<Game> &search, const typename Game::State &root) { search.start(Game{}, root); };
static_assert(!StartsOnTemporary<TicTacToe>);

template <class Game>
void check_root_values(const Game &game, const typename Game::State &root,
                       const AlphaBetaResult<typename Game::Move> &result) {
    std::vector<typename Game::Move> moves;
    game.moves(root, moves);
    REQUIRE(result.root_values.size() == moves.size());
    for (std::size_t i = 0; i < moves.size(); ++i) {
        const std::size_t cost = reference_cost(game, root, moves[i]);
        const std::size_t remaining = result.depth - std::min(result.depth, cost);
        CHECK(result.root_values[i].move == moves[i]);
        CHECK(result.root_values[i].value == minimax(game, game.apply(root, moves[i]), remaining).value);
    }
}

struct TracedGame : GraphGame {
    struct Step {
        State from;
        Move move;
        bool operator==(const Step &) const = default;
    };
    std::vector<std::int64_t> ranks;
    mutable std::vector<Step> steps;
    mutable std::uint64_t listed = 0;

    void moves(State s, std::vector<Move> &out) const {
        GraphGame::moves(s, out);
        listed += vertices[s].next.size();
    }
    State apply(State s, Move m) const {
        steps.push_back({s, m});
        return m;
    }
    std::int64_t move_rank(State, Move m) const { return ranks[m]; }
    std::vector<Move> tried_from(State s) const {
        std::vector<Move> tried;
        for (const Step &step : steps)
            if (step.from == s)
                tried.push_back(step.move);
        return tried;
    }
};

RankedGraphGame random_ranked_dag(std::mt19937 &random, std::size_t n, bool rounds) {
    RankedGraphGame game;
    static_cast<RoundGraphGame &>(game) = random_dag(random, n, rounds);
    for (std::size_t i = 0; i < n; ++i)
        game.ranks.push_back(small_value(random));
    return game;
}

struct WatchedGame : RankedGraphGame {
    struct Failure {};
    mutable std::uint64_t looks = 0;
    std::uint64_t failing_look = 0;

    std::optional<GameValue> terminal_value(State s) const {
        if (++looks == failing_look)
            throw Failure{};
        return RankedGraphGame::terminal_value(s);
    }
};

WatchedGame random_watched_dag(std::mt19937 &random, std::size_t n, bool rounds) {
    WatchedGame game;
    static_cast<RankedGraphGame &>(game) = random_ranked_dag(random, n, rounds);
    return game;
}

template <class Move> bool same_answer(const AlphaBetaResult<Move> &a, const AlphaBetaResult<Move> &b) {
    return a.value == b.value && a.principal_variation == b.principal_variation && a.depth == b.depth &&
           a.solved == b.solved && same_root_values(a, b);
}

struct CopyLimitedGame {
    struct Failure {};
    struct Move {
        std::size_t to;
        std::uint64_t *copies_left;

        Move(std::size_t target, std::uint64_t *left) : to(target), copies_left(left) {}
        Move(const Move &other) : to(other.to), copies_left(other.copies_left) { count(); }
        Move &operator=(const Move &other) {
            to = other.to;
            copies_left = other.copies_left;
            count();
            return *this;
        }
        ~Move() = default;
        bool operator==(const Move &other) const { return to == other.to; }
        void count() const {
            if (*copies_left > 0 && --*copies_left == 0)
                throw Failure{};
        }
    };
    using State = std::size_t;

    GraphGame graph;
    mutable std::uint64_t copies_left = 0;

    bool maximizing(State s) const { return graph.maximizing(s); }
    void moves(State s, std::vector<Move> &out) const {
        for (const std::size_t to : graph.vertices[s].next)
            out.emplace_back(to, &copies_left);
    }
    State apply(State, const Move &move) const { return move.to; }
    std::optional<GameValue> terminal_value(State s) const { return graph.terminal_value(s); }
    GameValue evaluate(State s) const { return graph.evaluate(s); }
    std::uint64_t hash(State s) const { return graph.hash(s); }
};

struct FragileStateGame {
    struct Failure {};
    struct State {
        std::size_t at;
        const bool *failing;

        State(std::size_t vertex, const bool *fails) : at(vertex), failing(fails) {}
        State(const State &other) : at(other.at), failing(other.failing) {
            if (*failing)
                throw Failure{};
        }
        State &operator=(const State &) = default;
        ~State() = default;
    };
    using Move = std::size_t;

    GraphGame graph;

    bool maximizing(const State &s) const { return graph.maximizing(s.at); }
    void moves(const State &s, std::vector<Move> &out) const { graph.moves(s.at, out); }
    State apply(const State &s, Move m) const { return State(m, s.failing); }
    std::optional<GameValue> terminal_value(const State &s) const { return graph.terminal_value(s.at); }
    GameValue evaluate(const State &s) const { return graph.evaluate(s.at); }
    std::uint64_t hash(const State &s) const { return graph.hash(s.at); }
};

struct HistoryGame {
    using Move = int;
    using State = std::vector<Move>;

    bool maximizing(const State &s) const { return s.size() % 2 == 0; }
    void moves(const State &, std::vector<Move> &out) const { out.insert(out.end(), {1, 2, 3}); }
    State apply(State s, Move m) const {
        s.push_back(m);
        return s;
    }
    std::optional<GameValue> terminal_value(const State &) const { return std::nullopt; }
    GameValue evaluate(const State &s) const {
        GameValue value = 1000 * static_cast<GameValue>(s.size());
        for (std::size_t i = 0; i < s.size(); ++i)
            value += s[i] * static_cast<GameValue>(i % 3 + 1);
        return value;
    }
    std::uint64_t hash(const State &s) const {
        std::uint64_t h = 1;
        for (const Move m : s)
            h = 4 * h + static_cast<std::uint64_t>(m);
        return h;
    }
};

struct TreeSize {
    std::uint64_t positions{};
    bool horizon{};
};

template <class Game>
TreeSize minimax_tree(const Game &game, const typename Game::State &state, std::size_t depth) {
    TreeSize size{1, false};
    if (game.terminal_value(state))
        return size;
    if (depth == 0)
        return {1, true};
    std::vector<typename Game::Move> moves;
    game.moves(state, moves);
    for (const auto &move : moves) {
        const std::size_t remaining = depth - std::min(depth, reference_cost(game, state, move));
        const TreeSize child = minimax_tree(game, game.apply(state, move), remaining);
        size.positions += child.positions;
        size.horizon = size.horizon || child.horizon;
    }
    return size;
}

TicTacToe::State board(const char *cells, bool x_to_move) {
    TicTacToe::State s;
    std::copy(cells, cells + 9, s.cells.begin());
    s.x_to_move = x_to_move;
    return s;
}
}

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
    struct Rounds {
        using State = int;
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
    const auto win = alpha_beta_search(nim, Nim::State{{1, 2, 4}, true}, to_depth(64));
    REQUIRE_FALSE(win.principal_variation.empty());
    CHECK(win.principal_variation.front() == Nim::Move{2, 1});
    CHECK(alpha_beta_search(nim, Nim::State{{1, 2, 4}, false}, to_depth(64)).value == -1);
}

TEST_CASE("tic-tac-toe is a draw, and its known wins are found") {
    const TicTacToe game;
    const auto empty = alpha_beta_search(game, TicTacToe::State{}, to_depth(9));
    CHECK(empty.value == 0);
    CHECK(empty.solved);
    CHECK(empty.nodes < 20000);
    REQUIRE_FALSE(empty.principal_variation.empty());
    CHECK(empty.principal_variation.front() == 0);

    const auto at_once = alpha_beta_search(game, board("XX OO    ", true), to_depth(9));
    CHECK(at_once.value == 1);
    REQUIRE_FALSE(at_once.principal_variation.empty());
    CHECK(at_once.principal_variation.front() == 2);
    const auto edge = alpha_beta_search(game, board("X   O   X", false), to_depth(9));
    CHECK(edge.value == 0);
    REQUIRE_FALSE(edge.principal_variation.empty());
    CHECK(edge.principal_variation.front() == 1);
    CHECK(alpha_beta_search(game, board("X O O   X", true), to_depth(9)).value == 1);
    CHECK(alpha_beta_search(game, board("XO       ", true), to_depth(9)).value == 1);
    CHECK(alpha_beta_search(game, board("X   O    ", true), to_depth(9)).value == 0);
}

TEST_CASE("root values equal plain minimax for every root move") {
    std::mt19937 random(695);
    for (int trial = 0; trial < 200; ++trial) {
        const RoundGraphGame game = random_dag(random, 10 + random() % 30, trial % 2 == 1);
        if (game.terminal_value(0))
            continue;
        for (std::size_t depth = 1; depth <= 6; ++depth) {
            AlphaBetaSettings settings = to_depth(depth);
            const auto without = alpha_beta_search(game, std::size_t{0}, settings);
            CHECK(without.root_values.empty());
            settings.root_values = true;
            const auto with = alpha_beta_search(game, std::size_t{0}, settings);
            check_root_values(game, 0, with);
            CHECK(with.value == without.value);
            CHECK(with.principal_variation == without.principal_variation);
            settings.prune = false;
            check_root_values(game, 0, alpha_beta_search(game, std::size_t{0}, settings));
        }
    }
}

TEST_CASE("root values belong to the last completed depth") {
    std::mt19937 random(31);
    const GraphGame game = random_tree(random, 7);
    AlphaBetaSettings settings{7, 0, 16};
    settings.root_values = true;
    std::set<std::size_t> depths;
    for (settings.node_budget = 0; settings.node_budget < 400; ++settings.node_budget) {
        const auto result = alpha_beta_search(game, std::size_t{0}, settings);
        check_root_values(game, 0, result);
        depths.insert(result.depth);
    }
    CHECK(depths.size() > 3);
}

TEST_CASE("a search without pruning agrees with alpha-beta and visits no fewer positions") {
    std::mt19937 random(1300);
    bool saved = false;
    for (int trial = 0; trial < 200; ++trial) {
        const RoundGraphGame game = random_dag(random, 10 + random() % 30, trial % 2 == 1);
        for (std::size_t depth = 1; depth <= 6; ++depth) {
            AlphaBetaSettings settings = to_depth(depth);
            const auto pruned = alpha_beta_search(game, std::size_t{0}, settings);
            settings.prune = false;
            const auto plain = alpha_beta_search(game, std::size_t{0}, settings);
            const auto expected = minimax(game, std::size_t{0}, depth);
            CHECK(plain.value == expected.value);
            CHECK(plain.principal_variation == expected.moves);
            CHECK(plain.value == pruned.value);
            CHECK(plain.nodes >= pruned.nodes);
            CHECK(plain.cut_branches == 0);
            CHECK(plain.table_hits == 0);
            saved = saved || plain.nodes > pruned.nodes;
        }
    }
    CHECK(saved);
}

TEST_CASE("the counts tell what a small tree's search skipped and remembered") {
    GraphGame game;
    game.vertices.resize(7);
    game.vertices[0].maximizing = true;
    game.vertices[0].next = {1, 2};
    game.vertices[1].next = {3, 4};
    game.vertices[2].next = {5, 6, 4};
    game.vertices[3].value = 5;
    game.vertices[4].value = 6;
    game.vertices[5].value = 3;
    game.vertices[6].value = 9;
    game.keys = ZobristKeys(7);
    AlphaBetaSettings settings = to_depth(2);
    const auto pruned = alpha_beta_search(game, std::size_t{0}, settings);
    CHECK(pruned.value == 5);
    CHECK(pruned.cut_branches == 2);
    CHECK(pruned.table_hits == 0);
    CHECK(pruned.nodes == 3 + 6);
    settings.prune = false;
    CHECK(alpha_beta_search(game, std::size_t{0}, settings).nodes == 3 + 8);

    GraphGame meeting;
    meeting.vertices.resize(5);
    meeting.vertices[0].maximizing = true;
    meeting.vertices[0].next = {1, 2};
    meeting.vertices[1].next = {3};
    meeting.vertices[2].next = {3};
    meeting.vertices[3].next = {4};
    meeting.keys = ZobristKeys(5);
    const auto met = alpha_beta_search(meeting, std::size_t{0}, to_depth(3));
    CHECK(met.solved);
    CHECK(met.table_hits == 1);
    CHECK(met.nodes == 3 + 5 + 6);
}

TEST_CASE("a game's move ranks change the counts and never the result") {
    std::mt19937 random(1302);
    bool differs = false;
    for (int trial = 0; trial < 200; ++trial) {
        const RankedGraphGame ranked = random_ranked_dag(random, 10 + random() % 30, trial % 2 == 1);
        const RoundGraphGame &unranked = ranked;
        for (std::size_t depth = 1; depth <= 6; ++depth) {
            AlphaBetaSettings settings = to_depth(depth);
            settings.root_values = trial % 4 >= 2;
            const auto a = alpha_beta_search(unranked, std::size_t{0}, settings);
            const auto b = alpha_beta_search(ranked, std::size_t{0}, settings);
            CHECK(a.value == b.value);
            CHECK(a.principal_variation == b.principal_variation);
            if (settings.root_values && !ranked.terminal_value(0))
                check_root_values(ranked, 0, b);
            differs = differs || a.nodes != b.nodes;
        }
    }
    CHECK(differs);

    const auto plain = alpha_beta_search(TicTacToe{}, TicTacToe::State{}, to_depth(9));
    const auto centre_first = alpha_beta_search(RankedTicTacToe{}, TicTacToe::State{}, to_depth(9));
    CHECK(centre_first.value == plain.value);
    CHECK(centre_first.principal_variation == plain.principal_variation);
    CHECK(centre_first.nodes < plain.nodes);
}

TEST_CASE("a search without a depth limit proves the result only when it reaches the end") {
    const TicTacToe game;
    const TicTacToe::State start = board("X   O    ", true);
    const auto proven = alpha_beta_search(game, start, to_depth(no_depth_limit));
    CHECK(proven.solved);
    CHECK(proven.depth == 7);
    CHECK(proven.value == minimax(game, start, 9).value);
    const auto stopped =
        alpha_beta_search(game, start, AlphaBetaSettings{no_depth_limit, proven.nodes - 1, 16});
    CHECK_FALSE(stopped.solved);
    CHECK(stopped.depth == 6);

    std::mt19937 random(1306);
    int proofs = 0;
    int estimates = 0;
    for (int trial = 0; trial < 200; ++trial) {
        const RoundGraphGame graph = random_dag(random, 10 + random() % 20, trial % 2 == 1);
        const GameValue truth = minimax(graph, std::size_t{0}, graph.vertices.size()).value;
        for (const bool prune : {true, false})
            for (const std::uint64_t budget : {std::uint64_t{20}, std::uint64_t{80}, unlimited}) {
                AlphaBetaSettings settings{no_depth_limit, budget, 16};
                settings.prune = prune;
                const auto result = alpha_beta_search(graph, std::size_t{0}, settings);
                if (budget == unlimited)
                    CHECK(result.solved);
                if (result.solved)
                    CHECK(result.value == truth);
                ++(result.solved ? proofs : estimates);
            }
    }
    CHECK(proofs > 400);
    CHECK(estimates > 50);
}

TEST_CASE("a search without pruning visits the whole minimax tree and is solved when no line is cut off") {
    std::mt19937 random(69801);
    int budgets = 0;
    int solved_below_limit = 0;
    for (int trial = 0; trial < 150; ++trial) {
        const RankedGraphGame game = random_ranked_dag(random, 10 + random() % 20, trial % 2 == 1);
        if (game.terminal_value(0))
            continue;
        std::uint64_t total = 0;
        for (std::size_t depth = 1; depth <= 6; ++depth) {
            const TreeSize tree = minimax_tree(game, std::size_t{0}, depth);
            AlphaBetaSettings settings = to_depth(depth);
            settings.prune = false;
            settings.root_values = true;
            if (depth > 1) {
                settings.node_budget = total + tree.positions - 1;
                const auto stopped = alpha_beta_search(game, std::size_t{0}, settings);
                CHECK(stopped.depth == depth - 1);
                CHECK_FALSE(stopped.solved);
                CHECK(stopped.nodes == settings.node_budget);
                CHECK(stopped.value == minimax(game, std::size_t{0}, depth - 1).value);
                check_root_values(game, 0, stopped);
                ++budgets;
            }
            total += tree.positions;
            settings.node_budget = total;
            const auto result = alpha_beta_search(game, std::size_t{0}, settings);
            CHECK(result.depth == depth);
            CHECK(result.nodes == total);
            CHECK(result.solved == !tree.horizon);
            const auto pruned = alpha_beta_search(game, std::size_t{0}, to_depth(depth));
            CHECK((pruned.solved || !result.solved));
            if (result.solved) {
                solved_below_limit += depth < 6 ? 1 : 0;
                break;
            }
        }
    }
    CHECK(budgets > 100);
    CHECK(solved_below_limit > 10);
}

TEST_CASE("cut branches are the moves a search listed and never tried") {
    std::mt19937 random(69802);
    std::uint64_t cuts = 0;
    for (int trial = 0; trial < 120; ++trial) {
        TracedGame game;
        static_cast<GraphGame &>(game) = random_tree(random, 2 + random() % 5);
        if (game.terminal_value(0))
            continue;
        for (std::size_t i = 0; i < game.vertices.size(); ++i)
            game.ranks.push_back(small_value(random));
        std::uint64_t cut_before = 0;
        std::uint64_t nodes_before = 0;
        for (std::size_t depth = 1; depth <= 6; ++depth) {
            AlphaBetaSettings settings = to_depth(depth);
            settings.root_values = trial % 2 == 1;
            game.steps.clear();
            game.listed = 0;
            const auto result = alpha_beta_search(game, std::size_t{0}, settings);
            CHECK(result.table_hits == 0);
            CHECK(result.cut_branches == game.listed - game.steps.size());
            CHECK(result.nodes == result.depth + game.steps.size());
            if (depth > 1 && result.depth == depth) {
                settings.node_budget = (nodes_before + result.nodes) / 2;
                const auto stopped = alpha_beta_search(game, std::size_t{0}, settings);
                CHECK(stopped.depth == depth - 1);
                CHECK(stopped.cut_branches >= cut_before);
                CHECK(stopped.cut_branches <= result.cut_branches);
            }
            cut_before = result.cut_branches;
            nodes_before = result.nodes;
            cuts += result.cut_branches;
            if (result.solved)
                break;
        }
    }
    CHECK(cuts > 0);
}

TEST_CASE("the table's move goes first, then the higher rank, then the game's own order") {
    TracedGame game;
    game.vertices.resize(12);
    game.vertices[0].maximizing = true;
    game.vertices[0].next = {1, 2, 3, 4};
    game.vertices[1].next = {5};
    game.vertices[2].next = {6};
    game.vertices[3].next = {8, 9, 10};
    game.vertices[4].next = {7};
    game.vertices[3].estimate = 9;
    for (const std::size_t leaf : {5u, 6u, 7u})
        game.vertices[leaf].value = 1;
    for (const std::size_t leaf : {8u, 9u, 10u})
        game.vertices[leaf].value = 5;
    game.keys = ZobristKeys(game.vertices.size());
    game.ranks.assign(game.vertices.size(), 0);
    game.ranks[2] = std::numeric_limits<std::int64_t>::max();
    game.ranks[4] = std::numeric_limits<std::int64_t>::max();
    game.ranks[3] = std::numeric_limits<std::int64_t>::min();
    game.ranks[8] = 1;
    game.ranks[9] = 4;
    game.ranks[10] = 4;

    const auto result = alpha_beta_search(game, std::size_t{0}, to_depth(2));
    CHECK(result.value == 5);
    CHECK(result.solved);
    CHECK(result.principal_variation == std::vector<std::size_t>{3, 8});
    CHECK(game.tried_from(0) == std::vector<std::size_t>{2, 4, 1, 3, 3, 2, 4, 1});
    CHECK(game.tried_from(3) == std::vector<std::size_t>{9, 10, 8});
}

TEST_CASE("a small table changes neither root values nor the best move of a ranked game") {
    std::mt19937 random(69803);
    for (int trial = 0; trial < 120; ++trial) {
        const RankedGraphGame game = random_ranked_dag(random, 10 + random() % 30, trial % 2 == 1);
        if (game.terminal_value(0))
            continue;
        for (std::size_t depth = 1; depth <= 6; ++depth) {
            const auto expected = minimax(game, std::size_t{0}, depth);
            AlphaBetaSettings settings = to_depth(depth);
            settings.prune = false;
            const auto plain = alpha_beta_search(game, std::size_t{0}, settings);
            for (const unsigned table_bits : {0u, 2u, 16u})
                for (const bool root_values : {false, true}) {
                    settings = to_depth(depth, table_bits);
                    settings.root_values = root_values;
                    const auto result = alpha_beta_search(game, std::size_t{0}, settings);
                    CHECK(result.value == expected.value);
                    REQUIRE_FALSE(result.principal_variation.empty());
                    CHECK(result.principal_variation.front() == expected.moves.front());
                    CHECK(result.nodes <= plain.nodes);
                    if (root_values)
                        check_root_values(game, 0, result);
                }
        }
    }
}

TEST_CASE("the largest and smallest values survive every way of searching") {
    std::mt19937 random(69804);
    constexpr std::array<GameValue, 3> extremes{-game_value_limit + 1, 0, game_value_limit - 1};
    for (int trial = 0; trial < 80; ++trial) {
        RankedGraphGame game = random_ranked_dag(random, 10 + random() % 20, trial % 2 == 1);
        for (auto &vertex : game.vertices) {
            vertex.value = extremes[random() % 3];
            vertex.estimate = extremes[random() % 3];
        }
        if (game.terminal_value(0))
            continue;
        for (std::size_t depth = 1; depth <= 5; ++depth)
            for (const bool prune : {true, false})
                for (const bool root_values : {true, false}) {
                    AlphaBetaSettings settings = to_depth(depth);
                    settings.prune = prune;
                    settings.root_values = root_values;
                    const auto expected = minimax(game, std::size_t{0}, depth);
                    const auto result = alpha_beta_search(game, std::size_t{0}, settings);
                    CHECK(result.value == expected.value);
                    CHECK(result.principal_variation == expected.moves);
                    if (root_values)
                        check_root_values(game, 0, result);
                }
    }
}

TEST_CASE("a game that can go round for ever stops at the budget and is never proven") {
    GraphGame game;
    game.vertices.resize(3);
    game.vertices[0].maximizing = true;
    game.vertices[0].next = {1};
    game.vertices[1].next = {0, 2};
    game.vertices[2].value = 4;
    game.vertices[0].estimate = 9;
    game.vertices[1].estimate = 9;
    game.keys = ZobristKeys(3);
    for (const bool prune : {true, false}) {
        AlphaBetaSettings settings{no_depth_limit, 500, 16};
        settings.prune = prune;
        settings.root_values = true;
        const auto result = alpha_beta_search(game, std::size_t{0}, settings);
        CHECK_FALSE(result.solved);
        CHECK(result.nodes == 500);
        CHECK(result.depth > 2);
        CHECK(result.value == 4);
        check_root_values(game, 0, result);
    }
}

TEST_CASE("one search object reports each search on its own") {
    std::mt19937 random(69805);
    for (const bool prune : {true, false}) {
        AlphaBetaSettings settings{no_depth_limit, 300, 8};
        settings.prune = prune;
        settings.root_values = true;
        AlphaBetaSearch<RankedGraphGame> search(settings);
        for (int trial = 0; trial < 60; ++trial) {
            const RankedGraphGame game = random_ranked_dag(random, 10 + random() % 30, trial % 2 == 1);
            const std::size_t end = game.vertices.size() - 1;
            for (const std::size_t root : {std::size_t{0}, end, std::size_t{1}}) {
                const auto reused = search.search(game, root);
                const auto fresh = alpha_beta_search(game, root, settings);
                CHECK(same_in_full(reused, fresh));
                if (game.terminal_value(root)) {
                    CHECK(reused.solved);
                    CHECK(reused.depth == 0);
                    CHECK(reused.value == game.vertices[root].value);
                    CHECK(reused.root_values.empty());
                    CHECK(reused.cut_branches == 0);
                    CHECK(reused.table_hits == 0);
                }
            }
        }
    }
}

TEST_CASE("a sliced search equals the uninterrupted one for every slice size") {
    std::mt19937 random(702);
    int slices = 0;
    for (int trial = 0; trial < 60; ++trial) {
        const RankedGraphGame game = random_ranked_dag(random, 8 + random() % 14, trial % 2 == 1);
        for (const std::uint64_t budget : {std::uint64_t{0}, std::uint64_t{90}, unlimited})
            for (const AlphaBetaSettings &settings : every_way(no_depth_limit, budget)) {
                const auto whole = alpha_beta_search(game, std::size_t{0}, settings);
                AlphaBetaSearch<RankedGraphGame> search(settings);
                for (const std::uint64_t slice : {1u, 2u, 7u, 64u}) {
                    search.start(game, 0);
                    std::uint64_t calls = 0;
                    bool full_slices = true;
                    while (!search.done()) {
                        const std::uint64_t before = search.result().nodes;
                        const bool finished = search.advance(slice);
                        ++calls;
                        const std::uint64_t used = search.result().nodes - before;
                        full_slices = full_slices && finished == search.done() && used <= slice &&
                                      (finished || used == slice);
                    }
                    CHECK(full_slices);
                    CHECK(same_in_full(search.result(), whole));
                    if (!game.terminal_value(0))
                        CHECK(calls == (whole.nodes + slice - 1) / slice);
                    slices += static_cast<int>(calls);
                }
            }
    }
    CHECK(slices > 1000);
}

TEST_CASE("a sliced search reports the last completed depth at any moment") {
    const TicTacToe game;
    const TicTacToe::State root = board("X   O    ", true);
    for (const AlphaBetaSettings &settings : every_way(5, unlimited)) {
        std::vector<AlphaBetaResult<int>> to(1);
        for (std::size_t depth = 1; depth <= 5; ++depth) {
            AlphaBetaSettings shallow = settings;
            shallow.max_depth = depth;
            to.push_back(alpha_beta_search(game, root, shallow));
        }
        AlphaBetaSearch<TicTacToe> search(settings);
        search.start(game, root);
        std::uint64_t nodes = 0;
        std::set<std::size_t> depths;
        for (bool finished = false; !finished; finished = search.advance(1), ++nodes) {
            const auto &result = search.result();
            REQUIRE(result.depth < to.size());
            const auto &complete = to[result.depth];
            CHECK(result.nodes == nodes);
            CHECK(result.nodes >= complete.nodes);
            CHECK(result.value == complete.value);
            CHECK(result.solved == complete.solved);
            CHECK(result.principal_variation == complete.principal_variation);
            CHECK(same_root_values(result, complete));
            depths.insert(result.depth);
        }
        CHECK(depths == std::set<std::size_t>{0, 1, 2, 3, 4});
        CHECK(same(search.result(), to.back()));
    }
}

TEST_CASE("an abandoned search leaves nothing behind for the next one") {
    std::mt19937 random(70202);
    for (const AlphaBetaSettings &settings : every_way(8, 400)) {
        AlphaBetaSearch<RankedGraphGame> search(settings);
        for (int trial = 0; trial < 60; ++trial) {
            const RankedGraphGame left = random_ranked_dag(random, 40, trial % 2 == 1);
            const RankedGraphGame next = random_ranked_dag(random, 10 + random() % 30, trial % 2 == 0);
            search.start(left, 0);
            search.advance(1 + random() % 60);
            const std::size_t root = random() % next.vertices.size();
            const auto fresh = alpha_beta_search(next, root, settings);
            if (trial % 3 == 0) {
                CHECK(same(search.search(next, root), fresh));
            } else {
                search.start(next, root);
                while (!search.advance(5))
                    continue;
            }
            CHECK(search.done());
            CHECK(same_in_full(search.result(), fresh));
        }
    }
}

TEST_CASE("a search without work is done") {
    const TicTacToe game;
    AlphaBetaSearch<TicTacToe> search(to_depth(3));
    CHECK(search.done());
    CHECK(search.advance(10));
    CHECK(search.result().depth == 0);
    CHECK(search.result().nodes == 0);
    CHECK(search.result().principal_variation.empty());

    search.start(game, TicTacToe::State{});
    CHECK_FALSE(search.done());
    CHECK_FALSE(search.advance(0));
    CHECK(search.result().nodes == 0);
    CHECK(search.advance(unlimited));
    const auto finished = search.result();
    CHECK(finished.depth == 3);
    CHECK(search.advance(10));
    CHECK(same(search.result(), finished));

    search.start(game, board("XXXOO    ", false));
    CHECK(search.done());
    CHECK(search.result().value == 1);
    CHECK(search.result().solved);
    CHECK(search.result().nodes == 1);
}

TEST_CASE("a game that throws ends its sliced search at the last completed depth") {
    GraphGame game;
    game.vertices.resize(3);
    game.vertices[0].next = {1};
    game.vertices[1].next = {2};
    game.vertices[1].estimate = 3;
    game.vertices[2].value = game_value_limit;
    game.keys = ZobristKeys(3);
    AlphaBetaSearch<GraphGame> search(to_depth(4));
    search.start(game, 0);
    CHECK_FALSE(search.advance(2));
    CHECK_FALSE(search.advance(2));
    CHECK_THROWS_AS(search.advance(1), std::invalid_argument);
    CHECK(search.done());
    CHECK(search.result().depth == 1);
    CHECK(search.result().value == 3);

    game.vertices[2].value = 7;
    CHECK(same(search.search(game, 0), alpha_beta_search(game, std::size_t{0}, to_depth(4))));
}

TEST_CASE("the size of a slice may change from call to call") {
    std::mt19937 random(70601);
    for (int trial = 0; trial < 40; ++trial) {
        const RankedGraphGame game = random_ranked_dag(random, 25, trial % 2 == 1);
        for (const AlphaBetaSettings &settings : every_way(9, 500)) {
            const auto whole = alpha_beta_search(game, std::size_t{0}, settings);
            AlphaBetaSearch<RankedGraphGame> search(settings);
            search.start(game, 0);
            std::uint64_t asked = 0;
            bool exact = true;
            for (int call = 0; call < 12; ++call) {
                const std::uint64_t slice = random() % 9;
                asked += slice;
                search.advance(slice);
                exact = exact && search.result().nodes == std::min(asked, whole.nodes);
            }
            CHECK(exact);
            CHECK(search.advance(unlimited));
            CHECK(same_in_full(search.result(), whole));
        }
    }
}

TEST_CASE("a search that is started again reports nothing until its first depth completes") {
    std::mt19937 random(70602);
    const RankedGraphGame game = random_ranked_dag(random, 40, true);
    for (const AlphaBetaSettings &settings : every_way(6, 0)) {
        AlphaBetaSettings one_deep = settings;
        one_deep.max_depth = 1;
        const auto first = alpha_beta_search(game, std::size_t{0}, one_deep);
        REQUIRE(first.nodes > 2);
        AlphaBetaSearch<RankedGraphGame> search(settings);
        search.search(game, 1);
        REQUIRE(search.result().depth == 1);
        search.start(game, 0);
        for (std::uint64_t nodes = 0; nodes < first.nodes; ++nodes) {
            const auto &result = search.result();
            CHECK_FALSE(search.done());
            CHECK(result.nodes == nodes);
            CHECK(result.depth == 0);
            CHECK(result.value == 0);
            CHECK_FALSE(result.solved);
            CHECK(result.principal_variation.empty());
            CHECK(result.root_values.empty());
            search.advance(1);
        }
        CHECK(search.done());
        CHECK(same_in_full(search.result(), first));
    }
}

TEST_CASE("a search keeps its own root, and asks a game nothing once it is done or dropped") {
    const Nim nim;
    Nim::State root{{3, 2, 2}, true};
    const auto whole = alpha_beta_search(nim, root, to_depth(5));
    AlphaBetaSearch<Nim> sliced(to_depth(5));
    sliced.start(nim, root);
    root = Nim::State{{1, 0, 0}, false};
    while (!sliced.advance(3))
        continue;
    CHECK(same(sliced.result(), whole));

    std::mt19937 random(70603);
    const WatchedGame dropped = random_watched_dag(random, 40, true);
    const WatchedGame next = random_watched_dag(random, 40, true);
    AlphaBetaSearch<WatchedGame> search(to_depth(6));
    search.start(dropped, 0);
    search.advance(20);
    REQUIRE_FALSE(search.done());
    const std::uint64_t before = dropped.looks;
    search.advance(0);
    CHECK(dropped.looks == before);
    search.start(next, 0);
    search.advance(unlimited);
    CHECK(dropped.looks == before);
    const std::uint64_t after = next.looks;
    CHECK(search.advance(unlimited));
    CHECK(next.looks == after);
}

TEST_CASE("searches that take turns do not disturb each other") {
    std::mt19937 random(70604);
    for (int trial = 0; trial < 30; ++trial) {
        const RankedGraphGame game = random_ranked_dag(random, 40, trial % 2 == 1);
        for (const AlphaBetaSettings &settings : every_way(7, 600)) {
            AlphaBetaSearch<RankedGraphGame> one(settings);
            AlphaBetaSearch<RankedGraphGame> other(settings);
            one.start(game, 0);
            other.start(game, 1);
            while (!one.done() || !other.done()) {
                one.advance(3);
                other.advance(2);
            }
            CHECK(same_in_full(one.result(), alpha_beta_search(game, std::size_t{0}, settings)));
            CHECK(same_in_full(other.result(), alpha_beta_search(game, std::size_t{1}, settings)));
        }
    }
}

TEST_CASE("a copy of a halfway search goes on by itself") {
    std::mt19937 random(70605);
    for (int trial = 0; trial < 30; ++trial) {
        const RankedGraphGame game = random_ranked_dag(random, 40, trial % 2 == 1);
        for (const AlphaBetaSettings &settings : every_way(7, 600)) {
            const auto whole = alpha_beta_search(game, std::size_t{0}, settings);
            AlphaBetaSearch<RankedGraphGame> search(settings);
            search.start(game, 0);
            search.advance(whole.nodes / 2);
            AlphaBetaSearch<RankedGraphGame> copy = search;
            const auto halfway = copy.result();
            search.advance(unlimited);
            CHECK(same_in_full(search.result(), whole));
            CHECK_FALSE(copy.done());
            CHECK(same_in_full(copy.result(), halfway));
            search.search(game, 1);
            copy.advance(unlimited);
            CHECK(same_in_full(copy.result(), whole));
        }
    }
}

TEST_CASE("wherever a game throws, its search ends at the last completed depth and can start again") {
    std::mt19937 random(70606);
    std::set<std::size_t> depths;
    for (int trial = 0; trial < 6; ++trial) {
        WatchedGame game = random_watched_dag(random, 14, trial % 2 == 1);
        if (game.terminal_value(0))
            continue;
        for (const AlphaBetaSettings &settings : every_way(5, 200)) {
            game.looks = 0;
            const auto whole = alpha_beta_search(game, std::size_t{0}, settings);
            const std::uint64_t looks = game.looks;
            AlphaBetaSearch<WatchedGame> search(settings);
            for (std::uint64_t failing = 2; failing <= looks; ++failing) {
                game.looks = 0;
                game.failing_look = failing;
                search.start(game, 0);
                CHECK_THROWS_AS(search.advance(unlimited), WatchedGame::Failure);
                game.failing_look = 0;
                CHECK(search.done());
                const auto ended = search.result();
                REQUIRE(ended.nodes > 0);
                CHECK(search.advance(unlimited));
                CHECK(same_in_full(search.result(), ended));

                AlphaBetaSearch<WatchedGame> sound(settings);
                sound.start(game, 0);
                sound.advance(ended.nodes - 1);
                CHECK(same_answer(ended, sound.result()));
                depths.insert(ended.depth);

                search.start(game, 0);
                while (!search.advance(4))
                    continue;
                CHECK(same_in_full(search.result(), whole));
            }
        }
    }
    CHECK(depths.contains(0));
    CHECK(depths.size() > 3);
}

TEST_CASE("a start that ends or fails at once still drops the search that was running") {
    GraphGame game;
    game.vertices.resize(5);
    game.vertices[0].next = {1};
    game.vertices[1].next = {2};
    game.vertices[2].next = {3};
    game.vertices[0].estimate = game.vertices[1].estimate = game.vertices[2].estimate = 4;
    game.vertices[3].value = 9;
    game.vertices[4].value = game_value_limit;
    game.keys = ZobristKeys(5);
    AlphaBetaSearch<GraphGame> search(to_depth(3));

    search.start(game, 0);
    CHECK_FALSE(search.advance(3));
    REQUIRE(search.result().depth == 1);
    search.start(game, 3);
    CHECK(search.done());
    CHECK(search.result().value == 9);
    CHECK(search.result().depth == 0);
    CHECK(search.result().nodes == 1);
    CHECK(search.result().principal_variation.empty());

    search.start(game, 0);
    CHECK_FALSE(search.advance(3));
    CHECK_THROWS_AS(search.start(game, 4), std::invalid_argument);
    CHECK(search.done());
    CHECK(search.result().depth == 0);
    CHECK(search.result().value == 0);
    CHECK(search.result().principal_variation.empty());
    CHECK(search.advance(unlimited));
    CHECK(search.result().nodes == 0);
}

TEST_CASE("a search can start from a move read out of its own result") {
    std::mt19937 random(706);
    int followed = 0;
    for (int trial = 0; trial < 40; ++trial) {
        const RankedGraphGame game = random_ranked_dag(random, 20, trial % 2 == 1);
        if (game.terminal_value(0))
            continue;
        for (const AlphaBetaSettings &settings : every_way(4, 200)) {
            AlphaBetaSearch<RankedGraphGame> search(settings);
            const auto first = search.search(game, 0);
            const std::size_t next = first.principal_variation.front();
            const auto fresh = alpha_beta_search(game, next, settings);

            search.start(game, search.result().principal_variation.front());
            search.advance(unlimited);
            CHECK(same_in_full(search.result(), fresh));

            search.search(game, 0);
            CHECK(same_in_full(search.search(game, search.result().principal_variation.front()), fresh));
            ++followed;
        }
    }
    CHECK(followed > 50);
}

TEST_CASE("a search can start from the whole line of its own result") {
    const HistoryGame game;
    for (const AlphaBetaSettings &settings : every_way(3, unlimited)) {
        AlphaBetaSearch<HistoryGame> search(settings);
        const HistoryGame::State line = search.search(game, {}).principal_variation;
        REQUIRE(line.size() == 3);
        const auto fresh = alpha_beta_search(game, line, settings);
        CHECK(fresh.value > 6000);

        search.start(game, search.result().principal_variation);
        search.advance(unlimited);
        CHECK(same_in_full(search.result(), fresh));

        search.search(game, {});
        CHECK(same_in_full(search.search(game, search.result().principal_variation), fresh));
    }
}

TEST_CASE("a move whose copy throws never leaves a result of two depths") {
    std::mt19937 random(70607);
    std::set<std::size_t> depths;
    for (int trial = 0; trial < 6; ++trial) {
        CopyLimitedGame game;
        game.graph = random_tree(random, 4);
        if (game.terminal_value(0))
            continue;
        for (const AlphaBetaSettings &settings : every_way(4, unlimited)) {
            std::vector<AlphaBetaResult<CopyLimitedGame::Move>> to(1);
            for (std::size_t depth = 1; depth <= 4 && !to.back().solved; ++depth) {
                AlphaBetaSettings shallow = settings;
                shallow.max_depth = depth;
                to.push_back(alpha_beta_search(game, std::size_t{0}, shallow));
            }
            AlphaBetaSearch<CopyLimitedGame> search(settings);
            bool threw = true;
            for (std::uint64_t limit = 1; threw; ++limit) {
                search.start(game, 0);
                game.copies_left = limit;
                try {
                    search.advance(unlimited);
                    threw = false;
                } catch (const CopyLimitedGame::Failure &) {
                    threw = true;
                }
                game.copies_left = 0;
                REQUIRE(search.done());
                REQUIRE(search.result().depth < to.size());
                CHECK(same_answer(search.result(), to[search.result().depth]));
                depths.insert(search.result().depth);
            }
            CHECK(same_in_full(search.result(), to.back()));
        }
    }
    CHECK(depths.contains(0));
    CHECK(depths.size() > 3);
}

TEST_CASE("a start whose root cannot be copied leaves no result of the search before it") {
    std::mt19937 random(70608);
    FragileStateGame game;
    do
        game.graph = random_tree(random, 4);
    while (game.graph.terminal_value(0));
    bool failing = false;
    const FragileStateGame::State root(0, &failing);
    for (const AlphaBetaSettings &settings : every_way(4, unlimited))
        for (const std::uint64_t slice : {std::uint64_t{0}, std::uint64_t{9}, unlimited}) {
            AlphaBetaSearch<FragileStateGame> search(settings);
            const auto whole = search.search(game, root);
            CHECK(whole.depth > 1);
            search.start(game, root);
            search.advance(slice);
            failing = true;
            CHECK_THROWS_AS(search.start(game, root), FragileStateGame::Failure);
            failing = false;
            CHECK(search.done());
            CHECK(same_in_full(search.result(), AlphaBetaResult<std::size_t>{}));
            CHECK(same_in_full(search.search(game, root), whole));
        }
}

TEST_CASE("the same search gives the same result twice") {
    std::mt19937 random(77);
    const RoundGraphGame game = random_dag(random, 60, true);
    const TicTacToe tic;
    for (const std::uint64_t budget : {std::uint64_t{50}, std::uint64_t{400}, unlimited}) {
        const AlphaBetaSettings settings{12, budget, 6};
        AlphaBetaSearch<RoundGraphGame> search(settings);
        const auto first = search.search(game, 0);
        CHECK(same(first, search.search(game, 0)));
        CHECK(same(first, alpha_beta_search(game, std::size_t{0}, settings)));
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
        std::vector<AlphaBetaResult<std::size_t>> to;
        for (std::size_t depth = 1; depth <= 7; ++depth) {
            to.push_back(alpha_beta_search(game, std::size_t{0}, to_depth(depth)));
            if (to.back().solved)
                break;
        }
        for (std::size_t d = 1; d < to.size(); ++d) {
            const auto &complete = to[d - 1];
            for (const std::uint64_t budget : {complete.nodes, to[d].nodes - 1}) {
                const auto result = alpha_beta_search(game, std::size_t{0}, AlphaBetaSettings{7, budget, 16});
                CHECK(result.depth == d);
                CHECK(result.value == complete.value);
                CHECK(result.principal_variation == complete.principal_variation);
                CHECK(result.nodes == budget);
                ++checked;
            }
        }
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
    const ZobristKeys standard(10000, std::mt19937_64::default_seed);
    CHECK(standard[9999] == 9981545732273789042ULL);
    CHECK_THROWS_AS(keys[4096], std::out_of_range);
}
