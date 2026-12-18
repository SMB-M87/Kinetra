# Comments of src/simulation/physics.cpp

Raw material, not published: the comments removed from `src/simulation/physics.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// Whether every value is finite, as std::isfinite() decides for each, without a branch per
````

Before: `template <std::size_t N> bool all_finite(const std::array<float, N> &values) {`

## Line 15

````cpp
/// value, so the compiler can test several at once. A value is finite when its magnitude bits
````

Before: `template <std::size_t N> bool all_finite(const std::array<float, N> &values) {`

## Line 16

````cpp
/// lie below those of infinity. Their difference then has its top bit set, and the bitwise and
````

Before: `template <std::size_t N> bool all_finite(const std::array<float, N> &values) {`

## Line 17

````cpp
/// of the differences has it exactly when every value is finite.
````

Before: `template <std::size_t N> bool all_finite(const std::array<float, N> &values) {`

## Line 26

````cpp
/// Float epsilons of ContactSettings' rounding guards in ToleranceMode::relative, times the
````

Before: `constexpr float coincident_epsilons = 8, clip_epsilons = 64;`

## Line 27

````cpp
/// pair's magnitude (contact_magnitude()): each the largest power of two whose guard for a pair
````

Before: `constexpr float coincident_epsilons = 8, clip_epsilons = 64;`

## Line 28

````cpp
/// of about a unit stays within the absolute default (8.4 and 84 epsilons there), so such a
````

Before: `constexpr float coincident_epsilons = 8, clip_epsilons = 64;`

## Line 29

````cpp
/// pair decides as before.
````

Before: `constexpr float coincident_epsilons = 8, clip_epsilons = 64;`

## Line 32

````cpp
/// The magnitude a contact's rounding guards are relative to: the largest coordinate of both
````

Before: `float contact_magnitude(const Body &a, const Body &b) {`

## Line 33

````cpp
/// centers and the larger bounding_radius() of the pair. Its rounding of positions and extents
````

Before: `float contact_magnitude(const Body &a, const Body &b) {`

## Line 34

````cpp
/// is a few epsilons of this.
````

Before: `float contact_magnitude(const Body &a, const Body &b) {`

## Line 40

````cpp
/// The coincident distance and clip depth of `settings` for the pair `a`, `b`.
````

Before: `float coincident_distance(const Body &a, const Body &b, const ContactSettings &settings) {`

## Line 110

````cpp
// A contained circle must exit via the nearest face. The contact normal is
````

Before: `const float dx = box.half_extents.x - std::abs(local.x);`

## Line 111

````cpp
// opposite that exit because correction moves the first body against it.
````

Before: `const float dx = box.half_extents.x - std::abs(local.x);`

## Line 122

````cpp
/// SAT gives the minimum translation axis. Clipping the incident face against the
````

Before: `std::optional<Contact> boxes(const Body &a, const Body &b, const ContactSettings &settings) {`

## Line 123

````cpp
/// reference face yields a representative contact without arbitrary corner torque.
````

Before: `std::optional<Contact> boxes(const Body &a, const Body &b, const ContactSettings &settings) {`

## Line 161

````cpp
// Clip the incident edge to the reference face's side planes.
````

Before: `for (float sign : {-1.f, 1.f}) {`

## Line 195

````cpp
// Every point turns by the same angle: one sine and cosine for all of them.
````

Before: `const Rotation turn{body.angle};`

## Line 231

````cpp
// SAT selects a reference edge; clip the incident edge to its side planes.
````

Before: `std::optional<Contact> polygon_contact(const Body &a, const Body &b, const ContactSettings &settings,`

## Line 232

````cpp
// Keep the existing representative-point contact contract (no stacking manifold).
````

Before: `std::optional<Contact> polygon_contact(const Body &a, const Body &b, const ContactSettings &settings,`

## Line 282

````cpp
// Double interpolation avoids spurious torque on centered face impacts.
````

Before: `const double fraction = pd / (pd - qd);`

## Line 326

````cpp
// Suppress low-speed bounce to reduce jitter at resting contacts.
````

Before: `const float bounce = (a.motion == Motion::controlled || b.motion == Motion::controlled ||`

## Line 348

````cpp
// namespace
````

Before: `void ValidBody::reject_motion() {`

## Line 361

````cpp
// Steering, contacts and stall detection validate every body they read, several times a
````

Before: `const std::array bounded{b.mass,        b.radius,   b.half_extents.x, b.half_extents.y,`

## Line 362

````cpp
// step. So the fields are tested together, without a branch per field: first that every
````

Before: `const std::array bounded{b.mass,        b.radius,   b.half_extents.x, b.half_extents.y,`

## Line 363

````cpp
// value is finite, then each bound as a comparison of a value with its lower limit, where
````

Before: `const std::array bounded{b.mass,        b.radius,   b.half_extents.x, b.half_extents.y,`

## Line 364

````cpp
// `-restitution < -1` is `restitution > 1`. Once every value is finite, each comparison
````

Before: `const std::array bounded{b.mass,        b.radius,   b.half_extents.x, b.half_extents.y,`

## Line 365

````cpp
// decides as it did; with a nonfinite value the body is rejected whatever they give.
````

Before: `const std::array bounded{b.mass,        b.radius,   b.half_extents.x, b.half_extents.y,`

## Line 532

````cpp
// limited() leaves a velocity under an infinite limit unchanged, so the default caps nothing.
````

Before: `return limited(velocity + acceleration * dt, speed_limit);`

## Line 539

````cpp
// As World::step() integrates a free body: forces first, then the move, in each substep.
````

Before: `const float substep = seconds / world_step_substeps;`

## Line 563

````cpp
// Double intermediates preserve grazing hits and tiny relative movements.
````

Before: `const double dx = double(end.x) - start.x, dy = double(end.y) - start.y;`

## Line 564

````cpp
// A speed threshold can discard a real hit when target and projectile co-move.
````

Before: `const double dx = double(end.x) - start.x, dy = double(end.y) - start.y;`

## Line 595

````cpp
// The circle-expanded convex hull consists of offset faces and round vertex arcs.
````

Before: `const auto points = hull(obstacle);`

## Line 596

````cpp
// Face hits must project onto the original edge; vertex circles handle corners.
````

Before: `const auto points = hull(obstacle);`

## Line 640

````cpp
// Test the box axes in its own frame, where small footprints stay representable.
````

Before: `if (std::max(from_x, to_x) <= -half_x || std::min(from_x, to_x) >= half_x ||`

## Line 649

````cpp
// The remaining separating axis is perpendicular to the segment. Projecting onto it
````

Before: `const double projection = std::abs(from_x * to_y - from_y * to_x);`

## Line 650

````cpp
// keeps the footprint in the comparison even when entry and exit times would round alike.
````

Before: `const double projection = std::abs(from_x * to_y - from_y * to_x);`

## Line 694

````cpp
/// Where a box's move against an obstacle meets the region its center may not enter.
````

Before: `struct BoxEntry {`

## Line 697

````cpp
/// The move never enters the region, touching its edge at most, or only leaves it.
````

Before: `clear,`

## Line 699

````cpp
/// The box starts inside the region on both axes; `axis` is the one it overlaps least.
````

Before: `inside,`

## Line 701

````cpp
/// The move enters the region at the share `fraction` of it, last on `axis`.
````

Before: `entering,`

## Line 703

````cpp
/// FlushExit::at_touch only: the box starts flush on both axes and approaches on both, so
````

Before: `flush_corner,`

## Line 704

````cpp
/// it comes no closer on either.
````

Before: `flush_corner,`

## Line 712

````cpp
/// The x component of `v` for axis 0, its y component otherwise.
````

Before: `float &component(Vec2 &v, int axis) {`

## Line 720

````cpp
/// Throws as clear_box_move() promises for its arguments.
````

Before: `template <std::size_t N>`

## Line 731

````cpp
/// The flush of the box moves' overloads on two centers, a rounding guard of their coordinates
````

Before: `float centers_flush(Vec2 first, Vec2 second, Vec2 extent) {`

## Line 732

````cpp
/// and the summed extent. The offset between two rounded positions is off by at most an epsilon
````

Before: `float centers_flush(Vec2 first, Vec2 second, Vec2 extent) {`

## Line 733

````cpp
/// of the larger, and the summed extent by half an epsilon of itself: 2 epsilons of the largest
````

Before: `float centers_flush(Vec2 first, Vec2 second, Vec2 extent) {`

## Line 734

````cpp
/// covers both, as i4sim's flush of twice the rounding of a position on its largest floor did.
````

Before: `float centers_flush(Vec2 first, Vec2 second, Vec2 extent) {`

## Line 742

````cpp
/// The region a box's center may not enter, per axis: the gap counts, unless the box is already
````

Before: `Vec2 box_region(Vec2 offset, Vec2 extent, float gap, float flush) {`

## Line 743

````cpp
/// closer on that axis, flush or nearly so, when it may only come no closer. A box that overlaps
````

Before: `Vec2 box_region(Vec2 offset, Vec2 extent, float gap, float flush) {`

## Line 744

````cpp
/// on one axis, as one beside the obstacle does, keeps the gap on that axis.
````

Before: `Vec2 box_region(Vec2 offset, Vec2 extent, float gap, float flush) {`

## Line 758

````cpp
/// Where `move` from `offset` meets the region `limit` of box_region(), leaving an axis on which
````

Before: `BoxEntry box_entry(Vec2 offset, Vec2 move, Vec2 extent, Vec2 limit, FlushExit flush_exit) {`

## Line 759

````cpp
/// the box starts flush as `flush_exit` says.
````

Before: `BoxEntry box_entry(Vec2 offset, Vec2 move, Vec2 extent, Vec2 limit, FlushExit flush_exit) {`

## Line 761

````cpp
// Inside on both axes, as after a contact: no entry point exists, so the box only stops
````

Before: `const bool inside_x = std::abs(offset.x) < limit.x, inside_y = std::abs(offset.y) < limit.y;`

## Line 762

````cpp
// approaching on the axis it overlaps least, the one it can leave soonest.
````

Before: `const bool inside_x = std::abs(offset.x) < limit.x, inside_y = std::abs(offset.y) < limit.y;`

## Line 768

````cpp
// Slab test of the move against the region: the share of the move before it enters, and
````

Before: `const bool at_touch = flush_exit == FlushExit::at_touch;`

## Line 769

````cpp
// the axis on which it enters last. Cutting only that axis lets the box slide along the
````

Before: `const bool at_touch = flush_exit == FlushExit::at_touch;`

## Line 770

````cpp
// other, which a cut of the whole move would stop.
````

Before: `const bool at_touch = flush_exit == FlushExit::at_touch;`

## Line 771

````cpp
//
````

Before: `const bool at_touch = flush_exit == FlushExit::at_touch;`

## Line 772

````cpp
// The box enters an axis's slab at its near edge, `half`, and leaves it at the far edge,
````

Before: `const bool at_touch = flush_exit == FlushExit::at_touch;`

## Line 773

````cpp
// `out`. They differ only on an axis the box starts flush on, a hair inside touching, where
````

Before: `const bool at_touch = flush_exit == FlushExit::at_touch;`

## Line 774

````cpp
// box_region() put the edge where the box is. With FlushExit::moving_away the box leaves that
````

Before: `const bool at_touch = flush_exit == FlushExit::at_touch;`

## Line 775

````cpp
// axis at once when it moves away, however little; with FlushExit::at_touch only at touching,
````

Before: `const bool at_touch = flush_exit == FlushExit::at_touch;`

## Line 776

````cpp
// so the boxes count as overlapping there until then, and the other axis is cut where it
````

Before: `const bool at_touch = flush_exit == FlushExit::at_touch;`

## Line 777

````cpp
// enters. Only that axis has `half` below touching, as the gap is nonnegative.
````

Before: `const bool at_touch = flush_exit == FlushExit::at_touch;`

## Line 793

````cpp
// The same quotients as a symmetric slab's, ordered by the direction of the step.
````

Before: `const float first = ((step > 0 ? -half : half) - start) / step;`

## Line 805

````cpp
// Both axes entered at once, as a box at the edge of its region on both approaches on both: a
````

Before: `if (at_touch && at_once[0] && at_once[1] && (flush[0] || flush[1])) {`

## Line 806

````cpp
// tie, which cuts y. A box flush on y then keeps x and ends overlapping on both. With
````

Before: `if (at_touch && at_once[0] && at_once[1] && (flush[0] || flush[1])) {`

## Line 807

````cpp
// FlushExit::at_touch the axis it is not flush on is cut, and both when it is flush on both.
````

Before: `if (at_touch && at_once[0] && at_once[1] && (flush[0] || flush[1])) {`

## Line 815

````cpp
// namespace
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush, FlushExit flush_exit) {`

## Line 847

````cpp
/// Whether a relative move of `step` on one axis, from `start`, stays out of the slab of half
````

Before: `bool stays_out(float start, float step, float half) {`

## Line 848

````cpp
/// width `half` over the whole move, as box_entry() decides it for that axis: it never enters, or
````

Before: `bool stays_out(float start, float step, float half) {`

## Line 849

````cpp
/// enters at a share of 1 or more. Then box_entry() finds the move clear, whatever the other axis.
````

Before: `bool stays_out(float start, float step, float half) {`

## Line 850

````cpp
/// An axis the pair starts flush on is entered at once or never, so it is cut only to a share of 0
````

Before: `bool stays_out(float start, float step, float half) {`

## Line 851

````cpp
/// and never reaches this test: under either FlushExit the far edge of a cut axis is `half`.
````

Before: `bool stays_out(float start, float step, float half) {`

## Line 857

````cpp
// namespace
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 872

````cpp
// Flush on both axes and approaching on both: the time of impact is now on both.
````

Before: `result = {{0, 0}, {0, 0}};`

## Line 876

````cpp
// Both stop approaching on the axis they overlap least: the time of impact is now.
````

Before: `if (component(offset, axis) * component(relative, axis) < 0)`

## Line 881

````cpp
// Both boxes travel the same share of their own component on the axis of entry, so the
````

Before: `const float own_a = component(move_a, axis), own_b = component(move_b, axis);`

## Line 882

````cpp
// pair stops at the region's edge there at the time of impact, and each keeps the other
````

Before: `const float own_a = component(move_a, axis), own_b = component(move_b, axis);`

## Line 883

````cpp
// component: a box sliding along the other's face keeps sliding. The difference of the
````

Before: `const float own_a = component(move_a, axis), own_b = component(move_b, axis);`

## Line 884

````cpp
// two rounded products can still enter the slab by a rounding; a lower share makes the
````

Before: `const float own_a = component(move_a, axis), own_b = component(move_b, axis);`

## Line 885

````cpp
// result clear by box_entry()'s own test, so passing it back in returns it unchanged.
````

Before: `const float own_a = component(move_a, axis), own_b = component(move_b, axis);`

## Line 888

````cpp
// A share of zero is +0: the slab test can find -0, which would turn the zero
````

Before: `float share = entry.fraction == 0 ? 0.f : entry.fraction;`

## Line 889

````cpp
// components' signs by the order of the boxes. The share is lowered by a unit in the last
````

Before: `float share = entry.fraction == 0 ? 0.f : entry.fraction;`

## Line 890

````cpp
// place, then by 2, 4 and so on: where the two components nearly cancel, their rounding
````

Before: `float share = entry.fraction == 0 ? 0.f : entry.fraction;`

## Line 891

````cpp
// is many units of their difference, and a doubling step reaches a clear share in a few
````

Before: `float share = entry.fraction == 0 ? 0.f : entry.fraction;`

## Line 892

````cpp
// steps (at most 4 in 1.8 million random cuts) and 0, which is always clear, in about 25.
````

Before: `float share = entry.fraction == 0 ? 0.f : entry.fraction;`

## Line 931

````cpp
// Hold the convex mover still and sweep the circle in relative coordinates.
````

Before: `auto hit = sweep_circle(obstacle, obstacle.position - travel, body, settings);`

## Line 1000

````cpp
// Whether bounds() gives both bodies the same box, by the fields it reads for the shape, so
````

Before: `bool same_geometry(const Body &a, const Body &b) {`

## Line 1001

````cpp
// that turning a fixed circle keeps the index. Comparing with == treats -0 and +0 as equal,
````

Before: `bool same_geometry(const Body &a, const Body &b) {`

## Line 1002

````cpp
// which changes no overlap test.
````

Before: `bool same_geometry(const Body &a, const Body &b) {`

## Line 1017

````cpp
// namespace
````

Before: `bool World::fixed_index_current() const {`

## Line 1041

````cpp
// Throws for a bad box and leaves the index invalid.
````

Before: `fixed_bodies_.resize(ids.size());`

## Line 1042

````cpp
// Assigning element by element reuses the vertex storage of the previous copies.
````

Before: `fixed_bodies_.resize(ids.size());`

## Line 1060

````cpp
// Both lists ascend in body index, so merging them gives the sorted, unique list that
````

Before: `fixed_grid_.query(area, fixed_found_);`

## Line 1061

````cpp
// one grid over all bodies would return.
````

Before: `fixed_grid_.query(area, fixed_found_);`

## Line 1081

````cpp
// Slots are numbered below `vacant`, which also bounds the number of bodies, so a body's
````

Before: `const bool reuse = !free_slots_.empty();`

## Line 1082

````cpp
// index fits Slot::index and never equals `vacant`.
````

Before: `const bool reuse = !free_slots_.empty();`

## Line 1096

````cpp
// An allocation failed: undo the appends, so the world is as it was.
````

Before: `asleep_.resize(appended);`

## Line 1111

````cpp
// The only step that can fail, an allocation, comes first, so a failure changes nothing.
````

Before: `if (reusable(handle.slot))`

## Line 1115

````cpp
// Swap-remove: the last body takes the removed body's index, so no other body moves and
````

Before: `if (removed != last) {`

## Line 1116

````cpp
// removal costs the same at every index. Its handle follows it.
````

Before: `if (removed != last) {`

## Line 1130

````cpp
// Before any change.
````

Before: `for (std::size_t i = handles_.size(); i-- > 0;) {`

## Line 1131

````cpp
// Descending, so that the stack hands out the slot of index 0 first.
````

Before: `for (std::size_t i = handles_.size(); i-- > 0;) {`

## Line 1155

````cpp
// A slot at the last generation is retired rather than reused: its next generation would
````

Before: `return slots_[slot].generation != std::numeric_limits<std::uint32_t>::max();`

## Line 1156

````cpp
// wrap to one that an old handle may still hold.
````

Before: `return slots_[slot].generation != std::numeric_limits<std::uint32_t>::max();`

## Line 1173

````cpp
// Saved before the body changes, so that thaw_sleepers() after a failed push_back puts
````

Before: `frozen_.push_back({i, b.motion, b.position, b.velocity, b.angular_velocity});`

## Line 1174

````cpp
// back exactly the bodies that changed.
````

Before: `frozen_.push_back({i, b.motion, b.position, b.velocity, b.angular_velocity});`

## Line 1176

````cpp
// As a fixed body, step() neither integrates nor moves it, reads no velocity of it and
````

Before: `b.motion = Motion::fixed;`

## Line 1177

````cpp
// gives the others a wall to meet.
````

Before: `b.motion = Motion::fixed;`

## Line 1183

````cpp
// step() writes a fixed body's position, velocity and angular velocity, if only by adding
````

Before: `for (const auto &f : frozen_) {`

## Line 1184

````cpp
// zero times its inverse mass in a contact, which can turn a component of -0 into +0; the
````

Before: `for (const auto &f : frozen_) {`

## Line 1185

````cpp
// contract is every bit as before, so those are put back with its motion.
````

Before: `for (const auto &f : frozen_) {`

## Line 1198

````cpp
// Discrete correction passes per substep: a correction can create a new contact, which only
````

Before: `constexpr int correction_passes = 6;`

## Line 1199

````cpp
// a later pass finds.
````

Before: `constexpr int correction_passes = 6;`

## Line 1201

````cpp
// Swept events per substep for each moving body (at least one body counts); the bound that
````

Before: `constexpr std::size_t events_per_moving_body = 8;`

## Line 1202

````cpp
// keeps a jammed scene from holding up the step.
````

Before: `constexpr std::size_t events_per_moving_body = 8;`

## Line 1205

````cpp
// The passes of World::step. They are free functions over the bodies and their boxes, so
````

Before: `Vec2 linear_velocity(const Body &b) {`

## Line 1206

````cpp
// that World's header declares none of them; the broad phase stays with World and reaches a
````

Before: `Vec2 linear_velocity(const Body &b) {`

## Line 1207

````cpp
// pass as two callables:
````

Before: `Vec2 linear_velocity(const Body &b) {`

## Line 1208

````cpp
//   index(box_of)                    indexes every body by box_of(body) and writes `boxes`,
````

Before: `Vec2 linear_velocity(const Body &b) {`

## Line 1209

````cpp
//   candidates(area, with_fixed, out) lists the bodies whose box overlaps `area`, in body
````

Before: `Vec2 linear_velocity(const Body &b) {`

## Line 1210

````cpp
//                                    index order, which breaks ties between equal events.
````

Before: `Vec2 linear_velocity(const Body &b) {`

## Line 1212

````cpp
// A fixed body never moves, whatever velocity the caller left in it.
````

Before: `Vec2 linear_velocity(const Body &b) {`

## Line 1217

````cpp
// Whether the swept event loop covers the body: translation sweeps assume a constant
````

Before: `bool sweep_supported(const Body &b) {`

## Line 1218

````cpp
// orientation, which holds for a circle and for anything that does not turn.
````

Before: `bool sweep_supported(const Body &b) {`

## Line 1223

````cpp
// Whether the body is a box or polygon that turns: the bodies the translation sweep leaves out.
````

Before: `bool turning(const Body &b) {`

## Line 1228

````cpp
// The box that holds the body along its travel over `seconds`. A turning body swept by its time
````

Before: `Aabb swept_bounds(const Body &b, float seconds, RotationalSweep sweep) {`

## Line 1229

````cpp
// of impact (RotationalSweep::on) may take any angle on the way, so its box is that of the circle
````

Before: `Aabb swept_bounds(const Body &b, float seconds, RotationalSweep sweep) {`

## Line 1230

````cpp
// of its bounding radius.
````

Before: `Aabb swept_bounds(const Body &b, float seconds, RotationalSweep sweep) {`

## Line 1240

````cpp
// Force integration: gravity and each body's acceleration act on the velocity for `seconds`.
````

Before: `void integrate_forces(std::span<Body> bodies, Vec2 gravity, float seconds) {`

## Line 1250

````cpp
// Moves every body along its velocity for `seconds`, without looking at contacts.
````

Before: `void advance(std::span<Body> bodies, float seconds) {`

## Line 1260

````cpp
// The sweep of a pair with a turning box or polygon over `remaining` seconds, as a fraction of it:
````

Before: `std::optional<SweepContact> rotational_hit(const Body &a, const Body &b, float remaining,`

## Line 1261

````cpp
// time_of_impact() with a quarter of the penetration slop as its touching distance, so a contact
````

Before: `std::optional<SweepContact> rotational_hit(const Body &a, const Body &b, float remaining,`

## Line 1262

````cpp
// it reports is within the slop that the correction passes leave. The contact carries no depth;
````

Before: `std::optional<SweepContact> rotational_hit(const Body &a, const Body &b, float remaining,`

## Line 1263

````cpp
// a pair that overlaps from the start is the correction passes' to push apart.
````

Before: `std::optional<SweepContact> rotational_hit(const Body &a, const Body &b, float remaining,`

## Line 1264

````cpp
//
````

Before: `std::optional<SweepContact> rotational_hit(const Body &a, const Body &b, float remaining,`

## Line 1265

````cpp
// A pair that starts within the touching distance, as after its own event, and does not close
````

Before: `std::optional<SweepContact> rotational_hit(const Body &a, const Body &b, float remaining,`

## Line 1266

````cpp
// at the contact would be passed over for the rest of the step (earliest_swept_event()), while a
````

Before: `std::optional<SweepContact> rotational_hit(const Body &a, const Body &b, float remaining,`

## Line 1267

````cpp
// turning body can still swing another corner into the other. So its sweep starts again from the
````

Before: `std::optional<SweepContact> rotational_hit(const Body &a, const Body &b, float remaining,`

## Line 1268

````cpp
// distance it has, with half of it as the touching distance: the next time it comes that close.
````

Before: `std::optional<SweepContact> rotational_hit(const Body &a, const Body &b, float remaining,`

## Line 1269

````cpp
// The gap that triggers an event halves with each such contact, until the rounding guard of
````

Before: `std::optional<SweepContact> rotational_hit(const Body &a, const Body &b, float remaining,`

## Line 1270

````cpp
// time_of_impact() stops it and the pair is left to the correction passes, as before.
````

Before: `std::optional<SweepContact> rotational_hit(const Body &a, const Body &b, float remaining,`

## Line 1289

````cpp
// A swept contact between bodies `first` < `second`, as a fraction of the remaining travel.
````

Before: `struct SweptEvent {`

## Line 1295

````cpp
// The earliest contact that two approaching bodies reach within `remaining` seconds, among
````

Before: `template <typename Candidates>`

## Line 1296

````cpp
// the pairs whose swept boxes in `boxes` overlap; none when every body can travel freely.
````

Before: `template <typename Candidates>`

## Line 1297

````cpp
// Adds the pairs it tested to `candidate_pairs`; `found` is scratch storage.
````

Before: `template <typename Candidates>`

## Line 1309

````cpp
// A fixed body skips the fixed candidates below, so it needs none.
````

Before: `candidates(boxes[i], a.motion != Motion::fixed, found);`

## Line 1323

````cpp
// Match resolve(): a spinning circle can have a tiny apparent
````

Before: `const float elapsed = remaining * hit->fraction;`

## Line 1324

````cpp
// linear approach while the actual contact point is separating.
````

Before: `const float elapsed = remaining * hit->fraction;`

## Line 1325

````cpp
// Testing a different velocity here can repeat a zero-time event
````

Before: `const float elapsed = remaining * hit->fraction;`

## Line 1326

````cpp
// that resolve() correctly leaves unchanged, starving the frame.
````

Before: `const float elapsed = remaining * hit->fraction;`

## Line 1337

````cpp
// Persistent corner contacts can alternately reintroduce tiny
````

Before: `const float resting_slop =`

## Line 1338

````cpp
// approach velocities. Let the bounded discrete passes handle
````

Before: `const float resting_slop =`

## Line 1339

````cpp
// motion within positional slop instead of chasing convergence
````

Before: `const float resting_slop =`

## Line 1340

````cpp
// through thousands of zero-time CCD events. Scale down for tiny
````

Before: `const float resting_slop =`

## Line 1341

````cpp
// shapes so the tolerance cannot swallow their full thickness.
````

Before: `const float resting_slop =`

## Line 1346

````cpp
// Stable pair order breaks ties.
````

Before: `if (closing > tolerance && (!earliest || hit->fraction < earliest->hit.fraction))`

## Line 1354

````cpp
// The swept event loop: moves all bodies along one shared timeline of `seconds`. Each event
````

Before: `template <typename Index, typename Candidates>`

## Line 1355

````cpp
// indexes the swept boxes, advances everyone to the earliest contact and resolves that
````

Before: `template <typename Index, typename Candidates>`

## Line 1356

````cpp
// pair's velocities, until the time is used up or `event_budget` events have run. Returns
````

Before: `template <typename Index, typename Candidates>`

## Line 1357

````cpp
// the time left when the budget ran out, and 0 otherwise.
````

Before: `template <typename Index, typename Candidates>`

## Line 1365

````cpp
// A fixed body's swept box is its plain box: it has no velocity.
````

Before: `index([&](const Body &b) { return swept_bounds(b, remaining, sweep); });`

## Line 1381

````cpp
// One discrete correction pass: resolves every overlap among the pairs whose boxes in
````

Before: `template <typename Candidates>`

## Line 1382

````cpp
// `boxes` overlap, in body order, each pair seeing the corrections before it (Gauss-Seidel).
````

Before: `template <typename Candidates>`

## Line 1387

````cpp
// Only movers initiate queries. Fixed bodies remain indexed, including
````

Before: `if (bodies[i].motion == Motion::fixed)`

## Line 1388

````cpp
// those inserted before a mover; moving pairs are still visited once.
````

Before: `if (bodies[i].motion == Motion::fixed)`

## Line 1389

````cpp
// Boxes stay those of the pass's start, as one rebuild per pass gave.
````

Before: `if (bodies[i].motion == Motion::fixed)`

## Line 1404

````cpp
// namespace
````

Before: `void World::step(float dt) {`

## Line 1414

````cpp
// Sleeping bodies are fixed for the step and get their state back however it ends. Before
````

Before: `struct Thaw {`

## Line 1415

````cpp
// the fixed index is checked, so that the same sleepers keep the index from step to step.
````

Before: `struct Thaw {`

## Line 1426

````cpp
// The caller may have changed a fixed body since the last step. The index itself is
````

Before: `boxes_.resize(bodies_.size());`

## Line 1427

````cpp
// rebuilt at the first pass, where a bad box throws as it would from one grid.
````

Before: `boxes_.resize(bodies_.size());`

## Line 1428

````cpp
// While the index is valid, boxes_ keeps the fixed boxes it was built from: a pass
````

Before: `boxes_.resize(bodies_.size());`

## Line 1429

````cpp
// writes only the boxes of moving bodies.
````

Before: `boxes_.resize(bodies_.size());`

## Line 1438

````cpp
// Fixed boxes are the same in every pass; only the moving bodies are indexed again.
````

Before: `auto index = [this](auto box_of) {`

## Line 1453

````cpp
// Each substep has its own force integration, swept event loop and correction passes.
````

Before: `const float substep = dt / world_step_substeps;`

## Line 1460

````cpp
// Rebuild after correction passes as correction can create new contacts.
````

Before: `for (int pass = 0; pass < correction_passes; ++pass) {`

## Line 1468

````cpp
// namespace kinetra
````
