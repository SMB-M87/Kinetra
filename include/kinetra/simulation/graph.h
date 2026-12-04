#pragma once
#include <cstddef>
#include <span>
#include <vector>

namespace kinetra {
/// A directed edge between two vertices of a graph, given by their indices.
struct DirectedEdge {
    std::size_t from;
    std::size_t to;
};

/// The strongly connected components of a directed graph: maximal sets of vertices in which
/// every vertex reaches every other along the edges. Every vertex is in exactly one; a vertex
/// on no cycle is a component of its own.
///
/// Components are numbered in reverse topological order: an edge from a vertex of component
/// `a` to a vertex of another component `b` has `b < a`, so the components no edge leaves come
/// first. The numbering and the order within a component depend only on the set of edges, not
/// on their order or repetition, so the same graph gives the same result on every platform.
struct StronglyConnectedComponents {
    /// The component of each vertex, indexed by vertex.
    std::vector<std::size_t> component_of;
    /// The members of every component, component after component and ascending within one;
    /// component `c` spans `[offsets[c], offsets[c + 1])`.
    std::vector<std::size_t> vertices;
    /// One more entry than there are components; starts at zero, ends at the vertex count.
    std::vector<std::size_t> offsets{0};

    /// Number of components.
    std::size_t count() const { return offsets.size() - 1; }
    /// The members of `component`, ascending. Throws std::out_of_range for a component at or
    /// past `count()`.
    std::span<const std::size_t> members(std::size_t component) const;
};

/// The strongly connected components of the graph on vertices `0 .. vertex_count - 1` with
/// `edges`, by Tarjan's algorithm: one pass, iterative, so a path of any length cannot overflow
/// the call stack. Time and memory are linear in vertices plus edges. Self-loops and repeated
/// edges are allowed and change nothing. Throws std::invalid_argument for an edge with an
/// endpoint at or past `vertex_count`.
StronglyConnectedComponents strongly_connected_components(std::size_t vertex_count,
                                                          std::span<const DirectedEdge> edges);

/// Who waits for whom: a directed graph over agents `0 .. agents() - 1` with an edge from a
/// waiter to each agent it waits for. A group of agents that wait for each other in a cycle can
/// make no progress until one of them stops waiting: a deadlock. What counts as waiting is the
/// caller's rule; the graph holds no time and no positions, and is rebuilt as often as the
/// caller likes (every tick, say) with `reset`.
///
/// Results depend only on the set of waits, not on the order they were added in. A copy is
/// independent. Not thread-safe.
class WaitForGraph {
  public:
    /// A graph over `agents` agents without waits.
    explicit WaitForGraph(std::size_t agents = 0) : agents_(agents) {}

    /// Removes every wait and sets the number of agents.
    void reset(std::size_t agents);
    /// Records that `waiter` waits for `holder`; recording a wait again changes no result.
    /// Throws std::invalid_argument, before changing anything, for an agent at or past
    /// `agents()` and for an agent that waits for itself.
    void add_wait(std::size_t waiter, std::size_t holder);

    std::size_t agents() const { return agents_; }
    /// The waits recorded since the last reset, in the order they were added, repeats included.
    std::span<const DirectedEdge> waits() const { return waits_; }
    /// The agents `waiter` waits for, ascending and without repeats. Throws
    /// std::invalid_argument for an agent at or past `agents()`.
    std::vector<std::size_t> holders(std::size_t waiter) const;
    /// Every group of two or more agents that wait for each other in a cycle: a strongly
    /// connected component of the graph with more than one member, so every member waits,
    /// directly or along a chain, for every other. Members ascending; groups ordered by their
    /// smallest member. Empty when nothing deadlocks. Linear in agents plus waits.
    std::vector<std::vector<std::size_t>> cycles() const;

  private:
    void check_agent(std::size_t agent) const;

    std::size_t agents_;
    std::vector<DirectedEdge> waits_;
};
} // namespace kinetra
