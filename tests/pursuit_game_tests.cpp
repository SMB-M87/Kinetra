// Contract tests for PursuitGame and retrograde_analysis: the cycle of moves by speed, the
// evaluation's parts, retrograde values equal to minimax by layers on random numbered games and
// small graphs, full-depth alpha-beta equal to the table, the classical facts of capture at
// distance zero (trees and cycles), the same evaluation and values on an isomorphic graph, the
// hash of interchangeable pursuers, the move order, the distance table against breadth-first
// distances, a game with other rules, and invalid input.
#include <kinetra/simulation/game_search.h>
#include <kinetra/simulation/graph.h>
#include <kinetra/simulation/pursuit_game.h>
#include <kinetra/simulation/retrograde.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <set>
#include <stdexcept>
#include <vector>

using namespace kinetra;

static_assert(SearchGame<PursuitGame>);
static_assert(DepthCostGame<PursuitGame>);
static_assert(RetrogradeGame<PursuitGame>);

namespace {
constexpr std::uint32_t infinite = std::numeric_limits<std::uint32_t>::max();

std::vector<DirectedEdge> path_links(std::size_t n) {
    std::vector<DirectedEdge> links;
    for (std::size_t v = 0; v + 1 < n; ++v)
        links.push_back({v, v + 1});
    return links;
}

std::vector<DirectedEdge> cycle_links(std::size_t n) {
    std::vector<DirectedEdge> links = path_links(n);
    links.push_back({n - 1, 0});
    return links;
}

/// A random tree on `n` vertices: each vertex after the first links to an earlier one.
std::vector<DirectedEdge> random_tree(std::mt19937 &random, std::size_t n) {
    std::vector<DirectedEdge> links;
    for (std::size_t v = 1; v < n; ++v)
        links.push_back({static_cast<std::size_t>(random() % v), v});
    return links;
}

/// A random connected graph on `n` vertices: a random tree plus `extra` random links.
std::vector<DirectedEdge> random_graph(std::mt19937 &random, std::size_t n, std::size_t extra) {
    std::vector<DirectedEdge> links = random_tree(random, n);
    for (std::size_t k = 0; k < extra; ++k)
        links.push_back({static_cast<std::size_t>(random() % n), static_cast<std::size_t>(random() % n)});
    return links;
}

/// Fisher-Yates from the generator's raw draws, the same on every standard library, unlike
/// std::shuffle.
template <class T> void shuffle(std::vector<T> &items, std::mt19937 &random) {
    for (std::size_t i = items.size(); i > 1; --i)
        std::swap(items[i - 1], items[random() % i]);
}

PursuitRules rules_with(std::vector<std::uint32_t> speeds) {
    PursuitRules rules;
    rules.pursuer_speeds = std::move(speeds);
    return rules;
}

/// Minimax by layers, independent of successors() and predecessors(): layer d holds every
/// state's capture time when the pursuers capture within d moves, `infinite` otherwise, each
/// state's moves taken from moves() and apply(). Layers until one no longer changes.
std::vector<std::uint32_t> minimax_by_layers(const PursuitGame &game) {
    const std::size_t count = game.state_count();
    std::vector<std::uint32_t> layer(count, infinite);
    for (std::size_t i = 0; i < count; ++i)
        if (game.captured(game.state_at(i)))
            layer[i] = 0;
    std::vector<std::size_t> moves;
    for (;;) {
        std::vector<std::uint32_t> next = layer;
        for (std::size_t i = 0; i < count; ++i) {
            const PursuitState state = game.state_at(i);
            if (game.captured(state))
                continue;
            moves.clear();
            game.moves(state, moves);
            const bool pursuers = !game.maximizing(state);
            std::uint32_t best = pursuers ? infinite : 0;
            for (const std::size_t move : moves) {
                const std::uint32_t after = layer[game.index(game.apply(state, move))];
                const std::uint32_t value = after == infinite ? infinite : after + 1;
                best = pursuers ? std::min(best, value) : std::max(best, value);
            }
            next[i] = best;
        }
        if (next == layer)
            return layer;
        layer = std::move(next);
    }
}

std::uint32_t widened(std::uint16_t value) {
    return value == retrograde_never ? infinite : value;
}

/// A numbered game given by explicit successor lists, for retrograde_analysis() alone.
struct ListGame {
    std::vector<std::vector<std::size_t>> next;
    std::vector<std::vector<std::size_t>> previous;
    std::vector<bool> won;
    std::vector<bool> attacker;

