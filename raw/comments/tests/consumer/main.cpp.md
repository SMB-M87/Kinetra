# Comments of tests/consumer/main.cpp

Raw material, not published: the comments removed from `tests/consumer/main.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 57

````cpp
// Retain a relocation to a compiled Runtime entry point without opening a window.
````

Before: `auto consumer_run_session = &kinetra::run_session;`

## Line 59

````cpp
// The drawing of a body and its heading compile and link from outside, local_extents() included.
````

Before: `auto consumer_draw_body = &kinetra::draw_body;`

## Line 62

````cpp
// The parts of a Runtime compile and link from outside: drawing, pacing and read-back.
````

Before: `auto consumer_renderer = &kinetra::Runtime::renderer;`

## Line 73

````cpp
/// A system of the pipeline check: counts the ticks it runs in.
````

Before: `struct CountTick {`

## Line 78

````cpp
/// The diagnostic record of the refill check: the aids of one body are the number of the
````

Before: `using SeenRecord = kinetra::DiagnosticRecord<int, kinetra::NoForces, std::size_t>;`

## Line 79

````cpp
/// tick's bodies it saw.
````

Before: `using SeenRecord = kinetra::DiagnosticRecord<int, kinetra::NoForces, std::size_t>;`

## Line 82

````cpp
/// The refill of the diagnostic check: records for each aided body of the last fill how many
````

Before: `struct ReplaySeen {`

## Line 83

````cpp
/// bodies it saw, from the kept count.
````

Before: `struct ReplaySeen {`

## Line 96

````cpp
/// States of the state machine check: Searching keeps the searches it made beyond a visit.
````

Before: `struct Resting {};`

## Line 106

````cpp
/// The layers of the layer set check: PATHS with its part ROUTES.
````

Before: `enum class Layer { paths, routes };`

## Line 111

````cpp
// namespace
````

Before: `int main() {`

## Line 123

````cpp
// A body standing still for 0.2 s waits in both of its windows.
````

Before: `kinetra::ProgressWindows windows({0.1, 1});`

## Line 139

````cpp
// A circle passes a fixed wall turned by 0.4 rad beside its path: as the wall's enclosing
````

Before: `const kinetra::AvoidanceAgent walker{0, {}, {2, 0}, 0.3f};`

## Line 140

````cpp
// circle it turns away, as the wall's shape it keeps its velocity.
````

Before: `const kinetra::AvoidanceAgent walker{0, {}, {2, 0}, 0.3f};`

## Line 151

````cpp
// steer()'s arrival as the preferred velocity of avoidance: a resting circle seeks a target
````

Before: `const kinetra::AvoidanceAgent seeker{0, {}, {}, 0.3f};`

## Line 152

````cpp
// past the wall, and the parts name the same result.
````

Before: `const kinetra::AvoidanceAgent seeker{0, {}, {}, 0.3f};`

## Line 159

````cpp
// Guaranteed avoidance: two circles closing fast stay apart by braking, and SweptNeighbors
````

Before: `kinetra::AvoidanceSettings guaranteed;`

## Line 160

````cpp
// pairs them although their bodies lie apart.
````

Before: `kinetra::AvoidanceSettings guaranteed;`

## Line 170

````cpp
// Computed with World::step()'s displacement, the agent moves as World would move it.
````

Before: `guaranteed.displacement = kinetra::StepDisplacement::world_step;`

## Line 177

````cpp
// Seeded values and durations in ticks are header-only and need no other header.
````

Before: `std::mt19937 random(7);`

## Line 181

````cpp
// The pipeline is header-only; Every<2> runs its system on every second tick.
````

Before: `kinetra::Pipeline<int, kinetra::Every<2, CountTick>> pipeline;`

## Line 188

````cpp
// The diagnostic record is header-only: a choice made after the fill is filled again
````

Before: `SeenRecord seen;`

## Line 189

````cpp
// from the kept inputs by its refill step.
````

Before: `SeenRecord seen;`

## Line 200

````cpp
// The state machine is header-only; a state's memory outlives its visit.
````

Before: `kinetra::StateMachine<Resting, Searching> machine;`

## Line 207

````cpp
// Events and contacts: a contact starts once and its start is logged.
````

Before: `kinetra::ContactTracker contacts;`

## Line 218

````cpp
// The route follower is header-only; the application supplies the planner and the target
````

Before: `int plans = 0;`

## Line 219

````cpp
// policy. It plans at once, plans again when its replan time has run out, and arrives.
````

Before: `int plans = 0;`

## Line 232

````cpp
// A floating origin moves the trip's points by a whole chunk.
````

Before: `follower.follow({{1, 0}, {4, 0}});`

## Line 237

````cpp
// The broad phase of an application that moves its bodies itself: the bounds of two
````

Before: `kinetra::Body left, right;`

## Line 238

````cpp
// bodies, the pair they form, and the fixed box near the first, kept for the next area.
````

Before: `kinetra::Body left, right;`

## Line 256

````cpp
// An index of points finds the points in an area in order, and lists close neighbors.
````

Before: `kinetra::PointIndex points(2);`

## Line 264

````cpp
// Box moves: a head-on move stops at the gap, and a box swept along a path around a fixed
````

Before: `const kinetra::Vec2 stopped = kinetra::clear_box_move({-5, 0}, {4, 0}, {2, 1}, 0.125f, 0.015625f);`

## Line 265

````cpp
// box misses it.
````

Before: `const kinetra::Vec2 stopped = kinetra::clear_box_move({-5, 0}, {4, 0}, {2, 1}, 0.125f, 0.015625f);`

## Line 272

````cpp
// Two boxes closing head-on both stop at the gap, each after the same share of its move.
````

Before: `const auto pair = kinetra::box_pair_time_of_impact({-5, 0}, {4, 0}, {-4, 0}, {2, 1}, 0.125f, 0.015625f);`

## Line 276

````cpp
// A box flush on y that moves away on it by less than its depth stops on x at touch.
````

Before: `const kinetra::Vec2 flush_stop = kinetra::clear_box_move(`

## Line 281

````cpp
// A chunk cache makes the two chunks a view touches resident, and a wall and a pillar
````

Before: `kinetra::ChunkCache<std::vector<kinetra::Body>> chunks(32, 1024, 16);`

## Line 282

````cpp
// placed in a chunk collide where they overlap.
````

Before: `kinetra::ChunkCache<std::vector<kinetra::Body>> chunks(32, 1024, 16);`

## Line 293

````cpp
// Routes of a box on a weighted grid: a straight route through a standing box goes around
````

Before: `const kinetra::WeightedGrid aisle_grid({20, 10}, {1, 1});`

## Line 294

````cpp
// it through its corners, and a target where the box does not fit moves into its cell.
````

Before: `const kinetra::WeightedGrid aisle_grid({20, 10}, {1, 1});`

## Line 307

````cpp
// The view helpers of a session's frame are header-only and need no window.
````

Before: `kinetra::ZoomControl zoom;`

## Line 312

````cpp
// The layer set is header-only; a layer lists its part in the menu while it is selected.
````

Before: `kinetra::LayerSet<Layer, 2, parent_layer> layers{Layer::routes};`

## Line 322

````cpp
// Rows over settings that are read as a copy and written whole, through a setter.
````

Before: `struct Settings {`

## Line 331

````cpp
// A second label at the same anchor moves up, clear of the first.
````

Before: `kinetra::LabelStack labels;`

## Line 339

````cpp
// GJK measures the gap between two shapes; EPA finds none to undo.
````

Before: `auto apart = polygon;`

## Line 345

````cpp
// Public session and input types remain independent of Lab.
````

Before: `kinetra::LaunchMenu menu({{"CONSUMER", "External application", {}, 0}}, "CONSUMER",`

## Line 350

````cpp
// A scripted device gives the input of each frame, without a window.
````

Before: `kinetra::SyntheticInput device;`

## Line 354

````cpp
// The settings overlay and session requests link without a window.
````

Before: `bool statistics = false;`

## Line 371

````cpp
// Debug labels need a window to draw; their style is a plain value.
````

Before: `if (kinetra::DebugLabelStyle{}.stack.step <= 0)`

## Line 421

````cpp
// A floating origin moves the plan's points by a whole chunk.
````

Before: `const auto before = coordinator.target(0)->point;`

## Line 466

````cpp
// A sleeping body stays put under gravity and keeps its velocity; woken, it falls.
````

Before: `world.gravity = {0, -10};`

## Line 478

````cpp
// Two variants × one scenario × three seeds, on two threads, in matrix order.
````

Before: `const kinetra::Experiment experiment{{"baseline", "candidate"}, {"floor"}, {1, 2, 3}};`

## Line 485

````cpp
// A candidate ahead of its baseline on every pair gets an interval above zero.
````

Before: `const std::vector<double> baseline_runs{10, 12, 11, 13, 9, 10, 12, 11, 14, 10};`

## Line 493

````cpp
// CMA-ES moves its best toward a minimum at 0.25 within ten generations, from normal draws.
````

Before: `kinetra::CmaEsSettings tuning;`
