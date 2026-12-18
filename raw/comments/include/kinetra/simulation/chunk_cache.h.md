# Comments of include/kinetra/simulation/chunk_cache.h

Raw material, not published: the comments removed from `include/kinetra/simulation/chunk_cache.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 19

````cpp
/// A chunk of a square grid of chunks without bounds: chunk (x, y) covers world x from
````

Before: `struct ChunkCoordinate {`

## Line 20

````cpp
/// `x * chunk_size` to `(x + 1) * chunk_size`, and y alike. Ordered by x, then y, which is the
````

Before: `struct ChunkCoordinate {`

## Line 21

````cpp
/// order ChunkCache keeps its chunks in.
````

Before: `struct ChunkCoordinate {`

## Line 28

````cpp
/// The chunks from `first` to `last`, both included, on each axis: a rectangle of chunks.
````

Before: `struct ChunkRange {`

## Line 32

````cpp
/// Whether `chunk` lies in the range.
````

Before: `constexpr bool contains(ChunkCoordinate chunk) const {`

## Line 36

````cpp
/// How many chunks the range holds; zero when `last` lies before `first` on an axis, and
````

Before: `constexpr std::uint64_t count() const {`

## Line 37

````cpp
/// the largest std::uint64_t for a range of every int on both axes, whose count is 2^64.
````

Before: `constexpr std::uint64_t count() const {`

## Line 49

````cpp
/// The resident chunks of a world generated in square chunks around a view: what update()
````

Before: `template <class Chunk> class ChunkCache {`

## Line 50

````cpp
/// keeps, generates and evicts as the view moves. A chunk is whatever the caller generates for
````

Before: `template <class Chunk> class ChunkCache {`

## Line 51

````cpp
/// a coordinate (the obstacles of a terrain, for example); the cache holds no rule of what a
````

Before: `template <class Chunk> class ChunkCache {`

## Line 52

````cpp
/// chunk contains, only which chunks are resident.
````

Before: `template <class Chunk> class ChunkCache {`

## Line 53

````cpp
///
````

Before: `template <class Chunk> class ChunkCache {`

## Line 54

````cpp
/// Distances are world units. `chunk_size` is the side of a chunk. `coordinate_limit` bounds
````

Before: `template <class Chunk> class ChunkCache {`

## Line 55

````cpp
/// the world coordinates of a view: a view must lie within plus or minus it on both axes, which
````

Before: `template <class Chunk> class ChunkCache {`

## Line 56

````cpp
/// keeps the chunks where floats still resolve the chunk's contents. `maximum_chunks` bounds
````

Before: `template <class Chunk> class ChunkCache {`

## Line 57

````cpp
/// how many chunks one update() may make resident, which bounds the memory of a view zoomed far
````

Before: `template <class Chunk> class ChunkCache {`

## Line 58

````cpp
/// out. The application passes all three.
````

Before: `template <class Chunk> class ChunkCache {`

## Line 59

````cpp
///
````

Before: `template <class Chunk> class ChunkCache {`

## Line 60

````cpp
/// A value type: a copy holds copies of the chunks. Not thread-safe; a const cache may be read
````

Before: `template <class Chunk> class ChunkCache {`

## Line 61

````cpp
/// from several threads.
````

Before: `template <class Chunk> class ChunkCache {`

## Line 64

````cpp
/// The resident chunks, ordered by coordinate: by x, then y.
````

Before: `using Chunks = std::map<ChunkCoordinate, Chunk>;`

## Line 67

````cpp
/// An empty cache of chunks of side `chunk_size`, for views within ±`coordinate_limit`
````

Before: `ChunkCache(float chunk_size, float coordinate_limit, int maximum_chunks)`

## Line 68

````cpp
/// world units of up to `maximum_chunks` chunks. Throws std::invalid_argument for a chunk
````

Before: `ChunkCache(float chunk_size, float coordinate_limit, int maximum_chunks)`

## Line 69

````cpp
/// size or a coordinate limit that is not finite and positive, a limit whose chunks lie
````

Before: `ChunkCache(float chunk_size, float coordinate_limit, int maximum_chunks)`

## Line 70

````cpp
/// beyond the range of int, or a maximum below one.
````

Before: `ChunkCache(float chunk_size, float coordinate_limit, int maximum_chunks)`

## Line 79

````cpp
// The chunks at the limit: when they lie within int, so does the chunk of every view
````

Before: `chunk_index(-coordinate_limit);`

## Line 80

````cpp
// within() accepts. range() still checks what its margin adds.
````

Before: `chunk_index(-coordinate_limit);`

## Line 85

````cpp
/// Side of a chunk, in world units.
````

Before: `float chunk_size() const { return chunk_size_; }`

## Line 87

````cpp
/// Largest absolute world coordinate of a view.
````

Before: `float coordinate_limit() const { return coordinate_limit_; }`

## Line 89

````cpp
/// Most chunks one update() makes resident.
````

Before: `int maximum_chunks() const { return maximum_chunks_; }`

## Line 91

````cpp
/// The chunks the last update() left resident; none before the first.
````

Before: `const Chunks &chunks() const { return chunks_; }`

## Line 94

````cpp
/// Whether `area` is a view update() and range() accept: finite, ordered (`min` no greater
````

Before: `bool within(Aabb area) const {`

## Line 95

````cpp
/// than `max` on each axis) and within ±coordinate_limit() on both axes, edges included.
````

Before: `bool within(Aabb area) const {`

## Line 101

````cpp
/// The chunk that holds `point`: `floor(point / chunk_size())` per axis, computed in
````

Before: `ChunkCoordinate chunk_of(Vec2 point) const { return {chunk_index(point.x), chunk_index(point.y)}; }`

## Line 102

````cpp
/// float. A point on an edge between chunks belongs to the chunk after it. Throws
````

Before: `ChunkCoordinate chunk_of(Vec2 point) const { return {chunk_index(point.x), chunk_index(point.y)}; }`

## Line 103

````cpp
/// std::invalid_argument for a nonfinite point or a chunk beyond the range of int.
````

Before: `ChunkCoordinate chunk_of(Vec2 point) const { return {chunk_index(point.x), chunk_index(point.y)}; }`

## Line 105

````cpp
/// The world area of `chunk`: from `chunk * chunk_size()` to one `chunk_size()` further on
````

Before: `Aabb area(ChunkCoordinate chunk) const {`

## Line 106

````cpp
/// each axis, computed in float.
````

Before: `Aabb area(ChunkCoordinate chunk) const {`

## Line 111

````cpp
/// The chunks that `area` touches, from chunk_of(area.min) to chunk_of(area.max), and
````

Before: `ChunkRange range(Aabb area, int margin = 0) const {`

## Line 112

````cpp
/// `margin` chunks more on every side. Throws std::invalid_argument, for an area that is not
````

Before: `ChunkRange range(Aabb area, int margin = 0) const {`

## Line 113

````cpp
/// within(), a negative margin or a range beyond the range of int; it does not bound the
````

Before: `ChunkRange range(Aabb area, int margin = 0) const {`

## Line 114

````cpp
/// count (update() does).
````

Before: `ChunkRange range(Aabb area, int margin = 0) const {`

## Line 131

````cpp
/// Makes resident exactly the chunks of range(view, margin): evicts every other chunk and
````

Before: `template <class Generate>`

## Line 132

````cpp
/// adds each missing one as `generate(coordinate)` returns it, in coordinate order. A chunk
````

Before: `template <class Generate>`

## Line 133

````cpp
/// that stays resident is kept as it is and not generated again. Returns whether a chunk was
````

Before: `template <class Generate>`

## Line 134

````cpp
/// added or evicted.
````

Before: `template <class Generate>`

## Line 135

````cpp
///
````

Before: `template <class Generate>`

## Line 136

````cpp
/// `generate` must give the same chunk for the same coordinate whenever it is called, so a
````

Before: `template <class Generate>`

## Line 137

````cpp
/// chunk that is evicted and comes back is the chunk it was; the cache does not check it.
````

Before: `template <class Generate>`

## Line 138

````cpp
/// Throws std::invalid_argument, before changing anything, for what range() rejects and for
````

Before: `template <class Generate>`

## Line 139

````cpp
/// a range of more than maximum_chunks() chunks. Throws what `generate` throws, before
````

Before: `template <class Generate>`

## Line 140

````cpp
/// changing anything; on a failed allocation while it stores the new chunks, some old chunks
````

Before: `template <class Generate>`

## Line 141

````cpp
/// may be evicted and some new ones added.
````

Before: `template <class Generate>`

## Line 148

````cpp
// Generate first, so a throwing generator leaves the cache as it was. The missing chunks
````

Before: `std::vector<std::pair<ChunkCoordinate, Chunk>> added;`

## Line 149

````cpp
// come in coordinate order, x before y, which is the order the cache iterates in.
````

Before: `std::vector<std::pair<ChunkCoordinate, Chunk>> added;`

## Line 150

````cpp
// In 64 bits, so a range that ends at the largest int ends the loop.
````

Before: `std::vector<std::pair<ChunkCoordinate, Chunk>> added;`

## Line 164

````cpp
/// Evicts every chunk.
````

Before: `void clear() { chunks_.clear(); }`

## Line 173

````cpp
/// `floor(value / chunk_size_)`, in float, as an int; throws for a nonfinite value and past
````

Before: `int chunk_index(float value) const {`

## Line 174

````cpp
/// the range of int.
````

Before: `int chunk_index(float value) const {`

## Line 177

````cpp
// Both bounds are powers of two, so the float comparisons are exact; a NaN fails both.
````

Before: `if (!(index >= -2147483648.0f && index < 2147483648.0f))`

## Line 184

````cpp
// namespace kinetra
````
