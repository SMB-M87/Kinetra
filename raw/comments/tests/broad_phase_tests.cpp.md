# Comments of tests/broad_phase_tests.cpp

Raw material, not published: the comments removed from `tests/broad_phase_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for kinetra::BoundsCache, kinetra::OverlapSweep and kinetra::WideQuery
````

Before: `#include <kinetra/simulation/broad_phase.h>`

## Line 2

````cpp
// (include/kinetra/simulation/broad_phase.h). Each is compared with the plain computation it
````

Before: `#include <kinetra/simulation/broad_phase.h>`

## Line 3

````cpp
// stands in for: bounds(), a test of every pair, and SpatialGrid::query(). Every case but the
````

Before: `#include <kinetra/simulation/broad_phase.h>`

## Line 4

````cpp
// ones on odd boxes runs at two world scales, the second away from the origin.
````

Before: `#include <kinetra/simulation/broad_phase.h>`

## Line 24

````cpp
// Lists as doctest prints them when a comparison fails: the first entries and the count.
````

Before: `namespace doctest {`

## Line 42

````cpp
// namespace doctest
````

Before: `namespace {`

## Line 45

````cpp
/// A world frame: `origin` is where the scene's (0, 0) lies, `scale` world units per scene unit.
````

Before: `struct Frame {`

## Line 50

````cpp
/// The box around the scene point `center` with scene half extents `half`.
````

Before: `Aabb box(Vec2 center, Vec2 half) const { return {at(center - half), at(center + half)}; }`

## Line 60

````cpp
/// Checks that two boxes hold the same bits, edge by edge, so a failure shows which.
````

Before: `void check_same_bits(Aabb found, Aabb expected) {`

## Line 83

````cpp
/// The reference of OverlapSweep: every pair tested, in ascending order.
````

Before: `Pairs every_pair(std::span<const Aabb> boxes) {`

## Line 93

````cpp
/// `count` boxes of half a scene unit to two units, scattered over a square of `spread` scene
````

Before: `std::vector<Aabb> scattered(const Frame &frame, std::mt19937 &random, std::size_t count, float spread) {`

## Line 94

````cpp
/// units, so that a box overlaps a few others.
````

Before: `std::vector<Aabb> scattered(const Frame &frame, std::mt19937 &random, std::size_t count, float spread) {`

## Line 105

````cpp
/// A hall of fixed boxes: `columns` by `rows` pillars of one scene unit, three units apart.
````

Before: `std::vector<Aabb> pillars(const Frame &frame, int columns, int rows) {`

## Line 114

````cpp
/// The reference of WideQuery::query(): what the index itself writes.
````

Before: `std::vector<std::size_t> asked(const SpatialGrid &index, Aabb area) {`

## Line 118

````cpp
// namespace
````

Before: `TEST_CASE("cached bounds have the bits of bounds() for every shape") {`

## Line 137

````cpp
// Twice: the second call reads what the first remembered.
````

Before: `for (int call = 0; call < 2; ++call)`

## Line 152

````cpp
// Each field on its own: a cache that left one out of its comparison would return the
````

Before: `body.position = frame.at({1.25f, 2});`

## Line 153

````cpp
// bounds of the step before.
````

Before: `body.position = frame.at({1.25f, 2});`

## Line 164

````cpp
// Back to an unrotated box, and to a circle under the same id.
````

Before: `body.angle = 0;`

## Line 178

````cpp
// An id far beyond the ones asked before, and ids asked in turn.
````

Before: `check_same_bits(cache.of(40, second), bounds(second));`

## Line 183

````cpp
// Another body under a known id replaces what the id held.
````

Before: `check_same_bits(cache.of(0, second), bounds(second));`

## Line 208

````cpp
// A third of the bodies stands still in a tick, the others move or turn.
````

Before: `const int action = uniform_index(random, 6);`

## Line 228

````cpp
// Listed right to left, so the sweep's order is the reverse of the indices. Boxes 0 and
````

Before: `const std::vector<Aabb> boxes{`

## Line 229

````cpp
// 1 overlap, 1 and 2 share an edge, 2 and 3 share a corner, 4 lies apart and 5 overlaps
````

Before: `const std::vector<Aabb> boxes{`

## Line 230

````cpp
// box 0 on X only.
````

Before: `const std::vector<Aabb> boxes{`

## Line 254

````cpp
// A column: every box starts at the same X, so all are tested against each other.
````

Before: `std::vector<Aabb> boxes;`

## Line 278

