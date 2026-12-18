# Comments of labs/dotio/tests/dotio_tests.cpp

Raw material, not published: the comments removed from `labs/dotio/tests/dotio_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Headless tests for Dotio: legacy math, arena generation and streaming, geometry and
````

Before: `#include "dotio/ai/fuzzy.h"`

## Line 2

````cpp
// routes, fuzzy AI states, combat, spawning, difficulty and the application commands.
````

Before: `#include "dotio/ai/fuzzy.h"`

## Line 3

````cpp
//
````

Before: `#include "dotio/ai/fuzzy.h"`

## Line 4

````cpp
// Every world owns its grid. Cases that build on the plain bordered arena call open_map()
````

Before: `#include "dotio/ai/fuzzy.h"`

## Line 5

````cpp
// on their world's grid; fixture() starts on one.
````

Before: `#include "dotio/ai/fuzzy.h"`

## Line 14

````cpp
// The header-only panel, to click the rows the way the session does; it needs no window.
````

Before: `#include <kinetra/runtime/debug_menu.h>`

## Line 44

````cpp
/// Streams a seeded world with enemies around its player for `duration` seconds in steps
````

Before: `std::vector<kinetra::Vec2> population(float dt, float resources, kinetra::Vec2 active = {1120, 700},`

## Line 45

````cpp
/// of `dt`, checks spawn placement, spacing and admission, and returns the positions of
````

Before: `std::vector<kinetra::Vec2> population(float dt, float resources, kinetra::Vec2 active = {1120, 700},`

## Line 46

````cpp
/// the active enemies. `active` is the normal player view in world units.
````

Before: `std::vector<kinetra::Vec2> population(float dt, float resources, kinetra::Vec2 active = {1120, 700},`

## Line 93

````cpp
/// Observable behavior of one enemy attacking the player for one second at a difficulty.
````

Before: `struct Encounter {`

## Line 100

````cpp
/// Runs one second of an attacking enemy 700 units from the player on the open arena.
````

Before: `Encounter encounter(dotio::Difficulty difficulty) {`

## Line 130

````cpp
/// Every cell of `grid`, row by row.
````

Before: `std::vector<int> cells_of(const dotio::Grid &grid) {`

## Line 139

````cpp
/// Wakes pool slot `index` as a wandering enemy at rest at `position`, facing `heading`
````

Before: `dotio::Enemy &wanderer(dotio::Simulation &world, kinetra::Vec2 position, float heading, int index = 0) {`

## Line 140

````cpp
/// radians in legacy coordinates.
````

Before: `dotio::Enemy &wanderer(dotio::Simulation &world, kinetra::Vec2 position, float heading, int index = 0) {`

## Line 147

````cpp
/// Speed a wandering enemy settles at, in legacy pixels per update: every update it gains
````

Before: `float wander_speed(const dotio::Simulation &world) {`

## Line 148

````cpp
/// its force times the movement multiplier and then loses a fifth of its speed.
````

Before: `float wander_speed(const dotio::Simulation &world) {`

## Line 153

````cpp
/// Speed an enemy at rest gains from one update of `state`, in legacy pixels per update.
````

Before: `float acceleration(dotio::Enemy &enemy, AiState state) {`

## Line 154

````cpp
/// The enemy gets a waypoint far along its row and sight of the player, so every state
````

Before: `float acceleration(dotio::Enemy &enemy, AiState state) {`

## Line 155

````cpp
/// that needs a path or a target has one.
````

Before: `float acceleration(dotio::Enemy &enemy, AiState state) {`

## Line 165

````cpp
/// Distance the fixture's enemy covers in one second on the open arena at a movement
````

Before: `float travelled(float movement_multiplier, bool pursuing) {`

## Line 166

````cpp
/// multiplier, wandering east by steering or pursuing along a path to the east.
````

Before: `float travelled(float movement_multiplier, bool pursuing) {`

## Line 181

````cpp
// namespace
````

Before: `TEST_CASE("incremental residency matches the terrain of a full rebuild and keeps the planner in step") {`

## Line 244

````cpp
// Smoothed by every method (#247), the route still ends at its goal and no leg crosses a
````

Before: `CHECK(dotio::smooth_route(world->grid(), cell_center(5, 5), route, {}, 20, 50).waypoints == route);`

## Line 245

