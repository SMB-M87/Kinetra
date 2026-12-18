#include "kinetra/simulation/broad_phase.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>

namespace kinetra {
namespace {
constexpr std::size_t insertion_moves_per_box = 8;
}

Aabb BoundsCache::of(std::size_t id, const Body &body) {
    if (body.shape != Shape::box)
        return bounds(body);
    if (body.angle == 0)
        return {body.position - body.half_extents, body.position + body.half_extents};
    if (known_.size() <= id)
        known_.resize(id + 1);
    auto &known = known_[id];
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
    if (area.min.x > area.max.x || area.min.y > area.max.y)
        throw std::invalid_argument("kinetra::WideQuery: the area is inverted");
    if (covers(area))
        return ids_;
    const Aabb wide = area.expanded({slack, slack});
    try {
        index.query(wide, ids_);
    } catch (const std::invalid_argument &) {
        index.query(area, exact);
        valid_ = false;
        return exact;
    } catch (...) {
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

}
