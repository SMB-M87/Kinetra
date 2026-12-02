// Contract tests for ChunkCache in include/kinetra/simulation/chunk_cache.h: which chunks a view
// makes resident, which it generates and evicts, its order, its limits and invalid input. Every
// scene is written in chunk units and runs in three frames: chunks of 32 world units at the
// origin, of a quarter unit a thousand chunks away, and of 4096 units on the other side. The
// scenes use dyadic values, so an edge between chunks stays one in every frame.
#include <kinetra/simulation/chunk_cache.h>

#include <doctest/doctest.h>

#include <cmath>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace kinetra;

namespace {
/// A world frame: chunks of `size` world units, the scenes' chunk (0, 0) at chunk `offset`.
struct Frame {
    float size;
    ChunkCoordinate offset;
    /// The world point of a scene point given in chunk units.
    Vec2 at(Vec2 point) const {
        return {(float(offset.x) + point.x) * size, (float(offset.y) + point.y) * size};
    }
    /// The world area of a scene area given in chunk units.
    Aabb area(Aabb scene) const { return {at(scene.min), at(scene.max)}; }
    /// The coordinate of scene chunk (x, y).
    ChunkCoordinate chunk(int x, int y) const { return {offset.x + x, offset.y + y}; }
};

const Frame frames[] = {{32, {0, 0}}, {0.25f, {-1000, 600}}, {4096, {7, -3}}};

/// Scene views lie within 64 chunks of the scene's origin; the limit leaves room around them.
constexpr float limit_in_chunks = 2048;

/// A chunk that names its coordinate and the call of the generator that made it, so a chunk
/// generated again differs from the one kept.
struct Chunk {
    ChunkCoordinate coordinate;
    int call{};
};

/// A cache of `frame` and a generator that counts its calls and records the coordinates.
struct Fixture {
    explicit Fixture(const Frame &of, int maximum = 4096)
        : frame(of), cache(of.size, limit_in_chunks * of.size, maximum) {}
    Frame frame;
    ChunkCache<Chunk> cache;
    std::vector<ChunkCoordinate> generated;
    bool update(Aabb scene_view, int margin = 0) {
        return cache.update(frame.area(scene_view), margin, [this](ChunkCoordinate coordinate) {
            generated.push_back(coordinate);
            return Chunk{coordinate, int(generated.size())};
        });
    }
    /// The resident coordinates, in the cache's order.
    std::vector<ChunkCoordinate> resident() const {
        std::vector<ChunkCoordinate> result;
        for (const auto &[coordinate, chunk] : cache.chunks()) {
            CHECK(chunk.coordinate == coordinate);
            result.push_back(coordinate);
        }
        return result;
    }
    /// Scene chunks from (x0, y0) to (x1, y1), both included, x before y.
    std::vector<ChunkCoordinate> block(int x0, int y0, int x1, int y1) const {
        std::vector<ChunkCoordinate> result;
        for (int x = x0; x <= x1; ++x)
            for (int y = y0; y <= y1; ++y)
                result.push_back(frame.chunk(x, y));
        return result;
    }
};

std::string name(const Frame &frame) {
    return "chunks of " + std::to_string(frame.size) + " at " + std::to_string(frame.offset.x) + ", " +
           std::to_string(frame.offset.y);
}

constexpr float not_a_number = std::numeric_limits<float>::quiet_NaN();
constexpr float unbounded = std::numeric_limits<float>::infinity();
} // namespace

TEST_CASE("a chunk cache makes resident the chunks a view touches, in x then y order") {
    for (const auto &frame : frames) {
        INFO(name(frame));
        Fixture fixture(frame);
        CHECK(fixture.cache.chunks().empty());
        CHECK(fixture.update({{0.5f, 1.5f}, {2.5f, 2.5f}}));
        // Chunks 0 to 2 on x and 1 to 2 on y, generated in the order the cache keeps them.
        CHECK(fixture.resident() == fixture.block(0, 1, 2, 2));
        CHECK(fixture.generated == fixture.block(0, 1, 2, 2));
        // The ordering holds across negative coordinates too: (-1, 5) comes before (0, -5).
        Fixture signs(frame);
        signs.update({{-0.5f, -4.5f}, {0.5f, 5.5f}});
        CHECK(signs.resident().front() == frame.chunk(-1, -5));
        CHECK(signs.resident().back() == frame.chunk(0, 5));
        CHECK(signs.resident().size() == 22);
    }
}

