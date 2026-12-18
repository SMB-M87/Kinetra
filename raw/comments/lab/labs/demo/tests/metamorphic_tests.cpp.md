# Comments of labs/demo/tests/metamorphic_tests.cpp

Raw material, not published: the comments removed from `labs/demo/tests/metamorphic_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Metamorphic relations of Demo on short scenarios (#243, step 11).
````

Before: `#include "demo/simulation.h"`

## Line 2

````cpp
//
````

Before: `#include "demo/simulation.h"`

## Line 3

````cpp
// Each case arranges a scene in the authored arena, as the passing suite does: the frame walls,
````

Before: `#include "demo/simulation.h"`

## Line 4

````cpp
// inner walls, the player in a corner and agents commanded to their goals with PASSING on, under
````

Before: `#include "demo/simulation.h"`

## Line 5

````cpp
// reciprocal avoidance and under legacy steering. It runs the scene as authored and transformed:
````

Before: `#include "demo/simulation.h"`

## Line 6

````cpp
// turned by quarter turns about the arena's center, moved by whole terrain chunks (32 units), or
````

Before: `#include "demo/simulation.h"`

## Line 7

````cpp
// with its agents added in reverse order, which reverses their order in the world. The
````

Before: `#include "demo/simulation.h"`

## Line 8

````cpp
// transformed scene is the same scene, so the run must give the transformed outcome: each
````

Before: `#include "demo/simulation.h"`

## Line 9

````cpp
// agent's arrival within 6 ticks (0.05 s, the i4sim convergence checks' tolerance), the same
````

Before: `#include "demo/simulation.h"`

## Line 10

````cpp
// passing plans and their ends, no deep overlap, and the closest approach of two agents within
````

Before: `#include "demo/simulation.h"`

## Line 11

````cpp
// 0.02 units. A quarter turn turns the arena's frame too, 28 units wide and 44 high.
````

Before: `#include "demo/simulation.h"`

## Line 12

````cpp
//
````

Before: `#include "demo/simulation.h"`

## Line 13

````cpp
// A relation that fails beyond its tolerance is a finding; such a case is named `finding:` and
````

Before: `#include "demo/simulation.h"`

## Line 14

````cpp
// marked should_fail, with the run that shows it, until a change fixes it. KINETRA_PRINT_GOLDEN=1
````

Before: `#include "demo/simulation.h"`

## Line 15

````cpp
// prints each scene's arrivals and closest approach, authored and transformed.
````

Before: `#include "demo/simulation.h"`

## Line 46

````cpp
/// Ticks within which an agent's arrival must agree: 0.05 s at 120 ticks per second.
````

Before: `constexpr int arrival_tolerance_ticks = 6;`

## Line 48

````cpp
/// World units within which the closest approach of two agents must agree.
````

Before: `constexpr float approach_tolerance = 0.02f;`

## Line 50

````cpp
/// World units by which an agent may leave its transformed authored position before the
````

Before: `constexpr float divergence = 0.01f;`

## Line 51

````cpp
/// report names the tick, for a reader who looks for where two runs part.
````

Before: `constexpr float divergence = 0.01f;`

## Line 53

````cpp
/// Distance from its goal within which an agent has arrived, as in the passing suite.
````

Before: `constexpr float arrival = 0.6f;`

## Line 55

````cpp
/// A terrain chunk's side in world units: a move by whole chunks keeps every chunk boundary.
````

Before: `constexpr float chunk = demo::Terrain::chunk_size;`

## Line 58

````cpp
/// One trip: an agent's start and goal.
````

Before: `struct Trip {`

## Line 63

````cpp
/// An authored scene: inner walls and the agents' trips, run for a number of ticks.
````

Before: `struct Scene {`

## Line 71

````cpp
/// How a scene is transformed: turned clockwise as drawn by quarter turns about the arena's
````

Before: `struct Transform {`

## Line 72

````cpp
/// center, the origin, then moved; its agents added in reverse order.
````

Before: `struct Transform {`

## Line 85

````cpp
/// `body`, a disc or an axis-aligned box, transformed: a box turned by a quarter swaps its
````

Before: `Body transformed(Body body, const Transform &transform) {`

## Line 86

````cpp
/// half extents.
````

Before: `Body transformed(Body body, const Transform &transform) {`

## Line 94

````cpp
/// What a run gives the comparison, per agent of the authored scene.
````

Before: `struct Outcome : kinetra_lab::testing::PassingTally {`

