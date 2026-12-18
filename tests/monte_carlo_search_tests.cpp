#include <kinetra/simulation/monte_carlo_search.h>

#include <doctest/doctest.h>

#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <vector>

using namespace kinetra;

namespace {
struct TreeGame {
    struct Vertex {
        std::vector<std::size_t> next;
        bool maximizing{};
        GameValue value{};
        GameValue estimate{};
    };
    using State = std::size_t;
    using Move = std::size_t;

    std::vector<Vertex> vertices;

    bool maximizing(State s) const { return vertices[s].maximizing; }
    void moves(State s, std::vector<Move> &out) const {
        out.insert(out.end(), vertices[s].next.begin(), vertices[s].next.end());
    }
    State apply(State, Move m) const { return m; }
    std::optional<GameValue> terminal_value(State s) const {
        return vertices[s].next.empty() ? std::optional<GameValue>(vertices[s].value) : std::nullopt;
    }
    GameValue evaluate(State s) const { return vertices[s].estimate; }
    std::uint64_t hash(State s) const { return s; }

    std::size_t add(bool maximizing, GameValue value = 0) {
        vertices.push_back({{}, maximizing, value, 0});
        return vertices.size() - 1;
    }
    void leaf(std::size_t parent, GameValue value) {
        const std::size_t child = add(false, value);
        vertices[parent].next.push_back(child);
    }
};

GameValue small_value(std::mt19937 &random) {
    return static_cast<GameValue>(random() % 11) - 5;
}

TreeGame random_tree(std::mt19937 &random, std::size_t levels) {
    TreeGame game;
    const auto vertex = [&] {
        game.vertices.push_back({{}, random() % 2 == 0, small_value(random), small_value(random)});
        return game.vertices.size() - 1;
    };
    vertex();
    std::vector<std::size_t> frontier{0};
    for (std::size_t level = 0; level < levels; ++level) {
        std::vector<std::size_t> next;
        for (const std::size_t parent : frontier) {
            if (level > 0 && random() % 6 == 0)
                continue;
            const std::size_t children = (level == 0 ? 2 : 1) + random() % (level == 0 ? 3 : 4);
            for (std::size_t c = 0; c < children; ++c) {
                const std::size_t child = vertex();
                game.vertices[parent].next.push_back(child);
                next.push_back(child);
            }
        }
        frontier = next;
    }
    return game;
}

template <class Game> GameValue exact_value(const Game &game, const typename Game::State &state) {
    const AlphaBetaSettings to_the_end{64, std::numeric_limits<std::uint64_t>::max(), 16};
    const auto result = alpha_beta_search(game, state, to_the_end);
    REQUIRE(result.solved);
    return result.value;
}

template <class Game>
bool chose_minimax_move(const Game &game, const typename Game::State &root,
                        const MonteCarloResult<typename Game::Move> &result) {
    REQUIRE_FALSE(result.root_moves.empty());
    const auto &chosen = result.root_moves[result.best].move;
    return exact_value(game, game.apply(root, chosen)) == exact_value(game, root);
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
        return static_cast<std::uint64_t>(s.heaps[0] | s.heaps[1] << 4 | s.heaps[2] << 8) |
               (s.maximizer_to_move ? 1U << 12 : 0U);
    }
};

struct CountingLine {
    using State = int;
    using Move = int;
    bool maximizing(State) const { return true; }
    void moves(State, std::vector<Move> &out) const { out.push_back(0); }
    State apply(State s, Move) const { return s + 1; }
    std::optional<GameValue> terminal_value(State) const { return std::nullopt; }
    GameValue evaluate(State s) const { return s; }
    std::uint64_t hash(State s) const { return static_cast<std::uint64_t>(s); }
};
struct RoundLine : CountingLine {
    std::size_t depth_cost(State s, Move) const { return s % 2 == 1 ? 1 : 0; }
};

struct LastMoveTree : TreeGame {
    std::size_t playout_move(State, const std::vector<Move> &moves) const { return moves.size() - 1; }
};

