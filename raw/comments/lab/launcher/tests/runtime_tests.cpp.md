# Comments of launcher/tests/runtime_tests.cpp

Raw material, not published: the comments removed from `launcher/tests/runtime_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Graphics integration tests for the bundled launcher: the real Lab sessions, created
````

Before: `#include "demo/presentation/session.h"`

## Line 2

````cpp
// through launcher::applications(), with an OpenGL context. They need
````

Before: `#include "demo/presentation/session.h"`

## Line 3

````cpp
// KINETRA_TEST_GRAPHICS; only one Runtime exists at a time, so every case owns its own.
````

Before: `#include "demo/presentation/session.h"`

## Line 51

````cpp
/// Number of showcase scenes, the first cards of i4sim's blueprint screen.
````

Before: `std::size_t showcase_scenes() {`

## Line 58

````cpp
/// Creates the session of `variant` exactly as the launcher does, including the camera reset.
````

Before: `std::unique_ptr<Session> start(Variant variant, Camera2D &camera,`

## Line 64

````cpp
// Evo's first start sends the founders to school; the test takes the world they found.
````

Before: `return launcher::schooled(registrations.at(selection.application).create(camera, selection.configuration),`

## Line 69

````cpp
/// The state summary of a Lab session; every launcher registration creates one.
````

Before: `std::string status(Session &session) {`

## Line 78

````cpp
/// One pixel at a logical window position of the frame the last end() read back; the case
````

Before: `std::array<std::uint8_t, 4> pixel(const Runtime &runtime, Vec2 point) {`

## Line 79

````cpp
/// must have called reader().read_back(true).
````

Before: `std::array<std::uint8_t, 4> pixel(const Runtime &runtime, Vec2 point) {`

## Line 86

````cpp
/// The color channels of the frame the last end() read back in `box` (logical pixels), row by
````

Before: `std::vector<std::uint8_t> pixels(const Runtime &runtime, Aabb box) {`

## Line 87

````cpp
/// row; the case must have called reader().read_back(true).
````

Before: `std::vector<std::uint8_t> pixels(const Runtime &runtime, Aabb box) {`

## Line 103

````cpp
/// The pixels of the frame in `box` (logical pixels) within `tolerance` of `color` on every
````

Before: `int inked(const Runtime &runtime, Aabb box, Color color, int tolerance = 48) {`

## Line 104

````cpp
/// channel. Text is antialiased, so tests look for its ink in the area a text covers
````

Before: `int inked(const Runtime &runtime, Aabb box, Color color, int tolerance = 48) {`

## Line 105

````cpp
/// instead of at one pixel (as Kinetra's runtime tests do).
````

Before: `int inked(const Runtime &runtime, Aabb box, Color color, int tolerance = 48) {`

## Line 118

````cpp
/// The frame of a click at `point` from `input`: the pointer moves there and the left button
````

Before: `Input click_at(SyntheticInput &input, Vec2 point) {`

## Line 119

````cpp
/// goes down and up.
````

Before: `Input click_at(SyntheticInput &input, Vec2 point) {`

## Line 124

````cpp
/// The action rows `variant`'s settings panel adds after MY DATA's: Dotio's RESET HUD.
````

Before: `std::size_t actions_of(Variant variant) {`

## Line 129

````cpp
/// A panel with the same rows as a Lab session's, used to find its rows and buttons and to
````

Before: `struct PanelLayout {`

## Line 130

````cpp
/// mirror which help sections are open.
````

Before: `struct PanelLayout {`

## Line 137

````cpp
/// The mirror's own input, which takes the clicks the session's panel gets.
````

Before: `SyntheticInput mirror_input;`

## Line 139

````cpp
/// `actions` action rows the lab adds after MY DATA's, which a test has none of: Dotio's
````

Before: `std::size_t actions;`

## Line 140

````cpp
/// RESET HUD (dotio::settings_action_rows).
````

Before: `std::size_t actions;`

## Line 153

````cpp
/// The click at `point` from `input`, as the session's panel receives it; the mirror
````

Before: `Input click(SyntheticInput &input, Vec2 point) {`

## Line 154

````cpp
/// applies it too.
````

Before: `Input click(SyntheticInput &input, Vec2 point) {`

## Line 159

````cpp
/// A click on the row labelled `label` (kinetra_lab::settings_row).
````