## Line 96

````cpp
/// Per agent, the first tick after which it was within `arrival` of its goal; negative for
````

Before: `std::vector<int> arrival_ticks;`

## Line 97

````cpp
/// one that never was.
````

Before: `std::vector<int> arrival_ticks;`

## Line 99

````cpp
/// Ticks until every agent arrived, or the whole run: the closest approach, the deep
````

Before: `int travel_ticks{};`

## Line 100

````cpp
/// overlaps and the passing plans count over these.
````

Before: `int travel_ticks{};`

## Line 104

````cpp
/// Per tick, every agent's position, in the simulation's coordinates.
````

Before: `std::vector<std::vector<Vec2>> positions;`

## Line 106

````cpp
/// Where the simulation's origin lay in the world (demo::Simulation::origin()).
````

Before: `Vec2 origin{};`

## Line 108

````cpp
/// The passing events in the order the run recorded them.
````

Before: `std::vector<kinetra::PassingEvent> events;`

## Line 112

````cpp
/// Runs `scene` transformed by `transform`, under reciprocal avoidance or legacy steering. Goals,
````

Before: `Outcome run(const Scene &scene, const Transform &transform, bool reciprocal) {`

## Line 113

````cpp
/// arrivals and the closest approach are in the simulation's coordinates, relative to its
````

Before: `Outcome run(const Scene &scene, const Transform &transform, bool reciprocal) {`

## Line 114

````cpp
/// origin.
````

Before: `Outcome run(const Scene &scene, const Transform &transform, bool reciprocal) {`

## Line 122

````cpp
// Agent i of the run is agent original[i] of the scene.
````

Before: `std::vector<std::size_t> original(agents);`

## Line 181

````cpp
/// The largest distance of an agent from its transformed authored position while the agents
````

Before: `std::string describe_parting(const Outcome &base, const Outcome &other, const Transform &transform) {`

## Line 182

````cpp
/// travel, and the first tick at which it exceeds `divergence`, for a reader.
````

Before: `std::string describe_parting(const Outcome &base, const Outcome &other, const Transform &transform) {`

## Line 203

````cpp
/// The agents' motion models a relation runs under.
````

Before: `enum class Models { both, reciprocal, legacy };`

## Line 206

````cpp
/// Requires of `scene` that its run transformed by `transform` gives its authored run, within
````

Before: `void check_relation(std::string_view name, const Scene &scene, const Transform &transform,`

## Line 207

````cpp
/// the tolerances, under the motion models `models`.
````

Before: `void check_relation(std::string_view name, const Scene &scene, const Transform &transform,`

## Line 240

````cpp
/// Two agents head-on in the open.
````

Before: `Scene head_on() {`

## Line 245

````cpp
/// One agent against two in a column.
````

Before: `Scene column() {`

## Line 250

````cpp
/// Two agents crossing at right angles.
````

Before: `Scene crossing() {`

## Line 255

````cpp
/// Two streams of three agents through a doorway, as Demo's Doorway showcase.
````

Before: `Scene doorway() {`

## Line 267

````cpp
/// Checks `transform` on every scene, but the doorway under legacy steering, whose run parts
````

Before: `void check_every_scene(std::string_view name, const Transform &transform) {`

## Line 268

````cpp
/// under any transform (a finding below).
````

Before: `void check_every_scene(std::string_view name, const Transform &transform) {`

## Line 274

````cpp
// namespace
````

Before: `TEST_CASE("the scene transforms turn about the arena's center and move by whole chunks") {`

## Line 305

````cpp
// Power-of-two scaling (#243, step 10, design D13): a scene with every length and speed
````

Before: `namespace {`

## Line 306

````cpp
// multiplied by 2^k, the simulation's `length_scale` and the tuning with them, runs bit for bit
````

Before: `namespace {`

## Line 307

````cpp
// scaled: every position, velocity and acceleration times 2^k, every angle, turn and passing
````

Before: `namespace {`

## Line 308

````cpp
// event the same. Unlike the relations above it is exact. Base and scaled run both run at run
````

Before: `namespace {`

## Line 309

````cpp
// time: from literals the compiler could compute one beforehand, and Clang fuses a product and
````

Before: `namespace {`

## Line 310

````cpp
// a sum otherwise than at run time (Kinetra's tests/scaling.h).
````

Before: `namespace {`

## Line 312

````cpp
/// `value`, read back through a volatile, so that the compiler cannot compute at compile time
````