````cpp
// wall; with smoothing off it is the planner's route.
````

Before: `CHECK(dotio::smooth_route(world->grid(), cell_center(5, 5), route, {}, 20, 50).waypoints == route);`

## Line 397

````cpp
// Flood fill verifies every free cell belongs to the playable region.
````

Before: `std::vector<std::pair<int, int>> queue{{2, 2}};`

## Line 426

````cpp
/// FNV-1a over the terrain of the 5×5 districts of the resident window at the start, row by row.
````

Before: `std::uint64_t terrain_hash(std::uint32_t seed) {`

## Line 437

````cpp
// namespace
````

Before: `TEST_CASE("a seed carves its recorded terrain") {`

## Line 439

````cpp
// Pins the maze itself, which the fingerprints only reach through the run: a change to how a
````

Before: `TEST_CASE("a seed carves its recorded terrain") {`

## Line 440

````cpp
// district is carved, or to the draws it takes, shows here first. Record a new value only
````

Before: `TEST_CASE("a seed carves its recorded terrain") {`

## Line 441

````cpp
// with the change that means to move it, and say why in the commit.
````

Before: `TEST_CASE("a seed carves its recorded terrain") {`

## Line 448

````cpp
/// Plays `seconds` of a Medium game from `seed` with a scripted player that walks in a
````

Before: `int fingerprint_code(AiState state) {`

## Line 449

````cpp
/// turning circle and shoots ahead, and returns a hash of the player's and every enemy's
````

Before: `int fingerprint_code(AiState state) {`

## Line 450

````cpp
/// position, state and resources, sampled every tick.
````

Before: `int fingerprint_code(AiState state) {`

## Line 451

````cpp
/// The number the fingerprint mixes for an enemy's state, as recorded: 0 wander, 1 attack,
````

Before: `int fingerprint_code(AiState state) {`

## Line 452

````cpp
/// 2 pursue, 4 recover, 8 kamikaze.
````

Before: `int fingerprint_code(AiState state) {`

## Line 469

````cpp
/// How often a characterized run saw each part its hash mixes beyond the fingerprint's,
````

Before: `struct Coverage {`

## Line 470

````cpp
/// summed over its ticks, so a case can require that each part occurred.
````

Before: `struct Coverage {`

## Line 473

````cpp
/// The rounds that ended in the run: Simulation::reset_count() at its end.
````

Before: `std::uint64_t resets{};`

## Line 477

````cpp
/// A seeded game at `difficulty` of `seconds` at 60 updates a second with a fixed command sequence: the
````

Before: `std::uint64_t scripted_run(std::uint32_t seed, int seconds, Coverage *coverage = nullptr,`

## Line 478

````cpp
/// player walks a slow circle and shoots in half-second bursts. Returns a hash of the
````

Before: `std::uint64_t scripted_run(std::uint32_t seed, int seconds, Coverage *coverage = nullptr,`

## Line 479

````cpp
/// player, the reset count and every active enemy's position, fear and state after every
````

Before: `std::uint64_t scripted_run(std::uint32_t seed, int seconds, Coverage *coverage = nullptr,`

## Line 480

````cpp
/// update.
````

Before: `std::uint64_t scripted_run(std::uint32_t seed, int seconds, Coverage *coverage = nullptr,`

## Line 481

````cpp
///
````

Before: `std::uint64_t scripted_run(std::uint32_t seed, int seconds, Coverage *coverage = nullptr,`

## Line 482

````cpp
/// With `coverage`, the run is characterized: PASSING is on and enemies wander along paths,
````

Before: `std::uint64_t scripted_run(std::uint32_t seed, int seconds, Coverage *coverage = nullptr,`

## Line 483

````cpp
/// and the hash also mixes every active enemy's remaining route and passing target, the
````

Before: `std::uint64_t scripted_run(std::uint32_t seed, int seconds, Coverage *coverage = nullptr,`

## Line 484

````cpp
/// passing events of the update, the active arrows and bolts and the crates. `coverage`
````

Before: `std::uint64_t scripted_run(std::uint32_t seed, int seconds, Coverage *coverage = nullptr,`

## Line 485

````cpp
/// counts what it mixed. `prepare`, when set, changes the application after that and before
````

Before: `std::uint64_t scripted_run(std::uint32_t seed, int seconds, Coverage *coverage = nullptr,`

