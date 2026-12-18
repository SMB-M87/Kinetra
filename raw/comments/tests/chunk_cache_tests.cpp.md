# Comments of tests/chunk_cache_tests.cpp

Raw material, not published: the comments removed from `tests/chunk_cache_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for ChunkCache in include/kinetra/simulation/chunk_cache.h: which chunks a view
````

Before: `#include <kinetra/simulation/chunk_cache.h>`

## Line 2

````cpp
// makes resident, which it generates and evicts, its order, its limits and invalid input. Every
````

Before: `#include <kinetra/simulation/chunk_cache.h>`

## Line 3

````cpp
// scene is written in chunk units and runs in three frames: chunks of 32 world units at the
````

Before: `#include <kinetra/simulation/chunk_cache.h>`

## Line 4

````cpp
// origin, of a quarter unit a thousand chunks away, and of 4096 units on the other side. The
````

Before: `#include <kinetra/simulation/chunk_cache.h>`

## Line 5

````cpp
// scenes use dyadic values, so an edge between chunks stays one in every frame.
````

Before: `#include <kinetra/simulation/chunk_cache.h>`

## Line 21

````cpp
/// A world frame: chunks of `size` world units, the scenes' chunk (0, 0) at chunk `offset`.
````

Before: `struct Frame {`

## Line 25

````cpp
/// The world point of a scene point given in chunk units.
````

Before: `Vec2 at(Vec2 point) const {`

## Line 29

````cpp
/// The world area of a scene area given in chunk units.
````

Before: `Aabb area(Aabb scene) const { return {at(scene.min), at(scene.max)}; }`

## Line 31

````cpp
/// The coordinate of scene chunk (x, y).
````

Before: `ChunkCoordinate chunk(int x, int y) const { return {offset.x + x, offset.y + y}; }`

## Line 37

````cpp
/// Scene views lie within 64 chunks of the scene's origin; the limit leaves room around them.
````

Before: `constexpr float limit_in_chunks = 2048;`

## Line 40

````cpp
/// A chunk that names its coordinate and the call of the generator that made it, so a chunk
````

Before: `struct Chunk {`

## Line 41

````cpp
/// generated again differs from the one kept.
````

Before: `struct Chunk {`

## Line 47

````cpp
/// A cache of `frame` and a generator that counts its calls and records the coordinates.
````

Before: `struct Fixture {`

## Line 60

````cpp
/// The resident coordinates, in the cache's order.
````

Before: `std::vector<ChunkCoordinate> resident() const {`

## Line 69

````cpp
/// Scene chunks from (x0, y0) to (x1, y1), both included, x before y.
````

Before: `std::vector<ChunkCoordinate> block(int x0, int y0, int x1, int y1) const {`

## Line 86

````cpp
// namespace
````

Before: `TEST_CASE("a chunk cache makes resident the chunks a view touches, in x then y order") {`

## Line 94

````cpp
// Chunks 0 to 2 on x and 1 to 2 on y, generated in the order the cache keeps them.
````

Before: `CHECK(fixture.resident() == fixture.block(0, 1, 2, 2));`

## Line 97

````cpp
// The ordering holds across negative coordinates too: (-1, 5) comes before (0, -5).
````

Before: `Fixture signs(frame);`

## Line 110

````cpp
// The view starts on the boundary between chunks 0 and 1 and ends on the one between 2
````

Before: `fixture.update({{1, 1}, {3, 3}});`

## Line 111

````cpp
// and 3: it touches chunks 1 to 3, not 0.
````

Before: `fixture.update({{1, 1}, {3, 3}});`

## Line 114

````cpp
// A point view on a boundary touches the one chunk after it.
````

Before: `Fixture point(frame);`

## Line 118

````cpp
// Just below the boundary, the chunk before it.
````

Before: `Fixture below(frame);`

## Line 144

````cpp
// One chunk to the right: column 0 leaves, column 3 comes.
````

Before: `CHECK(fixture.update({{1.5f, 0.5f}, {3.5f, 2.5f}}));`

## Line 150

````cpp
// The same view again changes nothing and generates nothing.
````

Before: `fixture.generated.clear();`

## Line 154

````cpp
// A smaller view only evicts, and reports the change.
````

Before: `CHECK(fixture.update({{1.5f, 0.5f}, {1.5f, 0.5f}}));`

## Line 158

````cpp
// A chunk evicted and back is generated again.
````

Before: `CHECK(fixture.update({{0.5f, 0.5f}, {1.5f, 0.5f}}));`

## Line 161

````cpp
// A view far away replaces every chunk.
````

Before: `fixture.generated.clear();`

## Line 176

````cpp
// Four by four chunks, and thirteen in a row, are more than twelve.
````

Before: `CHECK_THROWS_AS(fixture.update({{0.5f, 0.5f}, {3.5f, 3.5f}}), std::invalid_argument);`

## Line 187

````cpp
// A margin of two around one chunk would be 25.
````

Before: `CHECK_THROWS_AS(fixture.update({{0.5f, 0.5f}, {0.5f, 0.5f}}, 2), std::invalid_argument);`

## Line 206

````cpp
// inverted on x
````

Before: `world({-beyond, inside.y}, inside),      world({inside.x, -beyond}, inside),`

## Line 207

````cpp
// inverted on y
````

Before: `world({-beyond, inside.y}, inside),      world({inside.x, -beyond}, inside),`

## Line 222

````cpp
// The limit itself is inside.
````

Before: `CHECK(fixture.cache.within({{-limit, -limit}, {limit, limit}}));`

## Line 235

````cpp
// The second missing chunk throws, after the first was generated.
````

Before: `CHECK_THROWS_AS(fixture.cache.update(frame.area(Aabb{{3.5f, 0.5f}, {4.5f, 0.5f}}), 0,`

## Line 261

````cpp
// Its lower edges are in it, its upper edges in the next chunks.
````

Before: `CHECK(cache.chunk_of(area.min) == chunk);`

## Line 268

````cpp
// Minus zero lies in chunk 0, as floor(-0 / 32) is -0.
````

Before: `CHECK(cache.chunk_of({-0.f, -0.f}) == ChunkCoordinate{0, 0});`

## Line 272

````cpp
// A point beyond the limit has a chunk too, as long as its index fits an int.
````

Before: `CHECK(cache.chunk_of({1e6f, -1e6f}) == ChunkCoordinate{31250, -31250});`

## Line 296

````cpp
// 2^31 - 128 is a float; its chunk of one unit is the last but 127 ints.
````

Before: `const float near_int = 2147483520.f;`

## Line 303

````cpp
// A view at the largest int is made resident without overflowing.
````

Before: `CHECK(cache.update({{near_int, 0}, {near_int, 0}}, 1, [](ChunkCoordinate c) { return Chunk{c}; }));`

## Line 337

````cpp
// After clear() every chunk of a view is missing again.
````

Before: `fixture.generated.clear();`
