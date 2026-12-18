# Comments of tests/graph_tests.cpp

Raw material, not published: the comments removed from `tests/graph_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for strongly_connected_components and WaitForGraph: components against
````

Before: `#include <kinetra/simulation/graph.h>`

## Line 2

````cpp
// brute-force reachability on seeded random graphs, the reverse topological numbering, a
````

Before: `#include <kinetra/simulation/graph.h>`

## Line 3

````cpp
// result that depends only on the edge set, deep graphs without recursion, and deadlocks as
````

Before: `#include <kinetra/simulation/graph.h>`

## Line 4

````cpp
// cycles of waits.
````

Before: `#include <kinetra/simulation/graph.h>`

## Line 18

````cpp
/// Reachability by repeated breadth-first search: `reach[a][b]` when b can be reached from a
````

Before: `std::vector<std::vector<bool>> brute_reachability(std::size_t n, const std::vector<DirectedEdge> &edges) {`

## Line 19

````cpp
/// along zero or more edges.
````

Before: `std::vector<std::vector<bool>> brute_reachability(std::size_t n, const std::vector<DirectedEdge> &edges) {`

## Line 48

````cpp
/// Every vertex appears once in `vertices`, ascending within each component, and agrees with
````

Before: `void check_layout(const StronglyConnectedComponents &scc, std::size_t n) {`

## Line 49

````cpp
/// `component_of`.
````

Before: `void check_layout(const StronglyConnectedComponents &scc, std::size_t n) {`

## Line 63

````cpp
// namespace
````

Before: `TEST_CASE("components are the classes of mutual reachability on random graphs") {`

## Line 153

````cpp
// waits on the cycle but is not in it
````

Before: `const auto cycles = graph.cycles();`

## Line 169

````cpp
// A three-cycle 6 -> 3 -> 5 -> 6 and a two-cycle 4 <-> 0, linked by a one-way wait.
````

Before: `graph.add_wait(6, 3);`