## Line 486

````cpp
/// the first update, as a debug-menu click would.
````

Before: `std::uint64_t scripted_run(std::uint32_t seed, int seconds, Coverage *coverage = nullptr,`

## Line 572

````cpp
// namespace
````

Before: `TEST_CASE("one seed and one command sequence give the same run and another seed differs") {`

## Line 581

````cpp
// Another seed played for a while, its round over and waiting, then restarted on 42.
````

Before: `const auto restarted = [](std::uint32_t seed, dotio::Difficulty difficulty) {`

## Line 601

````cpp
// The scripted run's own worlds restart at a death, as a new Application's do.
````

Before: `world.set_after_death(dotio::AfterDeath::restart);`

## Line 611

````cpp
// Written by a tester from the contract of Application::restart() (#477), not from the code.
````

Before: `TEST_CASE(`

## Line 623

````cpp
// The old world tuned otherwise by the debug menu, then restarted mid-round.
````

Before: `application.simulation().settings().active_spawn_limit = 30;`

## Line 663

````cpp
// A system switched off in the SYSTEMS rows stays off; the others stay on.
````

Before: `application->game_tick().disable(dotio::decide_system);`

## Line 679

````cpp
// The old world's run is gone: nothing selected, nothing seen of the new maze yet.
````

Before: `CHECK(application->selected_enemy() == nullptr);`

## Line 683

````cpp
// Not even once the new world's enemy in the old one's slot comes alive the same way.
````

Before: `application->simulation().get_enemies()[0].reset();`

## Line 689

````cpp
/// A random free cell of `world`'s grid at least three cells inside the window and in the
````

Before: `kinetra::Vec2 free_cell(dotio::Simulation &world, std::mt19937 &random) {`

## Line 690

````cpp
/// connected part of the generated floor (rows and columns below 128), drawn from `random`.
````

Before: `kinetra::Vec2 free_cell(dotio::Simulation &world, std::mt19937 &random) {`

## Line 699

````cpp
/// Whether every leg of `route`, starting at `from`, stays off the walls of `grid`.
````

Before: `bool clear_of_walls(const dotio::Grid &grid, kinetra::Vec2 from, std::span<const kinetra::Vec2> route) {`

## Line 709

````cpp
// namespace
````

Before: `TEST_CASE("routes between free cells of generated mazes exist and stay clear of walls") {`

## Line 732

````cpp
// The pursuit must not give up first.
````

Before: `auto &player = world->get_player();`

## Line 735

````cpp
// An enemy out of sight whose route to the player is longer than the 50 cells the
````

Before: `kinetra::Vec2 start{};`

## Line 736

````cpp
// original path storage held.
````

Before: `kinetra::Vec2 start{};`

## Line 753

````cpp
// A new route is longer than what was left of the old one.
````

Before: `plans += enemy.route.route().size() > remaining;`

## Line 766

````cpp
// The player stays put.
````

Before: `kinetra::Camera2D camera;`

## Line 782

````cpp
// Attacking enemies hold their distance, and a recovering one reloads at its
````

Before: `const bool holds = state_of(enemy) == AiState::attack ||`

## Line 783

````cpp
// shelter: both stand still on purpose.
````

Before: `const bool holds = state_of(enemy) == AiState::attack ||`

## Line 804

````cpp
// A wall above the player hides the cells behind it; the enemy below may not go there.
````

Before: `for (int column = 7; column <= 13; ++column)`

## Line 823

````cpp
// Unchanged cells: the remembered failure still counts at one hit left.
````

Before: `enemy.hits_remaining = 1;`

## Line 831

````cpp
// The player changes cell to below the enemy: the side above is open, behind the wall.
````

Before: `enemy.target = cell_center(14, 10);`

## Line 839

````cpp
// Back above the enemy the search fails again and keeps the old route; a new wall below
````

Before: `enemy.target = cell_center(10, 10);`

## Line 840

````cpp
// must then be searched for although both cells are the ones of the failure.
````

Before: `enemy.target = cell_center(10, 10);`

## Line 874

````cpp
// Another state in between: the memory waits, and the pursuit's own count is its visit's.
````

Before: `enter(enemy, AiState::pursue);`

## Line 882

````cpp
// The remembered failure counts again without a new search: kamikaze at one hit left.
````

