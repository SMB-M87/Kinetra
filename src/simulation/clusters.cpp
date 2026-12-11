#include <kinetra/simulation/clusters.h>
#include <kinetra/simulation/point_index.h>

#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>

namespace kinetra {

namespace {

/// The union-find forest over the points, by size and with path compression, so a join costs
/// nearly a constant. Which point a set's root is depends on the order the pairs come in; the
/// clusters do not, since proximity_clusters() names them by their lowest point.
class Forest {
  public:
    explicit Forest(std::size_t size) : parent_(size), size_(size, 1) {
        std::iota(parent_.begin(), parent_.end(), 0u);
    }

    std::uint32_t root(std::uint32_t point) {
        auto top = point;
        while (parent_[top] != top)
            top = parent_[top];
        // Path compression: every point on the way now points at the root.
        while (parent_[point] != top)
            point = std::exchange(parent_[point], top);
        return top;
    }

    void join(std::uint32_t a, std::uint32_t b) {
        a = root(a);
        b = root(b);
        if (a == b)
            return;
        // The larger set takes the smaller one in: its paths grow only for the fewer points.
        if (size_[a] < size_[b])
            std::swap(a, b);
        parent_[b] = a;
        size_[a] += size_[b];
    }

  private:
    std::vector<std::uint32_t> parent_;
    std::vector<std::uint32_t> size_;
};

/// The point index's cell for `reach`: pairs_within() wants the reach below 0.99 of the cell.
/// A reach of zero still needs a positive cell; any will do, since only identical points join.
/// A reach below proximity_reach_floor is zero here (see proximity_clusters()).
float cell_for(float reach) {
    return reach >= proximity_reach_floor ? reach * 1.25f : 1.f;
}

} // namespace

Clusters proximity_clusters(std::span<const Vec2> points, float reach) {
    if (!std::isfinite(reach) || reach < 0 || reach > proximity_reach_limit)
        throw std::invalid_argument("proximity_clusters: the reach must be finite, at least zero and at most "
                                    "proximity_reach_limit");
    // Below the floor the index's cells would be so small that their inverse is no longer finite.
    if (reach < proximity_reach_floor)
        reach = 0;
    if (points.size() >= std::numeric_limits<std::uint32_t>::max())
        throw std::invalid_argument("proximity_clusters: more points than an uint32_t counts");
    Clusters result;
    if (points.empty())
        return result;

    // The index lists the pairs close along both axes; the Euclidean reach keeps a part of them.
    PointIndex index(cell_for(reach));
    index.rebuild(points); // Throws for a nonfinite point.
    std::vector<std::pair<std::uint32_t, std::uint32_t>> pairs;
    index.pairs_within(reach, pairs);
    Forest forest(points.size());
    // In double: a float square overflows from a reach of about 1.8e19, below
    // proximity_reach_limit, and would let every pair along the axes through.
    const double reach_squared = static_cast<double>(reach) * static_cast<double>(reach);
    for (const auto &[a, b] : pairs) {
        const double dx = static_cast<double>(points[a].x) - static_cast<double>(points[b].x);
        const double dy = static_cast<double>(points[a].y) - static_cast<double>(points[b].y);
        if (dx * dx + dy * dy <= reach_squared)
            forest.join(a, b);
    }

    // A cluster per root, in the order of their first points; sums in double, so a large crowd
    // far from the origin keeps its center.
    const auto count = static_cast<std::uint32_t>(points.size());
    std::vector<std::uint32_t> slot(points.size(), std::numeric_limits<std::uint32_t>::max());
    std::vector<std::pair<double, double>> sums;
    result.labels.resize(points.size());
    for (std::uint32_t point = 0; point < count; ++point) {
        const auto top = forest.root(point);
        if (slot[top] == std::numeric_limits<std::uint32_t>::max()) {
            slot[top] = static_cast<std::uint32_t>(result.clusters.size());
            result.clusters.push_back({0, {}, {points[point], points[point]}, point});
            sums.emplace_back(0.0, 0.0);
        }
        const auto at = slot[top];
        auto &cluster = result.clusters[at];
        ++cluster.count;
        cluster.bounds.min = {std::min(cluster.bounds.min.x, points[point].x),
                              std::min(cluster.bounds.min.y, points[point].y)};
        cluster.bounds.max = {std::max(cluster.bounds.max.x, points[point].x),
                              std::max(cluster.bounds.max.y, points[point].y)};
        sums[at].first += points[point].x;
        sums[at].second += points[point].y;
        result.labels[point] = at;
    }
    for (std::size_t at = 0; at < result.clusters.size(); ++at) {
        const auto size = static_cast<double>(result.clusters[at].count);
        result.clusters[at].center = {static_cast<float>(sums[at].first / size),
                                      static_cast<float>(sums[at].second / size)};
    }

    // Largest first. The clusters are in the order of their first points already, so a stable
    // sort by count alone breaks ties by the lowest first point.
    std::vector<std::uint32_t> order(result.clusters.size());
    std::iota(order.begin(), order.end(), 0u);
    std::stable_sort(order.begin(), order.end(), [&](std::uint32_t a, std::uint32_t b) {
        return result.clusters[a].count > result.clusters[b].count;
    });
    std::vector<Cluster> sorted;
    sorted.reserve(order.size());
    std::vector<std::uint32_t> renamed(order.size());
    for (std::size_t place = 0; place < order.size(); ++place) {
        sorted.push_back(result.clusters[order[place]]);
        renamed[order[place]] = static_cast<std::uint32_t>(place);
    }
    for (auto &label : result.labels)
        label = renamed[label];
    result.clusters = std::move(sorted);
    return result;
}

} // namespace kinetra
