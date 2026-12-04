// Contract tests for strongly_connected_components and WaitForGraph: components against
// brute-force reachability on seeded random graphs, the reverse topological numbering, a
// result that depends only on the edge set, deep graphs without recursion, and deadlocks as
// cycles of waits.
#include <kinetra/simulation/graph.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cstddef>
#include <random>
#include <stdexcept>
#include <vector>

using namespace kinetra;

namespace {
/// Reachability by repeated breadth-first search: `reach[a][b]` when b can be reached from a
/// along zero or more edges.
std::vector<std::vector<bool>> brute_reachability(std::size_t n, const std::vector<DirectedEdge> &edges) {
    std::vector<std::vector<std::size_t>> out(n);
    for (const DirectedEdge &e : edges)
        out[e.from].push_back(e.to);
    std::vector<std::vector<bool>> reach(n, std::vector<bool>(n, false));
    for (std::size_t s = 0; s < n; ++s) {
        std::vector<std::size_t> queue{s};
        reach[s][s] = true;
        for (std::size_t i = 0; i < queue.size(); ++i)
            for (std::size_t w : out[queue[i]])
                if (!reach[s][w]) {
                    reach[s][w] = true;
                    queue.push_back(w);
                }
    }
    return reach;
}

std::vector<DirectedEdge> random_edges(std::mt19937 &random, std::size_t n, std::size_t m) {
    std::uniform_int_distribution<std::size_t> vertex(0, n - 1);
    std::vector<DirectedEdge> edges;
    for (std::size_t e = 0; e < m; ++e) {
        const std::size_t from = vertex(random);
        edges.push_back({from, vertex(random)});
    }
    return edges;
}

/// Every vertex appears once in `vertices`, ascending within each component, and agrees with
/// `component_of`.
void check_layout(const StronglyConnectedComponents &scc, std::size_t n) {
    REQUIRE(scc.component_of.size() == n);
    REQUIRE(scc.vertices.size() == n);
    REQUIRE(scc.offsets.front() == 0);
    REQUIRE(scc.offsets.back() == n);
    for (std::size_t c = 0; c < scc.count(); ++c) {
        const auto members = scc.members(c);
        REQUIRE_FALSE(members.empty());
        CHECK(std::is_sorted(members.begin(), members.end()));
        for (std::size_t v : members)
            CHECK(scc.component_of[v] == c);
    }
}
} // namespace

TEST_CASE("components are the classes of mutual reachability on random graphs") {
    std::mt19937 random(20261204);
    for (int trial = 0; trial < 400; ++trial) {
        const std::size_t n = 1 + random() % 24;
        const std::size_t m = random() % (3 * n + 1);
        const std::vector<DirectedEdge> edges = random_edges(random, n, m);
        const StronglyConnectedComponents scc = strongly_connected_components(n, edges);
        check_layout(scc, n);
        const auto reach = brute_reachability(n, edges);
        for (std::size_t a = 0; a < n; ++a)
            for (std::size_t b = 0; b < n; ++b)
                CHECK((scc.component_of[a] == scc.component_of[b]) == (reach[a][b] && reach[b][a]));
    }
}

TEST_CASE("an edge between components points to a lower component number") {
    std::mt19937 random(7);
    for (int trial = 0; trial < 200; ++trial) {
        const std::size_t n = 1 + random() % 30;
        const std::vector<DirectedEdge> edges = random_edges(random, n, random() % (2 * n + 1));
        const StronglyConnectedComponents scc = strongly_connected_components(n, edges);
        for (const DirectedEdge &e : edges)
            CHECK(scc.component_of[e.to] <= scc.component_of[e.from]);
    }
}

TEST_CASE("a chain is numbered from its end, so a component no edge leaves comes first") {
    const std::vector<DirectedEdge> edges{{0, 1}, {1, 2}, {2, 1}, {2, 3}};
    const StronglyConnectedComponents scc = strongly_connected_components(4, edges);
    REQUIRE(scc.count() == 3);
    CHECK(scc.component_of[3] == 0);
    CHECK(scc.component_of[1] == 1);
    CHECK(scc.component_of[2] == 1);
    CHECK(scc.component_of[0] == 2);
}

TEST_CASE("the result depends only on the set of edges, not their order or repeats") {
    std::mt19937 random(99);
    for (int trial = 0; trial < 100; ++trial) {
        const std::size_t n = 1 + random() % 40;
        std::vector<DirectedEdge> edges = random_edges(random, n, random() % (3 * n + 1));
        const StronglyConnectedComponents expected = strongly_connected_components(n, edges);
        std::vector<DirectedEdge> shuffled = edges;
        shuffled.insert(shuffled.end(), edges.begin(),
                        edges.begin() + static_cast<std::ptrdiff_t>(edges.size() / 2));
        std::shuffle(shuffled.begin(), shuffled.end(), random);
        const StronglyConnectedComponents actual = strongly_connected_components(n, shuffled);
        CHECK(actual.component_of == expected.component_of);
        CHECK(actual.vertices == expected.vertices);
        CHECK(actual.offsets == expected.offsets);
    }
}

