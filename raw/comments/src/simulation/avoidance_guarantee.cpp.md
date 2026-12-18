# Comments of src/simulation/avoidance_guarantee.cpp

Raw material, not published: the comments removed from `src/simulation/avoidance_guarantee.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
// The hard constraints of AvoidanceGuarantee::hard.
````

Before: `namespace kinetra::detail {`

## Line 14

````cpp
//
````

Before: `namespace kinetra::detail {`

## Line 15

````cpp
// Braking is modelled as the caller's own update repeated: each update takes `b dt` off the
````

Before: `namespace kinetra::detail {`

## Line 16

````cpp
// speed, or the rest of it, and moves by StepModel's displacement. A body's *braking trajectory*
````

Before: `namespace kinetra::detail {`

## Line 17

````cpp
// is where that puts it after each update from now on; its *braking region* is its envelope swept
````

Before: `namespace kinetra::detail {`

## Line 18

````cpp
// along the whole of it. Braking in this update keeps the body on its braking trajectory exactly,
````

Before: `namespace kinetra::detail {`

## Line 19

````cpp
// so a constraint that measures how far a velocity leads that trajectory, or leaves that region,
````

Before: `namespace kinetra::detail {`

## Line 20

````cpp
// always admits braking.
````

Before: `namespace kinetra::detail {`

## Line 21

````cpp
//
````

Before: `namespace kinetra::detail {`

## Line 22

````cpp
// A cooperative pair brakes together: their braking trajectories, taken at the same updates, are
````

Before: `namespace kinetra::detail {`

## Line 23

````cpp
// split by a line along their separating direction, and each keeps its lead on its own trajectory
````

Before: `namespace kinetra::detail {`

## Line 24

````cpp
// within half the gap beyond the clearance. A follower behind a leader as fast as itself then
````

Before: `namespace kinetra::detail {`

## Line 25

````cpp
// needs about its own motion over two updates beyond the clearance, not its stopping distance.
````

Before: `namespace kinetra::detail {`

## Line 26

````cpp
// Against a noncooperative body, which may keep its velocity, each braking region stays on its
````

Before: `namespace kinetra::detail {`

## Line 27

````cpp
// side of a split between the two regions, as before.
````

Before: `namespace kinetra::detail {`

## Line 30

````cpp
/// A point or direction in double; left uninitialized by default, as Local holds many.
````

Before: `struct D2 {`

## Line 52

````cpp
/// The unit direction of `v`, or zero.
````

Before: `D2 heading(D2 v) {`

## Line 58

````cpp
/// Float epsilons of the rounding guard of a body, times its coordinates, size and reach: the
````

Before: `constexpr float guard_epsilons = 32;`

## Line 59

````cpp
/// caller's float update and the float corners of the shapes round by a few epsilons of those,
````

Before: `constexpr float guard_epsilons = 32;`

## Line 60

````cpp
/// and the guard keeps a pair that much beyond the clearance.
````

Before: `constexpr float guard_epsilons = 32;`

## Line 62

````cpp
/// Polygon vertices an agent may have, as Body allows.
````

Before: `constexpr std::size_t max_polygon_vertices = 32;`

## Line 64

````cpp
/// GJK iterations on a pair's braking trajectories, and the relative progress below which it
````

Before: `constexpr int trajectory_iterations = 48;`

## Line 65

````cpp
/// stops: the direction only sets how wide the room is, the room is measured along it exactly.
````

Before: `constexpr int trajectory_iterations = 48;`

## Line 69

````cpp
/// An agent's envelope around its center, turned by its angle: the convex hull of `points`
````

Before: `struct Local {`

## Line 70

````cpp
/// grown by `radius`.
````

Before: `struct Local {`

## Line 94

````cpp
/// The core point of `core` farthest along `direction`.
````

Before: `D2 support_point(const Local &core, D2 direction) {`

## Line 102

````cpp
/// The farthest extent of `core` along the unit `direction`.
````

Before: `double support(const Local &core, D2 direction) {`

## Line 106

````cpp
/// The stopping displacement of a body at `velocity` braking continuously at `braking`:
````

Before: `D2 stopping(Vec2 velocity, double braking) {`

## Line 107

````cpp
/// `v |v| / (2 b)`, which holds the model's.
````

Before: `D2 stopping(Vec2 velocity, double braking) {`

## Line 113

````cpp
/// How far a body braking from `speed` has come along its velocity after `j` updates of the
````

Before: `struct Profile {`

## Line 114

````cpp
/// model: `c1 j + c2 j²` over its `steps` full updates, then `stopped`, its stopping distance.
````

Before: `struct Profile {`

## Line 115

````cpp
/// A full update takes `b dt` off the speed and moves by `(s − share b dt) dt`; the last takes
````

Before: `struct Profile {`

## Line 116

````cpp
/// the rest `r` and moves by `(1 − share) r dt`.
````

Before: `struct Profile {`

## Line 129

````cpp
/// A braking profile weighted by `weight` and delayed by `shift` updates.
````

Before: `struct Term {`

## Line 135

````cpp
/// The extreme of `base + Σ terms` over the updates k ≥ `from`, and an update where it is taken.
````

Before: `struct Extreme {`

## Line 139

````cpp
/// The least, or with `greatest` the largest, value of `base + Σ terms(k)` over the integers
````

Before: `template <std::size_t count>`

## Line 140

````cpp
/// k ≥ `from`. Between the updates where a term stops, the sum is a quadratic in k: its extreme
````

Before: `template <std::size_t count>`

## Line 141

````cpp
/// lies at an end of the span or at the integers beside its vertex, so a few values decide it.
````

Before: `template <std::size_t count>`

## Line 156

````cpp
// The updates where a term stops changing, ascending.
````

Before: `std::array<double, count> stops;`

## Line 170

````cpp
// The quadratic's coefficients over the span: from the terms still braking there.
````

Before: `double a1 = 0, a2 = 0;`

## Line 189

````cpp
/// A body as the split and the bounds see it, computed once per call: its envelope, its velocity's
````

Before: `struct Prepared {`

## Line 190

````cpp
/// direction and braking profile, its braking region's sweep from its center (its stopping
````

Before: `struct Prepared {`

## Line 191

````cpp
/// displacement, or for a noncooperative body its own motion over the update and then its
````

Before: `struct Prepared {`

## Line 192

````cpp
/// stopping displacement), its rounding guard, and its guarantee_bounds().
````

Before: `struct Prepared {`

## Line 203

````cpp
/// The rounding guard of a body whose motion reaches `reach` from its center.
````

Before: `double guard(const AvoidanceAgent &agent, double reach) {`

## Line 209

````cpp
/// A body's region for the split: its envelope swept from its center `offset` (in the pair's
````

Before: `ConvexShape swept_shape(const Local &core, D2 offset, D2 sweep) {`

## Line 210

````cpp
/// frame) along `sweep`, as a ConvexShape for GJK.
````

Before: `ConvexShape swept_shape(const Local &core, D2 offset, D2 sweep) {`

## Line 224

````cpp
/// The unit direction from the first region toward the second: GJK's separating direction,
````

Before: `D2 split_direction(const ConvexShape &first, const ConvexShape &second, D2 offset) {`

## Line 225

````cpp
/// EPA's where the cores overlap, else the centers', else the x axis. Any unit direction gives
````

Before: `D2 split_direction(const ConvexShape &first, const ConvexShape &second, D2 offset) {`

## Line 226

````cpp
/// a sound split, since the split measures both regions along it exactly; GJK's gives the
````

Before: `D2 split_direction(const ConvexShape &first, const ConvexShape &second, D2 offset) {`

## Line 227

````cpp
/// widest.
````

Before: `D2 split_direction(const ConvexShape &first, const ConvexShape &second, D2 offset) {`

## Line 242

````cpp
/// The second body's center relative to the first's, in double, exact for floats.
````

Before: `D2 offset_of(const Prepared &first, const Prepared &second) {`

## Line 248

````cpp
/// A pair's split: the direction from the first body toward the second, the room each may take
````

Before: `struct Split {`

## Line 249

````cpp
/// toward the other along it, and whether the pair is within the guarantee.
````

Before: `struct Split {`

## Line 255

````cpp
/// The room a split of `gap` leaves, of which a side takes `share`: the gap beyond the clearance,
````

Before: `double room(double gap, double share, const Prepared &first, const Prepared &second, double clearance,`

## Line 256

````cpp
/// the update's dip and both guards, or none.
````

Before: `double room(double gap, double share, const Prepared &first, const Prepared &second, double clearance,`

## Line 262

````cpp
/// The split of the first body's braking region against the second's; `shared` halves the
````

Before: `Split region_split(const Prepared &first, const Prepared &second, double clearance, const StepModel &model,`

## Line 263

````cpp
/// room, else the first takes it all.
````

Before: `Split region_split(const Prepared &first, const Prepared &second, double clearance, const StepModel &model,`

## Line 276

````cpp
/// Where two cooperative bodies stand relative to each other while both brake: the second
````

Before: `struct Relative {`

## Line 277

````cpp
/// body's center less the first's after each update, `offset + d₂ F₂(k) − d₁ F₁(k)`.
````

Before: `struct Relative {`

## Line 285

````cpp
/// The extreme over the updates of the relative position along `along`.
````

Before: `Extreme along(D2 direction, bool greatest) const {`

## Line 292

````cpp
/// The point of the segment `a b` nearest the origin, and in `t` where it lies along the segment.
````

Before: `D2 nearest_on_segment(D2 a, D2 b, double &t) {`

## Line 299

````cpp
/// GJK on the support of a convex set in the plane: the point of the set nearest the origin, or
````

Before: `template <typename Support> std::optional<D2> nearest_to_origin(Support support, D2 start) {`

## Line 300

````cpp
/// nothing where the set holds the origin; in double, with `support(d)` the set's farthest point
````

Before: `template <typename Support> std::optional<D2> nearest_to_origin(Support support, D2 start) {`

## Line 301

````cpp
/// along `d` and `start` a point of it.
````

Before: `template <typename Support> std::optional<D2> nearest_to_origin(Support support, D2 start) {`

## Line 303

````cpp
// The simplex: the points of the set whose hull holds the nearest point found so far.
````

Before: `std::array<D2, 3> simplex{start, start, start};`

## Line 307

````cpp
// Reduces the simplex to the segment `p q`'s points that span its point nearest the origin.
````

Before: `const auto keep_nearest = [&](D2 p, D2 q, double &best) {`

## Line 324

````cpp
// dot(v, w) / |v| bounds the distance from below; stop once it meets |v|.
````

Before: `if (square - dot(v, w) <= trajectory_progress * square)`

## Line 332

````cpp
// A triangle: the origin inside it, or its nearest point on one of its edges.
````

Before: `const D2 a = simplex[0], b = simplex[1], c = w;`

## Line 346

````cpp
/// The split of two cooperative bodies, by their braking trajectories: the direction along which
````

Before: `Split trajectory_split(const Prepared &first, const Prepared &second, double clearance,`

## Line 347

````cpp
/// the hull of their relative positions at every update lies farthest from where their envelopes
````

Before: `Split trajectory_split(const Prepared &first, const Prepared &second, double clearance,`

## Line 348

````cpp
/// meet (GJK on that hull and the Minkowski difference of their envelopes), and the least gap
````

Before: `Split trajectory_split(const Prepared &first, const Prepared &second, double clearance,`

## Line 349

````cpp
/// along it over the updates, exact for the model. *Why the hull:* if any direction keeps every
````

Before: `Split trajectory_split(const Prepared &first, const Prepared &second, double clearance,`

## Line 350

````cpp
/// update's gap at least the clearance, GJK's does, so a pair kept apart along last update's
````

Before: `Split trajectory_split(const Prepared &first, const Prepared &second, double clearance,`

## Line 351

````cpp
/// direction is found within the guarantee again.
````

Before: `Split trajectory_split(const Prepared &first, const Prepared &second, double clearance,`

## Line 356

````cpp
// The farthest point along `d` of the hull of the relative positions, grown by the second
````

Before: `const auto farthest = [&](D2 d) {`

## Line 357

````cpp
// envelope and less the first: the set of offsets where the envelopes would meet, mirrored.
````

Before: `const auto farthest = [&](D2 d) {`

## Line 372

````cpp
/// How far a body may reach over the update, from its center: for a cooperative agent along
````

Before: `struct Reach {`

## Line 373

````cpp
/// any velocity it can reach and then its stopping distance at that speed; for a
````

Before: `struct Reach {`

## Line 374

````cpp
/// noncooperative one, its own velocity over `dt` and its stopping displacement.
````

Before: `struct Reach {`

## Line 376

````cpp
// Noncooperative: the displacement of its region's far end.
````

Before: `double radius;`

## Line 377

````cpp
// Cooperative: the radius of every center it can reach.
````

Before: `};`

## Line 388

````cpp
/// The bounds of a body with envelope `core` and reach `motion`, as guarantee_bounds() says.
````

Before: `Aabb bounds_of(const AvoidanceAgent &agent, const Local &core, const Reach &motion, double clearance,`

## Line 398

````cpp
// Half the clearance and the dip, and twice the guard: two bounds that do not meet leave the
````

Before: `const double grow = core.radius + motion.radius + (clearance + model.dip) / 2 + 2 * guard(agent, extent);`

## Line 399

````cpp
// pair apart by at least the clearance, the dip and both guards, as the split keeps them.
````

Before: `const double grow = core.radius + motion.radius + (clearance + model.dip) / 2 + 2 * guard(agent, extent);`

## Line 406

````cpp
// Rounded outward, so the float box holds the double one.
````

Before: `const auto down = [](double v) {`

## Line 421

````cpp
/// Bounds that hold guarantee_bounds() of `agent`, from the circle of its radius, which holds
````

Before: `Aabb enclosing_bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings,`

## Line 422

````cpp
/// its envelope: cheaper, as they need no sine or cosine, so a far neighbor costs little.
````

Before: `Aabb enclosing_bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings,`

## Line 444

````cpp
/// How far the caller's own float update moves an agent at `position` from `current` to `next`
````

Before: `D2 realized(Vec2 position, Vec2 current, Vec2 next, Vec2 acceleration, const StepModel &model) {`

## Line 445

````cpp
/// under `acceleration`, in double: `position + next × dt`, or World::step()'s substeps, as a
````

Before: `D2 realized(Vec2 position, Vec2 current, Vec2 next, Vec2 acceleration, const StepModel &model) {`

## Line 446

````cpp
/// free body meets them. *Why the float update and not the model's:* a pair the split holds at
````

Before: `D2 realized(Vec2 position, Vec2 current, Vec2 next, Vec2 acceleration, const StepModel &model) {`

## Line 447

````cpp
/// no room must not close by the update's rounding, which, repeated at every update, would
````

Before: `D2 realized(Vec2 position, Vec2 current, Vec2 next, Vec2 acceleration, const StepModel &model) {`

## Line 448

````cpp
/// carry it below the clearance where an agent drifts slower than its coordinates resolve.
````

Before: `D2 realized(Vec2 position, Vec2 current, Vec2 next, Vec2 acceleration, const StepModel &model) {`

## Line 455

````cpp
// namespace
````

Before: `double braking_deceleration(const AvoidanceSettings &settings) {`

## Line 470

````cpp
// Semi-implicit Euler over n substeps moves by v dt + a dt² (n + 1) / (2 n).
````

Before: `model.share = double(world_step_substeps + 1) / (2 * world_step_substeps);`

## Line 472

````cpp
// Within the update the pair's relative velocity along a direction changes by at most
````

Before: `model.dip = double(settings.max_acceleration) * dt * dt / 4;`

## Line 473

````cpp
// 2 a dt; where it turns from closing to opening, the gap dips below both ends by at
````

Before: `model.dip = double(settings.max_acceleration) * dt * dt / 4;`

## Line 474

````cpp
// most a quarter of that times dt.
````

Before: `model.dip = double(settings.max_acceleration) * dt * dt / 4;`

## Line 490

````cpp
// The agent avoids, so it reaches as a cooperative agent does, whatever its own flag says.
````

Before: `AvoidanceAgent acting = agent;`

## Line 508

````cpp
// Both sides compute the split from the body with the lower id, so they agree bit for bit.
````

Before: `const bool first = agent.id < neighbor.id;`

## Line 528

````cpp
// The lead on the braking trajectory from `current` after each update k ≥ 1: the update, then
````

Before: `const std::array terms{Term{after, along_next, 1},`

## Line 529

````cpp
// braking from `velocity`, less braking from `current` all along.
````

Before: `const std::array terms{Term{after, along_next, 1},`

## Line 539

````cpp
// The bound on the last update: the motion and the stopping distance after it, against the
````

Before: `double margin = constraint.margin;`

## Line 540

````cpp
// margin, which for a trajectory is the lead on the stopping distance from `current`.
````

Before: `double margin = constraint.margin;`

## Line 544

````cpp
// n · ((1 − share) v + share v') dt + n · v' |v'| / (2 b) <= margin, with |v'| taken as `speed`.
````

Before: `const double left = margin - (1 - model.share) * model.dt * dot(n, now);`

## Line 582

````cpp
// namespace kinetra::detail
````

Before: `namespace kinetra {`

## Line 594

````cpp
// namespace kinetra
````