Before: `float opaque(float value) {`

## Line 313

````cpp
/// what depends on it.
````

Before: `float opaque(float value) {`

## Line 319

````cpp
/// `body` with every length and speed times `factor`; angle, turn and materials stay.
````

Before: `Body scaled(Body body, float factor) {`

## Line 331

````cpp
/// The bodies of a scaled run, per tick and mover: position, velocity, acceleration, angle and
````

Before: `struct ScaledRun {`

## Line 332

````cpp
/// turn; and its passing events.
````

Before: `struct ScaledRun {`

## Line 339

````cpp
/// How the agents of a scaled scene move and look.
````

Before: `struct ScaledModel {`

## Line 343

````cpp
/// Agents alternate a disc, a box and a pentagon rather than all discs.
````

Before: `bool mixed_shapes{};`

## Line 347

````cpp
/// Runs `scene` with every length and speed times `factor`.
````

Before: `ScaledRun run_scaled(const Scene &scene, const ScaledModel &model, float factor) {`

## Line 402

````cpp
/// Whether `a` and `b` have the same bits: unlike ==, it tells -0 from +0.
````

Before: `bool same_bits(float a, float b) {`

## Line 407

````cpp
/// The first index at which `scaled` is not `base` times `factor` bit for bit, if any.
````

Before: `std::optional<std::size_t> first_unscaled(std::span<const Vec2> scaled, std::span<const Vec2> base,`

## Line 423

````cpp
/// Requires the run of `scene` scaled by 2^-2, 2^3 and 2^10 to be its run at scale 1, scaled.
````

Before: `void check_scaling(const Scene &scene, const ScaledModel &model) {`

## Line 453

````cpp
// namespace
````

Before: `TEST_CASE("scenes scaled by a power of two run bit for bit scaled") {`

## Line 464

````cpp
// Findings: relations that fail beyond their tolerance today. Each is marked should_fail, so
````

Before: `TEST_CASE("finding: the doorway under legacy steering parts under every turn and a reorder" *`

## Line 465

````cpp
// that the change that fixes it drops the mark. KINETRA_PRINT_GOLDEN=1 and -tc='<name>' replay
````

Before: `TEST_CASE("finding: the doorway under legacy steering parts under every turn and a reorder" *`

## Line 466

````cpp
// one with its arrivals, closest approach and the tick where the runs part.
````

Before: `TEST_CASE("finding: the doorway under legacy steering parts under every turn and a reorder" *`

## Line 470

````cpp
// Under reciprocal avoidance every turn keeps the agents within 0.0001 units of their turned
````

Before: `for (const Transform transform : {Transform{1}, Transform{2}, Transform{3}, Transform{0, {}, true}})`

## Line 471

````cpp
// paths, and under legacy steering the head-on, column and crossing scenes within 0.003. The doorway
````

Before: `for (const Transform transform : {Transform{1}, Transform{2}, Transform{3}, Transform{0, {}, true}})`

## Line 472

````cpp
// under legacy steering does not: a turn changes its arrivals and its passing plans, a reorder its
````

Before: `for (const Transform transform : {Transform{1}, Transform{2}, Transform{3}, Transform{0, {}, true}})`

## Line 473

````cpp
// arrivals. Its six agents jostle in the doorway, so the run amplifies any change in the order of the
````

Before: `for (const Transform transform : {Transform{1}, Transform{2}, Transform{3}, Transform{0, {}, true}})`

## Line 474

````cpp
// world's work. A move by whole chunks is exact (below).
````

Before: `for (const Transform transform : {Transform{1}, Transform{2}, Transform{3}, Transform{0, {}, true}})`

## Line 479

````cpp
// The local origin (#244's step 9, #381): arrange() simulates a layout relative to the corner
````

Before: `TEST_CASE("1024 chunks from the origin every scene keeps the relation") {`

## Line 480

````cpp
// of the chunk that holds its center, so a layout moved by whole chunks gives the simulation the
````

Before: `TEST_CASE("1024 chunks from the origin every scene keeps the relation") {`

## Line 481

````cpp
// unmoved layout's coordinates. Its run is then the unmoved run bit for bit, in the simulation's
````

Before: `TEST_CASE("1024 chunks from the origin every scene keeps the relation") {`

## Line 482

````cpp
// coordinates, wherever it lies, as long as its world coordinates hold its positions exactly.
````

