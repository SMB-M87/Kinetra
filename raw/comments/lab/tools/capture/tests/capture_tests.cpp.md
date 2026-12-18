# Comments of tools/capture/tests/capture_tests.cpp

Raw material, not published: the comments removed from `tools/capture/tests/capture_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests for kinetra_capture, whose headers are in tools/capture/include/capture/: the
````

Before: `#include "capture/dotio_player.h"`

## Line 2

````cpp
// PNG writer (png.h), the scene list and the menu rows the scripts click (scenes.h), the showcase
````

Before: `#include "capture/dotio_player.h"`

## Line 3

````cpp
// cycle measurement (showcase.h), the busiest stretch of the captured i4sim floor (busy_stretch.h),
````

Before: `#include "capture/dotio_player.h"`

## Line 4

````cpp
// the scripted Dotio player (dotio_player.h), and the tour's frame drawing (canvas.h), pointer
````

Before: `#include "capture/dotio_player.h"`

## Line 5

````cpp
// motion (pointer_path.h), row lookup, part names and the creature that lasts (tour.h), chapters and spoken
````

Before: `#include "capture/dotio_player.h"`

## Line 6

````cpp
// lines (narration.h), and the recorder of the shared-UI clips (clip_recorder.h); also the switch that lets a
````

Before: `#include "capture/dotio_player.h"`

## Line 7

````cpp
// captured session run every due tick (stage.h). No Runtime is created; the tick case gets Demo, Dotio and
````

Before: `#include "capture/dotio_player.h"`

## Line 8

````cpp
// i4sim sessions, which need none.
````

Before: `#include "capture/dotio_player.h"`

## Line 79

````cpp
/// The chunks after the signature; checks every CRC.
````

Before: `std::vector<Chunk> chunks(const std::vector<std::uint8_t> &file) {`

## Line 95

````cpp
/// The RGB pixels of a file written by write_png: inflates IDAT and undoes the none and up
````

Before: `std::vector<std::uint8_t> decode(const std::vector<Chunk> &parts, std::uint32_t width, std::uint32_t height) {`

## Line 96

````cpp
/// filters, the only two it uses.
````

Before: `std::vector<std::uint8_t> decode(const std::vector<Chunk> &parts, std::uint32_t width, std::uint32_t height) {`

## Line 116

````cpp
// namespace
````

Before: `TEST_CASE("write_png writes a valid RGB file that decodes to its pixels") {`

## Line 123

````cpp
// Two equal rows, which the writer stores as differences.
````

Before: `std::copy_n(pixels.begin(), std::size_t{width} * 3, pixels.begin() + std::ptrdiff_t{width} * 3);`

## Line 144

````cpp
// Pure red twice and a grey: the reds map alike, the grey stays grey under every vision.
````

Before: `const std::vector<std::uint8_t> drawn{255, 0, 0, 128, 128, 128, 255, 0, 0};`

## Line 175

````cpp
/// RGB pixels of every kind write_png meets: noise, flat runs, repeated rows and gradients,
````

Before: `std::vector<std::uint8_t> mixed_pixels(std::uint32_t width, std::uint32_t height) {`

## Line 176

````cpp
/// from one fixed draw so the run is the same every time.
````

Before: `std::vector<std::uint8_t> mixed_pixels(std::uint32_t width, std::uint32_t height) {`

## Line 186

````cpp
// Every fourth row noise, then a flat color, a gradient and the noise row again.
````

Before: `pixels[at + channel] = y % 4 == 0   ? std::uint8_t(noise)`

## Line 197

````cpp
/// A PNG file of the RGB image `rgb`, its rows unfiltered, deflated by zlib at `level` with
````

Before: `std::vector<std::uint8_t> zlib_png(std::uint32_t width, std::uint32_t height,`

## Line 198

````cpp
/// `strategy`, so the launcher's reader meets zlib's stored, fixed and dynamic blocks.
````

Before: `std::vector<std::uint8_t> zlib_png(std::uint32_t width, std::uint32_t height,`

## Line 241

````cpp
/// `rgb` with an opaque alpha after every pixel, as launcher::read_png returns it.
````