    std::size_t state_count() const { return next.size(); }
    bool attacker_won(std::size_t s) const { return won[s]; }
    bool attacker_to_move(std::size_t s) const { return attacker[s]; }
    void successors(std::size_t s, std::vector<std::size_t> &out) const {
        out.insert(out.end(), next[s].begin(), next[s].end());
    }
    void predecessors(std::size_t s, std::vector<std::size_t> &out) const {
        out.insert(out.end(), previous[s].begin(), previous[s].end());
    }

    void link_back() {
        previous.assign(next.size(), {});
        for (std::size_t s = 0; s < next.size(); ++s)
            if (!won[s])
                for (const std::size_t t : next[s])
                    previous[t].push_back(s);
    }
};

/// A random game with cycles and repeated moves: about one state in eight won, sides drawn
/// per state, one to four moves each.
ListGame random_list_game(std::mt19937 &random, std::size_t n) {
    ListGame game;
    game.next.resize(n);
    for (std::size_t s = 0; s < n; ++s) {
        game.won.push_back(random() % 8 == 0);
        game.attacker.push_back(random() % 2 == 0);
        const std::size_t moves = 1 + random() % 4;
        for (std::size_t k = 0; k < moves; ++k)
            game.next[s].push_back(random() % n);
    }
    game.link_back();
    return game;
}

std::vector<std::uint32_t> list_minimax_by_layers(const ListGame &game) {
    const std::size_t n = game.state_count();
    std::vector<std::uint32_t> layer(n, infinite);
    for (std::size_t s = 0; s < n; ++s)
        if (game.won[s])
            layer[s] = 0;
    for (;;) {
        std::vector<std::uint32_t> next = layer;
        for (std::size_t s = 0; s < n; ++s) {
            if (game.won[s])
                continue;
            std::uint32_t best = game.attacker[s] ? infinite : 0;
            for (const std::size_t t : game.next[s]) {
                const std::uint32_t value = layer[t] == infinite ? infinite : layer[t] + 1;
                best = game.attacker[s] ? std::min(best, value) : std::max(best, value);
            }
            next[s] = best;
        }
        if (next == layer)
            return layer;
        layer = std::move(next);
    }
}
} // namespace

TEST_CASE("the cycle of moves spreads each speed evenly over the rounds") {
    const auto links = path_links(3);
    struct Case {
        std::vector<std::uint32_t> speeds;
        std::vector<std::size_t> movers;
        std::vector<bool> closes;
    };
    const std::vector<Case> cases = {
        {{4}, {0, 1}, {false, true}},
        {{8}, {0, 1, 1}, {false, false, true}},
        {{2}, {0, 0, 1}, {true, false, true}},
        {{5}, {0, 1, 0, 1, 0, 1, 0, 1, 1}, {false, true, false, true, false, true, false, false, true}},
        {{4, 8}, {0, 1, 2, 2}, {false, false, false, true}},
        {{1}, {0, 0, 0, 0, 1}, {true, true, true, false, true}},
    };
    for (const Case &c : cases) {
        const PursuitGame game(3, links, {}, rules_with(c.speeds));
        REQUIRE(game.cycle_length() == c.movers.size());
        for (std::size_t step = 0; step < c.movers.size(); ++step) {
            CHECK(game.mover(step) == c.movers[step]);
            CHECK(game.closes_round(step) == c.closes[step]);
        }
    }
}