Before: `enemy.hits_remaining = 1;`

## Line 888

````cpp
// A later pursuit starts with none of its cycles used; a state entered by its own
````

Before: `enter(enemy, AiState::pursue);`

## Line 889

````cpp
// decision does too.
````

Before: `enter(enemy, AiState::pursue);`

## Line 901

````cpp
// A spawn in the slot starts in wander; the search's key holds the spawn's generation, so
````

Before: `const auto generation = enemy.generation();`

## Line 902

````cpp
// the memory of the earlier life never matches.
````

Before: `const auto generation = enemy.generation();`

## Line 921

````cpp
// A decision during the cooldown counts nothing.
````

Before: `decide_by_state(enemy);`

## Line 935

````cpp
// The policy alone: a waypoint closer than the reach is passed and the next one taken.
````

Before: `const dotio::PassWithin pass{10};`

## Line 942

````cpp
// The last one passed still gives the point to steer toward, and leaves no waypoint.
````

Before: `CHECK(pass({195, 0}, waypoints) == kinetra::Vec2{200, 0});`

## Line 945

````cpp
// With pure pursuit (#247) the enemy looks ahead along its route while more than one
````

Before: `const dotio::FollowRoute pursue{10, true, 50};`

## Line 946

````cpp
// waypoint is left, and passes the last one within its reach as before.
````

Before: `const dotio::FollowRoute pursue{10, true, 50};`

## Line 954

````cpp
// Without it, PassWithin.
````

Before: `std::vector<kinetra::Vec2> cells{{100, 0}, {200, 0}};`

## Line 958

````cpp
// In a state: the pursuer keeps its trip while a waypoint is left and ends it with the
````

Before: `auto world = fixture();`

## Line 959

````cpp
// last one, steering toward that one in the update it passes it.
````

Before: `auto world = fixture();`

## Line 979

````cpp
// Without a trip a state steers by no route.
````

Before: `enemy.body.velocity = {};`

## Line 995

````cpp
// The border is wall: the plan to it fails, and the trip stays as it was.
````

Before: `enemy.target = cell_center(0, 12);`

## Line 1001

````cpp
// Because the trip still ends in another cell than the target's, the next decision plans
````

Before: `enemy.target = cell_center(6, 13);`

## Line 1002

````cpp
// again, and follows the route it finds once the target is reachable.
````

Before: `enemy.target = cell_center(6, 13);`

## Line 1017

````cpp
// One enemy awake, far from the player and behind a long cooldown, so that the only thing
````

Before: `auto &enemy = wake(*world, 0, world->get_player().body.position + kinetra::Vec2{300, 0});`

## Line 1018

````cpp
// a decision changes in its bow is the cooldown's count by one decision period.
````

Before: `auto &enemy = wake(*world, 0, world->get_player().body.position + kinetra::Vec2{300, 0});`

## Line 1032

````cpp
// The movement runs in every tick, decided or not.
````

Before: `CHECK(enemy.body.position != before);`

## Line 1036

````cpp
// Another GameTick counts from its own start.
````

Before: `dotio::GameTick fresh;`

## Line 1045

````cpp
// Pins a run with many deaths, recorded before the round's end (#476 step 1): the restart mode
````

Before: `TEST_CASE("a seeded run with deaths reproduces its recorded characterization in the restart mode") {`

## Line 1046

````cpp
// of Simulation::AfterDeath must end and start rounds exactly as reset() did, tick for tick.
````

Before: `TEST_CASE("a seeded run with deaths reproduces its recorded characterization in the restart mode") {`

## Line 1054

````cpp
// Pins a whole seeded game, so a refactor that changes any enemy decision, route or random
````

Before: `TEST_CASE("a seeded game reproduces its recorded fingerprint") {`

## Line 1055

````cpp
// draw shows here. When a deliberate behavior change moves it, record the new value and say
````

Before: `TEST_CASE("a seeded game reproduces its recorded fingerprint") {`

## Line 1056

````cpp
// why in the commit. It holds on every platform CI tests because the logic takes sin, cos,
````

Before: `TEST_CASE("a seeded game reproduces its recorded fingerprint") {`

## Line 1057

````cpp
// atan2 and asin from kinetra/simulation/math.h, which round the same on every C library in
````