Before: `std::vector<std::uint8_t> opaque(const std::vector<std::uint8_t> &rgb) {`

## Line 248

````cpp
// namespace
````

Before: `TEST_CASE("the launcher reads back what write_png writes, at any size") {`

## Line 278

````cpp
// Over 64 KiB at level 0: more than one stored block.
````

Before: `constexpr std::uint32_t wide = 200, tall = 120;`

## Line 284

````cpp
/// The text of a file in the Lab source tree, Kinetra's submodule included. A Markdown or `docs/`
````

Before: `static std::string source_text(const std::filesystem::path &relative) {`

## Line 285

````cpp
/// path read here must be listed in `read_anyway` of tools/release/needs_build.sh, and a Kinetra
````

Before: `static std::string source_text(const std::filesystem::path &relative) {`

## Line 286

````cpp
/// path in its `kinetra_read`, or a pull request that changes only that file skips this test in CI.
````

Before: `static std::string source_text(const std::filesystem::path &relative) {`

## Line 292

````cpp
/// The directory of a gallery's README, relative to the Lab source tree: Lab's own, or Kinetra's
````

Before: `static std::filesystem::path gallery_root(capture::Gallery gallery) {`

## Line 293

````cpp
/// in the submodule.
````

Before: `static std::filesystem::path gallery_root(capture::Gallery gallery) {`

## Line 299

````cpp
// A media guide lists every file of its gallery; a README shows the clips and leaves the
````

Before: `for (const auto gallery : {capture::Gallery::lab, capture::Gallery::kinetra}) {`

## Line 300

````cpp
// full-size application screenshots to the guide. Kinetra's guide lives on its wiki since
````

Before: `for (const auto gallery : {capture::Gallery::lab, capture::Gallery::kinetra}) {`

## Line 301

````cpp
// SMB-M87/Kinetra#473, so only Lab's is checked here.
````

Before: `for (const auto gallery : {capture::Gallery::lab, capture::Gallery::kinetra}) {`

## Line 326

````cpp
// The reverse of the case above: a capture whose scene is gone (the launcher's *-preview
````

Before: `std::set<std::string> rendered, by_hand;`

## Line 327

````cpp
// stills and Evo's LEARN and PLAY pages, #937) leaves no file behind that no refresh renders.
````

Before: `std::set<std::string> rendered, by_hand;`

## Line 328

````cpp
// The media guide lists the files that no scene renders: Evo's clips, which its commands
````

Before: `std::set<std::string> rendered, by_hand;`

## Line 329

````cpp
// record with `record_evo`, and in two rows of their own the videos' pictures and the
````

Before: `std::set<std::string> rendered, by_hand;`

## Line 330

````cpp
// screenshots taken by hand for design documents.
````

Before: `std::set<std::string> rendered, by_hand;`

## Line 374

````cpp
// capture_options() founds every capture's run and the tour's; a lab's memory takes the
````

Before: `const auto options = capture::capture_options();`

## Line 375

````cpp
// run's store from it (GuideMemory::store), so what a person saved never shows in a picture.
````

Before: `const auto options = capture::capture_options();`

## Line 389

````cpp
// Lab's clip names end in -clip, apart from the screenshots of the same view; Kinetra's
````

Before: `if (scene.gallery == capture::Gallery::lab)`

## Line 390

````cpp
// gallery holds only clips, named for the part of the shared UI they show.
````

Before: `if (scene.gallery == capture::Gallery::lab)`

## Line 459

````cpp
// A pair records from the same step (shorts.h), so a short can stack the two frame for frame.
````

Before: `std::set<std::string> on, off;`

## Line 476

````cpp
// Every Demo showcase but Maze and Chaos, whose two steerings look alike at a glance, and
````

Before: `CHECK(on.size() == 14);`

## Line 477

````cpp
// every i4sim showcase scene.
````

Before: `CHECK(on.size() == 14);`

## Line 482

````cpp
// The study page shows every frame it names; a scene without its frame, or a frame the page
````

Before: `const std::filesystem::path study = "labs/evo/docs/ui-study";`

## Line 483

````cpp
// does not show, means the page and the tool went apart.
````

