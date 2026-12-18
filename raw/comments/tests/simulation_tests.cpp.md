# Comments of tests/simulation_tests.cpp

Raw material, not published: the comments removed from `tests/simulation_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for the core simulation: collision geometry, world stepping and contact
````

Before: `#include <kinetra/simulation/clock.h>`

## Line 2

````cpp
// response (physics.h), spatial and collision grids, steering, the clocks and camera, seeded
````

Before: `#include <kinetra/simulation/clock.h>`

## Line 3

````cpp
// uniform values, invalid input, and a 400-body stability run.
````

Before: `#include <kinetra/simulation/clock.h>`

## Line 31

````cpp
/// Whether `actual` lies within `tolerance` of `expected`, inclusive.
````

Before: `bool near(float actual, float expected, float tolerance = 0.001f) {`

## Line 36

````cpp
/// Circle at `p` with `radius`.
````

Before: `Body circle(Vec2 p, float radius = 0.5f) {`

## Line 44

````cpp
/// Box at `p` with half extents `size`, rotated by `angle` radians.
````

Before: `Body box(Vec2 p, Vec2 size, float angle = 0) {`

## Line 54

````cpp
/// 400 boxes from a fixed seed, centered in [-40, 40]^2 with half extents in [0.01, 5].
````

Before: `std::vector<Aabb> random_boxes() {`

## Line 66

````cpp
/// Fingerprint of a mixed world over 360 steps: fixed walls, boxes and polygons interleaved by
````

Before: `std::uint64_t mixed_world_fingerprint() {`

## Line 67

````cpp
/// index with moving circles, boxes and polygons in a container, set out symmetrically so
````

Before: `std::uint64_t mixed_world_fingerprint() {`

## Line 68

````cpp
/// that equal-time events occur. Hashes every body's position, velocity and angles and
````

Before: `std::uint64_t mixed_world_fingerprint() {`

## Line 69

````cpp
/// candidate_pairs(). Nothing in it calls `sin` or `cos` away from angle zero, where every C
````

Before: `std::uint64_t mixed_world_fingerprint() {`

## Line 70

````cpp
/// library gives exact results: boxes and polygons stay unrotated (fixed or controlled, which
````

Before: `std::uint64_t mixed_world_fingerprint() {`

## Line 71

````cpp
/// receives no torque) and polygons have explicit vertices; only circles spin. The value then
````

Before: `std::uint64_t mixed_world_fingerprint() {`

## Line 72

````cpp
/// holds wherever float arithmetic is IEEE without contraction into fused multiply-adds.
````

Before: `std::uint64_t mixed_world_fingerprint() {`

## Line 78

````cpp
// Symmetric outlines, so their area centroid is the origin.
````

Before: `auto polygon = [](std::vector<Vec2> vertices) {`

## Line 119

````cpp
// A container added last, so that movers resting on it and on each other meet a fixed
````

Before: `for (const auto &[position, extent] :`

## Line 120

````cpp
// body with a higher index than their moving neighbors.
````

Before: `for (const auto &[position, extent] :`

## Line 151

````cpp
/// Angular velocity of a box mover with `motion` after one step into a fixed box off its center.
````

Before: `float spin_after_off_center_hit(Motion motion) {`

## Line 166

````cpp
/// A frictionless controlled circle driving into a resting dynamic circle.
````

Before: `struct PushingPair {`

## Line 184

````cpp
/// Steps `world` 120 times at 120 Hz.
````

Before: `void run_one_second(World &world) {`

## Line 190

````cpp
/// A 4 by 2 box at the origin moving right at speed 1.
````

Before: `Body long_mover() {`

## Line 197

````cpp
/// Steering with no clearance margin, a 10-unit lookahead and rectangular clearance on.
````

Before: `Steering lane_settings() {`

## Line 206

````cpp
/// Camera at (4, -3) with a 1920 by 1080 viewport and 32 pixels per unit.
````

Before: `Camera2D hd_camera() {`

## Line 215

````cpp
/// Row-major 3 by 3 occupancy with only the center cell solid.
````

Before: `constexpr std::array<int, 9> center_cell{0, 0, 0, 0, 1, 0, 0, 0, 0};`

## Line 218

````cpp
/// 3 by 3 grid of 2-unit cells from (-3, -3): the solid cell spans [-1, 1]^2.
````

Before: `CollisionGrid center_cell_grid() {`

## Line 223

````cpp
/// A controlled circle of radius 0.5 driven into the solid cell of center_cell_grid().
````

Before: `Body grid_actor() {`

## Line 234

````cpp
/// grid_actor() relaunched into a light crate, after their contact is resolved.
````

Before: `struct Push {`

## Line 252

````cpp
/// `value`, read back through a volatile so the compiler cannot fold a call on it at compile
````

Before: `float at_run_time(float value) {`

## Line 253

````cpp
/// time: folding rounds correctly whatever the C library does, so a test on constant
````

Before: `float at_run_time(float value) {`

## Line 254

````cpp
/// arguments would check the compiler instead of the library.
````

Before: `float at_run_time(float value) {`

## Line 259

````cpp
// namespace
````

Before: `TEST_CASE("atan2 and asin return the correctly rounded float on every C library") {`

## Line 261

````cpp
// The inputs are cases where glibc before 2.41 rounds atan2f and asinf to the wrong neighbor
````

Before: `TEST_CASE("atan2 and asin return the correctly rounded float on every C library") {`

## Line 262

````cpp
// of the exact result (found on Ubuntu 24.04, glibc 2.39). The expected values are the
````

Before: `TEST_CASE("atan2 and asin return the correctly rounded float on every C library") {`