Before: `TEST_CASE("1024 chunks from the origin every scene keeps the relation") {`

## Line 485

````cpp
// Before the local origin, at 32,768 units floats stepped by 1/256 of a unit, more than the
````

Before: `for (const auto &scene : {head_on(), column(), crossing()})`

## Line 486

````cpp
// 0.001 contact slop, and the agents arrived 6 to 112 ticks late (#381).
````

Before: `for (const auto &scene : {head_on(), column(), crossing()})`

## Line 493

````cpp
// The doorway under legacy steering too, which parts under a turn and a reorder (the finding
````

Before: `for (const auto &scene : {head_on(), column(), crossing(), doorway()})`

## Line 494

````cpp
// above). The offsets keep every coordinate of the scenes exact in the world:
````

Before: `for (const auto &scene : {head_on(), column(), crossing(), doorway()})`

## Line 495

````cpp
// whole and half units move exactly, but the doorway's rows at 1.8 units from its axis do
````

Before: `for (const auto &scene : {head_on(), column(), crossing(), doorway()})`

## Line 496

````cpp
// not once moved along y, so the doorway moves along x only.
````

Before: `for (const auto &scene : {head_on(), column(), crossing(), doorway()})`

## Line 533

````cpp
// The floating origin (#244's step 9, #381): in Terrain, under the local origin, stream() moves
````

Before: `namespace {`

## Line 534

````cpp
// the origin to the player's chunk once the player is more than rebase_chunks chunks from it,
````

Before: `namespace {`

## Line 535

````cpp
// so a run far out computes near its own origin. Terrain is seeded by its chunks, so a moved
````

Before: `namespace {`

## Line 536

````cpp
// run is another run; what a run that rebased on its way must give is the run that got there
````

Before: `namespace {`

## Line 537

````cpp
// without: once the player is far out, both stand in the same chunks with the same terrain and
````

Before: `namespace {`

## Line 538

````cpp
// agents, in the same simulation coordinates.
````

Before: `namespace {`

## Line 540

````cpp
/// A Terrain run's movers per tick, in the simulation's coordinates, and its origins.
````

Before: `struct TerrainRun {`

## Line 544

````cpp
/// The largest coordinate of a mover or a loaded terrain body, in the simulation's
````

Before: `float largest{};`

## Line 545

````cpp
/// coordinates, after the player first reached a stop.
````

Before: `float largest{};`

## Line 549

````cpp
/// Takes the player of `scene` to a free point near the world point `to`, through a ghost
````

Before: `void take_player(demo::Simulation &scene, kinetra::Camera2D &camera, Vec2 to) {`

## Line 550

````cpp
/// camera there, as a teleport click does, then streams around it.
````

Before: `void take_player(demo::Simulation &scene, kinetra::Camera2D &camera, Vec2 to) {`

## Line 565

````cpp
/// Terrain from seed 42 with 8 agents, the player taken to each of `stops` in turn and left
````

Before: `TerrainRun travel(std::span<const Vec2> stops, int ticks) {`

## Line 566

````cpp
/// there for `ticks` ticks.
````

Before: `TerrainRun travel(std::span<const Vec2> stops, int ticks) {`

## Line 592

````cpp
// namespace
````

Before: `TEST_CASE("a Terrain run far out that rebased on its way runs bit for bit as one that did not") {`

## Line 595

````cpp
// 1,024 chunks out, at once or by way of a stop past the limit and one 625 chunks the other
````

Before: `constexpr int ticks = 240;`

## Line 596

````cpp
// way, where the origin moves twice. Arriving far out evicts every mover but the player and
````

Before: `constexpr int ticks = 240;`

## Line 597

````cpp
// the terrain, so both runs then hold the same bodies in the same order.
````

Before: `constexpr int ticks = 240;`

## Line 607

````cpp
// The detour's origin moved at each stop.
````

Before: `CHECK(rebased.origins[ticks - 1] == Vec2{576, -chunk});`

## Line 623

````cpp
// Far out the simulation computes near its own origin: within the area it keeps around the
````

Before: `const float limit = float(demo::Simulation::rebase_chunks) * chunk;`

## Line 624

````cpp
// player, where floats step by at most 1/32,768 of a unit, not 32,768 units out, where
````

Before: `const float limit = float(demo::Simulation::rebase_chunks) * chunk;`

## Line 625

````cpp
// they step by 1/256.
````

Before: `const float limit = float(demo::Simulation::rebase_chunks) * chunk;`