Before: `const std::filesystem::path study = "labs/evo/docs/ui-study";`

## Line 521

````cpp
// The pick is Kinetra's default_theme() since SMB-M87/Kinetra#317: slightly round corners.
````

Before: `CHECK(capture::calm_theme().metrics.corner_radius > 0);`

## Line 526

````cpp
// #937's design record: layouts A, B and C, each as the first page and Demo's page, like the
````

Before: `const std::vector<std::string> names{"launcher-cards-a-labs", "launcher-cards-a-demo",`

## Line 527

````cpp
// lab-accents mockups: Gallery::style, never in a docs/media refresh, written to the output itself.
````

Before: `const std::vector<std::string> names{"launcher-cards-a-labs", "launcher-cards-a-demo",`

## Line 567

````cpp
/// A showcase blueprint in the Lab source tree.
````

Before: `static std::filesystem::path showcase_file(const std::string &name) {`

## Line 574

````cpp
// The pause in which the movers stand before they turn or the scene restarts, in steps.
````

Before: `const auto pause = static_cast<int>(double(i4sim::steps_in(i4sim::shuttle_pause_seconds, {})) /`

## Line 577

````cpp
// Shuttles stand twice per cycle, at the goal and back at the start; corridor recovery
````

Before: `const std::pair<const char *, int> scenes[]{{"junction-crossing", 2}, {"corridor-passing", 2},`

## Line 578

````cpp
// stands once, before it restarts.
````

Before: `const std::pair<const char *, int> scenes[]{{"junction-crossing", 2}, {"corridor-passing", 2},`

## Line 597

````cpp
/// The captured i4sim blueprint in the Lab source tree.
````

Before: `static std::filesystem::path captured_floor() {`

## Line 606

````cpp
// The session shows the controller's entries as menu rows one to one, so a click on a
````

Before: `REQUIRE_NOTHROW(capture::apply_menu_clicks(controller, capture::i4sim_motion_clicks));`

## Line 607

````cpp
// row's label runs the action of the entry with that label.
````

Before: `REQUIRE_NOTHROW(capture::apply_menu_clicks(controller, capture::i4sim_motion_clicks));`

## Line 613

````cpp
// The debug screenshot clicks LAYERS in the menu these clicks leave behind.
````

Before: `const std::string_view layers[]{capture::i4sim_layers_click};`

## Line 624

````cpp
// STEERING is no row; RECIPROCAL is one only while PROFILE's list is open.
````

Before: `for (const std::string_view label : {"STEERING", "RECIPROCAL"}) {`

## Line 643

````cpp
// Only every third index may start a window: 6 (4 + 4) beats 3 (5 + 1) and 0 (0 + 1).
````

Before: `CHECK(capture::busiest_window_start(activity, 2, 3) == 6);`

## Line 645

````cpp
// Equal sums: the earliest wins.
````

Before: `CHECK(capture::busiest_window_start(std::vector<int>{2, 2, 2, 2}, 2, 1) == 0);`

## Line 664

````cpp
// The workload sets movers off within the 20 s measured, but never all of them at once.
````

Before: `CHECK(busiest > 0);`

## Line 677

````cpp
// The rows are built anew for every click, as the session does: FORCES and PATHS add rows.
````

Before: `const auto menu = application.debug_entries();`

## Line 692

````cpp
// Every check row of the LAYERS section the clicks leave open is on, but AIDS.
````

Before: `bool in_layers = false;`

## Line 705

````cpp
// VELOCITY, FORCES with its four parts, AIDS, PATHS with its four, and the four layers below.
````

Before: `CHECK_MESSAGE(layers == 16, "the clicks cover every row of LAYERS");`

## Line 737

````cpp
/// A Dotio world without walls or enemies, and a camera on its player at clip size and the
````

Before: `struct OpenDotioWorld {`

## Line 738

````cpp
/// game's own zoom: one legacy pixel is one screen pixel, and the view reaches 480 legacy
````

Before: `struct OpenDotioWorld {`

## Line 739

````cpp
/// pixels to the sides and 270 up and down.
````

Before: `struct OpenDotioWorld {`