## Line 263

````cpp
// correctly rounded floats, which glibc 2.41 and later also return. The inputs pass through
````

Before: `TEST_CASE("atan2 and asin return the correctly rounded float on every C library") {`

## Line 264

````cpp
// at_run_time() so the C library computes them.
````

Before: `TEST_CASE("atan2 and asin return the correctly rounded float on every C library") {`

## Line 289

````cpp
// For each function, the first input is one where glibc 2.39 rounds the float function to the
````

Before: `TEST_CASE("sin, cos and exp return the correctly rounded float on every C library") {`

## Line 290

````cpp
// wrong neighbor of the exact result, and the second one where Windows' C runtime does (found
````

Before: `TEST_CASE("sin, cos and exp return the correctly rounded float on every C library") {`

## Line 291

````cpp
// in the Windows job of Kinetra-Lab's CI on 2026-11-30). The expected values are the correctly
````

Before: `TEST_CASE("sin, cos and exp return the correctly rounded float on every C library") {`

## Line 292

````cpp
// rounded floats.
````

Before: `TEST_CASE("sin, cos and exp return the correctly rounded float on every C library") {`

## Line 315

````cpp
// Past the largest float the result is infinite, as with expf.
````

Before: `CHECK(run_exp(88.f) == 0x1.f1056ep+126f);`

## Line 318

````cpp
// An angle of many turns keeps the float's own precision.
````

Before: `CHECK(run_sin(0x1.921fb6p+20f) == 0x1.7758b6p-5f);`

## Line 323

````cpp
// A quarter turn would be exact only with an exact pi/2; the float nearest to it leaves a
````

Before: `TEST_CASE("rotated turns a vector with the correctly rounded sine and cosine") {`

## Line 324

````cpp
// cosine of -4.37e-8, and the same on every C library.
````

Before: `TEST_CASE("rotated turns a vector with the correctly rounded sine and cosine") {`

## Line 334

````cpp
// Kinetra-Lab's Dotio aims its arrows with this angle; the recorded game pins its bits there.
````

Before: `TEST_CASE(`

## Line 337

````cpp
// A target crossing the line of fire at right angles at half the projectile's speed: the
````

Before: `CHECK(lead_angle(5, 10, std::numbers::pi_v<float> / 2) ==`

## Line 338

````cpp
// projectile meets it at 30 degrees off that line.
````

Before: `CHECK(lead_angle(5, 10, std::numbers::pi_v<float> / 2) ==`

## Line 343

````cpp
// Moving along the line, or standing still, needs no lead.
````

Before: `CHECK(lead_angle(5, 10, 0) == 0);`

## Line 346

````cpp
// Too slow to meet it: the sine is clamped, a quarter turn either way.
````

Before: `CHECK(lead_angle(20, 10, std::numbers::pi_v<float> / 2) == kinetra::asin(1));`

## Line 349

````cpp
// The formula as written, bit for bit: Kinetra's sin and asin, the product before the division.
````

Before: `const float angle = at_run_time(0.7f), target = at_run_time(3.3f), projectile = at_run_time(9.1f);`

## Line 355

````cpp
/// Kinetra-Lab's capture tool solved the intercept time with this copy (`lead_offset` in
````

Before: `float lab_intercept_time(Vec2 offset, Vec2 velocity, float bolt_speed) {`

## Line 356

````cpp
/// `tools/capture/src/dotio_player.cpp`, tolerance 1e-4) before intercept_time() replaced
````

Before: `float lab_intercept_time(Vec2 offset, Vec2 velocity, float bolt_speed) {`

## Line 357

````cpp
/// it; the test below pins the engine to its bits.
````

Before: `float lab_intercept_time(Vec2 offset, Vec2 velocity, float bolt_speed) {`

## Line 373

````cpp
// namespace
````

Before: `TEST_CASE("the intercept time is when a projectile meets a moving target, and empty when it cannot") {`

## Line 375

````cpp
// Kinetra-Lab's capture tool leads Dotio's enemies with this time; its captures pin the bits.
````

Before: `TEST_CASE("the intercept time is when a projectile meets a moving target, and empty when it cannot") {`

## Line 378

````cpp
// Where both are at that time: the projectile's distance equals the target's.
````

Before: `auto meets = [&](Vec2 offset, Vec2 velocity, float time) {`

## Line 391

````cpp
// Later than at rest: the target moves away from the line of fire.
````

Before: `CHECK(*time > 300 / projectile);`

## Line 395

````cpp
// Approaching at 8 against a projectile of 6: both roots lie ahead, 300/14 and 300/2.
````

Before: `const auto time = intercept_time({300, 0}, {-8, 0}, projectile, tolerance);`

## Line 412

````cpp
// |v|² − s² is 0.01 here: inside a tolerance of 0.1 the equation is solved as linear,
````

Before: `const float speed = std::sqrt(projectile * projectile + 0.01f);`

## Line 413

````cpp
// outside it by the quadratic formula; both meet the target, at slightly other times.
````

Before: `const float speed = std::sqrt(projectile * projectile + 0.01f);`

## Line 420

````cpp
// The quadratic formula loses digits to cancellation this close to equal speeds,
````

Before: `CHECK(*linear != *quadratic);`

## Line 421

````cpp
// which is why the linear path exists; it still lands near the same time.
````

Before: `CHECK(*linear != *quadratic);`

## Line 436

````cpp
// The offset of two translated positions is the same offset where the translation
````

Before: `const Vec2 shooter{12.5f, -3.25f}, target{312.5f, 36.75f}, velocity{-1.5f, 2.25f};`

## Line 437