TEST_CASE("the evaluation counts territory, exits and capped distances") {
    // 0 - 1 - 2 - 3 - 4 with exits at both ends; the pursuer on 0, the evader on 2.
    const auto links = path_links(5);
    const std::vector<std::size_t> exits{0, 4};
    const std::vector<std::size_t> pursuer{0};

    const PursuitGame equal(5, links, exits);
    const PursuitEvaluation at_equal = equal.evaluation(equal.start(2, pursuer));
    CHECK(at_equal.territory == 3); // 2, 3, 4; vertex 1 is reached at the same time
    CHECK(at_equal.exits == 1);
    CHECK(at_equal.distance == 2);
    CHECK(at_equal.value == 4 * 3 + 16 * 1 + 1 * 2);
    CHECK(equal.evaluate(equal.start(2, pursuer)) == at_equal.value);

    // Twice as fast, the pursuer reaches 4 when the evader does.
    const PursuitGame fast(5, links, exits, rules_with({8}));
    const PursuitEvaluation at_fast = fast.evaluation(fast.start(2, pursuer));
    CHECK(at_fast.territory == 2);
    CHECK(at_fast.exits == 0);
    CHECK(at_fast.value == 4 * 2 + 1 * 2);

    // A distance beyond the cap counts as the cap, and so does a pursuer that cannot reach.
    PursuitRules capped;
    capped.distance_cap = 1;
    capped.weights = {1, 1, 10};
    const PursuitGame near(5, links, exits, capped);
    CHECK(near.evaluation(near.start(2, pursuer)).distance == 1);
    std::vector<DirectedEdge> apart = path_links(3);
    const PursuitGame split(5, apart, exits);
    const PursuitEvaluation alone = split.evaluation(split.start(0, std::vector<std::size_t>{4}));
    CHECK(alone.territory == 3);
    CHECK(alone.exits == 1);
    CHECK(alone.distance == 8);
}

TEST_CASE("retrograde analysis equals minimax by layers on random numbered games") {
    std::mt19937 random(11);
    for (int round = 0; round < 300; ++round) {
        const ListGame game = random_list_game(random, 1 + random() % 40);
        const std::vector<std::uint16_t> table = retrograde_analysis(game);
        const std::vector<std::uint32_t> reference = list_minimax_by_layers(game);
        REQUIRE(table.size() == reference.size());
        for (std::size_t s = 0; s < table.size(); ++s)
            CHECK(widened(table[s]) == reference[s]);
    }
}

TEST_CASE("successors and predecessors of the pursuit game are each other's inverse") {
    std::mt19937 random(5);
    for (int round = 0; round < 20; ++round) {
        const std::size_t n = 2 + random() % 4;
        const std::vector<std::uint32_t> speeds =
            round % 2 == 0 ? std::vector<std::uint32_t>{4} : std::vector<std::uint32_t>{5, 2};
        const PursuitGame game(n, random_graph(random, n, 2), {}, rules_with(speeds));
        std::set<std::pair<std::size_t, std::size_t>> forward;
        std::set<std::pair<std::size_t, std::size_t>> backward;
        std::vector<std::size_t> out;
        for (std::size_t s = 0; s < game.state_count(); ++s) {
            REQUIRE(game.index(game.state_at(s)) == s);
            out.clear();
            game.successors(s, out);
            for (const std::size_t t : out)
                forward.insert({s, t});
            out.clear();
            game.predecessors(s, out);
            for (const std::size_t p : out)
                backward.insert({p, s});
        }
        CHECK(forward == backward);
    }
}

TEST_CASE("retrograde analysis of the pursuit game equals minimax by layers on small graphs") {
    std::mt19937 random(7);
    const std::vector<std::vector<std::uint32_t>> speed_sets = {{4}, {8}, {5}, {2}, {4, 4}, {5, 4}, {8, 2}};
    for (std::size_t round = 0; round < 42; ++round) {
        const std::vector<std::uint32_t> &speeds = speed_sets[round % speed_sets.size()];
        const std::size_t n = (speeds.size() == 1 ? 3 + random() % 6 : 2 + random() % 4);
        PursuitRules rules = rules_with(speeds);
        if (round % 3 == 2) // a capture test other than standing on the evader's vertex
            rules.capture = [](std::size_t pursuer, std::size_t evader) {
                return pursuer == evader || pursuer + 1 == evader || evader + 1 == pursuer;
            };
        const PursuitGame game(n, random_graph(random, n, random() % 4), {}, rules);
        const std::vector<std::uint16_t> table = retrograde_analysis(game);
        const std::vector<std::uint32_t> reference = minimax_by_layers(game);
        REQUIRE(table.size() == reference.size());
        for (std::size_t s = 0; s < table.size(); ++s)
            CHECK(widened(table[s]) == reference[s]);
    }
}