Before: `Input click_row(SyntheticInput &input, std::string_view label) {`

## Line 163

````cpp
/// A click on the action button whose center is at panel x `x`.
````

Before: `Input click_action(SyntheticInput &input, float x) {`

## Line 169

````cpp
/// A tap of Ctrl, which opens or closes the settings panel.
````

Before: `Input settings_key(SyntheticInput &input) {`

## Line 174

````cpp
/// Shift+Ctrl, which shows or hides the debug menu and switches Debug Mode on.
````

Before: `Input debug_keys(SyntheticInput &input) {`

## Line 179

````cpp
/// The debug menu where sessions place it (SettingsOverlay::update_debug); its row points do
````

Before: `DebugMenu placed_menu() {`

## Line 180

````cpp
/// not depend on its rows.
````

Before: `DebugMenu placed_menu() {`

## Line 187

````cpp
/// The rows of the debug menu of `session`, a Lab session, as it lists them now.
````

Before: `std::vector<DebugRowLabel> menu_rows(Session &session) {`

## Line 192

````cpp
/// A click on the debug-menu row labelled `label` of `session`, where a click runs its
````

Before: `Input menu_click(SyntheticInput &input, const Runtime &runtime, Session &session, std::string_view label,`

## Line 193

````cpp
/// action: on its label, or at panel x `x`, such as a stepper button. Throws, naming the
````

Before: `Input menu_click(SyntheticInput &input, const Runtime &runtime, Session &session, std::string_view label,`

## Line 194

````cpp
/// rows, when no row has the label or it lies below the window.
````

Before: `Input menu_click(SyntheticInput &input, const Runtime &runtime, Session &session, std::string_view label,`

## Line 201

````cpp
/// A row of a debug menu with its index, counted from 0 below the menu's heading.
````

Before: `struct IndexedRow {`

## Line 207

````cpp
/// The rows of the open section `heading` of `session`'s debug menu: those after its heading
````

Before: `std::vector<IndexedRow> section_rows(Session &session, std::string_view heading) {`

## Line 208

````cpp
/// up to the next row at depth 0. Fails the test when no row has the label.
````

Before: `std::vector<IndexedRow> section_rows(Session &session, std::string_view heading) {`

## Line 218

````cpp
/// Whether the check box of debug-menu row `row` at nesting level `depth` is drawn as on:
````

Before: `bool checked(const Runtime &runtime, std::size_t row, int depth) {`

## Line 219

````cpp
/// a filled box in the "on" color; a box that is off shows the panel through its middle.
````

Before: `bool checked(const Runtime &runtime, std::size_t row, int depth) {`

## Line 229

````cpp
/// Whether the check box of the debug-menu row labelled `label` of `session` is drawn as on.
````

Before: `bool checked(const Runtime &runtime, Session &session, std::string_view label) {`

## Line 235

````cpp
// namespace
````

Before: `TEST_CASE("the debug toolbar button shows beside settings only in debug mode") {`

## Line 243

````cpp
// The buttons are drawn three pixels inside their cells: SETTINGS to x 64, DEBUG to 112.
````

Before: `const auto button = [&](float x) {`

## Line 259

````cpp
// Tall enough for i4sim's LAYERS section with every part listed but those of AIDS (27 menu rows).
````

Before: `Runtime runtime("Default debug views", 640, 800);`

## Line 268

````cpp
// The showcase scenes come first; the first blueprint is the card after them.
````

Before: `for (std::size_t scene = 0; scene < showcase_scenes(); ++scene)`

## Line 279

````cpp
// VELOCITY, FORCES and AIDS (their parts show only while they are on), PATHS,
````

Before: `REQUIRE(layers.size() == 8);`

## Line 280

````cpp
// COLLISION SHAPES, ACTIVE AGENTS, HOME RANGE and SHOWCASE, of which only VELOCITY
````

Before: `REQUIRE(layers.size() == 8);`

## Line 281

````cpp
// and PATHS start on.
````

Before: `REQUIRE(layers.size() == 8);`

## Line 292

````cpp
// The statistics line's start, on HUD line 1.
````

Before: `const Vec2 statistics{hud::margin, hud::line_top(runtime.camera.viewport, 1)};`

## Line 298