````cpp
// is exact; a power of two scales every product exactly, the tolerance with its square.
````

Before: `const Vec2 shooter{12.5f, -3.25f}, target{312.5f, 36.75f}, velocity{-1.5f, 2.25f};`

## Line 450

````cpp
// Dotio's view in legacy pixels, enemies up to 8 px per tick, bolts of 6 to 14.
````

Before: `std::mt19937 random{2026};`

## Line 467

````cpp
// Both outcomes occur, so the comparison covers both.
````

Before: `CHECK(met > 1000);`

## Line 470

````cpp
// And the equal-speed path, which random speeds almost never take.
````

Before: `CHECK(intercept_time({300, 40}, {-6, 0}, 6, tolerance) == lab_intercept_time({300, 40}, {-6, 0}, 6));`

## Line 475

````cpp
// Kinetra-Lab's Dotio finds a raster cell this way; its recorded game pins the arithmetic.
````

Before: `TEST_CASE(`

## Line 481

````cpp
// Outside any grid, below the origin, floor and not truncation.
````

Before: `CHECK(grid_cell({-0.5f, -150}, 100) == GridCell{-2, -1});`

## Line 489

````cpp
// The arithmetic written out: (position - origin) / cell_size, floored in float.
````

Before: `const Vec2 position{at_run_time(1234.567f), at_run_time(89.01f)};`

## Line 509

````cpp
// A zero angle takes no call in Rotation; the C library's cosine and sine of it, taken here at
````

Before: `TEST_CASE("a kept rotation turns vectors as the sine and cosine of its angle do, bit for bit") {`

## Line 510

````cpp
// run time, must give the same bits, the sign of a zero included.
````

Before: `TEST_CASE("a kept rotation turns vectors as the sine and cosine of its angle do, bit for bit") {`

## Line 533

````cpp
// The moves are those of an approach that slows near its goal: under half the spacing of a
````

Before: `TEST_CASE("advance adds up moves that are each too small to change the position") {`

## Line 534

````cpp
// float at the position, so each one alone rounds away. They pass through at_run_time() so
````

Before: `TEST_CASE("advance adds up moves that are each too small to change the position") {`

## Line 535

````cpp
// that the compiler cannot add them up beforehand. The second scale moves every value to
````

Before: `TEST_CASE("advance adds up moves that are each too small to change the position") {`

## Line 536

````cpp
// another range of floats.
````

Before: `TEST_CASE("advance adds up moves that are each too small to change the position") {`

## Line 557

````cpp
// Position and carry together hold the sum far more finely than the position alone.
````

Before: `CHECK(std::abs(double(position.x) + double(carry.x) - exact_x) <= double(spacing) / 1000);`

## Line 583

````cpp
// The applications wrapped angles with std::remainder and the literals 6.283185307f and
````

Before: `TEST_CASE("a wrapped angle lies in [-pi, pi] and differs from the angle by whole turns exactly") {`

## Line 584

````cpp
// 6.28318530718f before wrapped_angle() existed; both are the float of 2 pi, so their recorded
````

Before: `TEST_CASE("a wrapped angle lies in [-pi, pi] and differs from the angle by whole turns exactly") {`

## Line 585

````cpp
// runs keep their bits.
````

Before: `TEST_CASE("a wrapped angle lies in [-pi, pi] and differs from the angle by whole turns exactly") {`

## Line 591

````cpp
// Past pi an angle comes back from the other end, which a plain fmod would not do.
````

Before: `CHECK(wrapped_angle(at_run_time(4)) == doctest::Approx(4 - 2 * pi));`

## Line 598

````cpp
// Exact: the angle less a whole number of float turns, with no rounding of its own.
````

Before: `const double turns = std::round((double(angle) - double(wrapped)) / double(2 * pi));`

## Line 614

````cpp
// A quarter turn counterclockwise from +X points up.
````

Before: `CHECK(unit_vector(at_run_time(pi / 2)).y == 1.f);`

## Line 626

````cpp
// Under translation and at another scale of world units: the helpers are exact halvings,
````

Before: `TEST_CASE("two boxes merge into the smallest box around both, in either order") {`

## Line 627

````cpp
// sums and differences, so the expected values hold exactly for powers of two.
````

Before: `TEST_CASE("two boxes merge into the smallest box around both, in either order") {`

## Line 641

````cpp
// A box inside another merges to the outer one; a box with itself to itself.
````

Before: `const Aabb inner = a.expanded(Vec2{-1, -1} * scale);`

## Line 668

````cpp
// A negative margin gives the bits of adding its magnitude to `min` and taking it from
````

Before: `const Vec2 depth{at_run_time(0.01f), at_run_time(0.01f)};`

## Line 669

````cpp
// `max`, as i4sim's exit pockets did, also where the sum rounds.
````

Before: `const Vec2 depth{at_run_time(0.01f), at_run_time(0.01f)};`

## Line 675

````cpp
// A box Body over the box covers exactly that box.
````

Before: `Body body;`

## Line 692

````cpp
// From a start: the leg to the first point counts as well.
````

Before: `CHECK(polyline_length(points[0], std::span{points}.subspan(1)) == 16 * scale);`

## Line 702

````cpp
// Where the sum rounds, it keeps the order of the legs: the same bits as the loops of the
````

Before: `const std::vector<Vec2> route{`

## Line 703

````cpp
// applications that it replaces.
````

Before: `const std::vector<Vec2> route{`

## Line 714

````cpp
// A loop on which the closing leg added first gives another float than added last.
````

Before: `const std::vector<Vec2> loop{`

## Line 733

````cpp
// The nearest edge decides, not the first or the last.
````

