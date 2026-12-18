# Comments of include/kinetra/simulation/clusters.h

Raw material, not published: the comments removed from `include/kinetra/simulation/clusters.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Groups of points that lie near each other (SMB-M87/Kinetra-Lab#631): the connected
````

Before: `#include <kinetra/simulation/math.h>`

## Line 3

````cpp
// components of the graph that joins every two points at most a reach apart. A crowd that
````

Before: `#include <kinetra/simulation/math.h>`

## Line 4

````cpp
// spreads over a large world falls apart into such groups; a camera or a map can then find
````

Before: `#include <kinetra/simulation/math.h>`

## Line 5

````cpp
// each of them.
````

Before: `#include <kinetra/simulation/math.h>`

## Line 16

````cpp
/// One group of points: those joined to each other by a chain of points, each at most the
````

Before: `struct Cluster {`

## Line 17

````cpp
/// reach from the next.
````

Before: `struct Cluster {`

## Line 19

````cpp
/// How many points it holds; at least one.
````

Before: `std::size_t count{};`

## Line 21

````cpp
/// The mean of its points, in the caller's units.
````

Before: `Vec2 center{};`

## Line 23

````cpp
/// The smallest box around its points, edges included.
````

Before: `Aabb bounds{};`

## Line 25

````cpp
/// Its point with the lowest index: names the cluster for a stable order.
````

Before: `std::size_t first{};`

## Line 29

````cpp
/// The clusters of a set of points, and which cluster each point belongs to.
````

Before: `struct Clusters {`

## Line 31

````cpp
/// Largest first; among clusters of the same count, the one whose `first` is lowest first.
````

Before: `std::vector<Cluster> clusters;`

## Line 33

````cpp
/// Per point, by its index, the index of its cluster in `clusters`.
````

Before: `std::vector<std::uint32_t> labels;`

## Line 37

````cpp
/// The smallest reach proximity_clusters() tells from zero, and the largest it takes, in the
````

Before: `inline constexpr float proximity_reach_floor = 1e-30f, proximity_reach_limit = 1e37f;`

## Line 38

````cpp
/// caller's units: a reach below the floor joins only points on top of each other.
````

Before: `inline constexpr float proximity_reach_floor = 1e-30f, proximity_reach_limit = 1e37f;`

## Line 41

````cpp
/// The connected components of `points` when every two at most `reach` apart (Euclidean
````

Before: `Clusters proximity_clusters(std::span<const Vec2> points, float reach);`

## Line 42

````cpp
/// distance, the reach itself included) are joined: two points share a cluster exactly when a
````

Before: `Clusters proximity_clusters(std::span<const Vec2> points, float reach);`

## Line 43

````cpp
/// chain of points leads from one to the other with no step longer than `reach`. A point
````

Before: `Clusters proximity_clusters(std::span<const Vec2> points, float reach);`

## Line 44

````cpp
/// alone is a cluster of one, and points on top of each other always share one. Units are
````

Before: `Clusters proximity_clusters(std::span<const Vec2> points, float reach);`

## Line 45

````cpp
/// the caller's; the result depends only on the points' offsets from each other, so it is the
````

Before: `Clusters proximity_clusters(std::span<const Vec2> points, float reach);`

## Line 46

````cpp
/// same under a translation, and under a scale of points and reach together, wherever the
````

Before: `Clusters proximity_clusters(std::span<const Vec2> points, float reach);`

## Line 47

````cpp
/// floats compare the same. Deterministic: no order of the input but its indices matters.
````

Before: `Clusters proximity_clusters(std::span<const Vec2> points, float reach);`

## Line 48

````cpp
///
````

Before: `Clusters proximity_clusters(std::span<const Vec2> points, float reach);`

## Line 49

````cpp
/// Takes about O(n + p) time beyond the point index's rebuild (union-find by size with path
````

Before: `Clusters proximity_clusters(std::span<const Vec2> points, float reach);`

## Line 50

````cpp
/// compression), for n points and p pairs within the reach along both axes, and holds the p
````

Before: `Clusters proximity_clusters(std::span<const Vec2> points, float reach);`

## Line 51

````cpp
/// pairs at once: a crowd packed tight against the reach has nearly n^2 / 2 of them, so call it
````

Before: `Clusters proximity_clusters(std::span<const Vec2> points, float reach);`

## Line 52

````cpp
/// on such a crowd rarely, not every frame. A reach below proximity_reach_floor acts as zero.
````

Before: `Clusters proximity_clusters(std::span<const Vec2> points, float reach);`

## Line 53

````cpp
/// Throws std::invalid_argument for a negative or nonfinite `reach`, one above
````

Before: `Clusters proximity_clusters(std::span<const Vec2> points, float reach);`

## Line 54

````cpp
/// proximity_reach_limit, a nonfinite point, or uint32_t's largest value of points or more.
````

Before: `Clusters proximity_clusters(std::span<const Vec2> points, float reach);`

## Line 57

````cpp
// namespace kinetra
````
