#pragma once
// Groups of points that lie near each other (SMB-M87/Kinetra-Lab#631): the connected
// components of the graph that joins every two points at most a reach apart. A crowd that
// spreads over a large world falls apart into such groups; a camera or a map can then find
// each of them.

#include <kinetra/simulation/math.h>

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace kinetra {

/// One group of points: those joined to each other by a chain of points, each at most the
/// reach from the next.
struct Cluster {
    /// How many points it holds; at least one.
    std::size_t count{};
    /// The mean of its points, in the caller's units.
    Vec2 center{};
    /// The smallest box around its points, edges included.
    Aabb bounds{};
    /// Its point with the lowest index: names the cluster for a stable order.
    std::size_t first{};
};

/// The clusters of a set of points, and which cluster each point belongs to.
struct Clusters {
    /// Largest first; among clusters of the same count, the one whose `first` is lowest first.
    std::vector<Cluster> clusters;
    /// Per point, by its index, the index of its cluster in `clusters`.
    std::vector<std::uint32_t> labels;
};

/// The smallest reach proximity_clusters() tells from zero, and the largest it takes, in the
/// caller's units: a reach below the floor joins only points on top of each other.
inline constexpr float proximity_reach_floor = 1e-30f, proximity_reach_limit = 1e37f;

/// The connected components of `points` when every two at most `reach` apart (Euclidean
/// distance, the reach itself included) are joined: two points share a cluster exactly when a
/// chain of points leads from one to the other with no step longer than `reach`. A point
/// alone is a cluster of one, and points on top of each other always share one. Units are
/// the caller's; the result depends only on the points' offsets from each other, so it is the
/// same under a translation, and under a scale of points and reach together, wherever the
/// floats compare the same. Deterministic: no order of the input but its indices matters.
///
/// Takes about O(n + p) time beyond the point index's rebuild (union-find by size with path
/// compression), for n points and p pairs within the reach along both axes, and holds the p
/// pairs at once: a crowd packed tight against the reach has nearly n^2 / 2 of them, so call it
/// on such a crowd rarely, not every frame. A reach below proximity_reach_floor acts as zero.
/// Throws std::invalid_argument for a negative or nonfinite `reach`, one above
/// proximity_reach_limit, a nonfinite point, or uint32_t's largest value of points or more.
Clusters proximity_clusters(std::span<const Vec2> points, float reach);

} // namespace kinetra