TEST_CASE("a chunk cache counts a view's edge on a chunk boundary in the chunk after it") {
    for (const auto &frame : frames) {
        INFO(name(frame));
        Fixture fixture(frame);
        // The view starts on the boundary between chunks 0 and 1 and ends on the one between 2
        // and 3: it touches chunks 1 to 3, not 0.
        fixture.update({{1, 1}, {3, 3}});
        CHECK(fixture.resident() == fixture.block(1, 1, 3, 3));
        // A point view on a boundary touches the one chunk after it.
        Fixture point(frame);
        point.update({{-2, -2}, {-2, -2}});
        CHECK(point.resident() == point.block(-2, -2, -2, -2));
        // Just below the boundary, the chunk before it.
        Fixture below(frame);
        below.update({{-2.25f, -2.25f}, {-2.25f, -2.25f}});
        CHECK(below.resident() == below.block(-3, -3, -3, -3));
    }
}

TEST_CASE("a chunk cache adds the margin's chunks on every side") {
    for (const auto &frame : frames) {
        INFO(name(frame));
        Fixture fixture(frame);
        fixture.update({{0.5f, 0.5f}, {1.5f, 0.5f}}, 2);
        CHECK(fixture.resident() == fixture.block(-2, -2, 3, 2));
        const auto range = fixture.cache.range(frame.area(Aabb{{0.5f, 0.5f}, {1.5f, 0.5f}}), 2);
        CHECK(range.first == frame.chunk(-2, -2));
        CHECK(range.last == frame.chunk(3, 2));
    }
}

TEST_CASE("a chunk cache keeps a resident chunk, evicts the rest and generates only the missing") {
    for (const auto &frame : frames) {
        INFO(name(frame));
        Fixture fixture(frame);
        fixture.update({{0.5f, 0.5f}, {2.5f, 2.5f}});
        const auto first = fixture.cache.chunks();
        fixture.generated.clear();
        // One chunk to the right: column 0 leaves, column 3 comes.
        CHECK(fixture.update({{1.5f, 0.5f}, {3.5f, 2.5f}}));
        CHECK(fixture.resident() == fixture.block(1, 0, 3, 2));
        CHECK(fixture.generated == fixture.block(3, 0, 3, 2));
        for (const auto &coordinate : fixture.block(1, 0, 2, 2))
            CHECK(fixture.cache.chunks().at(coordinate).call == first.at(coordinate).call);
        // The same view again changes nothing and generates nothing.
        fixture.generated.clear();
        CHECK_FALSE(fixture.update({{1.25f, 0.25f}, {3.75f, 2.75f}}));
        CHECK(fixture.generated.empty());
        // A smaller view only evicts, and reports the change.
        CHECK(fixture.update({{1.5f, 0.5f}, {1.5f, 0.5f}}));
        CHECK(fixture.resident() == fixture.block(1, 0, 1, 0));
        CHECK(fixture.generated.empty());
        // A chunk evicted and back is generated again.
        CHECK(fixture.update({{0.5f, 0.5f}, {1.5f, 0.5f}}));
        CHECK(fixture.generated == fixture.block(0, 0, 0, 0));
        // A view far away replaces every chunk.
        fixture.generated.clear();
        CHECK(fixture.update({{40.5f, -40.5f}, {40.5f, -40.5f}}));
        CHECK(fixture.resident() == fixture.block(40, -41, 40, -41));
        CHECK(fixture.generated == fixture.block(40, -41, 40, -41));
    }
}

TEST_CASE("a chunk cache accepts a view of its maximum chunks and rejects one more") {
    for (const auto &frame : frames) {
        INFO(name(frame));
        Fixture fixture(frame, 12);
        fixture.update({{0.5f, 0.5f}, {0.5f, 0.5f}});
        const auto before = fixture.resident();
        fixture.generated.clear();
        // Four by four chunks, and thirteen in a row, are more than twelve.
        CHECK_THROWS_AS(fixture.update({{0.5f, 0.5f}, {3.5f, 3.5f}}), std::invalid_argument);
        CHECK_THROWS_AS(fixture.update({{0.5f, 0.5f}, {12.5f, 0.5f}}), std::invalid_argument);
        CHECK(fixture.resident() == before);
        CHECK(fixture.generated.empty());
        CHECK(fixture.update({{0.5f, 0.5f}, {3.5f, 2.5f}}));
        CHECK(fixture.resident().size() == 12);
        CHECK(fixture.update({{0.5f, 0.5f}, {11.5f, 0.5f}}));
        CHECK(fixture.resident().size() == 12);
        CHECK(fixture.update({{0.5f, 0.5f}, {0.5f, 0.5f}}, 1));
        CHECK(fixture.resident().size() == 9);
        // A margin of two around one chunk would be 25.
        CHECK_THROWS_AS(fixture.update({{0.5f, 0.5f}, {0.5f, 0.5f}}, 2), std::invalid_argument);
    }
}

