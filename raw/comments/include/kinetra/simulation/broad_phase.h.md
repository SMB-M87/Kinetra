# Comments of include/kinetra/simulation/broad_phase.h

Raw material, not published: the comments removed from `include/kinetra/simulation/broad_phase.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// The broad phase of an application that moves its bodies itself, outside World: the bounds
````

Before: `namespace kinetra {`

## Line 13

````cpp
/// of its bodies, the pairs of them that can touch, and the fixed boxes near each. Each of
````

Before: `namespace kinetra {`

## Line 14

````cpp
/// the three keeps what it found in the last tick, since bodies move little from one tick to
````

Before: `namespace kinetra {`

## Line 15

````cpp
/// the next, and returns exactly what the plain computation returns: BoundsCache what
````

Before: `namespace kinetra {`

## Line 16

````cpp
/// bounds() does, OverlapSweep the pairs a test of every pair finds, WideQuery what
````

Before: `namespace kinetra {`

## Line 17

````cpp
/// SpatialGrid::query() writes. None decides what touching means; the narrow phase stays
````

Before: `namespace kinetra {`

## Line 18

````cpp
/// the caller's (collide(), or a test of its own).
````

Before: `namespace kinetra {`

## Line 19

````cpp
///
````

Before: `namespace kinetra {`

## Line 20

````cpp
/// The classes hold no reference to what they are asked about and are not thread-safe: use
````

Before: `namespace kinetra {`

## Line 21

````cpp
/// one object per thread, or lock.
````

Before: `namespace kinetra {`

## Line 24

````cpp
/// Two boxes of one list that overlap, by their indices in that list, with `first < second`.
````

Before: `struct OverlapPair {`

## Line 31

````cpp
/// bounds() for the bodies of a set, remembered for the rotated boxes that did not move.
````

Before: `class BoundsCache {`

## Line 32

````cpp
///
````

Before: `class BoundsCache {`

## Line 33

````cpp
/// The bounds of a box depend on its position, half extents and angle alone, and those of a
````

Before: `class BoundsCache {`

## Line 34

````cpp
/// rotated box cost a sine and a cosine, so a box that stands still keeps its bounds from
````

Before: `class BoundsCache {`

## Line 35

````cpp
/// tick to tick. The caller names each body by an index that means the same body in the next
````

Before: `class BoundsCache {`

## Line 36

````cpp
/// call. Keep one cache per place that reads the bodies: it remembers them as that reader
````

Before: `class BoundsCache {`

## Line 37

````cpp
/// last saw them.
````

Before: `class BoundsCache {`

## Line 40

````cpp
/// The bounds of `body`, which is body `id` of the caller's set, in world units: the Aabb
````

Before: `Aabb of(std::size_t id, const Body &body);`

## Line 41

````cpp
/// that bounds(body) returns, with the same bits for a body that validate() accepts. Like
````

Before: `Aabb of(std::size_t id, const Body &body);`

## Line 42

````cpp
/// bounds(), it does not validate the body. An unrotated box and a shape that is no box
````

Before: `Aabb of(std::size_t id, const Body &body);`

## Line 43

````cpp
/// are computed anew in every call, which costs no more than looking them up; a rotated
````

Before: `Aabb of(std::size_t id, const Body &body);`

## Line 44

````cpp
/// box is computed when its position, half extents or angle differ from the rotated box
````

Before: `Aabb of(std::size_t id, const Body &body);`

## Line 45

````cpp
/// last asked for under `id`. Storage grows to the largest `id` asked for with a rotated
````

Before: `Aabb of(std::size_t id, const Body &body);`

## Line 46

````cpp
/// box, so number the bodies from zero without gaps.
````

Before: `Aabb of(std::size_t id, const Body &body);`

## Line 48

````cpp
/// Forgets every remembered box, keeping the storage. Results never need it, since a box
````

Before: `void clear() { known_.clear(); }`

## Line 49

````cpp
/// that changed is computed anew; it only drops what a smaller set no longer uses.
````

Before: `void clear() { known_.clear(); }`

## Line 53

````cpp
/// A rotated box as it was last asked for, with its bounds. An angle of zero marks an
````

Before: `struct Known {`

## Line 54

````cpp
/// entry that holds none yet: of() never stores an unrotated box.
````

Before: `struct Known {`

## Line 63

````cpp
/// The pairs of a list of boxes that overlap, found by a sweep over the boxes sorted by their
````

Before: `class OverlapSweep {`

## Line 64

````cpp
/// left edge (sweep and prune along X).
````

Before: `class OverlapSweep {`

## Line 65

````cpp
///
````

Before: `class OverlapSweep {`

## Line 66

````cpp
/// The sweep keeps its order from call to call: when the boxes moved little since the last
````

Before: `class OverlapSweep {`

## Line 67

````cpp
/// call, as bodies do from tick to tick, sorting costs about one comparison per box, and a
````

Before: `class OverlapSweep {`

## Line 68

````cpp
/// call then costs the boxes that overlap on X rather than every pair. The result does not
````

Before: `class OverlapSweep {`

## Line 69

````cpp
/// depend on that order, nor on earlier calls.
````

Before: `class OverlapSweep {`

## Line 72

````cpp
/// Every pair `(first, second)` of indices into `boxes`, `first < second`, whose boxes
````

Before: `std::span<const OverlapPair> pairs(std::span<const Aabb> boxes);`

## Line 73

````cpp
/// overlap as Aabb::overlaps() says, so touching edges count; ascending, by `first` and
````

Before: `std::span<const OverlapPair> pairs(std::span<const Aabb> boxes);`

## Line 74

````cpp
/// then `second`. Exactly the pairs that a test of every pair finds, whatever the boxes
````

Before: `std::span<const OverlapPair> pairs(std::span<const Aabb> boxes);`

## Line 75

````cpp
/// hold: an inverted box, an infinite edge or a NaN, which overlaps nothing, included.
````

Before: `std::span<const OverlapPair> pairs(std::span<const Aabb> boxes);`

## Line 76

````cpp
/// Nothing is validated and nothing throws but a failed allocation.
````

Before: `std::span<const OverlapPair> pairs(std::span<const Aabb> boxes);`

## Line 77

````cpp
///
````

Before: `std::span<const OverlapPair> pairs(std::span<const Aabb> boxes);`

## Line 78

````cpp
/// The view is valid until the next call. The boxes are only tested along X before the
````

Before: `std::span<const OverlapPair> pairs(std::span<const Aabb> boxes);`

## Line 79

````cpp
/// exact test, so boxes stacked above each other are all tested against each other, and a
````

Before: `std::span<const OverlapPair> pairs(std::span<const Aabb> boxes);`

## Line 80

````cpp
/// call on boxes far from last call's order sorts them again, in O(n log n).
````

Before: `std::span<const OverlapPair> pairs(std::span<const Aabb> boxes);`

## Line 84

````cpp
/// The indices of the last call's boxes by ascending left edge, and the result's storage.
````

Before: `std::vector<std::size_t> order_;`

## Line 89

````cpp
/// The result of a SpatialGrid query over an area wider than the one asked for, kept for the
````

Before: `class WideQuery {`

## Line 90

````cpp
/// areas that lie inside it.
````

Before: `class WideQuery {`

## Line 91

````cpp
///
````

Before: `class WideQuery {`

## Line 92

````cpp
/// A body that moves little asks an index of fixed boxes about nearly the same area in every
````

Before: `class WideQuery {`

## Line 93

````cpp
/// tick. This asks the index once, for the area grown by a slack on every side, and serves
````

Before: `class WideQuery {`

## Line 94

````cpp
/// the following areas from those ids until one leaves the wider area. Keep one per body and
````

Before: `class WideQuery {`

## Line 95

````cpp
/// per index. It holds ids, not the index: after SpatialGrid::rebuild() call clear(), or its
````

Before: `class WideQuery {`

## Line 96

````cpp
/// ids name the boxes of the earlier rebuild.
````

Before: `class WideQuery {`

## Line 99

````cpp
/// Whether ids() serve `area`: a wider area is kept and `area` lies inside it, edges
````

Before: `bool covers(Aabb area) const {`

## Line 100

````cpp
/// included. False for an area with a NaN. It does not check that `area` is valid: an
````

Before: `bool covers(Aabb area) const {`

## Line 101

````cpp
/// inverted area that lies inside counts as covered; candidates() and query() reject it.
````

Before: `bool covers(Aabb area) const {`

## Line 106

````cpp
/// The ids of the boxes that overlap the kept wider area, ascending and unique: among
````

Before: `const std::vector<std::size_t> &ids() const { return ids_; }`

## Line 107

````cpp
/// them every box that overlaps an area covers() accepts. Meaningful only while such an
````

Before: `const std::vector<std::size_t> &ids() const { return ids_; }`

## Line 108

````cpp
/// area exists; candidates() returns this list when it serves the area asked for.
````

Before: `const std::vector<std::size_t> &ids() const { return ids_; }`

## Line 111

````cpp
/// Ids of `index`'s boxes, ascending and unique, among them every box that overlaps
````

Before: `const std::vector<std::size_t> &candidates(const SpatialGrid &index, Aabb area, float slack,`

## Line 112

````cpp
/// `area` (touching counts): a superset for a caller that tests each candidate itself.
````

Before: `const std::vector<std::size_t> &candidates(const SpatialGrid &index, Aabb area, float slack,`

## Line 113

````cpp
/// They are ids(), which `index` refills for `area` grown by `slack` world units on every
````

Before: `const std::vector<std::size_t> &candidates(const SpatialGrid &index, Aabb area, float slack,`

## Line 114

````cpp
/// side only when `area` is not covered. When `index` rejects the grown area for its
````

Before: `const std::vector<std::size_t> &candidates(const SpatialGrid &index, Aabb area, float slack,`

## Line 115

````cpp
/// size, nothing is kept and they are what `index.query(area, exact)` writes into
````

Before: `const std::vector<std::size_t> &candidates(const SpatialGrid &index, Aabb area, float slack,`

## Line 116

````cpp
/// `exact`; otherwise `exact` is left alone. The reference is to ids() or to `exact` and
````

Before: `const std::vector<std::size_t> &candidates(const SpatialGrid &index, Aabb area, float slack,`

## Line 117

````cpp
/// is valid until either changes.
````

Before: `const std::vector<std::size_t> &candidates(const SpatialGrid &index, Aabb area, float slack,`

## Line 118

````cpp
///
````

Before: `const std::vector<std::size_t> &candidates(const SpatialGrid &index, Aabb area, float slack,`

## Line 119

````cpp
/// Throws std::invalid_argument, keeping what it held, for a `slack` that is negative or
````

Before: `const std::vector<std::size_t> &candidates(const SpatialGrid &index, Aabb area, float slack,`

## Line 120

````cpp
/// not finite and for an `area` that SpatialGrid::query() rejects: nonfinite, inverted
````

Before: `const std::vector<std::size_t> &candidates(const SpatialGrid &index, Aabb area, float slack,`

## Line 121

````cpp
/// or oversized. If an allocation fails while `index` refills ids(), nothing is kept. A
````

Before: `const std::vector<std::size_t> &candidates(const SpatialGrid &index, Aabb area, float slack,`

## Line 122

````cpp
/// larger slack asks the index less often and returns more candidates each time; choose
````

Before: `const std::vector<std::size_t> &candidates(const SpatialGrid &index, Aabb area, float slack,`

## Line 123

````cpp
/// it near the distance a body covers in the ticks one answer should last. The index is
````

Before: `const std::vector<std::size_t> &candidates(const SpatialGrid &index, Aabb area, float slack,`

## Line 124

````cpp
/// asked about the wider area, so its cell size should suit an area of that size.
````

Before: `const std::vector<std::size_t> &candidates(const SpatialGrid &index, Aabb area, float slack,`

## Line 127

````cpp
/// Writes into `result` exactly what `index.query(area, result)` writes: the ids of the
````

Before: `void query(const SpatialGrid &index, Aabb area, float slack, std::vector<std::size_t> &result);`

## Line 128

````cpp
/// boxes that overlap `area`, ascending and unique, picked from candidates() by a test
````

Before: `void query(const SpatialGrid &index, Aabb area, float slack, std::vector<std::size_t> &result);`

## Line 129

````cpp
/// against `index.bounds()`. Throws as candidates() does, and then leaves `result`
````

Before: `void query(const SpatialGrid &index, Aabb area, float slack, std::vector<std::size_t> &result);`

## Line 130

````cpp
/// unchanged.
````

Before: `void query(const SpatialGrid &index, Aabb area, float slack, std::vector<std::size_t> &result);`

## Line 133

````cpp
/// Forgets the kept area, keeping the storage: the next call asks the index. Call it
````

Before: `void clear() { valid_ = false; }`

## Line 134

````cpp
/// after the index was rebuilt.
````

Before: `void clear() { valid_ = false; }`

## Line 143

````cpp
/// The neighbors that AvoidanceGuarantee::hard needs: the pairs of a snapshot of avoidance
````

Before: `class SweptNeighbors {`

## Line 144

````cpp
/// agents whose guarantee_bounds() overlap, found by an OverlapSweep over those bounds.
````

Before: `class SweptNeighbors {`

## Line 145

````cpp
///
````

Before: `class SweptNeighbors {`

## Line 146

````cpp
/// A pair whose bounds do not overlap cannot come within the clearance in the update, so a
````

Before: `class SweptNeighbors {`

## Line 147

````cpp
/// caller that gives each agent at least the agents it is paired with here, besides those it
````

Before: `class SweptNeighbors {`

## Line 148

````cpp
/// wants for its ORCA planes, misses no pair the guarantee needs. More is harmless:
````

Before: `class SweptNeighbors {`

## Line 149

````cpp
/// avoid_collisions() skips the hard constraint of a pair whose bounds do not meet. Fixed
````

Before: `class SweptNeighbors {`

## Line 150

````cpp
/// obstacles kept in a SpatialGrid instead are found by querying the grid with an area that
````

Before: `class SweptNeighbors {`

## Line 151

````cpp
/// holds the agent's guarantee_bounds() grown by the obstacles' half of the clearance (and of
````

Before: `class SweptNeighbors {`

## Line 152

````cpp
/// the update's dip with StepDisplacement::world_step) and their rounding guard. Not thread-safe, as
````

Before: `class SweptNeighbors {`

## Line 153

````cpp
/// OverlapSweep.
````

Before: `class SweptNeighbors {`

## Line 156

````cpp
/// Every pair `(first, second)` of indices into `agents`, `first < second`, whose
````

Before: `std::span<const OverlapPair> pairs(std::span<const AvoidanceAgent> agents, float dt,`

## Line 157

````cpp
/// guarantee_bounds() for `dt` and `settings` overlap, ascending as OverlapSweep::pairs()
````

Before: `std::span<const OverlapPair> pairs(std::span<const AvoidanceAgent> agents, float dt,`

## Line 158

````cpp
/// gives them. The view is valid until the next call. Throws as guarantee_bounds() does.
````

Before: `std::span<const OverlapPair> pairs(std::span<const AvoidanceAgent> agents, float dt,`

## Line 161

````cpp
/// The bounds of the last call's agents, by index; valid until the next call.
````

Before: `std::span<const Aabb> bounds() const { return bounds_; }`

## Line 169

````cpp
// namespace kinetra
````
