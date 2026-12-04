#pragma once

#include <compare>
#include <cstddef>
#include <kinetra/simulation/avoidance.h>
#include <kinetra/simulation/math.h>
#include <kinetra/simulation/physics.h>
#include <kinetra/simulation/spatial_grid.h>
#include <span>
#include <vector>

/// The broad phase of an application that moves its bodies itself, outside World: the bounds
/// of its bodies, the pairs of them that can touch, and the fixed boxes near each. Each of
/// the three keeps what it found in the last tick, since bodies move little from one tick to
/// the next, and returns exactly what the plain computation returns: BoundsCache what
/// bounds() does, OverlapSweep the pairs a test of every pair finds, WideQuery what
/// SpatialGrid::query() writes. None decides what touching means; the narrow phase stays
/// the caller's (collide(), or a test of its own).
///
/// The classes hold no reference to what they are asked about and are not thread-safe: use
/// one object per thread, or lock.
namespace kinetra {

/// Two boxes of one list that overlap, by their indices in that list, with `first < second`.
struct OverlapPair {
    std::size_t first{};
    std::size_t second{};
    friend auto operator<=>(const OverlapPair &, const OverlapPair &) = default;
};

/// bounds() for the bodies of a set, remembered for the rotated boxes that did not move.
///
/// The bounds of a box depend on its position, half extents and angle alone, and those of a
/// rotated box cost a sine and a cosine, so a box that stands still keeps its bounds from
/// tick to tick. The caller names each body by an index that means the same body in the next
/// call. Keep one cache per place that reads the bodies: it remembers them as that reader
/// last saw them.
class BoundsCache {
  public:
    /// The bounds of `body`, which is body `id` of the caller's set, in world units: the Aabb
    /// that bounds(body) returns, with the same bits for a body that validate() accepts. Like
    /// bounds(), it does not validate the body. An unrotated box and a shape that is no box
    /// are computed anew in every call, which costs no more than looking them up; a rotated
    /// box is computed when its position, half extents or angle differ from the rotated box
    /// last asked for under `id`. Storage grows to the largest `id` asked for with a rotated
    /// box, so number the bodies from zero without gaps.
    Aabb of(std::size_t id, const Body &body);
    /// Forgets every remembered box, keeping the storage. Results never need it, since a box
    /// that changed is computed anew; it only drops what a smaller set no longer uses.
    void clear() { known_.clear(); }

  private:
    /// A rotated box as it was last asked for, with its bounds. An angle of zero marks an
    /// entry that holds none yet: of() never stores an unrotated box.
    struct Known {
        Vec2 position, half_extents;
        float angle{};
        Aabb box;
    };
    std::vector<Known> known_;
};

/// The pairs of a list of boxes that overlap, found by a sweep over the boxes sorted by their
/// left edge (sweep and prune along X).
///
/// The sweep keeps its order from call to call: when the boxes moved little since the last
/// call, as bodies do from tick to tick, sorting costs about one comparison per box, and a
/// call then costs the boxes that overlap on X rather than every pair. The result does not
/// depend on that order, nor on earlier calls.
class OverlapSweep {
  public:
    /// Every pair `(first, second)` of indices into `boxes`, `first < second`, whose boxes
    /// overlap as Aabb::overlaps() says, so touching edges count; ascending, by `first` and
    /// then `second`. Exactly the pairs that a test of every pair finds, whatever the boxes
    /// hold: an inverted box, an infinite edge or a NaN, which overlaps nothing, included.
    /// Nothing is validated and nothing throws but a failed allocation.
    ///
    /// The view is valid until the next call. The boxes are only tested along X before the
    /// exact test, so boxes stacked above each other are all tested against each other, and a
    /// call on boxes far from last call's order sorts them again, in O(n log n).
    std::span<const OverlapPair> pairs(std::span<const Aabb> boxes);

