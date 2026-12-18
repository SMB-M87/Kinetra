# Comments of src/simulation/graph.cpp

Raw material, not published: the comments removed from `src/simulation/graph.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 23

````cpp
/// Adjacency in compressed rows, each row's targets ascending. Two counting sorts, by target
````

Before: `struct Adjacency {`

## Line 24

````cpp
/// and then stably by source, keep it linear; the ascending rows are what make Tarjan's visit
````

Before: `struct Adjacency {`

## Line 25

````cpp
/// order, and so the numbering, a function of the edge set alone.
````

Before: `struct Adjacency {`

## Line 27

````cpp
// vertex_count + 1 entries
````

Before: `std::vector<std::size_t> targets;`

## Line 53

````cpp
/// One vertex of Tarjan's depth-first search in progress: the explicit stack replaces the
````

Before: `struct Frame {`

## Line 54

````cpp
/// recursion, so a path of 10^6 vertices needs no call stack.
````

Before: `struct Frame {`

## Line 59

````cpp
// namespace
````

Before: `std::span<const std::size_t> StronglyConnectedComponents::members(std::size_t component) const {`

## Line 76

````cpp
// `order` is the visit index of each vertex, `low` the smallest visit index it reaches
````

Before: `std::vector<std::size_t> order(vertex_count, unvisited);`

## Line 77

````cpp
// through its subtree and at most one edge back into the open stack.
````

Before: `std::vector<std::size_t> order(vertex_count, unvisited);`

## Line 80

````cpp
// Tarjan's stack: visited vertices without a component yet
````

Before: `std::vector<Frame> frames;`

## Line 99

````cpp
// invalidates `frame`
````

Before: `} else if (result.component_of[w] == unvisited) {`

## Line 101

````cpp
// w is still open, so on the stack: a cycle back into the current path.
````

Before: `low[v] = std::min(low[v], order[w]);`

## Line 106

````cpp
// Every edge of v is done: v roots a component when nothing below it reached
````

Before: `if (low[v] == order[v]) {`

## Line 107

````cpp
// above it. Its members are the open vertices from v up.
````

Before: `if (low[v] == order[v]) {`

## Line 125

````cpp
// Group the members by a counting sort over ascending vertices, which keeps each
````

Before: `result.offsets.assign(components + 1, 0);`

## Line 126

````cpp
// component's members ascending without a comparison sort.
````

Before: `result.offsets.assign(components + 1, 0);`

## Line 178

````cpp
// Members are ascending, so the first is the smallest; groups are disjoint, so no ties.
````

Before: `std::sort(`

## Line 184

````cpp
// namespace kinetra
````