## Line 754

````cpp
/// Puts the enemy of pool slot `slot` at `offset` from the player, alive and simulated.
````

Before: `dotio::Enemy &place(int slot, kinetra::Vec2 offset, kinetra::Vec2 velocity = {}) {`

## Line 763

````cpp
/// Blocks the grid cell that holds the point at `offset` from the player.
````

Before: `void wall(kinetra::Vec2 offset) {`

## Line 770

````cpp
// namespace
````

Before: `TEST_CASE("lead_offset aims where a bolt meets a moving target, and at the target when it cannot") {`

## Line 784

````cpp
// The target needs as long to its part of the way as the bolt to the whole.
````

Before: `const float target_ticks = (aim.y - offset.y) / velocity.y;`

## Line 794

````cpp
// 5 px per tick closing speed against 600 px: 120 ticks.
````

Before: `const auto aim = capture::lead_offset({600, 0}, {1, 0}, bolt);`

## Line 814

````cpp
// Nearer candidates that do not count: behind a wall, frozen, dead, and off screen.
````

Before: `auto &hidden = world.place(1, {-200, 0});`

## Line 822

````cpp
// Without the wall the hidden enemy is the nearest in sight.
````

Before: `world.world().grid().fill(0);`

## Line 829

````cpp
// Twice as wide a view as the game's own, so the room's crate and the cell behind it fit.
````

Before: `world.camera.pixels_per_unit = 12.5f;`

## Line 842

````cpp
// Behind the crate on the same line, and as far away to the other side.
````

Before: `world.place(0, crate * 1.4f);`

## Line 874

````cpp
// Legacy Y points down, as the screen's does: a target moving down is led downward.
````

Before: `enemy.body.velocity = {0, 2};`

## Line 881

````cpp
// A lead that runs past the window's edge stops at the edge.
````

Before: `enemy.body.position = world.player().body.position + kinetra::Vec2{460, 0};`

## Line 895

````cpp
// 180 pixels from the right edge of the 960-pixel window.
````

Before: `CHECK(capture::dotio_recovery_in_view(world.application, world.camera, 170));`

## Line 905

````cpp
/// Whether `color` is the gray `level` in every channel, within one step of eight bits.
````

Before: `bool is_gray(kinetra::Color color, float level) {`

## Line 910

````cpp
// namespace
````

Before: `TEST_CASE("a canvas fills, blends and clips at its edges") {`

## Line 920

````cpp
// Half-transparent blue over the red pixel mixes the two.
````

Before: `capture::fill(canvas, {2, 1}, {1, 1}, {0, 0, 1, 0.5f});`

## Line 934

````cpp
// I is 01110 on its top row and 00100 on the next one.
````

Before: `capture::draw_text(canvas, "I", {2, 3}, 2, white);`

## Line 952

````cpp
// Fifth row of the shape: outline, three cells of body, outline; two pixels per cell.
````

Before: `CHECK_MESSAGE(is_gray(canvas.pixel(10 + 2, 10 + 8), 1), "the body is light");`

## Line 1025

````cpp
// A quadratic curve leaves the straight line by at most half its control point's offset.
````

Before: `const float sideways = std::abs(kinetra::dot(offset, kinetra::perpendicular(along)));`

## Line 1058

````cpp
/// A canvas of `width` × 2 pixels whose first pixel has red `value`, so frames can be told apart.
````

Before: `static capture::Canvas numbered_frame(int width, std::uint8_t value) {`

## Line 1071

````cpp
// Read as a number: the file is text, which Windows ends with \r\n.
````

Before: `int rate = 0;`

## Line 1089

````cpp
// Frames 10, 14 and 18 after the start, then the first after the second start, as files 1 to 4.
````

Before: `const auto expected = [](std::uint8_t value) {`

## Line 1090

````cpp
// The PNG writer's own case checks the pixels; the files are told apart by their bytes.
````

Before: `const auto expected = [](std::uint8_t value) {`

## Line 1113

````cpp
// The slowest voice the tour is made for needs ten seconds for this line; a far longer wait
````

Before: `CHECK(capture::speech_seconds(line) > 150 / 15.0);`

