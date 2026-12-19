# Comments of labs/demo/tests/scene_characterization_tests.cpp

Raw material, not published: the comments removed from `labs/demo/tests/scene_characterization_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Characterization of the Demo's scene before its classes are split
````

Before: `#include "demo/debug/menu.h"`

## Line 2

````cpp
// (https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-11-30-refactor-program#demo).
````

Before: `#include "demo/debug/menu.h"`

## Line 3

````cpp
//
````

Before: `#include "demo/debug/menu.h"`

## Line 4

````cpp
// The crowd characterization pins the motion of Terrain's crowd. This suite pins what it
````

Before: `#include "demo/debug/menu.h"`

## Line 5

````cpp
// leaves out: all ten authored scenarios, legacy steering, PASSING on, and the player's
````

Before: `#include "demo/debug/menu.h"`

## Line 6

````cpp
// route with teleports, a selection and the camera lock. Each case drives a seeded
````

Before: `#include "demo/debug/menu.h"`

## Line 7

````cpp
// Application frame by frame, one tick per frame, checks the crowd invariants after every
````

Before: `#include "demo/debug/menu.h"`

## Line 8

````cpp
// frame and must reproduce a recorded line. The line ends in a 64-bit fingerprint of the
````

Before: `#include "demo/debug/menu.h"`

## Line 9

````cpp
// whole state after every frame: every body of the world, every agent with its route, the
````

Before: `#include "demo/debug/menu.h"`

## Line 10

````cpp
// player's route and goal, the selection, the passing plans and events, the showcase's
````

Before: `#include "demo/debug/menu.h"`

## Line 11

````cpp
// stops and slots, the recorded forces and aids, and the camera. Before it stand counts of
````

Before: `#include "demo/debug/menu.h"`

## Line 12

````cpp
// what the run exercised, and every case requires the counts it is about, so a line
````

Before: `#include "demo/debug/menu.h"`

## Line 13

````cpp
// cannot pin a run in which its subject never occurred.
````

Before: `#include "demo/debug/menu.h"`

## Line 14

````cpp
//
````

Before: `#include "demo/debug/menu.h"`

## Line 15

````cpp
// A behavior-preserving refactor leaves every line unchanged; a deliberate change updates
````

Before: `#include "demo/debug/menu.h"`

## Line 16

````cpp
// the line and says why in the commit message. Set KINETRA_PRINT_GOLDEN=1 to print the
````

Before: `#include "demo/debug/menu.h"`

## Line 17

````cpp
// current lines; the run still compares. The lines hold on every platform CI tests, as
````

Before: `#include "demo/debug/menu.h"`

## Line 18

````cpp
// the crowd characterization's do.
````

Before: `#include "demo/debug/menu.h"`

## Line 46

````cpp
/// Seed of every authored run; Chaos takes its roaming points from it.
````

Before: `constexpr std::uint32_t authored_seed = 42;`

## Line 48

````cpp
/// Frames of an authored run: 20 simulated seconds, enough for every shuttle to turn.
````

Before: `constexpr int authored_frames = 2400;`

## Line 51

````cpp
/// What a run exercised, summed over its frames, and the fingerprint of its states.
````

Before: `struct Recording {`

## Line 53

````cpp
/// Agents and world bodies at the end.
````

Before: `std::size_t agents{}, bodies{};`

## Line 55

````cpp
/// Frames after which the world held another number of bodies: streaming changed them. The
````

Before: `std::size_t renumbered{};`

## Line 56

````cpp
/// name in the line is older than the world's handles, from when streaming renumbered.
````

Before: `std::size_t renumbered{};`

## Line 58

````cpp
/// Waypoints ahead of the agents, and agents whose avoidance met its limit.
````

Before: `std::size_t waypoints{}, limited{};`

## Line 60

````cpp
/// Passing plans formed and ended, and plans active.
````

Before: `std::size_t formed{}, ended{}, plans{};`

