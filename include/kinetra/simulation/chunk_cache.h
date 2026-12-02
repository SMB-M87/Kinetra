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

/// A chunk of a square grid of chunks without bounds: chunk (x, y) covers world x from
/// `x * chunk_size` to `(x + 1) * chunk_size`, and y alike. Ordered by x, then y, which is the
/// order ChunkCache keeps its chunks in.
struct ChunkCoordinate {
    int x{};
    int y{};
    auto operator<=>(const ChunkCoordinate &) const = default;
};

/// The chunks from `first` to `last`, both included, on each axis: a rectangle of chunks.
struct ChunkRange {
    ChunkCoordinate first;
    ChunkCoordinate last;
    /// Whether `chunk` lies in the range.
    constexpr bool contains(ChunkCoordinate chunk) const {
        return chunk.x >= first.x && chunk.x <= last.x && chunk.y >= first.y && chunk.y <= last.y;
    }
    /// How many chunks the range holds; zero when `last` lies before `first` on an axis, and
    /// the largest std::uint64_t for a range of every int on both axes, whose count is 2^64.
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

/// The resident chunks of a world generated in square chunks around a view: what update()
/// keeps, generates and evicts as the view moves. A chunk is whatever the caller generates for
/// a coordinate (the obstacles of a terrain, for example); the cache holds no rule of what a
/// chunk contains, only which chunks are resident.
///
/// Distances are world units. `chunk_size` is the side of a chunk. `coordinate_limit` bounds
/// the world coordinates of a view: a view must lie within plus or minus it on both axes, which
/// keeps the chunks where floats still resolve the chunk's contents. `maximum_chunks` bounds
/// how many chunks one update() may make resident, which bounds the memory of a view zoomed far
/// out. The application passes all three.
///
/// A value type: a copy holds copies of the chunks. Not thread-safe; a const cache may be read
/// from several threads.
template <class Chunk> class ChunkCache {
  public:
    /// The resident chunks, ordered by coordinate: by x, then y.
    using Chunks = std::map<ChunkCoordinate, Chunk>;

    /// An empty cache of chunks of side `chunk_size`, for views within ±`coordinate_limit`
    /// world units of up to `maximum_chunks` chunks. Throws std::invalid_argument for a chunk
    /// size or a coordinate limit that is not finite and positive, a limit whose chunks lie
    /// beyond the range of int, or a maximum below one.
    ChunkCache(float chunk_size, float coordinate_limit, int maximum_chunks)
        : chunk_size_(chunk_size), coordinate_limit_(coordinate_limit), maximum_chunks_(maximum_chunks) {
        if (!std::isfinite(chunk_size) || chunk_size <= 0 || !std::isfinite(coordinate_limit) ||
            coordinate_limit <= 0)
            throw std::invalid_argument(
                "A chunk cache needs a finite positive chunk size and coordinate limit");
        if (maximum_chunks < 1)
            throw std::invalid_argument("A chunk cache needs a maximum of one chunk or more");
        // The chunks at the limit: when they lie within int, so does the chunk of every view
        // within() accepts. range() still checks what its margin adds.
        chunk_index(-coordinate_limit);
        chunk_index(coordinate_limit);
    }

    /// Side of a chunk, in world units.
    float chunk_size() const { return chunk_size_; }
    /// Largest absolute world coordinate of a view.
    float coordinate_limit() const { return coordinate_limit_; }
    /// Most chunks one update() makes resident.
    int maximum_chunks() const { return maximum_chunks_; }
    /// The chunks the last update() left resident; none before the first.
    const Chunks &chunks() const { return chunks_; }

    /// Whether `area` is a view update() and range() accept: finite, ordered (`min` no greater
    /// than `max` on each axis) and within ±coordinate_limit() on both axes, edges included.
    bool within(Aabb area) const {
        return finite(area.min) && finite(area.max) && area.min.x <= area.max.x && area.min.y <= area.max.y &&
               area.min.x >= -coordinate_limit_ && area.min.y >= -coordinate_limit_ &&
               area.max.x <= coordinate_limit_ && area.max.y <= coordinate_limit_;
    }
    /// The chunk that holds `point`: `floor(point / chunk_size())` per axis, computed in
    /// float. A point on an edge between chunks belongs to the chunk after it. Throws
    /// std::invalid_argument for a nonfinite point or a chunk beyond the range of int.
    ChunkCoordinate chunk_of(Vec2 point) const { return {chunk_index(point.x), chunk_index(point.y)}; }
    /// The world area of `chunk`: from `chunk * chunk_size()` to one `chunk_size()` further on
    /// each axis, computed in float.
    Aabb area(ChunkCoordinate chunk) const {
        const Vec2 corner{float(chunk.x) * chunk_size_, float(chunk.y) * chunk_size_};
        return {corner, corner + Vec2{chunk_size_, chunk_size_}};
    }
    /// The chunks that `area` touches, from chunk_of(area.min) to chunk_of(area.max), and
    /// `margin` chunks more on every side. Throws std::invalid_argument, for an area that is not
    /// within(), a negative margin or a range beyond the range of int; it does not bound the
    /// count (update() does).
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

    /// Makes resident exactly the chunks of range(view, margin): evicts every other chunk and
    /// adds each missing one as `generate(coordinate)` returns it, in coordinate order. A chunk
    /// that stays resident is kept as it is and not generated again. Returns whether a chunk was
    /// added or evicted.
    ///
    /// `generate` must give the same chunk for the same coordinate whenever it is called, so a
    /// chunk that is evicted and comes back is the chunk it was; the cache does not check it.
    /// Throws std::invalid_argument, before changing anything, for what range() rejects and for
    /// a range of more than maximum_chunks() chunks. Throws what `generate` throws, before
    /// changing anything; on a failed allocation while it stores the new chunks, some old chunks
    /// may be evicted and some new ones added.
    template <class Generate>
        requires std::convertible_to<std::invoke_result_t<Generate &, ChunkCoordinate>, Chunk>
    bool update(Aabb view, int margin, Generate &&generate) {
        const auto kept = range(view, margin);
        if (kept.count() > std::uint64_t(maximum_chunks_))
            throw std::invalid_argument("A chunk view needs more chunks than the cache's maximum");
        // Generate first, so a throwing generator leaves the cache as it was. The missing chunks
        // come in coordinate order, x before y, which is the order the cache iterates in.
        // In 64 bits, so a range that ends at the largest int ends the loop.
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
    /// Evicts every chunk.
    void clear() { chunks_.clear(); }

  private:
    float chunk_size_;
    float coordinate_limit_;
    int maximum_chunks_;
    Chunks chunks_;

    /// `floor(value / chunk_size_)`, in float, as an int; throws for a nonfinite value and past
    /// the range of int.
    int chunk_index(float value) const {
        const float index = std::floor(value / chunk_size_);
        // Both bounds are powers of two, so the float comparisons are exact; a NaN fails both.
        if (!(index >= -2147483648.0f && index < 2147483648.0f))
            throw std::invalid_argument("A chunk of a nonfinite value or beyond the range of int");
        return int(index);
    }
};

} // namespace kinetra