TEST_CASE("a chunk cache rejects an invalid view or margin and keeps its chunks") {
    for (const auto &frame : frames) {
        INFO(name(frame));
        Fixture fixture(frame);
        fixture.update({{0.5f, 0.5f}, {1.5f, 1.5f}});
        const auto before = fixture.resident();
        fixture.generated.clear();
        const float limit = fixture.cache.coordinate_limit();
        const float beyond = std::nextafter(limit, unbounded);
        const auto world = [&](Vec2 min, Vec2 max) { return Aabb{min, max}; };
        const Vec2 inside = frame.at({0.5f, 0.5f});
        const Aabb invalid[] = {
            world({not_a_number, inside.y}, inside), world(inside, {inside.x, not_a_number}),
            world({-unbounded, inside.y}, inside),   world(inside, {unbounded, inside.y}),
            world({inside.x + 1, inside.y}, inside), // inverted on x
            world({inside.x, inside.y + 1}, inside), // inverted on y
            world({-beyond, inside.y}, inside),      world({inside.x, -beyond}, inside),
            world(inside, {beyond, inside.y}),       world(inside, {inside.x, beyond}),
        };
        for (const auto &view : invalid) {
            CHECK_FALSE(fixture.cache.within(view));
            CHECK_THROWS_AS(fixture.cache.update(view, 0, [](ChunkCoordinate c) { return Chunk{c}; }),
                            std::invalid_argument);
            CHECK_THROWS_AS(fixture.cache.range(view), std::invalid_argument);
        }
        CHECK_THROWS_AS(fixture.update({{0.5f, 0.5f}, {0.5f, 0.5f}}, -1), std::invalid_argument);
        CHECK_THROWS_AS(fixture.cache.range(frame.area(Aabb{{0.5f, 0.5f}, {0.5f, 0.5f}}), -1),
                        std::invalid_argument);
        CHECK(fixture.resident() == before);
        CHECK(fixture.generated.empty());
        // The limit itself is inside.
        CHECK(fixture.cache.within({{-limit, -limit}, {limit, limit}}));
        CHECK(fixture.cache.within({{-limit, -limit}, {-limit, -limit}}));
    }
}

TEST_CASE("a chunk cache that a generator throws in keeps its chunks") {
    for (const auto &frame : frames) {
        INFO(name(frame));
        Fixture fixture(frame);
        fixture.update({{0.5f, 0.5f}, {1.5f, 1.5f}});
        const auto before = fixture.resident();
        int calls = 0;
        // The second missing chunk throws, after the first was generated.
        CHECK_THROWS_AS(fixture.cache.update(frame.area(Aabb{{3.5f, 0.5f}, {4.5f, 0.5f}}), 0,
                                             [&](ChunkCoordinate c) {
                                                 if (++calls == 2)
                                                     throw std::runtime_error("generator failed");
                                                 return Chunk{c};
                                             }),
                        std::runtime_error);
        CHECK(calls == 2);
        CHECK(fixture.resident() == before);
    }
}

TEST_CASE("a chunk cache maps a point to its chunk and a chunk to its area") {
    for (const auto &frame : frames) {
        INFO(name(frame));
        const ChunkCache<Chunk> cache(frame.size, limit_in_chunks * frame.size, 16);
        CHECK(cache.chunk_of(frame.at({0.5f, 0.5f})) == frame.chunk(0, 0));
        CHECK(cache.chunk_of(frame.at({-0.5f, 2})) == frame.chunk(-1, 2));
        CHECK(cache.chunk_of(frame.at({3, -3})) == frame.chunk(3, -3));
        for (const auto chunk : {frame.chunk(0, 0), frame.chunk(-5, 9), frame.chunk(31, -32)}) {
            const auto area = cache.area(chunk);
            CHECK(area.min.x == float(chunk.x) * frame.size);
            CHECK(area.min.y == float(chunk.y) * frame.size);
            CHECK(area.max.x == area.min.x + frame.size);
            CHECK(area.max.y == area.min.y + frame.size);
            // Its lower edges are in it, its upper edges in the next chunks.
            CHECK(cache.chunk_of(area.min) == chunk);
            CHECK(cache.chunk_of(area.center()) == chunk);
            CHECK(cache.chunk_of(area.max) == ChunkCoordinate{chunk.x + 1, chunk.y + 1});
        }
    }
    const ChunkCache<Chunk> cache(32, 1024, 16);
    // Minus zero lies in chunk 0, as floor(-0 / 32) is -0.
    CHECK(cache.chunk_of({-0.f, -0.f}) == ChunkCoordinate{0, 0});
    CHECK_THROWS_AS(cache.chunk_of({not_a_number, 0}), std::invalid_argument);
    CHECK_THROWS_AS(cache.chunk_of({0, unbounded}), std::invalid_argument);
    // A point beyond the limit has a chunk too, as long as its index fits an int.
    CHECK(cache.chunk_of({1e6f, -1e6f}) == ChunkCoordinate{31250, -31250});
    CHECK_THROWS_AS(cache.chunk_of({1e12f, 0}), std::invalid_argument);
}

