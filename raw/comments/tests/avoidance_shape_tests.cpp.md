# Comments of tests/avoidance_shape_tests.cpp

Raw material, not published: the comments removed from `tests/avoidance_shape_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for turned rectangles and shaped mixed pairs in kinetra::avoid_collisions and
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 2

````cpp
// kinetra::first_contact (include/kinetra/simulation/avoidance.h): the axis-aligned results
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 3

````cpp
// turned with the scene, velocities that stay out of the swept envelope, a circle through a
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 4

````cpp
// corridor of turned walls, crowds of turned rectangles, the earliest contact, reciprocal ties,
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 5

````cpp
// the default that keeps mixed pairs circles, and invalid input. Every scene also runs moved far
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 6

````cpp
// from the origin, turned, and at another scale. Overlap is measured with geometry of its own
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 7

````cpp
// (a point against a turned box, separating axes), not with the code under test.
````

Before: `#include <kinetra/simulation/avoidance.h>`

## Line 27

````cpp
/// A turned box: center, half extents along its own axes, and its angle.
````

Before: `struct Box {`

## Line 34

````cpp
/// The box of a rectangular agent.
````

Before: `Box box_of(const AvoidanceAgent &agent) {`

## Line 39

````cpp
/// The distance from `point` to the turned `box`; zero inside.
````

Before: `float distance_to_box(Vec2 point, const Box &box) {`

## Line 47

````cpp
/// The largest gap between `a` and `b` along the four axes of both boxes (separating axes):
````

Before: `float box_gap(const Box &a, const Box &b) {`

## Line 48

````cpp
/// positive when they are apart, negative when they overlap, by the overlap along the axis on
````

Before: `float box_gap(const Box &a, const Box &b) {`

## Line 49

````cpp
/// which it is smallest.
````

Before: `float box_gap(const Box &a, const Box &b) {`

## Line 63

````cpp
/// The physical gap between two agents by their shapes: circles, boxes or one of each.
````

Before: `float shape_gap(const AvoidanceAgent &a, const AvoidanceAgent &b) {`

## Line 75

````cpp
/// A placement of a scene: every position is turned by `angle` about the origin, scaled and
````

Before: `struct Frame {`

## Line 76

````cpp
/// then shifted; every velocity and length is turned and scaled.
````

Before: `struct Frame {`

## Line 84

````cpp
/// `v` placed by this frame, brought back to the scene's own frame.
````

Before: `Vec2 back(Vec2 v) const { return rotated(v / scale, -angle); }`

## Line 102

````cpp
/// The placements every scene runs in: as built, moved far from the origin, turned, and at a
````

Before: `std::vector<Frame> frames() {`

## Line 103

````cpp
/// hundredth and ten times the scale.
````

Before: `std::vector<Frame> frames() {`

## Line 108

````cpp
/// The placements for long runs: as built, and turned, moved and at a hundredth and ten times
````

Before: `std::vector<Frame> few_frames() {`

## Line 109

````cpp
/// the scale at once.
````

Before: `std::vector<Frame> few_frames() {`

## Line 115

````cpp
/// A rectangular agent; its radius encloses it.
````

Before: `AvoidanceAgent rectangle(std::uint64_t id, Vec2 position, Vec2 velocity, Vec2 half, float angle,`

## Line 118

````cpp
// A little above the rectangle's own radius, so that it still encloses it once scaled.
````

Before: `return {id, position, velocity, length(half) * 1.001f, cooperative, half, angle};`

## Line 122

````cpp
/// Settings under which the envelopes, not the limits, decide.
````

Before: `AvoidanceSettings loose_limits() {`

## Line 133

````cpp
/// A seeded scene of rectangular agents, the agent first.
````

Before: `std::vector<AvoidanceAgent> random_rectangles(std::mt19937 &random, std::size_t count) {`

## Line 143

````cpp
/// Runs agents toward their goals for `ticks` ticks at 60 Hz, every cooperative agent avoiding
````

Before: `float run_to_goals(std::vector<AvoidanceAgent> &agents, std::span<const Vec2> goals,`