## Line 62

````cpp
/// Frames in which the player had a route, teleports that succeeded, and frames with a
````

Before: `std::size_t walked{}, teleports{}, selected{}, locked{};`

## Line 63

````cpp
/// selected agent and with the camera on it.
````

Before: `std::size_t walked{}, teleports{}, selected{}, locked{};`

## Line 65

````cpp
/// Recorded steering forces and motion aids.
````

Before: `std::size_t forces{}, aids{};`

## Line 80

````cpp
/// Adds a count, an index or a flag.
````

Before: `void add(Fingerprint &state, std::size_t value) {`

## Line 95

````cpp
/// Adds the mover index of body `body`, or `none` for no body: how the recording names a
````

Before: `void add_mover(Fingerprint &state, const demo::Simulation &scene, std::optional<kinetra::BodyHandle> body,`

## Line 96

````cpp
/// body, the same number for as long as no mover is evicted.
````

Before: `void add_mover(Fingerprint &state, const demo::Simulation &scene, std::optional<kinetra::BodyHandle> body,`

## Line 102

````cpp
/// Adds every body of the world in the world's order, the terrain included, so a change of the
````

Before: `void add_world(Recording &recording, const demo::Simulation &scene) {`

## Line 103

````cpp
/// content of the bodies or of their order shows: physics visits the bodies in that order, and
````

Before: `void add_world(Recording &recording, const demo::Simulation &scene) {`

## Line 104

````cpp
/// a change of the order of the world's calls (add, insert, evict, remove) changes it.
````

Before: `void add_world(Recording &recording, const demo::Simulation &scene) {`

## Line 130

````cpp
/// Adds every agent with its route, the player's route and the selection.
````

Before: `void add_population(Recording &recording, const demo::Simulation &scene) {`

## Line 160

````cpp
/// Adds the passing plans and the events of the last tick.
````

Before: `void add_passing(Recording &recording, const demo::Simulation &scene) {`

## Line 187

````cpp
/// Adds where the showcase sends its agents: the stops of a shuttle, and the slots and
````

Before: `void add_showcase(Recording &recording, const demo::Simulation &scene) {`

## Line 188

````cpp
/// lures of Fleet and Swarm, the two scenarios whose agents follow lures.
````

Before: `void add_showcase(Recording &recording, const demo::Simulation &scene) {`

## Line 206

````cpp
/// Adds the steering forces and motion aids that the last tick recorded.
````

Before: `void add_recorded(Recording &recording, const demo::Simulation &scene) {`

## Line 245

````cpp
/// One seeded run.
````

Before: `struct Run {`

## Line 248

````cpp
/// Initial agents of Terrain; an authored scenario has its own.
````

Before: `int agent_count{};`

## Line 252

````cpp
/// Fills the intent of one frame, seeing the state before it; none is an idle player.
````

Before: `std::function<void(int frame, const Application &, const Camera2D &, FrameCommands &)> script{};`

## Line 254

````cpp
/// Changes the new application before the first frame, as a debug-menu click would; none
````

Before: `std::function<void(Application &)> prepare{};`

## Line 255

````cpp
/// leaves it as constructed.
````

Before: `std::function<void(Application &)> prepare{};`

## Line 259

````cpp
/// Runs `run` with the invariant checks and adds the state after every frame.
````

Before: `Recording record(const Run &run) {`

## Line 298

````cpp
/// Records `run` and compares its line with `expected`.
````

Before: `Recording check(std::string_view name, const Run &run, const std::string &expected) {`

## Line 305

````cpp
/// The authored scenario `scenario` with an idle player and the default settings.
````

Before: `Recording check_authored(Scenario scenario, const std::string &expected) {`

## Line 310

````cpp
/// Legacy steering for the whole run, with every force and aid recorded: the path that
````

Before: `void legacy(int, const Application &, const Camera2D &, FrameCommands &commands) {`

## Line 311