TEST_CASE("self-loops and isolated vertices are components of their own") {
    const std::vector<DirectedEdge> edges{{1, 1}};
    const StronglyConnectedComponents scc = strongly_connected_components(3, edges);
    CHECK(scc.count() == 3);
    check_layout(scc, 3);
    CHECK(strongly_connected_components(0, {}).count() == 0);
}

TEST_CASE("a cycle and a path of 10^5 edges need no recursion") {
    constexpr std::size_t n = 100'000;
    std::vector<DirectedEdge> path;
    for (std::size_t v = 0; v + 1 < n; ++v)
        path.push_back({v, v + 1});
    const StronglyConnectedComponents chain = strongly_connected_components(n, path);
    CHECK(chain.count() == n);
    CHECK(chain.component_of[n - 1] == 0);
    CHECK(chain.component_of[0] == n - 1);

    path.push_back({n - 1, 0});
    const StronglyConnectedComponents ring = strongly_connected_components(n, path);
    CHECK(ring.count() == 1);
    CHECK(ring.members(0).size() == n);
}

TEST_CASE("an edge outside the vertices throws") {
    const std::vector<DirectedEdge> edges{{0, 3}};
    CHECK_THROWS_AS(strongly_connected_components(3, edges), std::invalid_argument);
    const StronglyConnectedComponents scc = strongly_connected_components(2, {});
    CHECK_THROWS_AS(static_cast<void>(scc.members(2)), std::out_of_range);
}

TEST_CASE("two agents that wait for each other are one cycle") {
    WaitForGraph graph(4);
    graph.add_wait(2, 1);
    graph.add_wait(1, 2);
    graph.add_wait(0, 1); // waits on the cycle but is not in it
    const auto cycles = graph.cycles();
    REQUIRE(cycles.size() == 1);
    CHECK(cycles[0] == std::vector<std::size_t>{1, 2});
}

TEST_CASE("a chain of waits that ends at an agent that waits for nobody is no cycle") {
    WaitForGraph graph(4);
    graph.add_wait(0, 1);
    graph.add_wait(1, 2);
    graph.add_wait(2, 3);
    CHECK(graph.cycles().empty());
}

TEST_CASE("cycles are ordered by their smallest member, members ascending") {
    WaitForGraph graph(7);
    // A three-cycle 6 -> 3 -> 5 -> 6 and a two-cycle 4 <-> 0, linked by a one-way wait.
    graph.add_wait(6, 3);
    graph.add_wait(3, 5);
    graph.add_wait(5, 6);
    graph.add_wait(4, 0);
    graph.add_wait(0, 4);
    graph.add_wait(3, 4);
    const auto cycles = graph.cycles();
    REQUIRE(cycles.size() == 2);
    CHECK(cycles[0] == std::vector<std::size_t>{0, 4});
    CHECK(cycles[1] == std::vector<std::size_t>{3, 5, 6});
}

TEST_CASE("holders are ascending without repeats, and reset removes every wait") {
    WaitForGraph graph(5);
    graph.add_wait(0, 4);
    graph.add_wait(0, 2);
    graph.add_wait(0, 4);
    graph.add_wait(3, 0);
    CHECK(graph.holders(0) == std::vector<std::size_t>{2, 4});
    CHECK(graph.holders(1).empty());
    CHECK(graph.waits().size() == 4);
    graph.reset(2);
    CHECK(graph.agents() == 2);
    CHECK(graph.waits().empty());
    CHECK(graph.holders(1).empty());
}

TEST_CASE("cycles match the components of more than one agent on random wait graphs") {
    std::mt19937 random(4321);
    for (int trial = 0; trial < 200; ++trial) {
        const std::size_t n = 2 + random() % 20;
        WaitForGraph graph(n);
        std::vector<DirectedEdge> edges;
        for (const DirectedEdge &e : random_edges(random, n, random() % (2 * n)))
            if (e.from != e.to) {
                graph.add_wait(e.from, e.to);
                edges.push_back(e);
            }
        const auto reach = brute_reachability(n, edges);
        std::vector<std::vector<std::size_t>> expected;
        std::vector<bool> placed(n, false);
        for (std::size_t a = 0; a < n; ++a) {
            if (placed[a])
                continue;
            std::vector<std::size_t> group;
            for (std::size_t b = a; b < n; ++b)
                if (reach[a][b] && reach[b][a]) {
                    group.push_back(b);
                    placed[b] = true;
                }
            if (group.size() > 1)
                expected.push_back(group);
        }
        CHECK(graph.cycles() == expected);
    }
}

TEST_CASE("an invalid wait throws and changes nothing") {
    WaitForGraph graph(3);
    graph.add_wait(0, 1);
    CHECK_THROWS_AS(graph.add_wait(1, 1), std::invalid_argument);
    CHECK_THROWS_AS(graph.add_wait(3, 0), std::invalid_argument);
    CHECK_THROWS_AS(graph.add_wait(0, 3), std::invalid_argument);
    CHECK_THROWS_AS(static_cast<void>(graph.holders(3)), std::invalid_argument);
    CHECK(graph.waits().size() == 1);
}