## Line 144

````cpp
/// one shared snapshot per tick, and returns the smallest shape gap between any two agents.
````

Before: `float run_to_goals(std::vector<AvoidanceAgent> &agents, std::span<const Vec2> goals,`

## Line 172

````cpp
/// A circle of radius 0.3 before a corridor 1 wide between two walls 8 long, turned by 0.5 rad,
````

Before: `struct Corridor {`

## Line 173

````cpp
/// with its goal 2 past the corridor's middle, inside the circles that enclose the walls. The
````

Before: `struct Corridor {`

## Line 174

````cpp
/// walls are fixed: noncooperative and at rest.
````

Before: `struct Corridor {`

## Line 194

````cpp
/// Settings for the corridor and the crowds.
````

Before: `AvoidanceSettings walking_limits(MixedPairs mixed_pairs) {`

## Line 204

````cpp
/// How the rectangles of a ring turn: all by one angle, or each by its own, so that pairs meet
````

Before: `enum class Turn { alike, apart };`

## Line 205

````cpp
/// as octagons.
````

Before: `enum class Turn { alike, apart };`

## Line 208

````cpp
/// `count` rectangles on a ring of radius 6 head for the opposite points in every long-run
````

Before: `void check_turned_ring(int count, Turn turn) {`

## Line 209

````cpp
/// frame; none overlaps another, and each stops at its goal.
````

Before: `void check_turned_ring(int count, Turn turn) {`

## Line 231

````cpp
// namespace
````

Before: `TEST_CASE("turned rectangles avoid as the axis-aligned rectangles turned with them") {`

## Line 234

````cpp
// Rectangles that all turn by the same angle meet as turned boxes on the shape path; the
````

Before: `std::mt19937 random(11);`

## Line 235

````cpp
// same scene unturned meets on the axis-aligned path. Their planes are the same turned, so
````

Before: `std::mt19937 random(11);`

## Line 236

````cpp
// their velocities agree once turned back, for seeded scenes of one to five neighbors,
````

Before: `std::mt19937 random(11);`

## Line 237

````cpp
// overlapping or not. Where no velocity is feasible, the bounded relaxation may pick any of
````

Before: `std::mt19937 random(11);`

## Line 238

````cpp
// a set of equally good velocities between parallel planes, so only feasibility is compared.
````

Before: `std::mt19937 random(11);`

## Line 270

````cpp
// The scenes reach the branches that matter: infeasible sets and overlapping pairs.
````

Before: `CHECK(compared > 300);`

## Line 277

````cpp
// A long wall turned by 0.4 rad, its center 2 to the side of the circle's path: as a circle
````

Before: `const AvoidanceAgent wall = rectangle(1, {4, 2}, {}, {3, 0.2f}, 0.4f, false);`

## Line 278

````cpp
// of the wall's radius (about 3) the path is blocked, as the wall itself it is free.
````

Before: `const AvoidanceAgent wall = rectangle(1, {4, 2}, {}, {3, 0.2f}, 0.4f, false);`

## Line 284

````cpp
// By default the wall is the circle that encloses it, bit for bit as an unshaped circle.
````

Before: `AvoidanceAgent round = wall;`

## Line 298

````cpp
// A fixed square of half size 1 turned by 0.3 rad and a circle of radius 0.5 on the
````

Before: `const float turn = 0.3f;`

## Line 299

````cpp
// diagonal of one corner, with 0.05 clearance: the envelope's corner is rounded by 0.55.
````

Before: `const float turn = 0.3f;`

## Line 300

````cpp
// Overlapping 0.3 from the corner, the circle escapes along the diagonal by the overlap
````

Before: `const float turn = 0.3f;`

## Line 301

````cpp
// within one update. 1 from the corner and heading for it 0.1 units/s faster than reaches
````

Before: `const float turn = 0.3f;`

## Line 302

````cpp
// the envelope within the horizon, it turns 0.1 units/s outward along the same diagonal.
````

Before: `const float turn = 0.3f;`

## Line 316

