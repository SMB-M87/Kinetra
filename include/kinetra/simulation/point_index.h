#pragma once

#include <kinetra/simulation/math.h>

#include <cstddef>
#include <cstdint>
#include <span>
#include <utility>
#include <vector>

namespace kinetra {

/// Rebuildable index of points by square cells. A query returns what SpatialGrid returns for
/// boxes of zero size at the same points: the indices of the points inside an area, its
/// edges included, sorted and unique. It does so for less, since each point lies in one
/// cell, so a query needs no test against a box met in an earlier cell, and a cell keeps its
/// points' positions beside their indices. It can also list every close pair, or every
/// point's neighbors, in one pass over the cells instead of a query per point.
///
/// The cells cover the bounds of the points, at most 16 per point (1,024 for few points): a
/// spread wider than that takes larger cells. A query outside the cells looks in the nearest
/// one. Both change only how many points a query tests, never which it returns. Rebuild it
/// whenever the points move; there is no incremental update. Not safe to query from two
/// threads at once: a query orders its result in storage kept by the index.
class PointIndex {
  public:
    /// `cell` in the caller's units, about the reach of the common query; throws
    /// std::invalid_argument unless it is finite and positive.
    explicit PointIndex(float cell = 4);

    /// The cell of later rebuilds; throws std::invalid_argument as the constructor does.
    void set_cell(float cell);
    /// The cell the next rebuild starts from, before any widening for a wide spread.
    float cell() const { return cell_; }

    /// Replaces the index with `points`; index i in later queries is `points[i]`. Throws
    /// std::invalid_argument for a nonfinite point, or more points than an uint32_t counts,
    /// and leaves the previous index intact then.
    void rebuild(std::span<const Vec2> points);

    /// The indices of the points inside `area`, edges included, ascending and unique, into
    /// `found` (cleared first). Throws std::invalid_argument for a nonfinite or inverted area,
    /// and leaves `found` unchanged then.
    void query(Aabb area, std::vector<std::size_t> &found) const;

    /// Every pair of points at most `reach` apart along both axes, as (lower index, higher
    /// index), in no fixed order, into `pairs` (cleared first). `reach` must be at least zero
    /// and below 0.99 of the cell given, so that a pair lies in one cell or in two next to
    /// each other; throws std::invalid_argument otherwise.
    void pairs_within(float reach, std::vector<std::pair<std::uint32_t, std::uint32_t>> &pairs) const;

    /// Each point's neighbors at most `reach` apart along both axes, ascending, as lists: those
    /// of point i are near[starts[i]] up to near[starts[i + 1]]. pairs_within() and two
    /// counting sorts, which put them in order without comparisons. `reach` as for
    /// pairs_within().
    void neighbors_within(float reach, std::vector<std::uint32_t> &starts,
                          std::vector<std::uint32_t> &near) const;

    /// The number of points of the last rebuild.
    std::size_t size() const { return entries_.size(); }

  private:
    struct Entry {
        Vec2 point;
        std::uint32_t index;
    };
    int column_of(float x) const;
    int row_of(float y) const;

    float cell_;
    float inverse_{1};
    Vec2 origin_{};
    int columns_{0}, rows_{0};
    // The points of cell c are entries_[starts_[c]] up to entries_[starts_[c + 1]],
    // ascending, for the cells row by row: a row's cells from one column to another are one
    // stretch of entries_.
    std::vector<std::uint32_t> starts_{0};
    std::vector<Entry> entries_;
    // The cell of each point, by its index.
    std::vector<std::uint32_t> cells_of_;
    // Storage kept across calls: a query's bit per index, and neighbors_within()'s pairs and
    // counts.
    mutable std::vector<std::uint64_t> bits_;
    mutable std::vector<std::pair<std::uint32_t, std::uint32_t>> pairs_, sorted_;
    mutable std::vector<std::uint32_t> counts_;
};

} // namespace kinetra
