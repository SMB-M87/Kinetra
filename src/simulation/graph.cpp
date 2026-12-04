#include <kinetra/simulation/graph.h>

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <string>

namespace kinetra {
namespace {
constexpr std::size_t unvisited = std::numeric_limits<std::size_t>::max();

void check_edges(std::size_t vertex_count, std::span<const DirectedEdge> edges) {
    for (const DirectedEdge &edge : edges) {
        if (edge.from >= vertex_count || edge.to >= vertex_count) {
            throw std::invalid_argument("strongly_connected_components: edge " + std::to_string(edge.from) +
                                        " -> " + std::to_string(edge.to) +
                                        " has an endpoint at or past the " + std::to_string(vertex_count) +
                                        " vertices");
        }
    }
}

/// Adjacency in compressed rows, each row's targets ascending. Two counting sorts, by target
/// and then stably by source, keep it linear; the ascending rows are what make Tarjan's visit
/// order, and so the numbering, a function of the edge set alone.
struct Adjacency {
    std::vector<std::size_t> row_start; // vertex_count + 1 entries
    std::vector<std::size_t> targets;
};

Adjacency sorted_adjacency(std::size_t vertex_count, std::span<const DirectedEdge> edges) {
    std::vector<std::size_t> by_target_start(vertex_count + 1, 0);
    for (const DirectedEdge &edge : edges)
        ++by_target_start[edge.to + 1];
    for (std::size_t v = 0; v < vertex_count; ++v)
        by_target_start[v + 1] += by_target_start[v];
    std::vector<std::size_t> by_target(edges.size());
    for (std::size_t e = 0; e < edges.size(); ++e)
        by_target[by_target_start[edges[e].to]++] = e;

    Adjacency adjacency{std::vector<std::size_t>(vertex_count + 1, 0),
                        std::vector<std::size_t>(edges.size())};
    for (const DirectedEdge &edge : edges)
        ++adjacency.row_start[edge.from + 1];
    for (std::size_t v = 0; v < vertex_count; ++v)
        adjacency.row_start[v + 1] += adjacency.row_start[v];
    std::vector<std::size_t> fill(adjacency.row_start.begin(), adjacency.row_start.end() - 1);
    for (std::size_t e : by_target)
        adjacency.targets[fill[edges[e].from]++] = edges[e].to;
    return adjacency;
}

/// One vertex of Tarjan's depth-first search in progress: the explicit stack replaces the
/// recursion, so a path of 10^6 vertices needs no call stack.
struct Frame {
    std::size_t vertex;
    std::size_t next_edge;
};
} // namespace

std::span<const std::size_t> StronglyConnectedComponents::members(std::size_t component) const {
    if (component >= count())
        throw std::out_of_range("StronglyConnectedComponents::members: component " +
                                std::to_string(component) + " of " + std::to_string(count()));
    return std::span<const std::size_t>(vertices).subspan(offsets[component],
                                                          offsets[component + 1] - offsets[component]);
}

StronglyConnectedComponents strongly_connected_components(std::size_t vertex_count,
                                                          std::span<const DirectedEdge> edges) {
    check_edges(vertex_count, edges);
    const Adjacency adjacency = sorted_adjacency(vertex_count, edges);

    StronglyConnectedComponents result;
    result.component_of.assign(vertex_count, unvisited);
    // `order` is the visit index of each vertex, `low` the smallest visit index it reaches
    // through its subtree and at most one edge back into the open stack.
    std::vector<std::size_t> order(vertex_count, unvisited);
    std::vector<std::size_t> low(vertex_count, 0);
    std::vector<std::size_t> open; // Tarjan's stack: visited vertices without a component yet
    std::vector<Frame> frames;
    std::size_t visits = 0;
    std::size_t components = 0;

    for (std::size_t root = 0; root < vertex_count; ++root) {
        if (order[root] != unvisited)
            continue;
        order[root] = low[root] = visits++;
        open.push_back(root);
        frames.push_back({root, adjacency.row_start[root]});
        while (!frames.empty()) {
            Frame &frame = frames.back();
            const std::size_t v = frame.vertex;
            if (frame.next_edge < adjacency.row_start[v + 1]) {
                const std::size_t w = adjacency.targets[frame.next_edge++];
                if (order[w] == unvisited) {
                    order[w] = low[w] = visits++;
                    open.push_back(w);
                    frames.push_back({w, adjacency.row_start[w]}); // invalidates `frame`
                } else if (result.component_of[w] == unvisited) {
                    // w is still open, so on the stack: a cycle back into the current path.
                    low[v] = std::min(low[v], order[w]);
                }
                continue;
            }
            // Every edge of v is done: v roots a component when nothing below it reached
            // above it. Its members are the open vertices from v up.
            if (low[v] == order[v]) {
                std::size_t member = unvisited;
                do {
                    member = open.back();
                    open.pop_back();
                    result.component_of[member] = components;
                } while (member != v);
                ++components;
            }
            frames.pop_back();
            if (!frames.empty()) {
                const std::size_t parent = frames.back().vertex;
                low[parent] = std::min(low[parent], low[v]);
            }
        }
    }

    // Group the members by a counting sort over ascending vertices, which keeps each
    // component's members ascending without a comparison sort.
    result.offsets.assign(components + 1, 0);
    for (std::size_t c : result.component_of)
        ++result.offsets[c + 1];
    for (std::size_t c = 0; c < components; ++c)
        result.offsets[c + 1] += result.offsets[c];
    result.vertices.resize(vertex_count);
    std::vector<std::size_t> fill(result.offsets.begin(), result.offsets.end() - 1);
    for (std::size_t v = 0; v < vertex_count; ++v)
        result.vertices[fill[result.component_of[v]]++] = v;
    return result;
}

void WaitForGraph::reset(std::size_t agents) {
    agents_ = agents;
    waits_.clear();
}

void WaitForGraph::check_agent(std::size_t agent) const {
    if (agent >= agents_)
        throw std::invalid_argument("WaitForGraph: agent " + std::to_string(agent) + " is at or past the " +
                                    std::to_string(agents_) + " agents");
}

void WaitForGraph::add_wait(std::size_t waiter, std::size_t holder) {
    check_agent(waiter);
    check_agent(holder);
    if (waiter == holder)
        throw std::invalid_argument("WaitForGraph: agent " + std::to_string(waiter) +
                                    " cannot wait for itself");
    waits_.push_back({waiter, holder});
}

std::vector<std::size_t> WaitForGraph::holders(std::size_t waiter) const {
    check_agent(waiter);
    std::vector<std::size_t> result;
    for (const DirectedEdge &wait : waits_)
        if (wait.from == waiter)
            result.push_back(wait.to);
    std::sort(result.begin(), result.end());
    result.erase(std::unique(result.begin(), result.end()), result.end());
    return result;
}

std::vector<std::vector<std::size_t>> WaitForGraph::cycles() const {
    const StronglyConnectedComponents components = strongly_connected_components(agents_, waits_);
    std::vector<std::vector<std::size_t>> result;
    for (std::size_t c = 0; c < components.count(); ++c) {
        const std::span<const std::size_t> members = components.members(c);
        if (members.size() > 1)
            result.emplace_back(members.begin(), members.end());
    }
    // Members are ascending, so the first is the smallest; groups are disjoint, so no ties.
    std::sort(
        result.begin(), result.end(),
        [](const std::vector<std::size_t> &a, const std::vector<std::size_t> &b) { return a[0] < b[0]; });
    return result;
}
} // namespace kinetra