Before: `for (const float scale : {1.f, 1024.f}) {`

## Line 743

````cpp
// The body's place in the world does not move its local shape.
````

Before: `polygon.position = Vec2{-4096, 8192};`

## Line 821

````cpp
// Rebuilds keep the storage of cells in use; boxes that leave and return must still be found,
````

Before: `for (const bool scattered : {false, true}) {`

## Line 822

````cpp
// in the dense cells of a compact set and in the hashed cells that one far box forces.
````

Before: `for (const bool scattered : {false, true}) {`

## Line 849

````cpp
// A compact set fills a dense array of cells; one far box makes the grid fall back to its
````

Before: `auto compact = random_boxes();`

## Line 850

````cpp
// hash map. Both must match an exhaustive search, also through the caller's buffer.
````

Before: `auto compact = random_boxes();`

## Line 876

````cpp
// State left from one storage must not leak into the other, and a rejected rebuild keeps
````

Before: `const auto compact = random_boxes();`

## Line 877

````cpp
// the dense index it had.
````

Before: `const auto compact = random_boxes();`

## Line 906

````cpp
// Cells come from a product with the reciprocal of the cell size, which can put a
````

Before: `for (const float size : {0.1f, 0.3f, 3.f, 7.7f}) {`

## Line 907

````cpp
// coordinate on a cell edge one cell lower than a division would. Boxes and points on the
````

Before: `for (const float size : {0.1f, 0.3f, 3.f, 7.7f}) {`

## Line 908

````cpp
// edges of cell sizes whose reciprocal is not exact must still meet every query that
````

Before: `for (const float size : {0.1f, 0.3f, 3.f, 7.7f}) {`

## Line 909

````cpp
// touches them.
````

Before: `for (const float size : {0.1f, 0.3f, 3.f, 7.7f}) {`

## Line 931

````cpp
// A grid of at most 32 boxes keeps no cells, and a query whose cells could hold most boxes
````

Before: `const auto many = random_boxes();`

## Line 932

````cpp
// tests every box instead of visiting the cells. One grid rebuilt over 3, 32, 33 and 400
````

Before: `const auto many = random_boxes();`

## Line 933

````cpp
// boxes and back, with small, large and empty areas, takes every way.
````

Before: `const auto many = random_boxes();`

## Line 957

````cpp
// A grid of at most 32 boxes checks a box against the limits of cells() without computing
````

Before: `const auto many = random_boxes();`

## Line 958

````cpp
// its cells, and lets cells() decide near a limit. Boxes on either side of each limit,
````

Before: `const auto many = random_boxes();`

## Line 959

````cpp
// within one cell of it, are rejected by both grids alike, and leave the index as it was.
````

Before: `const auto many = random_boxes();`

## Line 1016

````cpp
// Without cells it has no extent to clip a query to, and tests its boxes against any area.
````

Before: `SpatialGrid grid(2);`

## Line 1027

````cpp
// At most 100,000 cells per area and cell coordinates within ±10^9.
````

Before: `SpatialGrid grid(1);`

## Line 1053

````cpp
// Over many boxes, which the grid keeps in cells, and over few, which it does not.
````

Before: `const auto many = random_boxes();`

## Line 1060

````cpp
// A rejected rebuild leaves the index, and so its boxes, as they were.
````

Before: `auto inverted = few;`

## Line 1205

````cpp
// The agent drifts up while its target lies to the right, behind an obstacle: along its
````

Before: `TEST_CASE("steering looks ahead along its velocity only above the travel speed") {`

## Line 1206

````cpp
// velocity nothing lies ahead, along the velocity it wants the obstacle does. `step` is the
````

Before: `TEST_CASE("steering looks ahead along its velocity only above the travel speed") {`

## Line 1207

````cpp
// caller's time unit in seconds, so the second pass is the same scene at a step of an eighth.
````

Before: `TEST_CASE("steering looks ahead along its velocity only above the travel speed") {`

## Line 1239

````cpp
// Integrated avoidance must pass a single obstacle without relying on collision correction.
````

Before: `const Steering settings;`

## Line 1254

````cpp
// A long rectangular mover can pass a box beside its path even when
````

Before: `const std::array<Body, 1> beside{box({4, 2.5f}, {1, 1})};`

## Line 1255

````cpp
// its circumscribed circle would report a blocked corridor.
````

Before: `const std::array<Body, 1> beside{box({4, 2.5f}, {1, 1})};`

## Line 1284

````cpp
// At rest, personal space still pushes away; it vanishes beyond the radius.
````

Before: `const Body agent = circle({0, 0}, 0.2f);`

## Line 1311

````cpp
// Seek alone, seek with separation, and avoidance that replaces both: the result equals
````

Before: `Body agent = circle({0, 0}, 0.2f);`

## Line 1312

````cpp
// steer() bit for bit, and each part is the one steer() applied.
````

Before: `Body agent = circle({0, 0}, 0.2f);`

## Line 1335

````cpp
// A neighbor behind and to the side, outside the swept path: separation pushes away.
````

Before: `const std::array<Body, 1> beside{circle({-0.5f, 1}, 0.2f)};`

## Line 1343

````cpp
// An obstacle straight ahead: avoidance replaces the other two.
````

Before: `agent.velocity = {3, 0};`

## Line 1354

````cpp
// A fixed box straight ahead, a moving circle ahead that comes toward the agent, and a
````

Before: `for (const auto &[shift, scale] : {std::pair{Vec2{}, 1.f}, std::pair{Vec2{1000, -500}, 10.f}}) {`

## Line 1355

````cpp
// circle beside the path. The circle's hit is nearer: with the relative velocity of 4
````

