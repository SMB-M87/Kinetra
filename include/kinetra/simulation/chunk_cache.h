#pragma once

#include <kinetra/simulation/math.h>

#include <cmath>
#include <compare>
#include <concepts>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace kinetra {

struct ChunkCoordinate {
    int x{};
    int y{};
    auto operator<=>(const ChunkCoordinate &) const = default;
};

struct ChunkRange {
    ChunkCoordinate first;
    ChunkCoordinate last;
    constexpr bool contains(ChunkCoordinate chunk) const {
        return chunk.x >= first.x && chunk.x <= last.x && chunk.y >= first.y && chunk.y <= last.y;
    }
    constexpr std::uint64_t count() const {
        if (last.x < first.x || last.y < first.y)
            return 0;
        const auto width = std::uint64_t(std::int64_t(last.x) - first.x + 1);
        const auto height = std::uint64_t(std::int64_t(last.y) - first.y + 1);
        return width > std::numeric_limits<std::uint64_t>::max() / height
                   ? std::numeric_limits<std::uint64_t>::max()
                   : width * height;
    }
};

template <class Chunk> class ChunkCache {
  public:
    using Chunks = std::map<ChunkCoordinate, Chunk>;

    ChunkCache(float chunk_size, float coordinate_limit, int maximum_chunks)
        : chunk_size_(chunk_size), coordinate_limit_(coordinate_limit), maximum_chunks_(maximum_chunks) {
        if (!std::isfinite(chunk_size) || chunk_size <= 0 || !std::isfinite(coordinate_limit) ||
            coordinate_limit <= 0)
            throw std::invalid_argument(
                "A chunk cache needs a finite positive chunk size and coordinate limit");
        if (maximum_chunks < 1)
            throw std::invalid_argument("A chunk cache needs a maximum of one chunk or more");
        chunk_index(-coordinate_limit);
        chunk_index(coordinate_limit);
    }

    float chunk_size() const { return chunk_size_; }
    float coordinate_limit() const { return coordinate_limit_; }
    int maximum_chunks() const { return maximum_chunks_; }
    const Chunks &chunks() const { return chunks_; }

    bool within(Aabb area) const {
        return finite(area.min) && finite(area.max) && area.min.x <= area.max.x && area.min.y <= area.max.y &&
               area.min.x >= -coordinate_limit_ && area.min.y >= -coordinate_limit_ &&
               area.max.x <= coordinate_limit_ && area.max.y <= coordinate_limit_;
    }
    ChunkCoordinate chunk_of(Vec2 point) const { return {chunk_index(point.x), chunk_index(point.y)}; }
    Aabb area(ChunkCoordinate chunk) const {
        const Vec2 corner{float(chunk.x) * chunk_size_, float(chunk.y) * chunk_size_};
        return {corner, corner + Vec2{chunk_size_, chunk_size_}};
    }
    ChunkRange range(Aabb area, int margin = 0) const {
        if (!within(area))
            throw std::invalid_argument(
                "A chunk view must be finite, ordered and within the coordinate limit");
        if (margin < 0)
            throw std::invalid_argument("A chunk margin must not be negative");
        const auto widened = [&](float value, std::int64_t side) {
            const std::int64_t index = std::int64_t(chunk_index(value)) + side * margin;
            if (index < std::numeric_limits<int>::min() || index > std::numeric_limits<int>::max())
                throw std::invalid_argument("A chunk range lies beyond the range of int");
            return int(index);
        };
        return {{widened(area.min.x, -1), widened(area.min.y, -1)},
                {widened(area.max.x, 1), widened(area.max.y, 1)}};
    }

    template <class Generate>
        requires std::convertible_to<std::invoke_result_t<Generate &, ChunkCoordinate>, Chunk>
    bool update(Aabb view, int margin, Generate &&generate) {
        const auto kept = range(view, margin);
        if (kept.count() > std::uint64_t(maximum_chunks_))
            throw std::invalid_argument("A chunk view needs more chunks than the cache's maximum");
        std::vector<std::pair<ChunkCoordinate, Chunk>> added;
        for (std::int64_t x = kept.first.x; x <= kept.last.x; ++x)
            for (std::int64_t y = kept.first.y; y <= kept.last.y; ++y) {
                const ChunkCoordinate coordinate{int(x), int(y)};
                if (!chunks_.contains(coordinate))
                    added.emplace_back(coordinate, std::invoke(generate, coordinate));
            }
        const auto evicted =
            std::erase_if(chunks_, [&](const auto &entry) { return !kept.contains(entry.first); });
        for (auto &[coordinate, chunk] : added)
            chunks_.emplace_hint(chunks_.end(), coordinate, std::move(chunk));
        return evicted > 0 || !added.empty();
    }
    void clear() { chunks_.clear(); }

  private:
    float chunk_size_;
    float coordinate_limit_;
    int maximum_chunks_;
    Chunks chunks_;

    int chunk_index(float value) const {
        const float index = std::floor(value / chunk_size_);
        if (!(index >= -2147483648.0f && index < 2147483648.0f))
            throw std::invalid_argument("A chunk of a nonfinite value or beyond the range of int");
        return int(index);
    }
};

}