Before: `TEST_CASE("a seeded game reproduces its recorded fingerprint") {`

## Line 1058

````cpp
// practice (the rare double-rounding exception is described there).
````

Before: `TEST_CASE("a seeded game reproduces its recorded fingerprint") {`

## Line 1061

````cpp
// Slow motion cycled through every speed and back to 1 before the first update leaves no
````

Before: `const auto cycled = [](dotio::Application &application) {`

## Line 1062

````cpp
// state behind. A slowed stretch within a run is the case "slow motion plays the fight of
````

Before: `const auto cycled = [](dotio::Application &application) {`

## Line 1063

````cpp
// real time in more frames".
````

Before: `const auto cycled = [](dotio::Application &application) {`

## Line 1072

````cpp
// The characterization pins what the fingerprint leaves out, so the class split
````

Before: `TEST_CASE("a seeded game with passing and path wander reproduces its recorded characterization") {`

## Line 1073

````cpp
// (https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-11-30-dotio-classes) can show that passing, routes,
````

Before: `TEST_CASE("a seeded game with passing and path wander reproduces its recorded characterization") {`

## Line 1074

````cpp
// projectiles and crates are unchanged too. Recorded at Lab ab1394d, and again when separation moved to
````

Before: `TEST_CASE("a seeded game with passing and path wander reproduces its recorded characterization") {`

## Line 1075

````cpp
// kinetra::SpatialGrid and tested each neighbor once (#237); it held unchanged when separation came to
````

Before: `TEST_CASE("a seeded game with passing and path wander reproduces its recorded characterization") {`

## Line 1076

````cpp
// work on the entities' held kinetra::Body (#237). Recorded again, with seeds 7 and 8 instead of 5 and
````

Before: `TEST_CASE("a seeded game with passing and path wander reproduces its recorded characterization") {`

## Line 1077

````cpp
// 11, when the maze shuffled through kinetra::uniform_index (#237). Like the fingerprint, it holds on every
````

Before: `TEST_CASE("a seeded game with passing and path wander reproduces its recorded characterization") {`

## Line 1078

````cpp
// platform CI tests. Plans are rare in an open game: these two Hard seeds form the most of
````

Before: `TEST_CASE("a seeded game with passing and path wander reproduces its recorded characterization") {`

## Line 1079

````cpp
// seeds 1 to 12 in 30 seconds, six passing events each.
````

Before: `TEST_CASE("a seeded game with passing and path wander reproduces its recorded characterization") {`

## Line 1097

````cpp
// The pipeline's rule for a setting that switches a behavior: PASSING off and its system off
````

Before: `TEST_CASE("passing off and the passing system off give the same run") {`

## Line 1098

````cpp
// give the same run (refactor program, "The pipeline").
````

Before: `TEST_CASE("passing off and the passing system off give the same run") {`

## Line 1118

````cpp
// With both on, the characterization's recorded run, which forms passing plans.
````

Before: `CHECK(run({}).first == 0x6ba8cd83429dc836ull);`

## Line 1156

````cpp
// Projectiles hit the crate before an actor behind it and transfer momentum.
````

Before: `auto &enemy = world.get_enemies()[0];`

## Line 1176

````cpp
// Cross both axes repeatedly, including negative world cells, and verify geometry continuity.
````

Before: `for (const float coordinate : {11250.f, 11250.f, 3250.f, 3250.f, 3250.f, 3250.f}) {`

## Line 1206

````cpp
// Every district edge offers several shared openings instead of one repeated exit.
````

Before: `for (int district = -2; district <= 2; ++district) {`

## Line 1249

````cpp
// Snapshot start poses for this physics step.
````

Before: `enemy.body.position = {850, 650};`

## Line 1269

````cpp
// The button stays down: the next frame holds it without a click.
````

Before: `CHECK_MESSAGE((menu.update(input.next_frame(), viewport, entries) && enabled != before),`

## Line 1308

````cpp
// A distant Ghost click can cross the current local raster while paused.
````

Before: `bool teleported = false;`

## Line 1328

````cpp
/// The labels of the application's debug menu as it stands, in display order.
````

Before: `std::vector<std::string> menu_labels(dotio::Application &application) {`

## Line 1336

````cpp
/// The row `label` of the application's debug menu as it stands.
````

