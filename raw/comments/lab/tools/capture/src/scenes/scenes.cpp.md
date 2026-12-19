# Comments of tools/capture/src/scenes/scenes.cpp

Raw material, not published: the comments removed from `tools/capture/src/scenes/scenes.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 55

````cpp
/// Window size of a screenshot, and of a clip: clips are rendered at their final size, so
````

Before: `constexpr int shot_width = 1920, shot_height = 1080, clip_width = 960, clip_height = 540;`

## Line 56

````cpp
/// small text stays legible in the GIF.
````

Before: `constexpr int shot_width = 1920, shot_height = 1080, clip_width = 960, clip_height = 540;`

## Line 58

````cpp
/// Length of a clip in frames: four seconds at 15 frames per second.
````

Before: `constexpr int clip_frames = 60;`

## Line 60

````cpp
/// Lengths of the Demo scenario clips from their start: Gravity until its shapes rest (8 s),
````

Before: `constexpr int demo_gravity_frames = 120, demo_maze_frames = 480, demo_doorway_frames = 120,`

## Line 61

````cpp
/// Maze until the player has walked the route and stands at its goal (32 s). A scenario whose
````

Before: `constexpr int demo_gravity_frames = 120, demo_maze_frames = 480, demo_doorway_frames = 120,`

## Line 62

````cpp
/// groups turn together lasts its first leg and the pause, until the groups turn back, so
````

Before: `constexpr int demo_gravity_frames = 120, demo_maze_frames = 480, demo_doorway_frames = 120,`

## Line 63

````cpp
/// the GIF loops as the scenario repeats: Doorway 8 s, Corridor 13.6 s, Crossing 11 s, Circle
````

Before: `constexpr int demo_gravity_frames = 120, demo_maze_frames = 480, demo_doorway_frames = 120,`

## Line 64

````cpp
/// 9.6 s, Bottleneck 13.6 s. Chaos, Fleet and Swarm run 12 s: Fleet's formations meet once
````

Before: `constexpr int demo_gravity_frames = 120, demo_maze_frames = 480, demo_doorway_frames = 120,`

## Line 65

````cpp
/// and Swarm's lure crosses its pillar.
````

Before: `constexpr int demo_gravity_frames = 120, demo_maze_frames = 480, demo_doorway_frames = 120,`

## Line 69

````cpp
/// Length of the Dotio debug clip and the i4sim clips: twelve seconds. Long enough for a
````

Before: `constexpr int long_clip_frames = 180;`

## Line 70

````cpp
/// Dotio enemy to run for shelter, reload and come back, and for an i4sim mover to cross
````

Before: `constexpr int long_clip_frames = 180;`

## Line 71

````cpp
/// its floor at the session's own speed.
````

Before: `constexpr int long_clip_frames = 180;`

## Line 73

````cpp
/// Clip frames per second.
````

Before: `constexpr int clip_fps = Stage::clip_fps;`

## Line 75

````cpp
/// Seconds a session runs before it is captured, so agents and enemies are under way. Dotio's
````

Before: `constexpr double warm_up_seconds = 2, dotio_warm_up_seconds = 8;`

## Line 76

````cpp
/// enemies first have to find the player.
````

Before: `constexpr double warm_up_seconds = 2, dotio_warm_up_seconds = 8;`

## Line 78

````cpp
/// Steps of session time per second.
````

Before: `constexpr int steps_per_second = clip_fps * Stage::steps_per_frame;`

## Line 80

````cpp
/// Steps a long clip records.
````

Before: `constexpr int long_clip_steps = long_clip_frames * Stage::steps_per_frame;`

## Line 82

````cpp
/// Seconds of the captured i4sim floor that are searched for its busiest stretch. The floor
````

Before: `constexpr int i4sim_search_seconds = 150;`

## Line 83

````cpp
/// needs about a minute before most movers have work.
````

Before: `constexpr int i4sim_search_seconds = 150;`

## Line 85

````cpp
/// Wheel notches the Dotio debug scenes zoom out: the screenshot for a wider view of the
````

Before: `constexpr float dotio_debug_zoom_out = -3, dotio_debug_clip_zoom_out = -9;`

## Line 86

````cpp
/// agents, the clip far enough to show the whole area the enemies spawn in.
````

Before: `constexpr float dotio_debug_zoom_out = -3, dotio_debug_clip_zoom_out = -9;`

## Line 88

````cpp
/// Longest a Dotio screenshot waits for an enemy in sight with a bolt on its way, in seconds.
````

Before: `constexpr int dotio_fight_wait_seconds = 20;`

## Line 90

````cpp
/// Longest the Dotio debug clip waits for an enemy to recover before it records anyway, in
````

Before: `constexpr int dotio_recovery_wait_seconds = 60;`

## Line 91

````cpp
/// seconds. A recovery needs nine shots at the player; it usually comes within twenty.
````

Before: `constexpr int dotio_recovery_wait_seconds = 60;`

## Line 93

````cpp
/// How far inside the window that enemy has to be, as a share of the window's height from
````

Before: `constexpr float dotio_recovery_margin = 0.2f;`

## Line 94

````cpp
/// every edge: it runs for shelter, and from the edge it would leave the clip at once.
````

Before: `constexpr float dotio_recovery_margin = 0.2f;`

## Line 97

````cpp
/// dotio-end-screen-clip: the player's health after the warm-up, one arrow's worth (an arrow takes
````

Before: `constexpr float dotio_end_health = 10;`

## Line 98

````cpp
/// 10), the longest it waits for the death, and the seconds the clip shows before and after it:
````

Before: `constexpr float dotio_end_health = 10;`

## Line 99

````cpp
/// 1.3 s of slow-down and freeze, the fade, and the card.
````

Before: `constexpr float dotio_end_health = 10;`

## Line 105

````cpp
/// A point at a fraction of the window, for clicks and aiming.
````

Before: `Vec2 at(const Stage &stage, float x, float y) {`

## Line 110

````cpp
// Launcher pages.
````

Before: `void launcher_menu(Stage &stage, std::initializer_list<std::size_t> cards = {}) {`

## Line 112

````cpp
/// The launcher's menu after `cards`: each the card that Right focuses and Enter starts, from
````

Before: `void launcher_menu(Stage &stage, std::initializer_list<std::size_t> cards = {}) {`

## Line 113

````cpp
/// the application list down, so {3} is Evo's page of worlds.
````

Before: `void launcher_menu(Stage &stage, std::initializer_list<std::size_t> cards = {}) {`

## Line 128

````cpp
/// A variant's value is its row.
````

Before: `constexpr std::size_t row(Variant variant) {`

## Line 134

````cpp
// The pointer rests on DEMO: its overlay grows over the card with the card's still.
````

Before: `kinetra::LaunchMenu menu(launcher_choices());`

## Line 156

````cpp
// Demo: starts in Debug Mode with its default layers on; the normal view turns it off.
````

Before: `void demo_walk(Stage &stage, int frame) {`

## Line 158

````cpp
/// The player walks to a point on the right, then to one on the lower left: the button
````

Before: `void demo_walk(Stage &stage, int frame) {`

## Line 159

````cpp
/// goes down there for one frame.
````

Before: `void demo_walk(Stage &stage, int frame) {`

## Line 181

````cpp
// The debug menu with its MOTION section: the values that can be tuned while it runs.
````

Before: `stage.toggle_debug_menu();`

## Line 188

````cpp
/// Wheel notches the aids screenshots zoom in, so one body and its neighbors fill the view.
````

Before: `constexpr float aids_zoom_in = 6;`

## Line 190

````cpp
/// Longest the aids screenshots run for an encounter, in steps: a minute.
````

Before: `constexpr int aids_step_limit = 3600;`

## Line 193

````cpp
/// Demo's AIDS for the agent nearest the middle of the view: its encounter, the velocity it
````

Before: `void demo_aids(Stage &stage) {`

## Line 194

````cpp
/// wants, its trail and what it senses, with the inspector on the right and LAYERS open.
````

Before: `void demo_aids(Stage &stage) {`

## Line 215

````cpp
// Three seconds for a whole trail, then the first moment the agent answers a neighbor.
````

Before: `stage.wait(3);`

## Line 230

````cpp
/// Where the Maze clip clicks, in world units: a cell across the labyrinth from the player,
````

Before: `constexpr Vec2 demo_maze_goal{16, 8};`

## Line 231

````cpp
/// so the route winds through it.
````

Before: `constexpr Vec2 demo_maze_goal{16, 8};`

## Line 234

````cpp
/// Records `frames` of Demo's `scenario` from its start, in Debug Mode as it starts. The
````

Before: `void demo_scenario_clip(Stage &stage, demo::Scenario scenario, int frames) {`

## Line 235

````cpp
/// Maze clip clicks demo_maze_goal in its first frame, so the player walks the route, and
````

Before: `void demo_scenario_clip(Stage &stage, demo::Scenario scenario, int frames) {`

## Line 236

````cpp
/// throws std::runtime_error when the click set no goal or the clip ended before the player
````

Before: `void demo_scenario_clip(Stage &stage, demo::Scenario scenario, int frames) {`

## Line 237

````cpp
/// arrived: a missed click or a slower walk would otherwise leave a clip that stops halfway.
````

Before: `void demo_scenario_clip(Stage &stage, demo::Scenario scenario, int frames) {`

## Line 263

````cpp
// Dotio: debug is opt-in; the debug view turns on Debug Mode and every visual row. The player
````

Before: `void dotio_shoot(Stage &stage, int frame) {`

## Line 264

````cpp
// is scripted against the world of the running session (dotio_player.h) instead of along a
````

Before: `void dotio_shoot(Stage &stage, int frame) {`

## Line 265

````cpp
// fixed timeline, so it reacts to the enemies it meets without knowing their moves ahead.
````

Before: `void dotio_shoot(Stage &stage, int frame) {`

## Line 267

````cpp
/// Aims the pointer at the enemy the scripted player would shoot (dotio_aim) and holds the
````

Before: `void dotio_shoot(Stage &stage, int frame) {`

## Line 268

````cpp
/// fire button for the first half of every second, so mana lasts and bolts are in the air.
````

Before: `void dotio_shoot(Stage &stage, int frame) {`

## Line 269

````cpp
/// Without an enemy in sight the pointer rests and the player holds fire.
````

Before: `void dotio_shoot(Stage &stage, int frame) {`

## Line 277

````cpp
/// The four directions the scripted player moves in, in turn.
````

Before: `constexpr Key dotio_route[]{Key::d, Key::s, Key::a, Key::w};`

## Line 280

````cpp
/// The player runs a square through the corridors, one second per side, and shoots at the
````

Before: `void dotio_play(Stage &stage, int frame) {`

## Line 281

````cpp
/// enemies it sees.
````

Before: `void dotio_play(Stage &stage, int frame) {`

## Line 287

````cpp
/// The player of the debug clip holds its ground, so paths and sight lines stay readable:
````

Before: `void dotio_sidestep(Stage &stage, int frame) {`

## Line 288

````cpp
/// every two seconds it sidesteps for half a second, in turn right, down, left and up.
````

Before: `void dotio_sidestep(Stage &stage, int frame) {`

## Line 297

````cpp
/// Turns on Debug Mode with Shift+Ctrl and clicks dotio_debug_clicks: INVULNERABLE and every
````

Before: `void dotio_debug_view(Stage &stage, float notches) {`

## Line 298

````cpp
/// layer of the debug menu. Then zooms `notches` wheel notches (negative zooms out). Leaves
````

Before: `void dotio_debug_view(Stage &stage, float notches) {`

## Line 299

````cpp
/// the menu open on its LAYERS section and the pointer in the field.
````

Before: `void dotio_debug_view(Stage &stage, float notches) {`

## Line 308

````cpp
/// Frames the Dotio warm-up plays; a scene that plays on continues the count from here.
````

Before: `constexpr int dotio_warm_up_frames = static_cast<int>(dotio_warm_up_seconds * clip_fps);`

## Line 319

````cpp
/// Whether the player has an enemy in sight and a bolt on its way to it.
````

Before: `bool dotio_fight_in_view(Stage &stage) {`

## Line 329

````cpp
/// Takes the screenshot of a started Dotio scene at a moment that shows the game: the player
````

Before: `void dotio_shot(Stage &stage) {`

## Line 330

````cpp
/// plays on until it shoots at an enemy in sight. The pointer then leaves the spot the
````

Before: `void dotio_shot(Stage &stage) {`

## Line 331

````cpp
/// player aimed at, because over the open debug menu it would highlight a row.
````

Before: `void dotio_shot(Stage &stage) {`

## Line 351

````cpp
/// Dotio's AIDS for the awake enemy nearest the player, with LOCKED on, so the camera follows
````

Before: `void dotio_aids(Stage &stage) {`

## Line 352

````cpp
/// it: the velocity it wants, its trail, the neighbor cells it searches and the enemies it
````

Before: `void dotio_aids(Stage &stage) {`

## Line 353

````cpp
/// touches, with the inspector on the right and LAYERS open.
````

Before: `void dotio_aids(Stage &stage) {`

## Line 373

````cpp
// Three seconds for a whole trail; the player stands still, so the fight stays readable.
````

Before: `stage.wait(3);`

## Line 395

````cpp
/// The center of the screen element with `card` in the Lab session's last frame. Throws
````

Before: `Vec2 shown_center(const Stage &stage, std::string_view card, std::string_view scene) {`

## Line 396

````cpp
/// std::runtime_error naming `scene` when none shows it.
````

Before: `Vec2 shown_center(const Stage &stage, std::string_view card, std::string_view scene) {`

## Line 404

````cpp
/// The HUD's grips in play (SMB-M87/Kinetra-Lab#943): the map's grip drags the small map to the
````

Before: `void dotio_hud_grips(Stage &stage) {`

## Line 405

````cpp
/// bottom left, its % button fades it to 70 and 40 percent, the bars' grip drags them to the top
````

Before: `void dotio_hud_grips(Stage &stage) {`

## Line 406

````cpp
/// middle, and - folds the map against the nearest side edge. The world runs on; no press
````

Before: `void dotio_hud_grips(Stage &stage) {`

## Line 407

````cpp
/// shoots.
````

Before: `void dotio_hud_grips(Stage &stage) {`

## Line 411

````cpp
// One clip, in parts: a drag presses on a grip, moves to `to` for a second and lets go; a
````

Before: `struct Part {`

## Line 412

````cpp
// press clicks a button; each part ends with a rest. A part finds its element when it starts.
````

Before: `struct Part {`

## Line 454

````cpp
/// The debug clip shows the AI cycle from a wide view with the menu closed. The player first
````

Before: `void dotio_debug_clip(Stage &stage) {`

## Line 455

````cpp
/// holds fire until an enemy has spent its ammunition on it and runs for shelter (Recover),
````

Before: `void dotio_debug_clip(Stage &stage) {`

## Line 456

````cpp
/// because one that is shot at from the start dies long before. Then it shoots back, and
````

Before: `void dotio_debug_clip(Stage &stage) {`

## Line 457

````cpp
/// the clip shows the flight, the reload out of sight and the return.
````

Before: `void dotio_debug_clip(Stage &stage) {`

## Line 477

````cpp
/// The end of a Dotio round for the release video (#476, D9): the player walks its square and
````

Before: `void dotio_end_screen(Stage &stage) {`

## Line 478

````cpp
/// shoots as in dotio-clip, with one hit of health left after the warm-up, until an arrow ends
````

Before: `void dotio_end_screen(Stage &stage) {`

## Line 479

````cpp
/// the round in AfterDeath::wait. The clip starts dotio_end_lead_seconds before the death and
````

Before: `void dotio_end_screen(Stage &stage) {`

## Line 480

````cpp
/// shows the slow-down, the freeze and the end screen. The run is played once to find the death,
````

Before: `void dotio_end_screen(Stage &stage) {`

## Line 481

````cpp
/// then again from the start to record: the seed and the script make both runs alike.
````

Before: `void dotio_end_screen(Stage &stage) {`

## Line 499

````cpp
// After the death the script holds nothing: the player is inert, and the card waits.
````

Before: `stage.record(lead + static_cast<int>(dotio_end_after_seconds * clip_fps), [&](int frame) {`

## Line 508

````cpp
// i4sim: the screenshots and clips show the captured blueprint (i4sim_capture_blueprint), with
````

Before: `enum class I4simView {`

## Line 509

````cpp
// the Reciprocal profile and plain A*, running at the session's own rate. Debug Mode is on at the start.
````

Before: `enum class I4simView {`

## Line 511

````cpp
/// What an i4sim capture shows around the floor.
````

Before: `enum class I4simView {`

## Line 513

````cpp
/// Debug Mode off: the floor, the labels and the statistics.
````

Before: `normal,`

## Line 515

````cpp
/// Debug Mode with the default layers, the debug menu closed.
````

Before: `debug,`

## Line 517

````cpp
/// Debug Mode with the debug menu open on LAYERS: every part and its swatch.
````

Before: `debug_with_layers,`

## Line 521

````cpp
/// The step after Space at which the busiest stretch of a long clip begins on the captured
````

Before: `int i4sim_busy_start() {`

## Line 522

````cpp
/// floor, on a whole second: the twelve seconds in which most movers drive. Measured in a
````

Before: `int i4sim_busy_start() {`

## Line 523

````cpp
/// headless run of the same floor (busy_stretch.h), so it follows the simulation.
````

Before: `int i4sim_busy_start() {`

## Line 530

````cpp
/// Loads `blueprint` paused and chooses its motion settings, in Debug Mode: the settings are
````

Before: `void i4sim_load(Stage &stage, std::string_view blueprint, I4simView view) {`

## Line 531

````cpp
/// rows of the debug menu, which only Debug Mode shows. The normal view turns Debug Mode off
````

Before: `void i4sim_load(Stage &stage, std::string_view blueprint, I4simView view) {`

## Line 532

````cpp
/// later, in i4sim_run(), after Space, which acts in Debug Mode only (#939).
````

Before: `void i4sim_load(Stage &stage, std::string_view blueprint, I4simView view) {`

## Line 545

````cpp
/// Starts the loaded floor with Space while Debug Mode is still on, as Space is a debug control
````

Before: `void i4sim_run(Stage &stage, I4simView view) {`

## Line 546

````cpp
/// (#939), then turns Debug Mode off for the normal view. Throws std::runtime_error when the
````

Before: `void i4sim_run(Stage &stage, I4simView view) {`

## Line 547

````cpp
/// floor does not run: a scripted key that a session ignores fails silently otherwise.
````

Before: `void i4sim_run(Stage &stage, I4simView view) {`

## Line 556

````cpp
/// Loads the captured blueprint with its motion settings and runs it to `into` steps into
````

Before: `void i4sim_start(Stage &stage, I4simView view, int into) {`

## Line 557

````cpp
/// its busiest stretch.
````

Before: `void i4sim_start(Stage &stage, I4simView view, int into) {`

## Line 564

````cpp
/// A screenshot shows the middle of the stretch the clips record.
````

Before: `constexpr int i4sim_shot_steps = long_clip_steps / 2;`

## Line 573

````cpp
// The LAYERS section fits the screenshot's height and leaves most of the floor free.
````

Before: `i4sim_start(stage, I4simView::debug_with_layers, i4sim_shot_steps);`

## Line 578

````cpp
/// i4sim's AIDS for every mover (ALL BODIES) in the middle of the stretch the clips record,
````

Before: `void i4sim_aids(Stage &stage) {`

## Line 579

````cpp
/// without the other layers and without SENSING, whose squares would cover the floor for a
````

Before: `void i4sim_aids(Stage &stage) {`

## Line 580

````cpp
/// whole fleet: the neighbors the movers answer, the velocities they want and their trails,
````

Before: `void i4sim_aids(Stage &stage) {`

## Line 581

````cpp
/// with the LAYERS section open.
````

Before: `void i4sim_aids(Stage &stage) {`

## Line 587

````cpp
// Three seconds for whole trails.
````

Before: `stage.wait(3);`

## Line 593

````cpp
/// A frame script with nothing down.
````

Before: `void no_input(int) {`

## Line 603

````cpp
// The menu stays closed: at clip size it would cover a fifth of the floor.
````

Before: `i4sim_start(stage, I4simView::debug, 0);`

## Line 608

````cpp
// i4sim showcase scenes: Debug Mode and the default layers on, as the session starts, the
````

Before: `void i4sim_showcase(Stage &stage, std::string_view scene) {`

## Line 609

````cpp
// debug menu closed, at the session's own rate.
````

Before: `void i4sim_showcase(Stage &stage, std::string_view scene) {`

## Line 611

````cpp
/// Records one cycle of the showcase scene in `showcase/<scene>.json`. The clip ends in the
````

Before: `void i4sim_showcase(Stage &stage, std::string_view scene) {`

## Line 612

````cpp
/// last standstill before the movers set off again (showcase_cycle_steps), so the GIF loops
````

Before: `void i4sim_showcase(Stage &stage, std::string_view scene) {`

## Line 613

````cpp
/// as the application repeats the scene.
````

Before: `void i4sim_showcase(Stage &stage, std::string_view scene) {`

## Line 619

````cpp
// A scene loads running; this step is the one in which the measurement starts.
````

Before: `stage.step();`

## Line 624

````cpp
// The UI study (labs/evo/docs/ui-study.md): one layer group or panel of a lab at a time, in the
````

Before: `using Clicks = std::initializer_list<std::string_view>;`

## Line 625

````cpp
// same sessions and moments as the gallery's screenshots, so a study frame differs from the
````

Before: `using Clicks = std::initializer_list<std::string_view>;`

## Line 626

````cpp
// gallery's only in what it switches. Every row is clicked by its label; the comments name
````

Before: `using Clicks = std::initializer_list<std::string_view>;`

## Line 627

````cpp
// the layers each lab starts with, which the clicks switch off where a frame shows another.
````

Before: `using Clicks = std::initializer_list<std::string_view>;`

## Line 629

````cpp
/// Debug-menu rows, by label, clicked in this order.
````

Before: `using Clicks = std::initializer_list<std::string_view>;`

## Line 632

````cpp
/// Demo's Terrain as demo_debug shows it, but with the debug menu open on LAYERS after
````

Before: `void study_demo(Stage &stage, Clicks clicks) {`

## Line 633

````cpp
/// `clicks`. Demo starts with VELOCITY and PATHS on (demo::starting_layers).
````

Before: `void study_demo(Stage &stage, Clicks clicks) {`

## Line 645

````cpp
/// Seconds of Bottleneck the study runs: the group squeezes through the gap.
````

Before: `constexpr double study_bottleneck_seconds = 5;`

## Line 647

````cpp
/// Wheel notches the Bottleneck frame zooms in, so the room fills most of the window.
````

Before: `constexpr float study_bottleneck_zoom_in = 4;`

## Line 650

````cpp
/// Demo's Bottleneck, the most crowded of its showcases, in Debug Mode as it starts, the menu
````

Before: `void study_demo_bottleneck(Stage &stage) {`

## Line 651

````cpp
/// closed: what the default layers show where many agents meet.
````

Before: `void study_demo_bottleneck(Stage &stage) {`

## Line 659

````cpp
/// The settings panel of a started session, opened with Ctrl, the pointer away from it.
````

Before: `void study_settings(Stage &stage) {`

## Line 671

````cpp
/// Dotio's fight with INVULNERABLE and only the layers `clicks` turns on, the menu open on
````

Before: `void study_dotio(Stage &stage, Clicks clicks) {`

## Line 672

````cpp
/// LAYERS, zoomed out as the debug clip is, so several enemies and their paths are in view.
````

Before: `void study_dotio(Stage &stage, Clicks clicks) {`

## Line 673

````cpp
/// Dotio starts with no layer on (dotio::starting_layers).
````

Before: `void study_dotio(Stage &stage, Clicks clicks) {`

## Line 688

````cpp
/// The captured i4sim floor as i4sim_debug shows it, after `clicks` in its LAYERS section.
````

Before: `void study_i4sim(Stage &stage, Clicks clicks) {`

## Line 689

````cpp
/// i4sim starts with GRID, PATHS, VELOCITY, FORCES, BORDERS and DETECTION on
````

Before: `void study_i4sim(Stage &stage, Clicks clicks) {`

## Line 690

````cpp
/// (i4sim::ViewLayers), so a frame of one group switches the others off.
````

Before: `void study_i4sim(Stage &stage, Clicks clicks) {`

## Line 704

````cpp
/// Seconds the study's Evo world lives before its frame: the tribes of the meadow with camps
````

Before: `constexpr double study_evo_seconds = 90;`

## Line 705

````cpp
/// have lit fires and built, so every row of its HUD has something to say.
````

Before: `constexpr double study_evo_seconds = 90;`

## Line 708

````cpp
/// Evo as a newcomer meets it: the meadow with camps after study_evo_seconds, as it starts,
````

Before: `void study_evo(Stage &stage) {`

## Line 709

````cpp
/// with its HUD rows and graph. The frame every pick of the study is measured against.
````

Before: `void study_evo(Stage &stage) {`

## Line 716

````cpp
/// The same world with Evo's debug menu open on LAYERS, which lists what Evo draws today.
````

Before: `void study_evo_debug(Stage &stage) {`

## Line 734

````cpp
/// A screenshot of the UI study, at the gallery screenshots' size.
````

Before: `Scene study(std::string_view name, void (*script)(Stage &)) {`

## Line 739

````cpp
/// A clip of the shared UI for Kinetra's README, at the size of the other clips.
````

Before: `Scene ui_clip(std::string_view name, void (*script)(Stage &)) {`

## Line 743

````cpp
// namespace
````

Before: `const std::vector<Scene> &scenes() {`

## Line 793

````cpp
// For the release video only (Gallery::style): rendered by name, never in a README.
````

Before: `{"dotio-end-screen-clip", SceneKind::clip, clip_width, clip_height, dotio_end_screen,`

## Line 893

````cpp
// namespace capture
````