struct SquaredRewardTree : TreeGame {
    double reward(GameValue value) const { return static_cast<double>(value * value) / 25.0; }
};

template <class Move> bool same(const MonteCarloResult<Move> &a, const MonteCarloResult<Move> &b) {
    if (a.root_moves.size() != b.root_moves.size())
        return false;
    for (std::size_t i = 0; i < a.root_moves.size(); ++i)
        if (!(a.root_moves[i].move == b.root_moves[i].move) ||
            a.root_moves[i].visits != b.root_moves[i].visits ||
            a.root_moves[i].reward != b.root_moves[i].reward)
            return false;
    return a.best == b.best && a.principal_variation == b.principal_variation && a.reward == b.reward &&
           a.iterations == b.iterations && a.nodes == b.nodes;
}

MonteCarloSettings with(std::uint64_t iterations, std::size_t playout_depth, GameValue low = -5,
                        GameValue high = 5) {
    MonteCarloSettings settings;
    settings.iterations = iterations;
    settings.playout_depth = playout_depth;
    settings.reward_low = low;
    settings.reward_high = high;
    return settings;
}
}

TEST_CASE("the most visited move is the minimax move on random trees") {
    std::mt19937 trees(7);
    for (int t = 0; t < 120; ++t) {
        CAPTURE(t);
        const TreeGame game = random_tree(trees, 2 + static_cast<std::size_t>(t % 3));
        for (const std::size_t playout_depth : {std::size_t{0}, std::size_t{8}}) {
            CAPTURE(playout_depth);
            std::mt19937 random(static_cast<unsigned>(t));
            const auto result = monte_carlo_search(game, std::size_t{0}, random, with(20000, playout_depth));
            CHECK(chose_minimax_move(game, std::size_t{0}, result));
            REQUIRE_FALSE(result.principal_variation.empty());
            CHECK(result.principal_variation.front() == result.root_moves[result.best].move);
        }
    }
}

TEST_CASE("the search follows the minimax move where the mean reward misleads") {
    TreeGame game;
    const std::size_t root = game.add(true);
    const std::size_t a = game.add(false);
    const std::size_t b = game.add(false);
    game.vertices[root].next = {a, b};
    for (const GameValue value : {5, 5, 5, 5, -5})
        game.leaf(a, value);
    game.leaf(b, 1);
    game.leaf(b, 1);
    REQUIRE(exact_value(game, root) == 1);

    std::mt19937 random(1);
    const auto result = monte_carlo_search(game, root, random, with(5000, 0));
    CHECK(result.root_moves[result.best].move == b);
    CHECK(result.root_moves[1].visits > 10 * result.root_moves[0].visits);
    const auto through_a = monte_carlo_search(game, a, random, with(5000, 0));
    CHECK(game.vertices[through_a.root_moves[through_a.best].move].value == -5);
    CHECK(through_a.reward < 0.05);
}

TEST_CASE("Nim's winning move is found by random playouts") {
    const Nim nim;
    const Nim::State root{{1, 2, 4}, true};
    REQUIRE(exact_value(nim, root) == 1);
    std::mt19937 random(3);
    MonteCarloSettings settings;
    settings.iterations = 20000;
    settings.playout_depth = 16;
    const auto result = monte_carlo_search(nim, root, random, settings);
    CHECK(result.root_moves[result.best].move == Nim::Move{2, 1});
    CHECK(result.root_moves.size() == 7);
    const auto reply = monte_carlo_search(nim, Nim::State{{1, 2, 4}, false}, random, settings);
    CHECK(reply.root_moves[reply.best].move == Nim::Move{2, 1});
    CHECK(reply.reward < 0.5);
}