Before: `kinetra::DebugEntry menu_row(dotio::Application &application, std::string_view label) {`

## Line 1344

````cpp
// namespace
````

Before: `TEST_CASE(`

## Line 1394

````cpp
// The rows follow the headings SIMULATION and LAYERS.
````

Before: `REQUIRE(rows.size() >= 2 + expected.size());`

## Line 1402

````cpp
// A row switches the layer at its place in the enum, and nothing else.
````

Before: `auto after = dotio::Layers::all();`

## Line 1409

````cpp
// Only the layers drawn in the colors of their parts or states, and ALL BODIES, lack a swatch.
````

Before: `for (const auto &row : rows)`

## Line 1427

````cpp
// FORCES is drawn in the colors of its parts, so its own row has none; the parts are listed
````

Before: `const auto forces = menu_row(application, "FORCES");`

## Line 1428

````cpp
// while it is on, each on and with its color.
````

Before: `const auto forces = menu_row(application, "FORCES");`

## Line 1447

````cpp
// A part's row switches that part alone.
````

Before: `menu_row(application, "RESULT").action();`

## Line 1455

````cpp
// Off again, FORCES hides its parts and keeps what they were.
````

Before: `menu_row(application, "FORCES").action();`

## Line 1511

````cpp
// STRENGTH (#248) steps through the levels that run, from the original game's 0.
````

Before: `CHECK(menu_row(application, "STRENGTH").value() == "0");`

## Line 1515

````cpp
// Every row stops at a value the world can run with, however often it is clicked.
````

Before: `for (const char *label :`

## Line 1556

````cpp
// The new rate starts from the last tick and this frame runs none, so the blend is zero:
````

Before: `application.ups = dotio::Application::real_time_ups / 2;`

## Line 1557

````cpp
// the snapshots of the tick before would draw the player a whole tick behind.
````

Before: `application.ups = dotio::Application::real_time_ups / 2;`

## Line 1577

````cpp
// How far the player gets in a fifth of a second of frames at the given UPS. It
````

Before: `const auto travelled = [&](std::uint64_t ups) {`

## Line 1578

````cpp
// starts from the same open spot every time and stays within its cell, so neither a wall
````

Before: `const auto travelled = [&](std::uint64_t ups) {`

## Line 1579

````cpp
// nor the streaming of the world around the player can come in between.
````

Before: `const auto travelled = [&](std::uint64_t ups) {`

## Line 1593

````cpp
// A frame runs at most the tick limit; the rest of its backlog is dropped.
````

Before: `application.tick_limit = 2;`

## Line 1624

````cpp
/// A fight of seed 42 at the time's current speed, with the commands of each tick decided by
````

Before: `std::pair<std::uint64_t, int> timed_fight(int ticks,`

## Line 1625

````cpp
/// the number of ticks run before it, so a slowed run gets the same commands per tick: the
````

Before: `std::pair<std::uint64_t, int> timed_fight(int ticks,`

## Line 1626

````cpp
/// player circles and shoots at a turning aim. It runs at 64 UPS with frames of 1/64 second,
````

Before: `std::pair<std::uint64_t, int> timed_fight(int ticks,`

## Line 1627

````cpp
/// whose sums are exact, until `ticks` ticks ran, and returns the hash of the player and every
````

Before: `std::pair<std::uint64_t, int> timed_fight(int ticks,`

## Line 1628

````cpp
/// active enemy after each tick and the number of frames that took. `prepare` sets the time.
````

Before: `std::pair<std::uint64_t, int> timed_fight(int ticks,`

## Line 1669

````cpp
// Slow motion is a factor on the rate, not on the tick (SMB-M87/Kinetra-Lab#728): at 1/4 the
````

Before: `TEST_CASE("slow motion plays the fight of real time in more frames") {`

## Line 1670

````cpp
// same fight takes four times the frames and reaches exactly the same states, the player's
````

Before: `TEST_CASE("slow motion plays the fight of real time in more frames") {`

## Line 1671

````cpp
// included, because input is read every frame and applied on each tick.
````

Before: `TEST_CASE("slow motion plays the fight of real time in more frames") {`

## Line 1687

````cpp
// The input rule of #728: a held key acts on the stepped tick, as on a running one, and
````

Before: `TEST_CASE("a held key moves the player on a stepped tick as on a running one") {`