TEST_CASE("a chunk range holds its corners and counts its chunks") {
    const ChunkRange range{{-2, 3}, {1, 5}};
    CHECK(range.contains({-2, 3}));
    CHECK(range.contains({1, 5}));
    CHECK(range.contains({0, 4}));
    CHECK_FALSE(range.contains({-3, 4}));
    CHECK_FALSE(range.contains({2, 4}));
    CHECK_FALSE(range.contains({0, 2}));
    CHECK_FALSE(range.contains({0, 6}));
    CHECK(range.count() == 12);
    CHECK(ChunkRange{{0, 0}, {0, 0}}.count() == 1);
    CHECK(ChunkRange{{1, 0}, {0, 0}}.count() == 0);
    CHECK(ChunkRange{{0, 1}, {0, 0}}.count() == 0);
    constexpr int low = std::numeric_limits<int>::min(), high = std::numeric_limits<int>::max();
    CHECK(ChunkRange{{low, 0}, {high, 0}}.count() == std::uint64_t(1) << 32);
    CHECK(ChunkRange{{low, low}, {high, high}}.count() == std::numeric_limits<std::uint64_t>::max());
}

TEST_CASE("a chunk cache rejects a range or a limit beyond the range of int") {
    // 2^31 - 128 is a float; its chunk of one unit is the last but 127 ints.
    const float near_int = 2147483520.f;
    ChunkCache<Chunk> cache(1, near_int, 16);
    CHECK(cache.range({{near_int, 0}, {near_int, 0}}, 127).last.x == std::numeric_limits<int>::max());
    CHECK_THROWS_AS(cache.range({{near_int, 0}, {near_int, 0}}, 128), std::invalid_argument);
    CHECK(cache.range({{-near_int, 0}, {-near_int, 0}}, 128).first.x == std::numeric_limits<int>::min());
    CHECK_THROWS_AS(cache.range({{-near_int, 0}, {-near_int, 0}}, 129), std::invalid_argument);
    // A view at the largest int is made resident without overflowing.
    CHECK(cache.update({{near_int, 0}, {near_int, 0}}, 1, [](ChunkCoordinate c) { return Chunk{c}; }));
    CHECK(cache.chunks().size() == 9);
    CHECK(cache.chunks().rbegin()->first == ChunkCoordinate{2147483521, 1});
    CHECK_THROWS_AS(ChunkCache<Chunk>(1, 2147483648.f, 16), std::invalid_argument);
    CHECK_THROWS_AS(ChunkCache<Chunk>(0.5f, near_int, 16), std::invalid_argument);
}

TEST_CASE("a chunk cache rejects an invalid size, limit or maximum") {
    CHECK_THROWS_AS(ChunkCache<Chunk>(0, 1024, 16), std::invalid_argument);
    CHECK_THROWS_AS(ChunkCache<Chunk>(-32, 1024, 16), std::invalid_argument);
    CHECK_THROWS_AS(ChunkCache<Chunk>(not_a_number, 1024, 16), std::invalid_argument);
    CHECK_THROWS_AS(ChunkCache<Chunk>(unbounded, 1024, 16), std::invalid_argument);
    CHECK_THROWS_AS(ChunkCache<Chunk>(32, 0, 16), std::invalid_argument);
    CHECK_THROWS_AS(ChunkCache<Chunk>(32, -1024, 16), std::invalid_argument);
    CHECK_THROWS_AS(ChunkCache<Chunk>(32, not_a_number, 16), std::invalid_argument);
    CHECK_THROWS_AS(ChunkCache<Chunk>(32, unbounded, 16), std::invalid_argument);
    CHECK_THROWS_AS(ChunkCache<Chunk>(32, 1024, 0), std::invalid_argument);
    CHECK_THROWS_AS(ChunkCache<Chunk>(32, 1024, -1), std::invalid_argument);
    const ChunkCache<Chunk> cache(32, 1024, 1);
    CHECK(cache.chunk_size() == 32);
    CHECK(cache.coordinate_limit() == 1024);
    CHECK(cache.maximum_chunks() == 1);
}

TEST_CASE("a chunk cache copy is independent and clear evicts every chunk") {
    for (const auto &frame : frames) {
        INFO(name(frame));
        Fixture fixture(frame);
        fixture.update({{0.5f, 0.5f}, {1.5f, 0.5f}});
        auto copy = fixture.cache;
        fixture.cache.clear();
        CHECK(fixture.cache.chunks().empty());
        CHECK(copy.chunks().size() == 2);
        // After clear() every chunk of a view is missing again.
        fixture.generated.clear();
        CHECK(fixture.update({{0.5f, 0.5f}, {1.5f, 0.5f}}));
        CHECK(fixture.generated == fixture.block(0, 0, 1, 0));
    }
}