TEST_CASE("one seed gives the same result and leaves the generator in the same state") {
    std::mt19937 trees(11);
    const TreeGame game = random_tree(trees, 4);
    const auto settings = with(400, 3);

    std::mt19937 first(42);
    std::mt19937 second(42);
    MonteCarloSearch<TreeGame> reused(settings);
    const auto a = reused.search(game, 0, first);
    const auto b = monte_carlo_search(game, std::size_t{0}, second, settings);
    CHECK(same(a, b));
    CHECK((first == second));
    std::mt19937 third(42);
    CHECK(same(reused.search(game, 0, third), a));

    std::mt19937 other(43);
    CHECK_FALSE(same(monte_carlo_search(game, std::size_t{0}, other, settings), a));
}

TEST_CASE("a playout draws one index per move, and none with the game's own policy") {
    std::mt19937 trees(5);
    const TreeGame tree = random_tree(trees, 3);
    std::mt19937 random(9);
    std::mt19937 before = random;
    const auto settings = with(200, 2);
    const auto drawn = monte_carlo_search(tree, std::size_t{0}, random, settings);
    CHECK_FALSE((random == before));

    LastMoveTree last;
    last.vertices = tree.vertices;
    before = random;
    const auto own = monte_carlo_search(last, std::size_t{0}, random, settings);
    CHECK((random == before));
    CHECK(own.iterations == drawn.iterations);

    std::size_t s = tree.vertices[0].next.front();
    for (int step = 0; step < 2 && !tree.vertices[s].next.empty(); ++step)
        s = tree.vertices[s].next.back();
    const GameValue reached =
        tree.vertices[s].next.empty() ? tree.vertices[s].value : tree.vertices[s].estimate;
    const auto one = monte_carlo_search(last, std::size_t{0}, random, with(1, 2));
    CHECK(one.root_moves[0].reward == static_cast<double>(reached + 5) / 10.0);
}

TEST_CASE("a playout plays the steps of depth that depth_cost counts") {
    std::mt19937 random(1);
    const auto plain = monte_carlo_search(CountingLine{}, 0, random, with(1, 3, 0, 100));
    CHECK(plain.root_moves[0].reward == 4.0 / 100.0);
    const auto rounds = monte_carlo_search(RoundLine{}, 0, random, with(1, 3, 0, 100));
    CHECK(rounds.root_moves[0].reward == 6.0 / 100.0);
    const auto none = monte_carlo_search(RoundLine{}, 0, random, with(1, 0, 0, 100));
    CHECK(none.root_moves[0].reward == 1.0 / 100.0);
    CHECK(monte_carlo_search(CountingLine{}, 0, random, with(1, 3, -10, 2)).root_moves[0].reward == 1.0);
}

TEST_CASE("a game's own rewards replace the linear map") {
    SquaredRewardTree game;
    const std::size_t root = game.add(true);
    game.leaf(root, -5);
    game.leaf(root, 3);
    std::mt19937 random(1);
    const auto result = monte_carlo_search(game, root, random, with(100, 0));
    CHECK(result.root_moves[result.best].move == game.vertices[root].next[0]);
    CHECK(result.root_moves[0].reward == 1.0);
    CHECK(result.root_moves[1].reward == doctest::Approx(9.0 / 25.0));
}

TEST_CASE("the budget counts iterations, and the tree grows by at most one position each") {
    std::mt19937 trees(3);
    const TreeGame game = random_tree(trees, 4);
    for (const std::uint64_t iterations : {1U, 2U, 7U, 300U}) {
        CAPTURE(iterations);
        std::mt19937 random(2);
        const auto result = monte_carlo_search(game, std::size_t{0}, random, with(iterations, 1));
        CHECK(result.iterations == iterations);
        CHECK(result.nodes <= iterations + 1);
        std::uint64_t visits = 0;
        for (const auto &move : result.root_moves)
            visits += move.visits;
        CHECK(visits == iterations);
        CHECK(result.root_moves.size() == game.vertices[0].next.size());
    }
    std::mt19937 random(2);
    const auto one = monte_carlo_search(game, std::size_t{0}, random, with(1, 0));
    CHECK(one.best == 0);
    CHECK(one.root_moves[1].visits == 0);
    CHECK(one.root_moves[1].reward == 0.0);
    CHECK(one.principal_variation.size() == 1);
}