Before: `for (const auto &[shift, scale] : {std::pair{Vec2{}, 1.f}, std::pair{Vec2{1000, -500}, 10.f}}) {`

## Line 1356

````cpp
// units per second its expanded bounds (0.3 + 0.2 + 0.3 clearance) meet the agent at
````

Before: `for (const auto &[shift, scale] : {std::pair{Vec2{}, 1.f}, std::pair{Vec2{1000, -500}, 10.f}}) {`

## Line 1357

````cpp
// (3 - 0.8) / 4 = 0.55 s, the box's (0.4 + 0.5) at (3 - 0.9) / 3 = 0.7 s. The same scene
````

Before: `for (const auto &[shift, scale] : {std::pair{Vec2{}, 1.f}, std::pair{Vec2{1000, -500}, 10.f}}) {`

## Line 1358

````cpp
// shifted far from the origin and at ten times the world units names the same obstacle,
````

Before: `for (const auto &[shift, scale] : {std::pair{Vec2{}, 1.f}, std::pair{Vec2{1000, -500}, 10.f}}) {`

## Line 1359

````cpp
// at the same time, at positions that shift and scale with it.
````

Before: `for (const auto &[shift, scale] : {std::pair{Vec2{}, 1.f}, std::pair{Vec2{1000, -500}, 10.f}}) {`

## Line 1367

````cpp
// Ignored: a fixed body does not move.
````

Before: `Body oncoming = circle(at({3, 0.1f}), 0.3f * scale);`

## Line 1388

````cpp
// Without the oncoming circle, the fixed box: it stands where it is.
````

Before: `const std::array<Body, 2> standing{beside, fixed};`

## Line 1395

````cpp
// Far from the target the agent wants its top speed toward it.
````

Before: `CHECK(forces.desired.x == doctest::Approx(settings.max_speed));`

## Line 1405

````cpp
// Nothing ahead: no encounter, and the acceleration is still steer()'s.
````

Before: `const std::array<Body, 1> behind{circle({-3, 0}, 0.3f)};`

## Line 1410

````cpp
// Two obstacles at the same place: the first in the span.
````

Before: `const std::array<Body, 2> twins{circle({2, 0}, 0.3f), circle({2, 0}, 0.3f)};`

## Line 1415

````cpp
// Halfway through the slowing radius the wanted speed is half of the top speed, and
````

Before: `const auto slowing = steer_forces(`

## Line 1416

````cpp
// within the stop radius it is zero.
````

Before: `const auto slowing = steer_forces(`

## Line 1434

````cpp
// Both overloads and steer_forces() agree bit for bit under the bounded escape too.
````

Before: `const std::array<ValidBody, 1> valid{ValidBody(ahead)};`

## Line 1439

````cpp
// It needs the update it cuts.
````

Before: `Steering stepless = bounded;`

## Line 1449

````cpp
/// The velocity `agent` has after one update of `settings.step` with `acceleration`.
````

Before: `Vec2 after_update(const Body &agent, Vec2 acceleration, const Steering &settings) {`

## Line 1453

````cpp
// namespace
````

Before: `TEST_CASE("a bounded escape cuts the escape where the update just clears the look ahead") {`

## Line 1455

````cpp
// The agent heads along x at a fixed box ahead; one update of the escape would carry its velocity
````

Before: `TEST_CASE("a bounded escape cuts the escape where the update just clears the look ahead") {`

## Line 1456

````cpp
// far past the edge of its look ahead.
````

Before: `TEST_CASE("a bounded escape cuts the escape where the update just clears the look ahead") {`

## Line 1470

````cpp
// The part away from the face the look ahead meets is cut to a share; the part along it,
````

Before: `const float share = cut.avoidance.x / whole.avoidance.x;`

## Line 1471

````cpp
// along the edge of the look ahead there, is kept.
````

Before: `const float share = cut.avoidance.x / whole.avoidance.x;`

## Line 1476

````cpp
// After the update the look ahead misses the box. The share alone takes the velocity just out
````

Before: `Body next = agent;`

## Line 1477

````cpp
// of the look ahead: a hair less of it meets the box.
````

Before: `Body next = agent;`

## Line 1485

````cpp
// The whole escape carries the velocity past the edge: the look ahead misses by far.
````

Before: `next.velocity = after_update(agent, whole.acceleration * 0.5f, bounded);`

## Line 1490

````cpp
// The agent moves up past a fixed box to its right and seeks a target to the lower right that the
````

Before: `TEST_CASE("a bounded escape cuts seek where the update would turn into an obstacle's look ahead") {`

## Line 1491

````cpp
// box does not block: seek alone would turn its velocity into the box's look ahead in one update.
````

Before: `TEST_CASE("a bounded escape cuts seek where the update would turn into an obstacle's look ahead") {`

## Line 1507

````cpp
// Seek toward the box is cut at the edge of its look ahead; along the edge, down past the
````

Before: `const float share = cut.acceleration.x / whole.acceleration.x;`

## Line 1508

````cpp
// box, it is kept.
````

Before: `const float share = cut.acceleration.x / whole.acceleration.x;`

## Line 1520

````cpp
// Without an obstacle in reach seek is whole.
````

Before: `CHECK(steer(agent, target, {}, bounded) == whole.seek);`

## Line 1524

````cpp
// The agent moves up past a fixed box to its right whose far side holds the target: its own look
````

Before: `TEST_CASE("a bounded escape goes around an obstacle that blocks the goal along the side it moves") {`

## Line 1525

````cpp
// ahead is clear, the way to the goal is not.
````

