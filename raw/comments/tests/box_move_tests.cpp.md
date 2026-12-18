# Comments of tests/box_move_tests.cpp

Raw material, not published: the comments removed from `tests/box_move_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for the moves of axis-aligned boxes in include/kinetra/simulation/physics.h:
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 2

````cpp
// clear_box_move(), the part of a move that keeps a gap to an obstacle; box_pair_time_of_impact(),
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 3

````cpp
// the moves of two boxes cut at their time of impact; box_body(), a box Body
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 4

````cpp
// over an Aabb or at a position, and circle_body(); and swept_path_overlaps(), a box swept along
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 5

````cpp
// a polyline. Every case runs at two world scales, the second away from the origin. The constructed scenes
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 6

````cpp
// use dyadic values, which both frames hold exactly, so a tie or an edge stays one in the second frame.
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 25

````cpp
/// A world frame: `origin` is where the scene's (0, 0) lies, `scale` world units per scene unit.
````

Before: `struct Frame {`

## Line 34

````cpp
/// Where the obstacle of the clear_box_move() scenes stands, in scene units.
````

Before: `constexpr Vec2 obstacle{3, -2};`

## Line 36

````cpp
/// The scenes' combined half extents, gap and flush tolerance, in scene units: the box's center
````

Before: `constexpr Vec2 extent{2, 1};`

## Line 37

````cpp
/// may not come within 2.125 of the obstacle's on x, nor within 1.125 on y.
````

Before: `constexpr Vec2 extent{2, 1};`

## Line 41

````cpp
/// clear_box_move() for a box whose center lies at `offset` from the obstacle's, in scene units,
````

Before: `Vec2 clear_move_in(const Frame &frame, Vec2 offset, Vec2 move, float scene_flush = flush,`

## Line 42

````cpp
/// in world units of `frame`.
````

Before: `Vec2 clear_move_in(const Frame &frame, Vec2 offset, Vec2 move, float scene_flush = flush,`

## Line 49

````cpp
/// The x component of `v` for axis 0, its y component otherwise.
````

Before: `float &component(Vec2 &v, int axis) {`

## Line 54

````cpp
/// A random scene for the FlushExit cases: a box's center at `offset` from an obstacle's, the
````

Before: `struct FlushScene {`

## Line 55

````cpp
/// summed half extents, the gap and two moves, in scene units. Half the scenes start flush on one
````

Before: `struct FlushScene {`

## Line 56

````cpp
/// axis, up to the flush tolerance inside touching, and move on it by up to twice the tolerance:
````

Before: `struct FlushScene {`

## Line 57

````cpp
/// the scenes where FlushExit::moving_away leaves that axis before the box is out of the obstacle.
````

Before: `struct FlushScene {`

## Line 83

````cpp
/// Whether a box at `offset` from an obstacle overlaps it on both axes, deeper than `depth` on one of
````

Before: `bool overlaps_beyond(Vec2 offset, Vec2 combined, float depth) {`

## Line 84

````cpp
/// them at least, for `combined` the summed half extents: what FlushExit::at_touch never ends in.
````

Before: `bool overlaps_beyond(Vec2 offset, Vec2 combined, float depth) {`

## Line 90

````cpp
/// Whether the move from `from` to `to` of a point at a box's center passes, on the way, through a
````

Before: `bool sweeps_beyond(Vec2 from, Vec2 to, Vec2 combined, float depth, float rounding) {`

## Line 91

````cpp
/// place where the box overlaps the obstacle on both axes deeper than `depth` on one of them, up to
````

Before: `bool sweeps_beyond(Vec2 from, Vec2 to, Vec2 combined, float depth, float rounding) {`

## Line 92

````cpp
/// `rounding`: the swept test against the two regions of such places.
````

Before: `bool sweeps_beyond(Vec2 from, Vec2 to, Vec2 combined, float depth, float rounding) {`

## Line 100

````cpp
/// Checks a result in world units of `frame` against `expected` in scene units.
````

Before: `void check_near(const Frame &frame, Vec2 found, Vec2 expected) {`

## Line 111

````cpp
/// A box obstacle at scene `center` with scene half extents `half`, in `frame`.
````

Before: `Body box_in(const Frame &frame, Vec2 center, Vec2 half) {`

## Line 120

````cpp
/// swept_path_overlaps() for a box of scene half extents {0.5, 0.5} from scene `from` along
````

Before: `bool path_overlaps(const Frame &frame, Vec2 from, std::vector<Vec2> path) {`

## Line 121

````cpp
/// scene `path`, against a box of half extents {1, 1} at the scene origin, in `frame`.
````

Before: `bool path_overlaps(const Frame &frame, Vec2 from, std::vector<Vec2> path) {`

## Line 128

````cpp
// namespace
````

Before: `TEST_CASE("a clear box move keeps a move that never comes within the gap") {`

## Line 133

````cpp
// Short of the gap, beside the obstacle on y, past its corner, to the gap's edge, and
````

Before: `const std::array<std::array<Vec2, 2>, 5> kept{{{Vec2{-5, 0}, Vec2{2, 0}},`

## Line 134

````cpp
// through the corner of the gap, which it touches at a share of 0.5 on both axes.
````

Before: `const std::array<std::array<Vec2, 2>, 5> kept{{{Vec2{-5, 0}, Vec2{2, 0}},`

## Line 156

````cpp
// To the gap and through the obstacle: both stop 2.125 from it.
````

Before: `check_near(frame, clear_move_in(frame, {-5, 0}, {4, 0}), {2.875f, 0});`

## Line 166

````cpp
// Enters the gap on y at a share of 0.375 and on x at 0.4375: x is cut, y kept.
````

Before: `check_near(frame, clear_move_in(frame, {-3, -1.5f}, {2, 1}), {0.875f, 1});`

## Line 168

````cpp
// Enters on x at 0.4375 and on y at 0.75: y is cut, x kept.
````

Before: `check_near(frame, clear_move_in(frame, {-3, -3}, {2, 2.5f}), {2, 1.875f});`

## Line 176

````cpp
// Both axes enter at a share of exactly 0.5.
````

Before: `const auto found = clear_move_in(frame, {-3.125f, -2.125f}, {2, 2});`

## Line 186

````cpp
// Straight below the obstacle, its x range inside the obstacle's: it stops at the gap on y.
````

Before: `check_near(frame, clear_move_in(frame, {0, -3}, {0, 2.5f}), {0, 1.875f});`

## Line 195

````cpp
// 2.0625 from the obstacle on x, within the gap: no closer on x, ...
````

Before: `check_near(frame, clear_move_in(frame, {-2.0625f, 0.5f}, {1, 0.5f}), {0, 0.5f});`

## Line 197

````cpp
// ... but a move away on x while it closes in on y is not cut: on x it leaves the region
````

Before: `check_near(frame, clear_move_in(frame, {-2.0625f, 1.5f}, {-0.125f, -1}), {-0.125f, -1});`

## Line 198

````cpp
// at once. With the full gap on x, it would leave at a share of 0.5 and y would be cut at
````

Before: `check_near(frame, clear_move_in(frame, {-2.0625f, 1.5f}, {-0.125f, -1}), {-0.125f, -1});`

## Line 199

````cpp
// 0.375, where it enters.
````

Before: `check_near(frame, clear_move_in(frame, {-2.0625f, 1.5f}, {-0.125f, -1}), {-0.125f, -1});`

## Line 207

````cpp
// A hair inside on x, by half the flush tolerance and by all of it, beside the obstacle on
````

Before: `for (const float depth : {flush / 2, flush}) {`

## Line 208

````cpp
// y: it slides away on x while closing in on y, as a flush box does.
````

Before: `for (const float depth : {flush / 2, flush}) {`

## Line 212

````cpp
// Toward the obstacle on x it stops.
````

Before: `check_near(frame, clear_move_in(frame, {-(2 - depth), 0.5f}, {1, 0.5f}), {0, 0.5f});`

## Line 215

````cpp
// Deeper than the tolerance, or with no tolerance, the gap counts on x and y is cut.
````

Before: `check_near(frame, clear_move_in(frame, {-(2 - 2 * flush), 1.5f}, {-0.125f, -1}), {-0.125f, -0.375f});`

## Line 225

````cpp
// Overlapping 0.5 on x and 0.75 on y: x is cut when it approaches, kept when it leaves.
````

Before: `check_near(frame, clear_move_in(frame, {-1.5f, 0.25f}, {1, 1}), {0, 1});`

## Line 228

````cpp
// Overlapping 1.5 on x and 0.25 on y: y is cut when it approaches.
````

Before: `check_near(frame, clear_move_in(frame, {-0.5f, 0.75f}, {1, -1}), {1, 0});`

## Line 231

````cpp
// Overlapping 0.5 on both: x is cut.
````

Before: `const auto tie = clear_move_in(frame, {-1.5f, 0.5f}, {1, -1});`

## Line 247

````cpp
// The region the contract keeps the box out of: the gap on each axis, or where the box is
````

Before: `auto limit = [&](float distance, float touch) {`

## Line 248

````cpp
// closer already but no deeper than the flush tolerance, as close as it is.
````

Before: `auto limit = [&](float distance, float touch) {`

## Line 261

````cpp
// Each component is the move's or a share of it.
````

Before: `CHECK(found.x * wanted.x >= 0);`

## Line 266

````cpp
// The cut move does not cross the gap, up to rounding.
````

Before: `const float rounding = 0.0001f * frame.scale;`

## Line 275

````cpp
// Kinetra-Lab#244, step 8: a box 0.0498 mm from a neighbor on x, within the gap, and 0.00098 mm
````

Before: `TEST_CASE("a clear box move that leaves a flush axis by less than its depth cuts the other at touch") {`

## Line 276

````cpp
// inside touching on y, within the flush, moves 0.6 mm toward it on x and away on y by 0.00034 mm,
````

Before: `TEST_CASE("a clear box move that leaves a flush axis by less than its depth cuts the other at touch") {`

## Line 277

````cpp
// less than its depth. With FlushExit::moving_away y counts as left at once and x is not cut: the
````

Before: `TEST_CASE("a clear box move that leaves a flush axis by less than its depth cuts the other at touch") {`

## Line 278

````cpp
// boxes end overlapping 0.55 mm on x and 0.00064 mm on y, a contact. With FlushExit::at_touch they
````

Before: `TEST_CASE("a clear box move that leaves a flush axis by less than its depth cuts the other at touch") {`

## Line 279

````cpp
// still overlap on y at the end, so x is cut, here to 0, as the box is within the gap on x already.
````

Before: `TEST_CASE("a clear box move that leaves a flush axis by less than its depth cuts the other at touch") {`

## Line 291

````cpp
// The pair's time of impact likewise, the second box at rest or taking half the closing on x.
````

Before: `const BoxPairMoves alone{move, {0, 0}}, halves{{0.300000012f, move.y}, {-0.300000012f, 0}};`

## Line 302

````cpp
// The overload on two centers, with a flush of its own: at these coordinates 2 epsilons of
````

Before: `CHECK(box_pair_time_of_impact(offset, {0, 0}, a, b, combined, lab_gap, FlushExit::at_touch) == pair);`

## Line 303

````cpp
// 138.5, 0.000033 mm, so y is not flush there, overlaps, and x is cut either way.
````

Before: `CHECK(box_pair_time_of_impact(offset, {0, 0}, a, b, combined, lab_gap, FlushExit::at_touch) == pair);`

## Line 311

````cpp
// 1/128 inside touching on y, within the flush; x enters its gap at a share of 0.375.
````

Before: `const Vec2 offset{-2.5f, 1 - 1.f / 128};`

## Line 317

````cpp
// Out to touching on y at a share of 0.125, before x enters: kept either way.
````

Before: `for (const auto &found : {both({1, 1.f / 16}).first, both({1, 1.f / 16}).second})`

## Line 320

````cpp
// Out to touching at 0.5, after x enters, out by a quarter of the depth only, or standing
````

Before: `for (const float y : {1.f / 64, 1.f / 512, 0.f}) {`

## Line 321

````cpp
// on y: x is cut where it enters, at 0.375. Moving away on y the default does not cut.
````

Before: `for (const float y : {1.f / 64, 1.f / 512, 0.f}) {`

## Line 328

````cpp
// Toward the obstacle on y it enters y at once and x last: x is cut either way.
````

Before: `const auto [by_default, at_touch] = both({1, -1.f / 16});`

## Line 332

````cpp
// Within the gap on x and flush on y, approaching on both: both enter at once, a tie,
````

Before: `check_near(frame, clear_move_in(frame, {-2.0625f, 1 - 1.f / 128}, {1, -1.f / 16}), {1, 0});`

## Line 333

````cpp
// which by default cuts y and lets x run into the obstacle. At touch x is cut.
````

Before: `check_near(frame, clear_move_in(frame, {-2.0625f, 1 - 1.f / 128}, {1, -1.f / 16}), {1, 0});`

## Line 339

````cpp
// Flush on both and approaching on both: at touch it comes no closer on either.
````

Before: `const Vec2 corner{-(2 - 1.f / 128), 1 - 1.f / 128};`

## Line 348

````cpp
// Sliding along y from a flush x, the obstacle beside it on y: kept, as by default.
````

Before: `check_near(frame, clear_move_in(frame, {-(2 - 1.f / 128), 0.5f}, {0, 1}, flush, FlushExit::at_touch),`

## Line 364

````cpp
// A start inside the region on both axes, or overlapping deeper than flush, is a contact.
````

Before: `if ((std::abs(offset.x) < keep.x && std::abs(offset.y) < keep.y) ||`

## Line 384

````cpp
// Never overlapping on both axes deeper than flush on one, at the end or on the way.
````

Before: `CHECK_FALSE(sweeps_beyond(start, start + found, scaled_extent, scaled_flush, rounding));`

## Line 390

````cpp
// The default ends in such an overlap in many of these scenes: the run exercises the case.
````

Before: `CHECK(caught > 100);`

## Line 394

````cpp
// The overload on both centers derives its flush from them: 2 float epsilons of the largest
````

Before: `TEST_CASE("a clear box move between two centers takes the rounding of their coordinates as flush") {`

## Line 395

````cpp
// coordinate, here of 131072 millimetres, 1/32. A box a rounding or two inside touching there
````

Before: `TEST_CASE("a clear box move between two centers takes the rounding of their coordinates as flush") {`

## Line 396

````cpp
// slides along as flush; four roundings inside, the gap counts, as with no flush at all.
````

Before: `TEST_CASE("a clear box move between two centers takes the rounding of their coordinates as flush") {`

## Line 410

````cpp
// At the origin the same pair has a flush of about a ten-thousandth and the gap counts.
````

Before: `CHECK(clear_box_move(Vec2{-(far_extent.x - rounding), 384}, {}, move, far_extent, far_gap) ==`

## Line 440

````cpp
// Zero is no negative: a point against a point, without gap or tolerance.
````

Before: `const auto zero = clear_box_move(offset, move, {0, 0}, 0, 0);`

## Line 446

````cpp
// box_pair_time_of_impact(): two boxes that both move, in the scenes of clear_box_move() above;
````

Before: `namespace {`

## Line 447

````cpp
// the first box's center lies at `offset` from the second's, in scene units.
````

Before: `namespace {`

## Line 450

````cpp
/// box_pair_time_of_impact() in world units of `frame`, for scene moves.
````

Before: `BoxPairMoves pair_in(const Frame &frame, Vec2 offset, Vec2 move_a, Vec2 move_b) {`

## Line 457

````cpp
/// Checks that both moves have the bits of `a` and `b` in scene units scaled to `frame`.
````

Before: `void check_kept(const Frame &frame, const BoxPairMoves &found, Vec2 a, Vec2 b) {`

## Line 465

````cpp
/// Checks that the pair's relative move from `offset` ends on the region's edge on x, the
````

Before: `void check_at_gap_on_x(const Frame &frame, Vec2 offset, const BoxPairMoves &found) {`

## Line 466

````cpp
/// first box's center 2.125 scene units left of the second's.
````

Before: `void check_at_gap_on_x(const Frame &frame, Vec2 offset, const BoxPairMoves &found) {`

## Line 471

````cpp
// namespace
````

Before: `TEST_CASE("a box pair's time of impact keeps moves that never come within the gap") {`

## Line 476

````cpp
// Short of the gap, both moving; past the corner; and a convoy at the same velocity,
````

Before: `check_kept(frame, pair_in(frame, {-5, 0}, {1, 0}, {-1, 0}), {1, 0}, {-1, 0});`

## Line 477

````cpp
// closer than the gap would allow a closing pair.
````

Before: `check_kept(frame, pair_in(frame, {-5, 0}, {1, 0}, {-1, 0}), {1, 0}, {-1, 0});`

## Line 481

````cpp
// Both moving apart, from the edge of the gap.
````

Before: `check_kept(frame, pair_in(frame, {-2.125f, 0}, {-1, 0}, {1, 0}), {-1, 0}, {1, 0});`

## Line 489

````cpp
// Closing at 4 from 5 apart: they meet the gap at a share of 2.875 / 4 of their moves.
````

Before: `const auto equal = pair_in(frame, {-5, 0}, {2, 0}, {-2, 0});`

## Line 494

````cpp
// Unequal speeds and moves through each other: the same share of each.
````

Before: `const auto unequal = pair_in(frame, {-5, 0}, {6, 0}, {-4, 0});`

## Line 499

````cpp
// A faster box behind a slower one: both stop at the shared time of impact, 2.875 / 3,
````

Before: `const auto chase = pair_in(frame, {-5, 0}, {4, 0}, {1, 0});`

## Line 500

````cpp
// as D6 of Kinetra-Lab's numerical foundation settles.
````

Before: `const auto chase = pair_in(frame, {-5, 0}, {4, 0}, {1, 0});`

## Line 511

````cpp
// The relative move (2, 2.5) of clear_box_move()'s corner case enters on x at 0.4375
````

Before: `const auto found = pair_in(frame, {-3, -3}, {1, 1.5f}, {-1, -1});`

## Line 512

````cpp
// and on y at 0.75: both y components are cut to 0.75 of their own, both x kept, and
````

Before: `const auto found = pair_in(frame, {-3, -3}, {1, 1.5f}, {-1, -1});`

## Line 513

````cpp
// the boxes pass beside each other on y's edge.
````

Before: `const auto found = pair_in(frame, {-3, -3}, {1, 1.5f}, {-1, -1});`

## Line 519

````cpp
// The same relative move with the second box at rest is clear_box_move()'s.
````

Before: `const auto fixed = pair_in(frame, {-3, -3}, {2, 2.5f}, {0, 0});`

## Line 529

````cpp
// At the gap's edge on x, side by side on y, each pressing toward the other on x while
````

Before: `for (const float x : {-2.125f, -2.0625f, 2.125f}) {`

## Line 530

````cpp
// passing on y: x stops for both, y is kept bit for bit. A cut of the whole move, as
````

Before: `for (const float x : {-2.125f, -2.0625f, 2.125f}) {`

## Line 531

````cpp
// the prototype of Kinetra-Lab#397 made, would stop both.
````

Before: `for (const float x : {-2.125f, -2.0625f, 2.125f}) {`

## Line 541

````cpp
// Only sliding, nothing toward the other: kept bit for bit.
````

Before: `check_kept(frame, pair_in(frame, {-2.125f, 0.5f}, {0, 1}, {0, -1}), {0, 1}, {0, -1});`

## Line 550

````cpp
// Overlapping 0.5 on x and 0.75 on y: both x components become zero when the pair
````

Before: `const auto closing = pair_in(frame, {-1.5f, 0.25f}, {1, 1}, {-0.5f, 0});`

## Line 551

````cpp
// approaches on x, and nothing is cut when it separates.
````

Before: `const auto closing = pair_in(frame, {-1.5f, 0.25f}, {1, 1}, {-0.5f, 0});`

## Line 559

````cpp
// The contract over many scenes, as clear_box_move()'s seeded run checks it, with both boxes
````

Before: `TEST_CASE("a box pair's time of impact keeps the pair out of the region it started outside of") {`

## Line 560

````cpp
// moving: shares on one axis at most, no entry into the region, a fixed point, order-free.
````

Before: `TEST_CASE("a box pair's time of impact keeps the pair out of the region it started outside of") {`

## Line 585

````cpp
// Each component is the box's own or a share of it, on one axis at most, the same
````

Before: `for (const auto &[own, kept] : {std::pair{a, found.a}, std::pair{b, found.b}}) {`

## Line 586

````cpp
// share for both boxes.
````

Before: `for (const auto &[own, kept] : {std::pair{a, found.a}, std::pair{b, found.b}}) {`

## Line 602

````cpp
// The relative move does not cross the gap, up to rounding.
````

Before: `const float rounding = 0.0001f * frame.scale;`

## Line 607

````cpp
// A fixed point: the result passed back in comes back bit for bit.
````

Before: `const auto again =`

## Line 614

````cpp
// Order-free: the boxes swapped give the moves swapped, bit for bit.
````

Before: `const auto swapped =`

## Line 621

````cpp
// With the second box at rest, the first box's move is clear_box_move()'s, up to the
````

Before: `const auto fixed =`

## Line 622

````cpp
// units in the last place the fixed point may lower its share by.
````

Before: `const auto fixed =`

## Line 631

````cpp
// The run must exercise the cut, not only clear moves.
````

Before: `CHECK(cut > 500);`

## Line 667

````cpp
// One axis cut at most, or both stopped, from flush on both.
````

Before: `const bool x_cut = found.a.x != a.x || found.b.x != b.x,`

## Line 681

````cpp
// Still a fixed point and order-free.
````

Before: `const auto again = at_touch(start, found.a, found.b);`

## Line 697

````cpp
// Two boxes 20 mm apart close head-on at 400 mm/s each while the first also slides up at
````

Before: `TEST_CASE("a box pair's time of impact stops a closing pair at the gap at any step and keeps its slide") {`

## Line 698

````cpp
// 100 mm/s, stepped at 200 and at 1600 steps per second, each step cut by the pair's time of
````

Before: `TEST_CASE("a box pair's time of impact stops a closing pair at the gap at any step and keeps its slide") {`

## Line 699

````cpp
// impact on the overload with two centers. Both runs stop the pair at the gap on x and keep the
````

Before: `TEST_CASE("a box pair's time of impact stops a closing pair at the gap at any step and keeps its slide") {`

## Line 700

````cpp
// slide on y, so they end in the same place up to rounding: the cut does not depend on the step.
````

Before: `TEST_CASE("a box pair's time of impact stops a closing pair at the gap at any step and keeps its slide") {`

## Line 716

````cpp
// Never closer than the gap on x while the boxes overlap on y.
````

Before: `CHECK(b.x - a.x >= 10 + pair_gap - 0.01f);`

## Line 727

````cpp
// At the gap, symmetric about the start's middle, and slid up 4 mm.
````

Before: `CHECK(std::abs(ends[1][1].x - ends[1][0].x - (10 + pair_gap)) <= 0.01f);`

## Line 738

````cpp
// A rounding inside touching on x, beside the other on y, closing on y: slides along as flush.
````

Before: `const Vec2 center_a = far_b + Vec2{-(far_extent.x - rounding), 384};`

## Line 744

````cpp
// With no flush the gap counts on x, and y is cut where the pair enters it, at 0.375.
````

Before: `const auto strict = box_pair_time_of_impact(center_a - far_b, move_a, move_b, far_extent, far_gap, 0);`

## Line 796

````cpp
// Inside the area overlaps it; against an edge is clear.
````

Before: `const Vec2 small = Vec2{0.25f, 0.25f} * frame.scale;`

## Line 816

````cpp
// Every other field keeps the default of a Body.
````

Before: `const Body defaults;`

## Line 826

````cpp
// The box over the same area, as box_body(area) makes it.
````

Before: `const auto wall = box_body(position, half, Motion::fixed);`

## Line 853

````cpp
// A fixed circle stops a dynamic one that runs into it, as a pillar does.
````

Before: `const auto pillar = circle_body(position, radius, Motion::fixed);`

## Line 876

````cpp
// The least dimension validate() accepts.
````

Before: `CHECK_NOTHROW(box_body({0, 0}, {0.0001f, 0.0001f}, Motion::fixed));`

## Line 884

````cpp
// Around the box: the path's bounds cover it, no leg does.
````

Before: `CHECK_FALSE(path_overlaps(frame, {-4, 3}, {{4, 3}, {4, -3}, {-4, -3}}));`

## Line 886

````cpp
// Through it on the first leg, from `from` to the first point.
````

Before: `CHECK(path_overlaps(frame, {-4, 0}, {{4, 0}, {4, 4}}));`

## Line 888

````cpp
// Through it on the second leg only; `from` and the second point alone pass it.
````

Before: `CHECK(path_overlaps(frame, {-4, 4}, {{-4, -4}, {0, 4}}));`

## Line 890

````cpp
// Along its edge, touching: clear.
````

Before: `CHECK_FALSE(path_overlaps(frame, {-4, 1.5f}, {{4, 1.5f}, {4, -1.5f}}));`

## Line 892

````cpp
// A point inside it as a leg of no length.
````

Before: `CHECK(path_overlaps(frame, {0.5f, 0.5f}, {{0.5f, 0.5f}}));`