````cpp
/// kinetra::steer_forces() takes, which the default runs leave out.
````

Before: `void legacy(int, const Application &, const Camera2D &, FrameCommands &commands) {`

## Line 318

````cpp
/// `scenario` under legacy steering; requires that forces and aids were recorded.
````

Before: `Recording check_legacy(Scenario scenario, const std::string &expected) {`

## Line 327

````cpp
/// Terrain under legacy steering: the player walks east and then north, so chunks stream in
````

Before: `void legacy_terrain(int frame, const Application &application, const Camera2D &camera,`

## Line 328

````cpp
/// and streaming evicts movers and swaps terrain, and twice every awake agent is commanded to a point, so
````

Before: `void legacy_terrain(int frame, const Application &application, const Camera2D &camera,`

## Line 329

````cpp
/// agents travel along routes as well as wander.
````

Before: `void legacy_terrain(int frame, const Application &application, const Camera2D &camera,`

## Line 338

````cpp
/// PASSING on for the whole run, with the forces and aids of reciprocal avoidance recorded.
````

Before: `void passing(int, const Application &, const Camera2D &, FrameCommands &commands) {`

## Line 345

````cpp
/// `scenario` with PASSING on, under legacy steering too with `also_legacy`, after `prepare`;
````

Before: `void check_passing(Scenario scenario, bool also_legacy, const std::string &expected,`

## Line 346

````cpp
/// requires that plans formed and ended.
````

Before: `void check_passing(Scenario scenario, bool also_legacy, const std::string &expected,`

## Line 364

````cpp
/// The ghost camera of Debug Mode, in which a click teleports the player.
````

Before: `void ghost(FrameCommands &commands) {`

## Line 369

````cpp
/// A click of `action` on the world point `point`, as the camera shows it before the frame.
````

Before: `PointerCommand click(PointerAction action, const Camera2D &camera, Vec2 point) {`

## Line 374

````cpp
/// The agents of the scene that are awake, as indices into the population's agents.
````

Before: `std::vector<std::size_t> awake_agents(const demo::Simulation &scene) {`

## Line 383

````cpp
/// Passing in streamed Terrain. Every two seconds a pair of awake agents is sent to each
````

Before: `void terrain_passing(int frame, const Application &application, const Camera2D &camera,`

## Line 384

````cpp
/// other's place with four clicks, as a user would: select the one, command it beside the
````

Before: `void terrain_passing(int frame, const Application &application, const Camera2D &camera,`

## Line 385

````cpp
/// other, select the other, command it beside the first. They meet head-on on commanded
````

Before: `void terrain_passing(int frame, const Application &application, const Camera2D &camera,`

## Line 386

````cpp
/// travel. The player walks north meanwhile, so terrain streams and movers are evicted while
````

Before: `void terrain_passing(int frame, const Application &application, const Camera2D &camera,`

## Line 387

````cpp
/// plans are active.
````

Before: `void terrain_passing(int frame, const Application &application, const Camera2D &camera,`

## Line 398

````cpp
// Each round takes the next pair from the two ends of the awake agents.
````

Before: `const std::size_t round = std::size_t(frame / 240) % (awake.size() / 2);`

## Line 402

````cpp
// A click within one unit of an agent selects it, so a command lands beside it.
````

Before: `const Vec2 beside{1.5f, 0};`

## Line 408

````cpp
/// Where the first awake agent of the scene is; the player's place when none is awake.
````

Before: `Vec2 first_awake_agent(const demo::Simulation &scene) {`

## Line 415

````cpp
/// The player's route through streamed Terrain. The ghost camera drifts east and three
````

Before: `void terrain_route(int frame, const Application &application, const Camera2D &camera,`

## Line 416

````cpp
/// clicks try a teleport there; the player then walks to two far points, so chunks stream
````

Before: `void terrain_route(int frame, const Application &application, const Camera2D &camera,`

## Line 417

````cpp
/// in and out and the route is planned again, teleports from the middle of a walk, walks
````