````cpp
// The nine layers (depth 1) with their parts (depth 2): PATHS has three, FORCES five,
````

Before: `REQUIRE(layers.size() == 19);`

## Line 299

````cpp
// BORDERS two, and AIDS shows its parts only while it is on. Every one starts on but
````

Before: `REQUIRE(layers.size() == 19);`

## Line 300

````cpp
// HEATMAP, AIDS and CONTACT SHAPES.
````

Before: `REQUIRE(layers.size() == 19);`

## Line 332

````cpp
// Space is the shared pause key (#728), a debug control (#939): Demo starts in debug
````

Before: `session->advance(0, input.tap(Key::space).next_frame(), runtime.camera);`

## Line 333

````cpp
// mode and holds its time with it; Dotio starts without and ignores it.
````

Before: `session->advance(0, input.tap(Key::space).next_frame(), runtime.camera);`

## Line 364

````cpp
// The DEBUG button, right of the guide's `?` button.
````

Before: `session->advance(0, click_at(input, {110, 12}), runtime.camera);`

## Line 388

````cpp
// A click on FPS's label moves from VSYNC to the limit and from the limit to UNCAPPED; the
````

Before: `session->advance(0, debug_keys(input), runtime.camera);`

## Line 389

````cpp
// session passes the choice on when it draws.
````

Before: `session->advance(0, debug_keys(input), runtime.camera);`

## Line 398

````cpp
// The choice belongs to the window: the next session starts from it.
````

Before: `session.reset();`

## Line 441

````cpp
// Past the showcase scenes to the first blueprint, and choose it.
````

Before: `for (std::size_t scene = 0; scene < showcase_scenes(); ++scene)`

## Line 449

````cpp
// A card of i4sim's page starts its scene without the blueprint screen.
````

Before: `const auto registrations = launcher::applications({0, 42, dotio::default_difficulty});`

## Line 465

````cpp
/// The world of an Evo `session`: the session itself, or once its founders left school the
````

Before: `Session &evo_world(Session &session, Camera2D &camera) {`

## Line 466

````cpp
/// world a launcher::SchoolWait hands over to, waited for frame by frame without time passing.
````

Before: `Session &evo_world(Session &session, Camera2D &camera) {`

## Line 479

````cpp
/// The status of Evo's `session` once it lived `seconds`.
````

Before: `std::string evo_status_after(std::unique_ptr<Session> session, int seconds, Camera2D &camera) {`

## Line 482

````cpp
// Every tick a second owes, whatever the machine's pace.
````

Before: `dynamic_cast<kinetra_lab::Session &>(world).run_every_due_tick();`

## Line 489

````cpp
// namespace
````

Before: `TEST_CASE("Evo starts one line at once, from a stored graduate, as the world the program measures") {`

## Line 499

````cpp
// No school: the founder is compiled in, so no wait shows, on the web either (#1032).
````

Before: `REQUIRE(dynamic_cast<launcher::SchoolWait *>(session.get()) == nullptr);`

## Line 506

````cpp
// The world `kinetra_evo --graduates --settle --one-founder` founds on the seed.
````

Before: `const evo::World measured(evo::one_line_settings(), seed, evo::graduate_founders(evo::stored_schools()));`

## Line 521

````cpp
// One list of registrations, as one run of the launcher holds: the founders go to school
````

Before: `constexpr std::uint32_t seed = 42;`

## Line 522

````cpp
// at the first start, and every later start takes them from the registration.
````

Before: `constexpr std::uint32_t seed = 42;`

## Line 549

````cpp
// The first start of a seed shows the founders at school, then their world. The hunters'
````

Before: `const bool schooled = dynamic_cast<launcher::SchoolWait *>(session.get()) != nullptr;`

## Line 550

````cpp
// pupil goes with the first, as every habitat's hand releases hunters (#694).
````

Before: `const bool schooled = dynamic_cast<launcher::SchoolWait *>(session.get()) != nullptr;`

## Line 557

````cpp
// The open world is the world of the release: its own seed, whatever the launcher's,
````

Before: `const bool release = row == EvoHabitat::open_world;`

## Line 558

````cpp
// and it goes on from where the release stored it.
````

Before: `const bool release = row == EvoHabitat::open_world;`

## Line 559

````cpp
// The settlers are the release film's run, on its seed.
````