TEST_CASE("alpha-beta at full depth equals the retrograde value") {
    std::mt19937 random(3);
    const std::vector<std::vector<std::uint32_t>> speed_sets = {{4}, {5}, {8}, {4, 4}, {5, 2}};
    AlphaBetaSettings settings;
    settings.node_budget = std::numeric_limits<std::uint64_t>::max();
    settings.table_bits = 20;
    std::size_t solved = 0;
    std::size_t escapes = 0;
    for (std::size_t round = 0; round < 10; ++round) {
        const std::vector<std::uint32_t> &speeds = speed_sets[round % speed_sets.size()];
        const std::size_t n = speeds.size() == 1 ? 4 + random() % 3 : 3 + random() % 2;
        const std::vector<std::size_t> exits{0};
        const PursuitGame game(n, random_graph(random, n, 1 + random() % 2), exits, rules_with(speeds));
        const std::vector<std::uint16_t> table = retrograde_analysis(game);
        std::uint16_t longest = 0;
        for (const std::uint16_t value : table)
            if (value != retrograde_never)
                longest = std::max(longest, value);
        // A capture in `longest` moves takes at most that many rounds; one more round shows
        // that an escape survives past every capture there is.
        settings.max_depth = longest + 1u;
        AlphaBetaSearch<PursuitGame> search(settings);
        for (std::size_t s = 0; s < table.size(); ++s) {
            PursuitState start = game.state_at(s);
            if (start.step != 0)
                continue;
            const AlphaBetaResult<std::size_t> result = search.search(game, start);
            if (table[s] == retrograde_never) {
                CHECK_FALSE(result.solved);
                CHECK(result.value >= 0);
                ++escapes;
            } else {
                CHECK(result.value == -(game.rules().capture_value - table[s]));
                ++solved;
            }
        }
    }
    CHECK(solved > 0);
    CHECK(escapes > 0);
}

TEST_CASE("with capture at distance zero one pursuer catches the evader on every tree") {
    std::mt19937 random(13);
    for (int round = 0; round < 50; ++round) {
        const std::size_t n = 1 + random() % 12;
        const PursuitGame game(n, random_tree(random, n), {});
        const std::vector<std::uint16_t> table = retrograde_analysis(game);
        for (const std::uint16_t value : table)
            CHECK(value != retrograde_never);
    }
    // From one end of a path of L links to the other: the evader waits at its end, so the
    // capture comes with the pursuer's L-th move, in round L, after 2L moves.
    for (std::size_t length = 1; length <= 9; ++length) {
        const PursuitGame path(length + 1, path_links(length + 1), {});
        const std::vector<std::uint16_t> table = retrograde_analysis(path);
        CHECK(table[path.index(path.start(length, std::vector<std::size_t>{0}))] == 2 * length);
    }
}

TEST_CASE(
    "with capture at distance zero one pursuer of equal speed never catches on a cycle of four or more") {
    for (std::size_t n = 4; n <= 8; ++n) {
        const PursuitGame game(n, cycle_links(n), {});
        const std::vector<std::uint16_t> table = retrograde_analysis(game);
        for (std::size_t s = 0; s < table.size(); ++s) {
            const PursuitState state = game.state_at(s);
            if (game.maximizing(state) && !game.captured(state))
                CHECK(table[s] == retrograde_never);
        }
        // A pursuer twice as fast gains a vertex per round and catches from everywhere.
        const PursuitGame fast(n, cycle_links(n), {}, rules_with({8}));
        for (const std::uint16_t value : retrograde_analysis(fast))
            CHECK(value != retrograde_never);
    }
    // On a cycle of three the pursuer is always next to the evader.
    const PursuitGame triangle(3, cycle_links(3), {});
    for (const std::uint16_t value : retrograde_analysis(triangle))
        CHECK(value != retrograde_never);
}