Before: `TEST_CASE("a bounded escape goes around an obstacle that blocks the goal along the side it moves") {`

## Line 1535

````cpp
// Far from the end of the face it speeds up along it, at the cap, where seek alone would
````

Before: `agent.velocity = {0, 1};`

## Line 1536

````cpp
// stop at the edge of the look ahead.
````

Before: `agent.velocity = {0, 1};`

## Line 1542

````cpp
// Within one look ahead of the end of the face it holds its speed along it.
````

Before: `agent.velocity = {0, 2};`

## Line 1547

````cpp
// The escape answers the look ahead along the agent's velocity alone.
````

Before: `Steering escape = bounded;`

## Line 1553

````cpp
// The target lies within the widened bounds of a fixed box ahead, which the agent heads into:
````

Before: `TEST_CASE("a bounded escape stops at the edge of an obstacle whose widened bounds hold the goal") {`

## Line 1554

````cpp
// there is no way around to it.
````

Before: `TEST_CASE("a bounded escape stops at the edge of an obstacle whose widened bounds hold the goal") {`

## Line 1567

````cpp
// It brakes to a stand: against its velocity, with no part across it, which would carry it
````

Before: `CHECK(forces.acceleration.x < 0);`

## Line 1568

````cpp
// along the face.
````

Before: `CHECK(forces.acceleration.x < 0);`

## Line 1574

````cpp
// The same box, the target now a waypoint on the way (Steering::final_target false): the agent
````

Before: `TEST_CASE("a bounded escape heads past the edge for a waypoint within an obstacle's widened bounds") {`

## Line 1575

````cpp
// heads for the point a stop radius past the edge nearest it, (2.55, 0.25), instead of standing,
````

Before: `TEST_CASE("a bounded escape heads past the edge for a waypoint within an obstacle's widened bounds") {`

## Line 1576

````cpp
// and comes to rest there, also from beside the box, never within the clearance. The escape does
````

Before: `TEST_CASE("a bounded escape heads past the edge for a waypoint within an obstacle's widened bounds") {`

## Line 1577

````cpp
// not read the setting.
````

Before: `TEST_CASE("a bounded escape heads past the edge for a waypoint within an obstacle's widened bounds") {`

## Line 1592

````cpp
// Widened by the agent's radius of 0.5 and the clearance of 0.3, the bounds end at x = 2.7.
````

Before: `CHECK(forces.desired.y / forces.desired.x == doctest::Approx(0.25f / 2.55f));`

## Line 1596

````cpp
// Standing 0.5 short of the bounds, it sets off for that point where the trip's end there
````

Before: `Body there = agent;`

## Line 1597

````cpp
// holds it.
````

Before: `Body there = agent;`

## Line 1624

````cpp
/// Whether two vectors are the same bits.
````

Before: `bool same_bits(Vec2 x, Vec2 y) {`

## Line 1629

````cpp
/// steer_forces() for `agent` with `obstacles`, and their goals where `goals` holds one each, taken
````

Before: `SteerForces forces_in_order(const Body &agent, Vec2 target, const std::vector<Body> &obstacles,`

## Line 1630

````cpp
/// in the order `order`, the indices into both.
````

Before: `SteerForces forces_in_order(const Body &agent, Vec2 target, const std::vector<Body> &obstacles,`

## Line 1642

````cpp
// Named by the index in the order given: map it back to the obstacle.
````

Before: `if (forces.encounter)`

## Line 1648

````cpp
/// Whether two results of forces_in_order() are the same bits, the encounter naming the same
````

Before: `bool same_forces(const SteerForces &x, const SteerForces &y) {`

## Line 1649

````cpp
/// obstacle at the same time and points.
````

Before: `bool same_forces(const SteerForces &x, const SteerForces &y) {`

## Line 1662

````cpp
// namespace
````

Before: `TEST_CASE("a bounded escape moves a waypoint within two obstacles' bounds alike in either order") {`

## Line 1664

````cpp
// A waypoint within the widened bounds of two boxes, the second north of the first and a little
````

Before: `TEST_CASE("a bounded escape moves a waypoint within two obstacles' bounds alike in either order") {`

## Line 1665

````cpp
// east: past the nearest face of either, the point lies within the other, and moved out of them
````

Before: `TEST_CASE("a bounded escape moves a waypoint within two obstacles' bounds alike in either order") {`

## Line 1666

````cpp
// one after the other, in their order, it ended at another point as the order changed. Of the faces of both,
````

Before: `TEST_CASE("a bounded escape moves a waypoint within two obstacles' bounds alike in either order") {`

## Line 1667

````cpp
// the point clear of both with the shortest move is taken, (2.55, 1), past the west face of the first,
````

Before: `TEST_CASE("a bounded escape moves a waypoint within two obstacles' bounds alike in either order") {`

## Line 1668

````cpp
// whatever their order, bit for bit.
````

Before: `TEST_CASE("a bounded escape moves a waypoint within two obstacles' bounds alike in either order") {`

## Line 1683

````cpp
// Widened by the agent's radius of 0.5 and the clearance of 0.3, the bounds of the south box end
````

Before: `CHECK(forward.desired.x > 0);`

## Line 1684

````cpp
// at x = 2.7; those of the north one begin at x = 2.9 and y = 0.9.
````

Before: `CHECK(forward.desired.x > 0);`

## Line 1687

````cpp
// Steered there, it comes to rest at that point, clear of both, in either order.
````

Before: `waypoint.step = 0.05f;`

## Line 1702

````cpp
// Every order of the same obstacles steers the same, bit for bit, under the bounded escape, for a
````

Before: `TEST_CASE("a bounded escape steers alike for every order of the obstacles") {`