Before: `const bool release = row == EvoHabitat::open_world;`

## Line 561

````cpp
// Every habitat's hand has the seed's hunters' pupil for HUNTERS; the release's stored
````

Before: `CHECK(application.tool_available(evo::HandTool::hunters));`

## Line 562

````cpp
// world goes to no school, and its hand has the hunter stored with it (#910).
````

Before: `CHECK(application.tool_available(evo::HandTool::hunters));`

## Line 582

````cpp
// A pupil of Demo's, of Dotio's and of i4sim's AI each founded a tribe; in the world
````

Before: `REQUIRE(count.tribes.size() == (release ? evo::habitats.size() : 3));`

## Line 583

````cpp
// of the release the graduates of each habitat's school did, and each still lives.
````

Before: `REQUIRE(count.tribes.size() == (release ? evo::habitats.size() : 3));`

## Line 594

````cpp
// The world of the release is the stored open world, which settles and has the founders
````

Before: `const auto stored = evo::stored_open_world();`

## Line 595

````cpp
// of the stored schools' graduates.
````

Before: `const auto stored = evo::stored_open_world();`

## Line 608

````cpp
// The row's meadow is the one of the same seed with every school and Demo's pupil as the
````

Before: `const auto hunted_maze = static_cast<std::size_t>(EvoHabitat::maze_with_hunters);`

## Line 609

````cpp
// hunters' founder, also when the founders come from an earlier start.
````

Before: `const auto hunted_maze = static_cast<std::size_t>(EvoHabitat::maze_with_hunters);`

## Line 625

````cpp
// The settlers are `kinetra_evo --seed 1 --settle`: seed 1's founders of every school, no
````

Before: `evo::WorldSettings film;`

## Line 626

````cpp
// hunters, settling, whatever the launcher's seed.
````

Before: `evo::WorldSettings film;`

## Line 646

````cpp
// A school that waits for the test, so the wait is seen before and after its pupil leaves.
````

Before: `SchoolWait wait(`

## Line 670

````cpp
// Before a pupil leaves school the bound of the build shows; then the pace of those so far.
````

Before: `CHECK(SchoolWait::seconds_left(0, 0, 3) >= 5);`

## Line 674

````cpp
// A bound the first pupil outlasts grows instead of promising a second.
````

Before: `CHECK(SchoolWait::seconds_left(130, 0, 3) > 1);`

## Line 677

````cpp
// A program that films frames waits for the world instead of drawing the wait.
````

Before: `auto schooling = std::make_unique<SchoolWait>(`

## Line 714

````cpp
// Shift+Ctrl switches Debug Mode on and shows the menu, without the settings panel.
````

Before: `session->advance(0, debug_keys(input), runtime.camera);`

## Line 719

````cpp
// RUNNING pauses and resumes.
````

Before: `session->advance(0, menu_click(input, runtime, *session, "RUNNING"), runtime.camera);`

## Line 724

````cpp
// LAYERS opens the layers; click each but AIDS. FORCES adds its four parts, which start
````

Before: `session->advance(0, menu_click(input, runtime, *session, "LAYERS"), runtime.camera);`

## Line 725

````cpp
// on and are left so; PATHS adds its four, which start off. The panel consumes the
````

Before: `session->advance(0, menu_click(input, runtime, *session, "LAYERS"), runtime.camera);`

## Line 726

````cpp
// click, so none of these clicks shoots.
````

Before: `session->advance(0, menu_click(input, runtime, *session, "LAYERS"), runtime.camera);`

## Line 739

````cpp
// ZOOM, a row of SIMULATION, with its [-] button.
````

Before: `session->advance(0, menu_click(input, runtime, *session, "SIMULATION"), runtime.camera);`

## Line 749

````cpp
// SYSTEMS opens its rows and closes SIMULATION.
````

Before: `CHECK(status(*session).find("systems off") == std::string::npos);`

## Line 777

````cpp
// SYSTEMS opens its rows and closes SIMULATION.
````

Before: `CHECK(status(*session).find("systems off") == std::string::npos);`

## Line 799

````cpp
/// Help lines of the application's SIM CONTROLS section.
````

Before: `std::size_t sim_lines;`

## Line 812

````cpp
// The button is the settings panel's, so it works with the debug mode off; Demo
````

Before: `session->advance(0, settings_key(input), runtime.camera);`