TEST_CASE("ties of scores and of visits go to the earliest move in the game's order") {
    TreeGame game;
    const std::size_t root = game.add(false);
    for (int i = 0; i < 3; ++i)
        game.leaf(root, 2);
    std::mt19937 random(1);
    const auto four = monte_carlo_search(game, root, random, with(4, 0));
    CHECK(four.root_moves[0].visits == 2);
    CHECK(four.root_moves[1].visits == 1);
    CHECK(four.root_moves[2].visits == 1);
    const auto six = monte_carlo_search(game, root, random, with(6, 0));
    CHECK(six.root_moves[2].visits == 2);
    CHECK(six.best == 0);
    CHECK(six.principal_variation.front() == game.vertices[root].next[0]);
}

TEST_CASE("a root that has ended has no moves") {
    TreeGame game;
    const std::size_t root = game.add(true, 3);
    std::mt19937 random(1);
    const std::mt19937 before = random;
    const auto result = monte_carlo_search(game, root, random, with(100, 4));
    CHECK(result.root_moves.empty());
    CHECK(result.principal_variation.empty());
    CHECK(result.reward == 0.8);
    CHECK(result.iterations == 0);
    CHECK(result.nodes == 1);
    CHECK((random == before));
}

TEST_CASE("invalid settings and games are rejected") {
    MonteCarloSettings settings;
    settings.iterations = 0;
    CHECK_THROWS_AS(MonteCarloSearch<TreeGame>{settings}, std::invalid_argument);
    for (const double exploration :
         {-0.5, std::numeric_limits<double>::infinity(), std::numeric_limits<double>::quiet_NaN()}) {
        settings = {};
        settings.exploration = exploration;
        CHECK_THROWS_AS(MonteCarloSearch<TreeGame>{settings}, std::invalid_argument);
    }
    settings = {};
    settings.reward_low = settings.reward_high;
    CHECK_THROWS_AS(MonteCarloSearch<TreeGame>{settings}, std::invalid_argument);
    settings = {};
    settings.reward_low = -game_value_limit;
    CHECK_THROWS_AS(MonteCarloSearch<TreeGame>{settings}, std::invalid_argument);

    std::mt19937 random(1);
    struct NoMoves : TreeGame {
        std::optional<GameValue> terminal_value(State) const { return std::nullopt; }
    } no_moves;
    no_moves.vertices = {{{1}, true, 0, 0}, {{}, false, 0, 0}};
    CHECK_THROWS_AS(monte_carlo_search(no_moves, std::size_t{0}, random), std::invalid_argument);

    TreeGame huge;
    const std::size_t root = huge.add(true);
    huge.leaf(root, game_value_limit);
    CHECK_THROWS_AS(monte_carlo_search(huge, root, random), std::invalid_argument);

    struct OutOfRange : TreeGame {
        std::size_t playout_move(State, const std::vector<Move> &moves) const { return moves.size(); }
    } out_of_range;
    out_of_range.vertices = random_tree(random, 3).vertices;
    CHECK_THROWS_AS(monte_carlo_search(out_of_range, std::size_t{0}, random, with(10, 2)),
                    std::invalid_argument);

    struct TooHigh : TreeGame {
        double reward(GameValue) const { return 1.5; }
    } too_high;
    const std::size_t top = too_high.add(true);
    too_high.leaf(top, 0);
    CHECK_THROWS_AS(monte_carlo_search(too_high, top, random), std::invalid_argument);
}

TEST_CASE("visit_log is the natural logarithm to a few units in the last place") {
    for (const std::uint64_t count :
         {1ULL, 2ULL, 3ULL, 7ULL, 10ULL, 100ULL, 1000ULL, 20001ULL, 1ULL << 20, 123456789ULL, 1ULL << 40}) {
        CAPTURE(count);
        const double expected = std::log(static_cast<double>(count));
        CHECK(std::abs(detail::visit_log(count) - expected) <=
              4 * std::numeric_limits<double>::epsilon() * expected);
    }
    CHECK(detail::visit_log(1) == 0.0);
}