TEST_CASE("an isomorphic graph gives the same evaluation and the same values") {
    std::mt19937 random(17);
    for (int round = 0; round < 30; ++round) {
        const std::size_t n = 3 + random() % 10;
        const std::vector<DirectedEdge> links = random_graph(random, n, random() % 6);
        std::vector<std::size_t> exits;
        for (std::size_t v = 0; v < n; ++v)
            if (random() % 3 == 0)
                exits.push_back(v);
        std::vector<std::size_t> relabel(n);
        std::iota(relabel.begin(), relabel.end(), std::size_t{0});
        shuffle(relabel, random);
        std::vector<DirectedEdge> moved;
        moved.reserve(links.size());
        for (const DirectedEdge &link : links)
            moved.push_back(random() % 2 == 0 ? DirectedEdge{relabel[link.from], relabel[link.to]}
                                              : DirectedEdge{relabel[link.to], relabel[link.from]});
        shuffle(moved, random);
        std::vector<std::size_t> moved_exits;
        moved_exits.reserve(exits.size());
        for (const std::size_t exit : exits)
            moved_exits.push_back(relabel[exit]);

        const PursuitRules rules =
            rules_with(round % 2 == 0 ? std::vector<std::uint32_t>{4, 5} : std::vector<std::uint32_t>{8});
        const PursuitGame game(n, links, exits, rules);
        const PursuitGame image(n, moved, moved_exits, rules);
        const auto map = [&](PursuitState state) {
            state.evader = relabel[state.evader];
            for (std::size_t i = 0; i < game.pursuer_count(); ++i)
                state.pursuers[i] = relabel[state.pursuers[i]];
            return state;
        };
        for (int k = 0; k < 40; ++k) {
            const PursuitState state = game.state_at(random() % game.state_count());
            const PursuitEvaluation a = game.evaluation(state);
            const PursuitEvaluation b = image.evaluation(map(state));
            CHECK(a.territory == b.territory);
            CHECK(a.exits == b.exits);
            CHECK(a.distance == b.distance);
            CHECK(a.value == b.value);
        }
        if (n <= 7) {
            const std::vector<std::uint16_t> table = retrograde_analysis(game);
            const std::vector<std::uint16_t> image_table = retrograde_analysis(image);
            for (std::size_t s = 0; s < table.size(); ++s)
                CHECK(table[s] == image_table[image.index(map(game.state_at(s)))]);
        }
    }
}

TEST_CASE("the hash treats pursuers of equal speed as one where the evader moves") {
    const PursuitGame game(6, path_links(6), {}, rules_with({4, 4, 5}));
    PursuitState a = game.start(2, std::vector<std::size_t>{0, 5, 3});
    PursuitState b = game.start(2, std::vector<std::size_t>{5, 0, 3});
    CHECK(game.hash(a) == game.hash(b));
    // The pursuer of another speed is not interchangeable with them.
    CHECK(game.hash(a) != game.hash(game.start(2, std::vector<std::size_t>{0, 3, 5})));
    // Within the round, pursuer 0 has moved and pursuer 1 not: no longer interchangeable.
    a.step = b.step = 2;
    CHECK(game.mover(2) == 2);
    CHECK(game.hash(a) != game.hash(b));
    // The move count is part of the position, since a capture's value depends on it.
    PursuitState later = game.start(2, std::vector<std::size_t>{0, 5, 3});
    later.moves = 4;
    CHECK(game.hash(later) != game.hash(game.start(2, std::vector<std::size_t>{0, 5, 3})));
    // The same in every run: keys from the fixed seed.
    const PursuitGame again(6, path_links(6), {}, rules_with({4, 4, 5}));
    CHECK(again.hash(later) == game.hash(later));
}

TEST_CASE("moves come nearest the evader first for a pursuer and farthest from the pursuers for the evader") {
    // 0 - 1 - 2 - 3 - 4 and 2 - 5: the evader on 2, the pursuer on 4.
    std::vector<DirectedEdge> links = path_links(5);
    links.push_back({2, 5});
    const PursuitGame game(6, links, {});
    const PursuitState state = game.start(2, std::vector<std::size_t>{4});
    std::vector<std::size_t> moves;
    game.moves(state, moves);
    CHECK(moves == std::vector<std::size_t>{1, 5, 2, 3}); // distances 3, 3, 2, 1 from the pursuer
    const PursuitState after = game.apply(state, 1);
    CHECK(after.evader == 1);
    CHECK(after.step == 1);
    CHECK(after.moves == 1);
    moves.clear();
    game.moves(after, moves);
    CHECK(moves == std::vector<std::size_t>{3, 4}); // distances 2, 3 to the evader
    CHECK(game.depth_cost(state, 1) == 0);
    CHECK(game.depth_cost(after, 3) == 1);
    CHECK_THROWS_AS(game.apply(after, 2), std::invalid_argument);
}