## Line 1688

````cpp
// on nothing while the game stands still.
````

Before: `TEST_CASE("a held key moves the player on a stepped tick as on a running one") {`

## Line 1772

````cpp
// The session pauses through the RUNNING row or an open settings panel: both set paused.
````

Before: `application.time().set_paused(true);`

## Line 1778

````cpp
// The GHOST CAMERA row sets ghost; the session starts the ghost at the player.
````

Before: `application.debug = application.ghost = true;`

## Line 1827

````cpp
// Portrait viewport uses the same proportional exclusion.
````

Before: `}`

## Line 1925

````cpp
// Enemies move after they are indexed, some by more than a cell, which rebuilds the
````

Before: `auto world = walled_world();`

## Line 1926

````cpp
// index. Every query must still hold each indexed enemy whose body overlaps its area
````

Before: `auto world = walled_world();`

## Line 1927

````cpp
// where it stands now, and list the pool slots ascending, each once.
````

Before: `auto world = walled_world();`

## Line 1935

````cpp
// A frozen and an inactive enemy stay out of the index, and so does a nonfinite one.
````

Before: `enemies[3].frozen = true;`

## Line 1947

````cpp
// One move in ten jumps by more than a cell.
````

Before: `const float scale = random() % 10 == 0 ? 4.f : 1.f;`

## Line 1967

````cpp
// A nonfinite area finds nothing, and a nonfinite move leaves the enemy out.
````

Before: `CHECK(neighbors.query({{std::numeric_limits<float>::infinity(), 0}, {0, 0}}).empty());`

## Line 1982

````cpp
// Each contact moves the enemy before the next is tested, so the order decides where it
````

Before: `for (const bool swapped : {false, true}) {`

## Line 1983

````cpp
// ends: slot 1 first, then slot 2, wherever they stand.
````

Before: `for (const bool swapped : {false, true}) {`

## Line 1999

````cpp
// Where the enemy stood before the pushes, then the pushes in either order.
````

Before: `const auto unpushed = enemy.body.position - enemy.separation();`

## Line 2019

````cpp
// Separation works on the held bodies, so a push also changes the neighbor's velocity by
````

Before: `auto world = fixture();`

## Line 2020

````cpp
// the contact's impulse. Every neighbor meets the enemy at the velocity of its move in this
````

Before: `auto world = fixture();`

## Line 2021

````cpp
// update, whatever the neighbors before pushed it by; afterwards the enemy's velocity is
````

Before: `auto world = fixture();`

## Line 2022

````cpp
// its displacement over the update.
````

Before: `auto world = fixture();`

## Line 2029

````cpp
// Both neighbors run into the enemy, so each contact exchanges an impulse.
````

Before: `enemies[1].body.velocity = {-3, 0};`

## Line 2038

````cpp
// The pushes again, from where the enemy stood before them, at the velocity of its move.
````

Before: `const auto unpushed = enemy.body.position - enemy.separation();`

## Line 2180

````cpp
// Speed gained and speed lost are both proportional, so the distance scales with it.
````

Before: `CHECK_MESSAGE(std::abs(doubled - 2 * normal) < 0.01f * normal,`

## Line 2257

````cpp
// A corridor along row 10 that a single wall cell at column 21 cuts in two.
````

Before: `carve(world->grid(), 10, 10, 10, 20);`

## Line 2266

````cpp
// Without fear an attacker charges the player instead of keeping its distance.
````

Before: `enter(enemy, AiState::attack);`

## Line 2270

````cpp
// Different starts make the last and longest step meet the wall at different depths.
````

Before: `for (int start = 0; start < 50; start += 5) {`

## Line 2282

````cpp
// Contact resolution leaves a body a fraction of a pixel inside the face it hit.
````

Before: `CHECK_MESSAGE(deepest < 1, "An enemy at the largest accepted speed got into a wall");`

## Line 2342

````cpp
// The room's west face.
````

Before: `auto &enemy = wanderer(*world, cell_center(20, 12), std::numbers::pi_v<float>);`

## Line 2345

````cpp
// Furthest the enemy got from the wall again after its nearest approach.
````

Before: `for (int second = 0; second < 5; ++second) {`

## Line 2386

````cpp
// Toward the corner of a room at its top right, from straight at one wall to straight at the other.
````