## Line 1703

````cpp
// waypoint on the way and for the trip's end: crowded scenes of three movers of i4sim's size around
````

Before: `TEST_CASE("a bounded escape steers alike for every order of the obstacles") {`

## Line 1704

````cpp
// the agent, fixed or moving, with and without their goals, the target within one of them or
````

Before: `TEST_CASE("a bounded escape steers alike for every order of the obstacles") {`

## Line 1705

````cpp
// anywhere. Moved out of one obstacle after another, the waypoint, the slide along the faces, the
````

Before: `TEST_CASE("a bounded escape steers alike for every order of the obstacles") {`

## Line 1706

````cpp
// cut at the edge of each look ahead and the first of equal hits all followed the order given.
````

Before: `TEST_CASE("a bounded escape steers alike for every order of the obstacles") {`

## Line 1727

````cpp
// A waypoint on the way and the trip's end, half the scenes each.
````

Before: `settings.final_target = scene % 2 == 0;`

## Line 1754

````cpp
// Most scenes meet an obstacle, which the escape answers.
````

Before: `CHECK(encounters > 1000);`

## Line 1759

````cpp
// The scene is a point reflection, so the accelerations are too.
````

Before: `Body left = circle({-2, 0}), right = circle({2, 0});`

## Line 1772

````cpp
// A mover in a corridor too narrow to pass a fixed box ahead: walls close both sides.
````

Before: `TEST_CASE("steer reads walls only under the bounded escape and validates them") {`

## Line 1783

````cpp
// The escape ignores them, bit for bit.
````

Before: `CHECK(steer(agent, {10, 0}, obstacles, escape, walls) == steer(agent, {10, 0}, obstacles, escape));`

## Line 1785

````cpp
// The bounded escape, with every side closed by a wall, backs off straight away from the box.
````

Before: `const Vec2 cut = steer(agent, {10, 0}, obstacles, bounded, walls);`

## Line 1798

````cpp
// Two movers head-on, each with every side closed by the walls: the one at the smaller position
````

Before: `TEST_CASE("a bounded escape lets the mover at the smaller position give way where every side is closed") {`

## Line 1799

````cpp
// backs off and the other keeps to its goal, whichever steers first and in a mirrored scene.
````

Before: `TEST_CASE("a bounded escape lets the mover at the smaller position give way where every side is closed") {`

## Line 1810

````cpp
// The left one backs off at the cap; the right one only stops closing in faster than the left
````

Before: `CHECK(to_left.x == doctest::Approx(-settings.max_acceleration));`

## Line 1811

````cpp
// one backs off, and does not back off itself.
````

Before: `CHECK(to_left.x == doctest::Approx(-settings.max_acceleration));`

## Line 1815

````cpp
// Both moved along y: the order along x decides as before.
````

Before: `Body low = left, high = right;`

## Line 1865

````cpp
// 0.016 s at 100 ticks per second: one tick, and 0.6 of the next.
````

Before: `CHECK(run.advance(0.016, 16, RunMode::running) == 1);`

## Line 1868

````cpp
// A long pause in frames of any length runs nothing.
````

Before: `for (const double elapsed : {0.5, 0.007, 3.0})`

## Line 1872

````cpp
// The run continues where it stopped: 0.6 of a tick is owed, and 0.003 s more is not
````

Before: `CHECK_MESSAGE(run.advance(0.003, 16, RunMode::running) == 0, "the pause was not replayed");`

## Line 1873

````cpp
// enough for the next one, which a clock that ran through the pause could not say.
````

Before: `CHECK_MESSAGE(run.advance(0.003, 16, RunMode::running) == 0, "the pause was not replayed");`

## Line 1949

````cpp
// A rate that comes from a float step, as an application with a fixed step passes it.
````

Before: `const float step = 1.f / 120;`

## Line 1966

````cpp
// The C++ standard fixes the sequence of a default-seeded std::mt19937: its first value
````

Before: `std::mt19937 random, reference;`

## Line 1967

````cpp
// is 3499211612. The value below is that draw's top 24 bits over 2^24, on every platform.
````

Before: `std::mt19937 random, reference;`

## Line 1971

````cpp
// Compared outside the assertion: doctest would print both generators' whole state.
````

Before: `const bool one_draw = random == reference;`

## Line 2028

````cpp
// The default seed's first two draws lie inside the unit circle: one attempt. The values
````

Before: `std::mt19937 random, reference;`

## Line 2029

````cpp
// use only the basic operations, std::sqrt and the portable logarithm, so they hold on
````

Before: `std::mt19937 random, reference;`

## Line 2030

````cpp
// every toolchain that does not fuse multiply-adds.
````

Before: `std::mt19937 random, reference;`

## Line 2040

````cpp
// Seed 1's first two draws lie outside the circle: a second attempt, two draws more.
````

Before: `std::mt19937 rejected(1), rejected_reference(1);`

## Line 2049

````cpp
// Over 200000 values each bound lies more than four standard errors from the true value.
````

Before: `std::mt19937 random(2026);`

## Line 2073

````cpp
/// The distance of two finite doubles of one sign in units in the last place.
````

Before: `std::int64_t ulps_apart(double a, double b) {`

## Line 2078

````cpp
// namespace
````

Before: `TEST_CASE(`

## Line 2082

````cpp
// Read through a volatile, so the sweep runs at run time and the C library computes it.
````

Before: `volatile double start = 1e-300;`

## Line 2219

````cpp
// validate() tests the fields together, without a branch per field; it must accept and
````

Before: `auto checked_in_turn = [](const Body &b) {`

## Line 2220

