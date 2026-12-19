# Comments of labs/demo/include/demo/world/terrain.h

Raw material, not published: the comments removed from `labs/demo/include/demo/world/terrain.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// Camera-driven, disposable obstacle chunks. A seed and chunk coordinate fully
````

Before: `class Terrain {`

## Line 12

````cpp
/// determine terrain; no visited-area history or SDL state is retained.
````

Before: `class Terrain {`

## Line 13

````cpp
///
````

Before: `class Terrain {`

## Line 14

````cpp
/// Each chunk is a square of chunk_size world units holding up to 9 fixed circles and
````

Before: `class Terrain {`

## Line 15

````cpp
/// rotated boxes, none overlapping another of the same chunk. The area around the
````

Before: `class Terrain {`

## Line 16

````cpp
/// player's start (x within ±32, y within ±19) stays free. Which chunks are resident is
````

Before: `class Terrain {`

## Line 17

````cpp
/// Kinetra's kinetra::ChunkCache; the Demo adds only what a chunk holds. A value type:
````

Before: `class Terrain {`

## Line 18

````cpp
/// copies share nothing.
````

Before: `class Terrain {`

## Line 21

````cpp
/// Side of a chunk in world units.
````

Before: `static constexpr float chunk_size = 32;`

## Line 23

````cpp
/// Largest absolute world coordinate a view or a queried body may reach.
````

Before: `static constexpr float coordinate_limit = 200000;`

## Line 25

````cpp
/// Most chunks one update() may load, which bounds memory for a far-out zoom.
````

Before: `static constexpr int maximum_chunks = 4096;`

## Line 27

````cpp
/// Chunk index: world x and y divided by chunk_size, rounded down.
````

Before: `using Coordinate = kinetra::ChunkCoordinate;`

## Line 29

````cpp
/// The loaded chunks and their fixed obstacles, ordered by coordinate: by x, then y.
````

Before: `using Chunks = kinetra::ChunkCache<std::vector<kinetra::Body>>::Chunks;`

## Line 32

````cpp
/// Terrain generated from `seed`; no chunk is loaded until update().
````

Before: `explicit Terrain(std::uint32_t seed) : seed_(seed) {}`

## Line 34

````cpp
/// The chunks the last update() loaded.
````

Before: `const Chunks &chunks() const { return cache_.chunks(); }`

## Line 36

````cpp
/// The world area of chunk `coordinate`: chunk_size units square from its corner.
````

Before: `kinetra::Aabb area(Coordinate coordinate) const { return cache_.area(coordinate); }`

## Line 38

````cpp
/// The chunk that holds `point` (kinetra::ChunkCache::chunk_of()). Throws
````

Before: `Coordinate chunk_of(kinetra::Vec2 point) const { return cache_.chunk_of(point); }`

## Line 39

````cpp
/// std::invalid_argument for a nonfinite point or a chunk beyond the range of int.
````

Before: `Coordinate chunk_of(kinetra::Vec2 point) const { return cache_.chunk_of(point); }`

## Line 41

````cpp
/// The seed every chunk is generated from.
````

Before: `std::uint32_t seed() const { return seed_; }`

## Line 44

````cpp
/// Whether `body` overlaps generated terrain, loaded or not, so a distant ghost
````

Before: `bool blocked(const kinetra::Body &body) const;`

## Line 45

````cpp
/// destination can be checked without becoming resident. A body outside
````

Before: `bool blocked(const kinetra::Body &body) const;`

## Line 46

````cpp
/// coordinate_limit or with non-finite bounds counts as blocked.
````

Before: `bool blocked(const kinetra::Body &body) const;`

## Line 49

````cpp
/// Load the chunks that `view` touches plus `margin` chunks around them; evict all
````

Before: `bool update(kinetra::Aabb view, int margin = 1);`

## Line 50

````cpp
/// others. Returns whether a chunk was loaded or evicted, so physics needs new
````

Before: `bool update(kinetra::Aabb view, int margin = 1);`

## Line 51

````cpp
/// obstacles. Throws std::invalid_argument, before changing anything, for a
````

Before: `bool update(kinetra::Aabb view, int margin = 1);`

## Line 52

````cpp
/// non-finite or unordered view, one beyond coordinate_limit, one that needs more
````

Before: `bool update(kinetra::Aabb view, int margin = 1);`

## Line 53

````cpp
/// than maximum_chunks, or a negative margin (kinetra::ChunkCache::update()); negative
````

Before: `bool update(kinetra::Aabb view, int margin = 1);`

## Line 54

````cpp
/// coordinates are fine.
````

Before: `bool update(kinetra::Aabb view, int margin = 1);`

## Line 61

````cpp
/// Seed each chunk separately so exploration order cannot affect generation.
````

Before: `std::vector<kinetra::Body> generate(Coordinate coordinate) const;`

## Line 62

````cpp
/// Keep shapes inside their chunk and preserve an obstacle-free spawn clearing.
````

Before: `std::vector<kinetra::Body> generate(Coordinate coordinate) const;`

## Line 66

````cpp
// namespace demo
````