  private:
    /// The indices of the last call's boxes by ascending left edge, and the result's storage.
    std::vector<std::size_t> order_;
    std::vector<OverlapPair> pairs_;
};

/// The result of a SpatialGrid query over an area wider than the one asked for, kept for the
/// areas that lie inside it.
///
/// A body that moves little asks an index of fixed boxes about nearly the same area in every
/// tick. This asks the index once, for the area grown by a slack on every side, and serves
/// the following areas from those ids until one leaves the wider area. Keep one per body and
/// per index. It holds ids, not the index: after SpatialGrid::rebuild() call clear(), or its
/// ids name the boxes of the earlier rebuild.
class WideQuery {
  public:
    /// Whether ids() serve `area`: a wider area is kept and `area` lies inside it, edges
    /// included. False for an area with a NaN. It does not check that `area` is valid: an
    /// inverted area that lies inside counts as covered; candidates() and query() reject it.
    bool covers(Aabb area) const {
        return valid_ && area.min.x >= wide_.min.x && area.min.y >= wide_.min.y &&
               area.max.x <= wide_.max.x && area.max.y <= wide_.max.y;
    }
    /// The ids of the boxes that overlap the kept wider area, ascending and unique: among
    /// them every box that overlaps an area covers() accepts. Meaningful only while such an
    /// area exists; candidates() returns this list when it serves the area asked for.
    const std::vector<std::size_t> &ids() const { return ids_; }

    /// Ids of `index`'s boxes, ascending and unique, among them every box that overlaps
    /// `area` (touching counts): a superset for a caller that tests each candidate itself.
    /// They are ids(), which `index` refills for `area` grown by `slack` world units on every
    /// side only when `area` is not covered. When `index` rejects the grown area for its
    /// size, nothing is kept and they are what `index.query(area, exact)` writes into
    /// `exact`; otherwise `exact` is left alone. The reference is to ids() or to `exact` and
    /// is valid until either changes.
    ///
    /// Throws std::invalid_argument, keeping what it held, for a `slack` that is negative or
    /// not finite and for an `area` that SpatialGrid::query() rejects: nonfinite, inverted
    /// or oversized. If an allocation fails while `index` refills ids(), nothing is kept. A
    /// larger slack asks the index less often and returns more candidates each time; choose
    /// it near the distance a body covers in the ticks one answer should last. The index is
    /// asked about the wider area, so its cell size should suit an area of that size.
    const std::vector<std::size_t> &candidates(const SpatialGrid &index, Aabb area, float slack,
                                               std::vector<std::size_t> &exact);
    /// Writes into `result` exactly what `index.query(area, result)` writes: the ids of the
    /// boxes that overlap `area`, ascending and unique, picked from candidates() by a test
    /// against `index.bounds()`. Throws as candidates() does, and then leaves `result`
    /// unchanged.
    void query(const SpatialGrid &index, Aabb area, float slack, std::vector<std::size_t> &result);

    /// Forgets the kept area, keeping the storage: the next call asks the index. Call it
    /// after the index was rebuilt.
    void clear() { valid_ = false; }

  private:
    bool valid_{};
    Aabb wide_;
    std::vector<std::size_t> ids_;
};

/// The neighbors that AvoidanceGuarantee::hard needs: the pairs of a snapshot of avoidance
/// agents whose guarantee_bounds() overlap, found by an OverlapSweep over those bounds.
///
/// A pair whose bounds do not overlap cannot come within the clearance in the update, so a
/// caller that gives each agent at least the agents it is paired with here, besides those it
/// wants for its ORCA planes, misses no pair the guarantee needs. More is harmless:
/// avoid_collisions() skips the hard constraint of a pair whose bounds do not meet. Fixed
/// obstacles kept in a SpatialGrid instead are found by querying the grid with an area that
/// holds the agent's guarantee_bounds() grown by the obstacles' half of the clearance (and of
/// the update's dip with StepDisplacement::world_step) and their rounding guard. Not thread-safe, as
/// OverlapSweep.
class SweptNeighbors {
  public:
    /// Every pair `(first, second)` of indices into `agents`, `first < second`, whose
    /// guarantee_bounds() for `dt` and `settings` overlap, ascending as OverlapSweep::pairs()
    /// gives them. The view is valid until the next call. Throws as guarantee_bounds() does.
    std::span<const OverlapPair> pairs(std::span<const AvoidanceAgent> agents, float dt,
                                       const AvoidanceSettings &settings);
    /// The bounds of the last call's agents, by index; valid until the next call.
    std::span<const Aabb> bounds() const { return bounds_; }

  private:
    std::vector<Aabb> bounds_;
    OverlapSweep sweep_;
};

} // namespace kinetra