## Line 813

````cpp
// starts with it on.
````

Before: `session->advance(0, settings_key(input), runtime.camera);`

## Line 819

````cpp
// The label is drawn on the button: ink where its text goes, and not the default
````

Before: `const auto text_area = [&](float width) {`

## Line 820

````cpp
// LAUNCHER, which the layout's own panel draws for comparison. Antialiased text is
````

Before: `const auto text_area = [&](float width) {`

## Line 821

````cpp
// compared by area, not by one pixel.
````

Before: `const auto text_area = [&](float width) {`

## Line 857

````cpp
// Past the showcase scenes to the first blueprint.
````

Before: `for (std::size_t scene = 0; scene < showcase_scenes(); ++scene)`

## Line 862

````cpp
// The rows are there whether the menu shows or not, with SIMULATION open at the start.
````

Before: `auto rows = lab_session.debug_rows();`

## Line 870

````cpp
// A click on a heading changes them: LAYERS opens and SIMULATION closes.
````

Before: `session->advance(0, debug_keys(input), runtime.camera);`

## Line 888

````cpp
// A scene card under MY SCENES whose configuration is named `name`, as the menu shows it.
````

Before: `const auto my_scene = [&](const std::string &name) -> std::optional<std::size_t> {`

## Line 906

````cpp
// The notice of SAVE AS FILE draws, and Enter leaves it for Demo's page, which lists the scene.
````

Before: `SyntheticInput input;`

## Line 965

````cpp
/// A lab's first session as its direct executable builds it, played by a script instead of the
````

Before: `class OpensItsMenu final : public Session {`

## Line 966

````cpp
/// window: it opens the settings panel and presses the panel's first button (SCENARIOS,
````

Before: `class OpensItsMenu final : public Session {`

## Line 967

````cpp
/// DIFFICULTY or HABITATS), or presses Escape on i4sim's blueprint screen, the way a user
````

Before: `class OpensItsMenu final : public Session {`

## Line 968

````cpp
/// opens the lab's menu. `asked` is set when the lab asks its host for its menu or its
````

Before: `class OpensItsMenu final : public Session {`

## Line 969

````cpp
/// configurations.
````

Before: `class OpensItsMenu final : public Session {`

## Line 1003

````cpp
// namespace
````

Before: `TEST_CASE("each lab started alone opens its own menu instead of ending the program") {`

## Line 1006

````cpp
// SMB-M87/Kinetra-Lab#777: a direct executable ran its session with run_session, which ends
````

Before: `Runtime runtime("Alone", 640, 480);`

## Line 1007

````cpp
// on the first button of the settings panel; the window closed as if it had crashed.
````

Before: `Runtime runtime("Alone", 640, 480);`

## Line 1012

````cpp
/// Help lines of the lab's SIM CONTROLS section.
````

Before: `std::size_t sim_lines;`

## Line 1044

````cpp
// The first start returns the executable's own session; a later one a new session.
````

Before: `CHECK(alone[0].create(camera, 0).get() == handed);`

## Line 1046

````cpp
// Evo's next start sends its founders to school again.
````

Before: `CHECK(alone[0].create(camera, 0).get() != nullptr);`

## Line 1053

````cpp
// The first session is the executable's, built with the memory it puts in the options; a
````

Before: `Runtime runtime("Alone guide", 160, 120);`

## Line 1054

````cpp
// later start from the lab's menu must use the same one, or its CALM MODE and SOUND differ.
````

Before: `Runtime runtime("Alone guide", 160, 120);`

## Line 1063

````cpp
// Each session keeps the memory it was started with: a start that holds the executable's
````

Before: `const auto first = alone[0].create(runtime.camera, options.demo_scenario);`

## Line 1064

````cpp
// one adds a holder of it.
````

Before: `const auto first = alone[0].create(runtime.camera, options.demo_scenario);`

## Line 1076

````cpp
// The menu's audio as a person set it, unlike the run's SOUND (on, volume 0.3) the labs carry.
````

Before: `runtime.audio().apply({.on = true, .volume = 0.5f});`

## Line 1093

````cpp
// The session itself applies the run's SOUND, which the check above would catch.
````

Before: `auto session = registrations.at(static_cast<std::size_t>(Variant::demo)).create(runtime.camera, 1);`