namespace {
/// Breadth-first distances in moves from `source` over `links`, independent of PursuitGame.
std::vector<std::uint32_t> reference_distances(std::size_t n, const std::vector<DirectedEdge> &links,
                                               std::size_t source) {
    std::vector<std::vector<std::size_t>> adjacent(n);
    for (const DirectedEdge &link : links) {
        adjacent[link.from].push_back(link.to);
        adjacent[link.to].push_back(link.from);
    }
    std::vector<std::uint32_t> out(n, infinite);
    std::vector<std::size_t> queue{source};
    out[source] = 0;
    for (std::size_t head = 0; head < queue.size(); ++head)
        for (const std::size_t next : adjacent[queue[head]])
            if (out[next] == infinite) {
                out[next] = out[queue[head]] + 1;
                queue.push_back(next);
            }
    return out;
}

/// Checks evaluate(), the evaluation's distance and the move order of `state` against
/// reference_distances(), for a game with the distances alone in its evaluation.
void check_against_reference(const PursuitGame &game, const std::vector<DirectedEdge> &links,
                             const PursuitState &state) {
    const std::size_t n = game.vertex_count();
    const auto evader = reference_distances(n, links, state.evader);
    std::size_t distance = 0;
    std::vector<std::vector<std::uint32_t>> pursuers;
    for (std::size_t i = 0; i < game.pursuer_count(); ++i) {
        pursuers.push_back(reference_distances(n, links, state.pursuers[i]));
        distance += std::min<std::size_t>(evader[state.pursuers[i]], game.rules().distance_cap);
    }
    CHECK(game.evaluation(state).distance == distance);
    CHECK(game.evaluate(state) == game.rules().weights.distance * static_cast<GameValue>(distance));
    for (std::size_t step = 0; step < game.cycle_length(); ++step) {
        PursuitState at = state;
        at.step = step;
        const std::size_t who = game.mover(step);
        const std::size_t from = who == 0 ? at.evader : at.pursuers[who - 1];
        const auto key = [&](std::size_t v) {
            if (who != 0)
                return evader[v];
            std::uint32_t nearest = infinite;
            for (const auto &row : pursuers)
                nearest = std::min(nearest, row[v]);
            return nearest;
        };
        std::vector<std::size_t> expected = {from};
        for (const std::size_t v : game.neighbors(from))
            expected.push_back(v);
        std::sort(expected.begin(), expected.end(), [&](std::size_t a, std::size_t b) {
            if (key(a) != key(b))
                return who == 0 ? key(a) > key(b) : key(a) < key(b);
            return a < b;
        });
        std::vector<std::size_t> moves;
        game.moves(at, moves);
        CHECK(moves == expected);
    }
}
} // namespace

TEST_CASE("the evaluation and the move order follow breadth-first distances with and without the table") {
    std::mt19937 random(2402);
    PursuitRules rules = rules_with({4, 5, 4});
    rules.weights = {.territory = 0, .exits = 0, .distance = 3};
    rules.distance_cap = 12;
    // Small graphs keep a table of every pair; a larger one searches by breadth.
    for (const std::size_t n : {std::size_t{2}, std::size_t{9}, std::size_t{40}, pursuit_table_vertices,
                                pursuit_table_vertices + 50}) {
        const auto links = random_graph(random, n, n / 3);
        const PursuitGame game(n, links, {}, rules);
        for (int trial = 0; trial < 20; ++trial) {
            const std::vector<std::size_t> pursuers{random() % n, random() % n, random() % n};
            check_against_reference(game, links, game.start(random() % n, pursuers));
        }
    }
    // Two components: an unreached pursuer counts the cap, and the order still holds.
    const std::vector<DirectedEdge> split{{0, 1}, {1, 2}, {3, 4}};
    const PursuitGame apart(5, split, {}, rules);
    check_against_reference(apart, split, apart.start(0, std::vector<std::size_t>{1, 3, 4}));
}

