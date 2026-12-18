# Comments of include/kinetra/simulation/graph.h

Raw material, not published: the comments removed from `include/kinetra/simulation/graph.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 7

````cpp
/// A directed edge between two vertices of a graph, given by their indices.
````

Before: `struct DirectedEdge {`

## Line 13

````cpp
/// The strongly connected components of a directed graph: maximal sets of vertices in which
````

Before: `struct StronglyConnectedComponents {`

## Line 14

````cpp
/// every vertex reaches every other along the edges. Every vertex is in exactly one; a vertex
````

Before: `struct StronglyConnectedComponents {`

## Line 15

````cpp
/// on no cycle is a component of its own.
````

Before: `struct StronglyConnectedComponents {`

## Line 16

````cpp
///
````

Before: `struct StronglyConnectedComponents {`

## Line 17

````cpp
/// Components are numbered in reverse topological order: an edge from a vertex of component
````

Before: `struct StronglyConnectedComponents {`

## Line 18

````cpp
/// `a` to a vertex of another component `b` has `b < a`, so the components no edge leaves come
````

Before: `struct StronglyConnectedComponents {`

## Line 19

````cpp
/// first. The numbering and the order within a component depend only on the set of edges, not
````

Before: `struct StronglyConnectedComponents {`

## Line 20

````cpp
/// on their order or repetition, so the same graph gives the same result on every platform.
````

Before: `struct StronglyConnectedComponents {`

## Line 22

````cpp
/// The component of each vertex, indexed by vertex.
````

Before: `std::vector<std::size_t> component_of;`

## Line 24

````cpp
/// The members of every component, component after component and ascending within one;
````

Before: `std::vector<std::size_t> vertices;`

## Line 25

````cpp
/// component `c` spans `[offsets[c], offsets[c + 1])`.
````

Before: `std::vector<std::size_t> vertices;`

## Line 27

````cpp
/// One more entry than there are components; starts at zero, ends at the vertex count.
````

Before: `std::vector<std::size_t> offsets{0};`

## Line 30

````cpp
/// Number of components.
````

Before: `std::size_t count() const { return offsets.size() - 1; }`

## Line 32

````cpp
/// The members of `component`, ascending. Throws std::out_of_range for a component at or
````

Before: `std::span<const std::size_t> members(std::size_t component) const;`

## Line 33

````cpp
/// past `count()`.
````

Before: `std::span<const std::size_t> members(std::size_t component) const;`

## Line 37

````cpp
/// The strongly connected components of the graph on vertices `0 .. vertex_count - 1` with
````

Before: `StronglyConnectedComponents strongly_connected_components(std::size_t vertex_count,`

## Line 38

````cpp
/// `edges`, by Tarjan's algorithm: one pass, iterative, so a path of any length cannot overflow
````

Before: `StronglyConnectedComponents strongly_connected_components(std::size_t vertex_count,`

## Line 39

````cpp
/// the call stack. Time and memory are linear in vertices plus edges. Self-loops and repeated
````

Before: `StronglyConnectedComponents strongly_connected_components(std::size_t vertex_count,`

## Line 40

````cpp
/// edges are allowed and change nothing. Throws std::invalid_argument for an edge with an
````

Before: `StronglyConnectedComponents strongly_connected_components(std::size_t vertex_count,`

## Line 41

````cpp
/// endpoint at or past `vertex_count`.
````

Before: `StronglyConnectedComponents strongly_connected_components(std::size_t vertex_count,`

## Line 45

````cpp
/// Who waits for whom: a directed graph over agents `0 .. agents() - 1` with an edge from a
````

Before: `class WaitForGraph {`

## Line 46

````cpp
/// waiter to each agent it waits for. A group of agents that wait for each other in a cycle can
````

Before: `class WaitForGraph {`

## Line 47

````cpp
/// make no progress until one of them stops waiting: a deadlock. What counts as waiting is the
````

Before: `class WaitForGraph {`

## Line 48

````cpp
/// caller's rule; the graph holds no time and no positions, and is rebuilt as often as the
````

Before: `class WaitForGraph {`

## Line 49

````cpp
/// caller likes (every tick, say) with `reset`.
````

Before: `class WaitForGraph {`

## Line 50

````cpp
///
````

Before: `class WaitForGraph {`

## Line 51

````cpp
/// Results depend only on the set of waits, not on the order they were added in. A copy is
````

Before: `class WaitForGraph {`

## Line 52

````cpp
/// independent. Not thread-safe.
````

Before: `class WaitForGraph {`

## Line 55

````cpp
/// A graph over `agents` agents without waits.
````

Before: `explicit WaitForGraph(std::size_t agents = 0) : agents_(agents) {}`

## Line 58

````cpp
/// Removes every wait and sets the number of agents.
````

Before: `void reset(std::size_t agents);`

## Line 60

````cpp
/// Records that `waiter` waits for `holder`; recording a wait again changes no result.
````

Before: `void add_wait(std::size_t waiter, std::size_t holder);`

## Line 61

````cpp
/// Throws std::invalid_argument, before changing anything, for an agent at or past
````

Before: `void add_wait(std::size_t waiter, std::size_t holder);`

## Line 62

````cpp
/// `agents()` and for an agent that waits for itself.
````

Before: `void add_wait(std::size_t waiter, std::size_t holder);`

## Line 66

````cpp
/// The waits recorded since the last reset, in the order they were added, repeats included.
````

Before: `std::span<const DirectedEdge> waits() const { return waits_; }`

## Line 68

````cpp
/// The agents `waiter` waits for, ascending and without repeats. Throws
````

Before: `std::vector<std::size_t> holders(std::size_t waiter) const;`

## Line 69

````cpp
/// std::invalid_argument for an agent at or past `agents()`.
````

Before: `std::vector<std::size_t> holders(std::size_t waiter) const;`

## Line 71

````cpp
/// Every group of two or more agents that wait for each other in a cycle: a strongly
````

Before: `std::vector<std::vector<std::size_t>> cycles() const;`

## Line 72

````cpp
/// connected component of the graph with more than one member, so every member waits,
````

Before: `std::vector<std::vector<std::size_t>> cycles() const;`

## Line 73

````cpp
/// directly or along a chain, for every other. Members ascending; groups ordered by their
````

Before: `std::vector<std::vector<std::size_t>> cycles() const;`

## Line 74

````cpp
/// smallest member. Empty when nothing deadlocks. Linear in agents plus waits.
````

Before: `std::vector<std::vector<std::size_t>> cycles() const;`

## Line 83

````cpp
// namespace kinetra
````