## Line 1114

````cpp
// would leave the picture silent.
````

Before: `CHECK(capture::speech_seconds(line) > 150 / 15.0);`

## Line 1156

````cpp
// The chapter card draws the title with the bitmap font, which has printable ASCII only.
````

Before: `CHECK_THROWS_AS(narration.begin_chapter(0, "Caf\xC3\xA9", "", Audience::everyone), std::invalid_argument);`

## Line 1174

````cpp
/// A narration at 60 frames a second with a chapter at each of `starts`.
````

Before: `static capture::Narration narration_with_chapters(std::initializer_list<long> starts) {`

## Line 1193

````cpp
// A tour cut short on purpose still gets what it has.
````

Before: `CHECK(narration_with_chapters({0, 600}).partial(700).chapters.size() == 2);`

## Line 1244

````cpp
/// Seconds of the long frame in the tick case: at Demo's real-time UPS of 120 and Dotio's of
````

Before: `constexpr double long_frame = 2;`

## Line 1245

````cpp
/// 60 it owes more ticks than a new kinetra::TickBudget's first guess of 64, so the guess, and
````

Before: `constexpr double long_frame = 2;`

## Line 1246

````cpp
/// not the clock, decides how many run unless the session runs every due tick.
````

Before: `constexpr double long_frame = 2;`

## Line 1248

````cpp
/// Ticks a new kinetra::TickBudget allows before it measured any (its default first guess).
````

Before: `constexpr std::uint64_t first_budget = 64;`

## Line 1251

````cpp
/// Ticks Demo's `session` runs in one long_frame.
````

Before: `std::uint64_t demo_frame_ticks(demo::Session &session) {`

## Line 1258

````cpp
/// Ticks Dotio's `session` runs in one long_frame.
````

Before: `std::uint64_t dotio_frame_ticks(dotio::Session &session) {`

## Line 1264

````cpp
// namespace
````

Before: `TEST_CASE("lasting_evo_creature takes the highest ranked creature that outlives the given time") {`

## Line 1267

````cpp
// A meadow in which living costs nothing, so its founders all reach old age, run until
````

Before: `evo::WorldSettings settings;`

## Line 1268

````cpp
// they are near the end of their lives with the children of those that ate beside them.
````

Before: `evo::WorldSettings settings;`

## Line 1284

````cpp
// With no time to outlive, the highest ranked creature is taken: a founder.
````

Before: `const auto oldest = capture::lasting_evo_creature(world, 0, by_age);`

## Line 1289

````cpp
// Asked for one that lasts, it passes that founder over, which dies of age first.
````

Before: `const auto lasting = capture::lasting_evo_creature(world, explained, by_age);`

## Line 1295

````cpp
// It is the highest ranked of those that last: nothing older is alive at the end.
````

Before: `const float chosen_age = creature(*lasting)->age;`

## Line 1303

````cpp
// The world itself, run on, bears the forecast out; asking changed nothing in it.
````

Before: `for (int tick = 0; tick < ticks(explained); ++tick)`

## Line 1317

````cpp
// The budget is the ticks that fit in a share of the frame at the cost earlier ticks took
````

Before: `const auto due = static_cast<std::uint64_t>(long_frame * double(demo::real_time_ups));`

## Line 1318

````cpp
// in wall-clock time, which differs per run; the capture tool turns it off, so a picture
````

Before: `const auto due = static_cast<std::uint64_t>(long_frame * double(demo::real_time_ups));`

## Line 1319

````cpp
// does not depend on how busy the machine is.
````

Before: `const auto due = static_cast<std::uint64_t>(long_frame * double(demo::real_time_ups));`

## Line 1332

````cpp
// Dotio's world is a singleton: one session at a time.
````

Before: `std::uint64_t dotio_budgeted = 0;`

## Line 1344

````cpp
// i4sim's session shows no tick count; the flag is what the capture tool sets.
````

Before: `const auto directory = i4sim::default_blueprint_directory();`

## Line 1351

````cpp
// The tour asks with no session while the launcher's menu shows.
````

Before: `CHECK_NOTHROW(capture::run_every_due_tick(nullptr));`
