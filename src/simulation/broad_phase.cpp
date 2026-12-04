#include "kinetra/simulation/broad_phase.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>

namespace kinetra {
namespace {
// Moves per box that the insertion sort of OverlapSweep may make before the order is sorted
// from scratch. Boxes that moved little since the last call need about none; boxes in a new
// arrangement would need a number that grows with the square of their count.
constexpr std::size_t insertion_moves_per_box = 8;
} // namespace

Aabb BoundsCache::of(std::size_t id, const Body &body) {
    if (body.shape != Shape::box)
        return bounds(body);
    // An unrotated box's axes are exactly (1, 0) and (-0, 1), so bounds() projects its half
    // extents onto X and Y unchanged: the box is its position plus and minus them, bit for
    // bit, and that costs less than finding it in the cache.
    if (body.angle == 0)
        return {body.position - body.half_extents, body.position + body.half_extents};
    if (known_.size() <= id)
        known_.resize(id + 1);
    auto &known = known_[id];
    // Compared by value, so a NaN never matches and is computed anew, as bounds() would. An
    // entry that holds no box yet has angle zero, which no box that comes this far has, so
    // it never matches either.
    if (known.position != body.position || known.half_extents != body.half_extents ||
        known.angle != body.angle) {
        known = {body.position, body.half_extents, body.angle, bounds(body)};
    }
    return known.box;
}

std::span<const OverlapPair> OverlapSweep::pairs(std::span<const Aabb> boxes) {
    auto &pairs = pairs_;
    pairs.clear();
    const std::size_t count = boxes.size();
    // The sweep needs the boxes in the order of their left edges. Every float but a NaN has
    // its place in that order, so only a NaN left edge breaks it; every pair is tested then.
    // Any other odd box is safe: the sweep tests a box against each later one that starts no
    // later than the box's right edge, and Aabb::overlaps() demands exactly that of a pair,
    // so no pair it accepts is skipped, whatever the other edges hold.
    const bool ordered =
        std::none_of(boxes.begin(), boxes.end(), [](const Aabb &box) { return std::isnan(box.min.x); });
    if (!ordered) {
        for (std::size_t i = 0; i < count; ++i)
            for (std::size_t j = i + 1; j < count; ++j)
                if (boxes[i].overlaps(boxes[j]))
                    pairs.push_back({i, j});
        return pairs;
    }
    auto &order = order_;
    if (order.size() != count) {
        order.resize(count);
        std::iota(order.begin(), order.end(), std::size_t{0});
    }
    // Last call's order is nearly right when the boxes moved little, and an insertion sort
    // then costs about one comparison per box. When it is far off, as on the first call or
    // after the boxes were rearranged, the insertion sort would take a number of moves that
    // grows with the square of the count: past a budget, a full sort finishes the job. Which
    // of two boxes with the same left edge comes first changes no result, since the pairs
    // are sorted below.
    const std::size_t budget = insertion_moves_per_box * count;
    std::size_t moves = 0;
    for (std::size_t a = 1; a < count; ++a) {
        const std::size_t id = order[a];
        const float left = boxes[id].min.x;
        std::size_t b = a;
        for (; b > 0 && boxes[order[b - 1]].min.x > left; --b)
            order[b] = order[b - 1];
        order[b] = id;
        moves += a - b;
        if (moves > budget) {
            std::sort(order.begin(), order.end(),
                      [&](std::size_t p, std::size_t q) { return boxes[p].min.x < boxes[q].min.x; });
            break;
        }
    }
    // Two boxes overlap on X exactly when the later one starts no later than the earlier one's
    // right edge and ends no earlier than its left edge; the walk stops at the first box that
    // starts too late, as every box after it does too, and overlaps() decides the rest.
    for (std::size_t a = 0; a < count; ++a) {
        const auto &box = boxes[order[a]];
        for (std::size_t b = a + 1; b < count && boxes[order[b]].min.x <= box.max.x; ++b)
            if (box.overlaps(boxes[order[b]])) {
                const auto [first, second] = std::minmax(order[a], order[b]);
                pairs.push_back({first, second});
            }
    }
    std::sort(pairs.begin(), pairs.end());
    return pairs;
}

const std::vector<std::size_t> &WideQuery::candidates(const SpatialGrid &index, Aabb area, float slack,
                                                      std::vector<std::size_t> &exact) {
    if (!(slack >= 0) || !std::isfinite(slack))
        throw std::invalid_argument("kinetra::WideQuery: the slack must be finite and not negative");
    // covers() accepts an inverted area that lies inside the kept one, and the slack can turn
    // an inverted area into a valid wider one, so neither would reach the index's own check.
    // An area with a NaN passes here, is never covered and is rejected by the index below.
    if (area.min.x > area.max.x || area.min.y > area.max.y)
        throw std::invalid_argument("kinetra::WideQuery: the area is inverted");
    if (covers(area))
        return ids_;
    const Aabb wide = area.expanded({slack, slack});
    try {
        index.query(wide, ids_);
    } catch (const std::invalid_argument &) {
        // The wider area may be one the index rejects only for its size: the exact query then
        // decides, and throws for an area the index rejects too. A query that throws leaves
        // its result alone, so until this one succeeds the kept area and its ids still match.
        index.query(area, exact);
        valid_ = false;
        return exact;
    } catch (...) {
        // A failed allocation may have left part of another area's ids behind.
        valid_ = false;
        throw;
    }
    valid_ = true;
    wide_ = wide;
    return ids_;
}

void WideQuery::query(const SpatialGrid &index, Aabb area, float slack, std::vector<std::size_t> &result) {
    const auto &from = candidates(index, area, slack, result);
    if (&from == &result)
        return;
    // The index returns exactly the boxes that overlap a query, ascending. A box that overlaps
    // `area` overlaps the wider area around it, so the wider area's ids whose boxes overlap
    // `area` are the ids a query of `area` returns, in the same order.
    const auto boxes = index.bounds();
    result.clear();
    for (const std::size_t id : from)
        if (boxes[id].overlaps(area))
            result.push_back(id);
}

std::span<const OverlapPair> SweptNeighbors::pairs(std::span<const AvoidanceAgent> agents, float dt,
                                                   const AvoidanceSettings &settings) {
    bounds_.clear();
    bounds_.reserve(agents.size());
    for (const auto &agent : agents)
        bounds_.push_back(guarantee_bounds(agent, dt, settings));
    return sweep_.pairs(bounds_);
}

} // namespace kinetra