TEST_CASE("a game with other rules equals one built with them") {
    std::mt19937 random(77);
    const std::size_t n = 30;
    const auto links = random_graph(random, n, 8);
    const std::vector<std::size_t> exits{0, 7, 21};
    const PursuitGame base(n, links, exits);
    PursuitRules rules = rules_with({5, 4});
    rules.weights = {.territory = 2, .exits = 3, .distance = 5};
    rules.distance_cap = 6;
    rules.capture = [](std::size_t pursuer, std::size_t evader) { return pursuer + 1 == evader; };
    const PursuitGame adopted = base.with_rules(rules);
    const PursuitGame built(n, links, exits, rules);
    CHECK(adopted.pursuer_count() == 2);
    CHECK(adopted.cycle_length() == built.cycle_length());
    CHECK(adopted.state_count() == built.state_count());
    for (int trial = 0; trial < 50; ++trial) {
        PursuitState state = built.start(random() % n, std::vector<std::size_t>{random() % n, random() % n});
        state.step = random() % built.cycle_length();
        CHECK(adopted.evaluate(state) == built.evaluate(state));
        CHECK(adopted.terminal_value(state) == built.terminal_value(state));
        CHECK(adopted.hash(state) == built.hash(state));
        CHECK(adopted.index(state) == built.index(state));
        std::vector<std::size_t> a, b;
        adopted.moves(state, a);
        built.moves(state, b);
        CHECK(a == b);
    }
    // The base game keeps its own rules, and rules out of range throw as in the constructor.
    CHECK(base.pursuer_count() == 1);
    CHECK_THROWS_AS(base.with_rules(rules_with({})), std::invalid_argument);
    CHECK_THROWS_AS(base.with_rules(rules_with({17})), std::invalid_argument);
}

TEST_CASE("a capture is worth less the later it comes and less than any position that goes on") {
    PursuitRules rules;
    rules.capture_value = 100;
    const PursuitGame game(3, path_links(3), {}, rules);
    PursuitState caught = game.start(1, std::vector<std::size_t>{1});
    CHECK(game.terminal_value(caught) == -100);
    caught.moves = 7;
    CHECK(game.terminal_value(caught) == -93);
    caught.moves = 250;
    CHECK(game.terminal_value(caught) == -1);
    CHECK_FALSE(game.terminal_value(game.start(0, std::vector<std::size_t>{2})).has_value());

    // From one end of a path of three, the search sees the capture after four moves, in the
    // second round.
    AlphaBetaSettings settings;
    settings.max_depth = 2;
    const AlphaBetaResult<std::size_t> result =
        alpha_beta_search(game, game.start(2, std::vector<std::size_t>{0}), settings);
    CHECK(result.depth == 2);
    CHECK(result.value == -96);
    CHECK(result.principal_variation == std::vector<std::size_t>{2, 1, 2, 2});
}