````cpp
// Each box moves a little, as bodies do in a tick, so the order shifts by a few places.
````

Before: `for (auto &box : boxes) {`

## Line 285

````cpp
// The scene is dense enough to mean something.
````

Before: `CHECK(total > 4000);`

## Line 295

````cpp
// A row sorted left to right first, which costs the sweep's order nothing, then its
````

Before: `std::vector<Aabb> row;`

## Line 296

````cpp
// mirror image, which is as far from that order as boxes get, then scattered sets of
````

Before: `std::vector<Aabb> row;`

## Line 297

````cpp
// other sizes: the order of an earlier call never shows in a result.
````

Before: `std::vector<Aabb> row;`

## Line 322

````cpp
// Each odd box goes between two boxes that overlap each other, where a NaN left edge
````

Before: `const std::vector<Aabb> odd{`

## Line 323

````cpp
// would end the sweep of the box before it.
````

Before: `const std::vector<Aabb> odd{`

## Line 337

````cpp
// The ordinary pairs around the odd box are found whatever it holds.
````

Before: `CHECK(std::find(found.begin(), found.end(), OverlapPair{0, 2}) != found.end());`

## Line 340

````cpp
// The sweep works on ordinary boxes afterwards, from the order that call left.
````

Before: `boxes[1] = {{0.75f, 0.75f}, {10.25f, 0.8f}};`

## Line 345

````cpp
// A box with a NaN edge overlaps nothing, itself included.
````

Before: `OverlapSweep sweep;`

## Line 354

````cpp
// Six boxes, which the index tests one by one, and a hall of 400, which it keeps in cells.
````

Before: `for (const int side : {2, 20}) {`

## Line 363

````cpp
// A body walks through the hall in steps of at most a fifth of the slack, over none,
````

Before: `Vec2 center{1, 1};`

## Line 364

````cpp
// one or several pillars at a time.
````

Before: `Vec2 center{1, 1};`

## Line 395

````cpp
// The candidates are the kept ids: the boxes of the area grown by the slack, which
````

Before: `CHECK(&candidates == &wide.ids());`

## Line 396

````cpp
// hold every box of the area itself. The caller's buffer is left alone.
````

Before: `CHECK(&candidates == &wide.ids());`

## Line 402

````cpp
// Inside the wider area, up to its edge on every side, the same ids serve.
````

Before: `for (const Vec2 offset :`

## Line 413

````cpp
// A smaller area inside is covered; one that reaches past an edge is not, on each side.
````

Before: `CHECK(wide.covers(frame.box({12, 12}, {0.25f, 0.25f})));`

## Line 420

````cpp
// Leaving the wider area asks the index again, around the new area.
````

Before: `const Aabb next = frame.box({15, 12}, half);`

## Line 452

````cpp
// Cells of one scene unit: an area of 300 by 300 cells is within the index's limit of
````

Before: `SpatialGrid index(frame.scale);`

## Line 453

````cpp
// 100,000 cells for one query, and the same area with a slack of 20 cells is not.
````

Before: `SpatialGrid index(frame.scale);`

## Line 461

````cpp
// A kept area from before is dropped: its ids no longer serve.
````

Before: `std::vector<std::size_t> exact;`

## Line 475

````cpp
// With a slack the index accepts, the same area is kept again.
````

Before: `wide.query(index, area, frame.scale, result);`

## Line 508

````cpp
// An inverted area inside the kept one, which covers() alone would accept, and one
````

Before: `const Aabb inside{frame.at({12.5f, 12.5f}), frame.at({11.5f, 11.5f})};`

## Line 509

````cpp
// that the slack would turn into a valid wider area.
````

Before: `const Aabb inside{frame.at({12.5f, 12.5f}), frame.at({11.5f, 11.5f})};`

## Line 515

````cpp
// An area with a NaN or an infinite edge, and one of more cells than the index takes.
````

Before: `const Aabb with_nan{frame.at({11, 11}), {nan, frame.at({13, 13}).y}};`

## Line 542

````cpp
// The index is rebuilt over other boxes, with other ids: the kept ids name the boxes
````

Before: `std::vector<Aabb> moved;`

## Line 543

````cpp
// of the earlier rebuild until the query is cleared.
````

Before: `std::vector<Aabb> moved;`

## Line 558

````cpp
// As an application uses them in a tick: bounds of its bodies, the pairs among them, and
````

Before: `for (const auto &frame : frames) {`

## Line 559

````cpp
// per body the fixed boxes within a margin, each against the plain computation.
````

Before: `for (const auto &frame : frames) {`