Before: `for (const float heading : {0.f, -pi / 8, -pi / 4, -3 * pi / 8, -pi / 2}) {`

## Line 2395

````cpp
// Furthest the enemy got from the corner again after its closest approach.
````

Before: `int sharp_turns = 0;`

## Line 2410

````cpp
// Drift and a side feeler turn less than this per update; a blocked forward feeler more.
````

Before: `sharp_turns += std::abs(std::remainder(enemy.wander_heading - facing, 2 * pi)) > 0.75f;`

## Line 2413

````cpp
// The enemy starts at rest.
````

Before: `slowest_half_second = std::min(slowest_half_second, walked);`

## Line 2453

````cpp
// In the middle of the room no feeler touches a wall and the heading is left alone.
````

Before: `CHECK_MESSAGE((blocked_feelers(enemy) == std::array{false, false, false}),`

## Line 2459

````cpp
// Along the east wall, close enough for the side feeler toward it only.
````

Before: `const float east_wall = 31 * cell;`

## Line 2471

````cpp
// Straight at the east wall: the forward feeler is blocked and the heading turns until it is free.
````

Before: `enemy.body.position = {east_wall - 50, cell_center(20, 30).y};`

## Line 2479

````cpp
// The smallest turn points at the wall on both sides; the second is free on the preferred side.
````

Before: `CHECK_MESSAGE(std::abs(enemy.wander_heading - dotio::wander_fan_rad[1]) < 0.0001f,`

## Line 2484

````cpp
// In the room's top right corner the preferred side is walled in, so the other side wins and
````

Before: `enemy.body.position = cell_center(10, 30);`

## Line 2485

````cpp
// becomes the preferred one.
````

Before: `enemy.body.position = cell_center(10, 30);`

## Line 2500

````cpp
// One wanderer in a room; the rest of the world is the same in every run.
````

Before: `const auto wander = [](std::uint32_t seed) {`

## Line 2527

````cpp
// The random goal can be the enemy's own cell, which gives an empty path; the next
````

Before: `int updates = 0;`

## Line 2528

````cpp
// decision tick plans again.
````

Before: `int updates = 0;`

## Line 2599

````cpp
/// A Medium application after `updates` updates at real time, so enemies have spawned; debug
````

Before: `std::unique_ptr<dotio::Application> started(kinetra::Camera2D &camera, int updates = 240) {`

## Line 2600

````cpp
/// on, as the AIDS layer and the ghost camera need.
````

Before: `std::unique_ptr<dotio::Application> started(kinetra::Camera2D &camera, int updates = 240) {`

## Line 2610

````cpp
/// Selects the first live enemy that is not frozen and returns its slot.
````

Before: `std::size_t select_first(dotio::Application &application) {`

## Line 2622

````cpp
// namespace
````

Before: `TEST_CASE("the systems section lists every system that may be switched off in tick order, all on") {`

## Line 2625

````cpp
// game_systems names every system of GameTick once, at its index.
````

Before: `static_assert(dotio::game_systems.size() == dotio::GameTick::size);`

## Line 2684

````cpp
// PASS ENEMIES has no row; a reset switches it on as well.
````

Before: `application.game_tick().disable(5);`

## Line 2705

````cpp
// Every row clicked twice before the first update: the recorded fingerprint.
````

Before: `CHECK(scripted_run(42, 30, nullptr, dotio::Difficulty::medium, [](dotio::Application &application) {`

## Line 2782

````cpp
// Nothing is selected: no enemy is aided.
````

Before: `application->advance(dotio::Application::tick_seconds, {}, camera);`

## Line 2793

````cpp
// Outside Debug Mode nothing is drawn, so nothing is recorded.
````

Before: `application->debug = false;`

## Line 2806

````cpp
// Three simulated seconds and more: the trail keeps the last three.
````

Before: `for (int update = 0; update < 240; ++update) {`

## Line 2817

````cpp
// Drawn between the last two updates, within one update's move of where it is.
````

Before: `CHECK(kinetra::distance(trail->points().back(),`

## Line 2822

````cpp
// The ghost camera wins, and the camera returns to the player when the selection ends.
````

Before: `application->ghost = true;`

## Line 2857

````cpp
// A death keeps the difficulty: the next life is at LEGENDARY too.
````

Before: `world->reset();`