````cpp
// (1 - 0.55) / 2 units/s reaches the envelope at the end of the horizon.
````

Before: `const Vec2 toward = diagonal * -((1 - 0.55f) / 2 + 0.1f);`

## Line 328

````cpp
// A circle or a turned rectangle against a fixed, turned box: whenever the result is
````

Before: `std::mt19937 random(5);`

## Line 329

````cpp
// feasible, moving at it for the horizon keeps the clearance to the box, measured by
````

Before: `std::mt19937 random(5);`

## Line 330

````cpp
// sampling the path with geometry of its own. Seeded scenes in every frame.
````

Before: `std::mt19937 random(5);`

## Line 363

````cpp
// Two boxes keep half the clearance on every side of each, a circle the clearance.
````

Before: `const float needed = box_agent ? 0.f : limits.clearance;`

## Line 364

````cpp
// The separating-axis gap of two boxes can be below their distance; it is exact
````

Before: `const float needed = box_agent ? 0.f : limits.clearance;`

## Line 365

````cpp
// where a face meets a corner, which is where the envelope is tight.
````

Before: `const float needed = box_agent ? 0.f : limits.clearance;`

## Line 374

````cpp
// The corridor is 1 wide and the circle 0.6 across: with the walls as their shapes it walks
````

Before: `for (const auto &frame : frames()) {`

## Line 375

````cpp
// through without touching them and stops at its goal; with the walls as their enclosing
````

Before: `for (const auto &frame : frames()) {`

## Line 376

````cpp
// circles it stays outside.
````

Before: `for (const auto &frame : frames()) {`

## Line 409

````cpp
// A circle of radius 0.3 moving right at 2 units/s toward a box turned a quarter turn
````

Before: `for (const auto &frame : frames()) {`

## Line 410

````cpp
// minus nothing: the box 2 long and 0.4 wide stands upright, so its face is 0.2 from its
````

Before: `for (const auto &frame : frames()) {`

## Line 411

````cpp
// center, and the circle meets it at (3 - 0.2 - 0.3 - 0.1) / 2 s. As circles they meet
````

Before: `for (const auto &frame : frames()) {`

## Line 412

````cpp
// sooner, at the box's radius. Two boxes turned apart meet where their corners touch.
````

Before: `for (const auto &frame : frames()) {`

## Line 430

````cpp
// A unit square turned by 45 degrees reaches 0.7071 along x; an axis-aligned one 0.5;
````

Before: `const auto diamond = frame.agent(rectangle(0, {}, {2, 0}, {0.5f, 0.5f}, pi / 4));`

## Line 431

````cpp
// half the clearance grows each, so its corner meets the face at
````

Before: `const auto diamond = frame.agent(rectangle(0, {}, {2, 0}, {0.5f, 0.5f}, pi / 4));`

## Line 432

````cpp
// (3 - 0.7071 - 0.05 * 1.4142 - 0.5 - 0.05) / 2 s.
````

Before: `const auto diamond = frame.agent(rectangle(0, {}, {2, 0}, {0.5f, 0.5f}, pi / 4));`

## Line 438

````cpp
// Beside the path, the corner passes by.
````

Before: `const auto aside = frame.agent(rectangle(1, {3, 1.35f}, {}, {0.5f, 0.5f}, 0));`

## Line 445

````cpp
// Against sampled times: before the reported time the shapes keep their clearance, just
````

Before: `std::mt19937 random(23);`

## Line 446

````cpp
// after it they do not. Seeded circles and turned rectangles moving against turned boxes.
````

Before: `std::mt19937 random(23);`

## Line 485

````cpp
// Two equal boxes turned alike at the same center, and two turned apart: the ID-based tie
````

Before: `for (const float other_angle : {0.3f, 1.1f}) {`

## Line 486

````cpp
// gives each a different escape, which cooperation then halves.
````

Before: `for (const float other_angle : {0.3f, 1.1f}) {`

## Line 506

````cpp
// A circle ignores its angle, which must still be finite.
````

Before: `auto circle = agent;`