Before: `void terrain_route(int frame, const Application &application, const Camera2D &camera,`

## Line 418

````cpp
/// on, and a held direction cancels the route. Then a click selects an agent, the camera
````

Before: `void terrain_route(int frame, const Application &application, const Camera2D &camera,`

## Line 419

````cpp
/// locks on it, a second click commands it, and the selection is cleared.
````

Before: `void terrain_route(int frame, const Application &application, const Camera2D &camera,`

## Line 455

````cpp
/// The player's route through the labyrinth: a walk to the far corner, a teleport from the
````

Before: `void maze_route(int frame, const Application &, const Camera2D &camera, FrameCommands &commands) {`

## Line 456

````cpp
/// middle of it into another corridor, and the walk again from there.
````

Before: `void maze_route(int frame, const Application &, const Camera2D &camera, FrameCommands &commands) {`

## Line 469

````cpp
/// The recorded line of Corridor with PASSING on.
````

Before: `const std::string corridor_passing =`

## Line 474

````cpp
/// Opens the debug menu's SYSTEMS section of `application` and clicks every system row twice,
````

Before: `void click_system_rows_twice(Application &application) {`

## Line 475

````cpp
/// as a user would before the first frame.
````

Before: `void click_system_rows_twice(Application &application) {`

## Line 493

````cpp
// namespace
````

Before: `TEST_CASE("Gravity reproduces its recorded characterization") {`

## Line 495

````cpp
// The ten authored scenarios, each for 20 simulated seconds with an idle player and the
````

Before: `TEST_CASE("Gravity reproduces its recorded characterization") {`

## Line 496

````cpp
// default settings: reciprocal avoidance, PASSING off, nothing recorded.
````

Before: `TEST_CASE("Gravity reproduces its recorded characterization") {`

## Line 559

````cpp
// Legacy steering, with every steering force and motion aid recorded and mixed.
````

Before: `TEST_CASE("Terrain under legacy steering reproduces its recorded characterization") {`

## Line 601

````cpp
// PASSING on: the showcase's commands are commanded travel, so opposing agents agree on
````

Before: `TEST_CASE("Corridor with passing reproduces its recorded characterization") {`

## Line 602

````cpp
// lanes. Each run must form and end plans.
````

Before: `TEST_CASE("Corridor with passing reproduces its recorded characterization") {`

## Line 636

````cpp
// The player's route, with teleports, a selection and the camera lock.
````

Before: `TEST_CASE("the player's route through streamed Terrain with teleports reproduces its recorded "`

## Line 659

````cpp
// The debug menu's SYSTEMS rows (demo::tick_systems): a system switched off is a debug
````

Before: `TEST_CASE("a seeded run keeps the crowd invariants with each system off alone") {`

## Line 660

````cpp
// function, so these runs pin only that a run goes on and that switching back changes nothing.
````

Before: `TEST_CASE("a seeded run keeps the crowd invariants with each system off alone") {`

## Line 671

````cpp
// A showcase with PASSING on, and streamed Terrain with commands, a walk and a selection.
````

Before: `CHECK_NOTHROW(`

## Line 686

````cpp
// The pipeline's rule for a setting that switches a behavior: PASSING off and its system off
````

Before: `TEST_CASE("PASSING off and the passing system off give the same run") {`

## Line 687

````cpp
// give the same run (refactor program, "The pipeline").
````

Before: `TEST_CASE("PASSING off and the passing system off give the same run") {`

## Line 691

````cpp
// The motion of every mover after every frame of Corridor, and how many plans and events
````

Before: `const auto run = [](bool setting, bool system) {`

## Line 692

````cpp
// there were, with the PASSING setting and the passing system as given.
````

Before: `const auto run = [](bool setting, bool system) {`

## Line 714

````cpp
// With both on, agents agree on lanes and move otherwise.
````

Before: `const auto both_on = run(true, true);`