````cpp
// reject the bodies that a check of each field in turn accepts and rejects.
````

Before: `auto checked_in_turn = [](const Body &b) {`

## Line 2353

````cpp
// The value was recorded with the broad phase before fixed bodies had an index of their
````

Before: `CHECK(mixed_world_fingerprint() == 0xdf591163af8d40a4ull);`

## Line 2354

````cpp
// own (Kinetra 73adc66). The pairs' order decides ties between equal-time events and the
````

Before: `CHECK(mixed_world_fingerprint() == 0xdf591163af8d40a4ull);`

## Line 2355

````cpp
// order of the correction passes, so a wrong merge of the two indexes changes it.
````

Before: `CHECK(mixed_world_fingerprint() == 0xdf591163af8d40a4ull);`

## Line 2360

````cpp
// World indexes fixed bodies once and must notice every change a caller makes through
````

Before: `struct Change {`

## Line 2361

````cpp
// body() or add(). A new world with the same bodies has never built an index. Each
````

Before: `struct Change {`

## Line 2362

````cpp
// change makes the wall, or a new fixed body, reach the leading mover earlier than the
````

Before: `struct Change {`

## Line 2363

````cpp
// old wall would, or makes the trailing mover, which comes first in index order and so
````

Before: `struct Change {`

## Line 2364

````cpp
// starts the query, meet the leading one after it turned fixed.
````

Before: `struct Change {`

## Line 2420

````cpp
// Insertion order must not drop moving/fixed pairs when fixed queries are skipped.
````

Before: `for (bool fixed_first : {false, true}) {`

## Line 2524

````cpp
/// A signed integer of 128 bits, wide enough for the exact orientation below.
````

Before: `__extension__ typedef __int128 Wide;`

## Line 2527

````cpp
/// The sign of cross(`b` - `a`, `c` - `a`) in integer arithmetic: every coordinate times 2^`shift`
````

Before: `int integer_orientation(Vec2 a, Vec2 b, Vec2 c, int shift) {`

## Line 2528

````cpp
/// must be an integer below 2^60 in magnitude, so differences and products stay exact in 128
````

Before: `int integer_orientation(Vec2 a, Vec2 b, Vec2 c, int shift) {`

## Line 2529

````cpp
/// bits. The reference orient2d() is checked against, independent of its expansions.
````

Before: `int integer_orientation(Vec2 a, Vec2 b, Vec2 c, int shift) {`

## Line 2542

````cpp
/// The sign of cross(`b` - `a`, `c` - `a`) as float arithmetic rounds it.
````

Before: `int float_orientation(Vec2 a, Vec2 b, Vec2 c) {`

## Line 2548

````cpp
/// `value` moved by `steps` floats, up for a positive count and down for a negative one.
````

Before: `float ulps(float value, int steps) {`

## Line 2556

````cpp
// namespace
````

Before: `TEST_CASE("orient2d decides Shewchuk's near-collinear grid as exact arithmetic does") {`

## Line 2558

````cpp
// Shewchuk's example: a point near (0.5, 0.5) against a line through (12, 12) and (24, 24), on a
````

Before: `TEST_CASE("orient2d decides Shewchuk's near-collinear grid as exact arithmetic does") {`

## Line 2559

````cpp
// grid of float steps. Float arithmetic misjudges part of the grid; orient2d() decides all of it
````

Before: `TEST_CASE("orient2d decides Shewchuk's near-collinear grid as exact arithmetic does") {`

## Line 2560

````cpp
// as the integer reference does.
````

Before: `TEST_CASE("orient2d decides Shewchuk's near-collinear grid as exact arithmetic does") {`

## Line 2575

````cpp
// The cases are adversarial: rounding decides a share of them wrong.
````

Before: `CHECK(float_wrong > 0);`

## Line 2579

````cpp
// Collinear within an ulp: the third point is rounded onto the line through the first two and
````

Before: `TEST_CASE("orient2d decides points collinear within an ulp as exact arithmetic does, at every magnitude") {`

## Line 2580

````cpp
// then moved by up to two floats on each axis, far from the origin (around 2^20, where a float
````

Before: `TEST_CASE("orient2d decides points collinear within an ulp as exact arithmetic does, at every magnitude") {`

## Line 2581

````cpp
// step is an eighth) and with one point near the origin and two far from it (2^-8 against 2^20).
````

Before: `TEST_CASE("orient2d decides points collinear within an ulp as exact arithmetic does, at every magnitude") {`

## Line 2582

````cpp
// orient2d() agrees with the integer reference on every case, also scaled by powers of two.
````

Before: `TEST_CASE("orient2d decides points collinear within an ulp as exact arithmetic does, at every magnitude") {`

## Line 2610

````cpp
// Exactly collinear far from the origin, where a float step is an eighth.
````

Before: `const Vec2 a{1048576.125f, 1048576.5f};`

## Line 2622

````cpp
// Products far apart in magnitude: the largest float coordinates against the smallest
````

Before: `const float big = std::numeric_limits<float>::max(), tiny = std::numeric_limits<float>::denorm_min();`

## Line 2623

````cpp
// subnormal step, which a float product loses.
````

Before: `const float big = std::numeric_limits<float>::max(), tiny = std::numeric_limits<float>::denorm_min();`

## Line 2632

````cpp
// The exact sum behind orient2d() and the exact half-plane test of avoidance: terms that cancel
````

Before: `TEST_CASE("the exact sum of doubles keeps the sign that rounding drops") {`

## Line 2633

````cpp
// in double arithmetic keep the sign of what rounding drops.
````

Before: `TEST_CASE("the exact sum of doubles keeps the sign that rounding drops") {`