TEST_CASE("invalid games, states and moves are rejected") {
    const auto links = path_links(3);
    CHECK_THROWS_AS(PursuitGame(0, {}, {}), std::invalid_argument);
    const std::vector<DirectedEdge> outside{{0, 3}};
    CHECK_THROWS_AS(PursuitGame(3, outside, {}), std::invalid_argument);
    const std::vector<std::size_t> bad_exit{3};
    CHECK_THROWS_AS(PursuitGame(3, links, bad_exit), std::invalid_argument);
    CHECK_THROWS_AS(PursuitGame(3, links, {}, rules_with({})), std::invalid_argument);
    CHECK_THROWS_AS(PursuitGame(3, links, {}, rules_with({4, 4, 4, 4, 4})), std::invalid_argument);
    CHECK_THROWS_AS(PursuitGame(3, links, {}, rules_with({0})), std::invalid_argument);
    CHECK_THROWS_AS(PursuitGame(3, links, {}, rules_with({17})), std::invalid_argument);
    PursuitRules negative;
    negative.weights.exits = -1;
    CHECK_THROWS_AS(PursuitGame(3, links, {}, negative), std::invalid_argument);
    PursuitRules heavy;
    heavy.weights.territory = game_value_limit / 2;
    CHECK_THROWS_AS(PursuitGame(3, links, {}, heavy), std::invalid_argument);
    // The cap alone carries the evaluation past the limit, with a 32-bit size_t (WebAssembly)
    // as with a 64-bit one; the same weight with the default cap fits.
    PursuitRules far;
    far.weights.distance = GameValue{1} << 40;
    CHECK_NOTHROW(PursuitGame(3, links, {}, far));
    far.distance_cap = std::numeric_limits<std::size_t>::max();
    CHECK_THROWS_AS(PursuitGame(3, links, {}, far), std::invalid_argument);
    PursuitRules no_capture;
    no_capture.capture_value = 0;
    CHECK_THROWS_AS(PursuitGame(3, links, {}, no_capture), std::invalid_argument);
    no_capture.capture_value = game_value_limit;
    CHECK_THROWS_AS(PursuitGame(3, links, {}, no_capture), std::invalid_argument);

    const PursuitGame game(3, links, {});
    CHECK_THROWS_AS(game.start(3, std::vector<std::size_t>{0}), std::invalid_argument);
    CHECK_THROWS_AS(game.start(0, std::vector<std::size_t>{3}), std::invalid_argument);
    CHECK_THROWS_AS(game.start(0, std::vector<std::size_t>{1, 2}), std::invalid_argument);
    CHECK_THROWS_AS(game.neighbors(3), std::invalid_argument);
    CHECK_THROWS_AS(game.exit(3), std::invalid_argument);
    CHECK_THROWS_AS(game.mover(2), std::invalid_argument);
    CHECK_THROWS_AS(game.closes_round(2), std::invalid_argument);
    CHECK_THROWS_AS(game.state_at(game.state_count()), std::invalid_argument);
    PursuitState wrong = game.start(0, std::vector<std::size_t>{1});
    wrong.step = 2;
    CHECK_THROWS_AS(game.index(wrong), std::invalid_argument);
    CHECK_THROWS_AS(game.apply(game.start(0, std::vector<std::size_t>{1}), 2), std::invalid_argument);

    // Self-links and repeated links change nothing.
    const std::vector<DirectedEdge> noisy{{0, 1}, {1, 0}, {1, 1}, {2, 1}, {1, 2}};
    const PursuitGame clean(3, noisy, {});
    CHECK(clean.neighbors(1).size() == 2);
    CHECK(retrograde_analysis(clean) == retrograde_analysis(game));

    // A graph whose states overflow std::size_t.
    const PursuitGame huge(std::size_t{1} << 14, {}, {}, rules_with({4, 4, 4, 4}));
    CHECK_THROWS_AS(huge.state_count(), std::overflow_error);
}

TEST_CASE("retrograde analysis rejects inconsistent games and values that do not fit") {
    ListGame game;
    game.next = {{1}, {}};
    game.won = {false, true};
    game.attacker = {true, false};
    game.link_back();
    CHECK(retrograde_analysis(game) == std::vector<std::uint16_t>{1, 0});

    ListGame stuck = game;
    stuck.won = {false, false};
    CHECK_THROWS_AS(retrograde_analysis(stuck), std::invalid_argument);

    ListGame outside = game;
    outside.next = {{2}, {}};
    CHECK_THROWS_AS(retrograde_analysis(outside), std::invalid_argument);
    ListGame outside_back = game;
    outside_back.previous = {{}, {5}};
    CHECK_THROWS_AS(retrograde_analysis(outside_back), std::invalid_argument);

    // A chain of 65,536 attacker states: the last takes 65,535 moves, which two bytes cannot
    // hold apart from `retrograde_never`.
    ListGame chain;
    const std::size_t length = 65536;
    chain.next.resize(length);
    for (std::size_t s = 0; s < length; ++s) {
        chain.won.push_back(s == 0);
        chain.attacker.push_back(true);
        if (s > 0)
            chain.next[s] = {s - 1};
    }
    chain.link_back();
    CHECK_THROWS_AS(retrograde_analysis(chain), std::overflow_error);
    chain.next.pop_back();
    chain.won.pop_back();
    chain.attacker.pop_back();
    chain.link_back();
    CHECK(retrograde_analysis(chain).back() == 65534);
}
