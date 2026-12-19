# Comments of launcher/tests/menu_tests.cpp

Raw material, not published: the comments removed from `launcher/tests/menu_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests of the bundled launcher's registrations (launcher/include/applications.h)
````

Before: `#include "demo/presentation/scene_file.h"`

## Line 2

````cpp
// through kinetra::LaunchMenu: names and order, each lab's look, a card per scene, difficulty, blueprint and
````

Before: `#include "demo/presentation/scene_file.h"`

## Line 3

````cpp
// world on the labs' pages, Dotio's default, hover and keyboard selection, a newcomer's clicks at resized
````

Before: `#include "demo/presentation/scene_file.h"`

## Line 4

````cpp
// viewports, and a restart over one data folder. Only Demo's and Dotio's sessions are created; Evo's, whose
````

Before: `#include "demo/presentation/scene_file.h"`

## Line 5

````cpp
// founders go to school first, start in runtime_tests.cpp.
````

Before: `#include "demo/presentation/scene_file.h"`

## Line 66

````cpp
/// A click at `point` from `input`: the pointer moves there and the button goes down and up.
````

Before: `kinetra::Input click_at(kinetra::SyntheticInput &input, kinetra::Vec2 point) {`

## Line 74

````cpp
/// The center of card `slot` of the menu's page in `viewport`.
````

Before: `kinetra::Vec2 card_point(const kinetra::LaunchMenu &menu, kinetra::Vec2 viewport, std::size_t slot) {`

## Line 78

````cpp
/// Clicks card `card` of the menu's page list, as a newcomer does: first `>` or `<` until its
````

Before: `std::optional<kinetra::LaunchSelection> pick(kinetra::LaunchMenu &menu, kinetra::SyntheticInput &input,`

## Line 79

````cpp
/// page shows, then the card.
````

Before: `std::optional<kinetra::LaunchSelection> pick(kinetra::LaunchMenu &menu, kinetra::SyntheticInput &input,`

## Line 94

````cpp
// namespace
````

Before: `TEST_CASE("the registrations follow the variant order") {`

## Line 98

````cpp
// Only the labs: MY DATA is in every lab's settings panel (#937).
````

Before: `REQUIRE(registrations.size() == 4);`

## Line 117

````cpp
// Calm stays the base: the surface, the text and the legend's colors are Calm's.
````

Before: `CHECK(same(looks[lab].colors.surface, ui::default_theme().colors.surface));`

## Line 126

````cpp
// The extras the user picked on 2026-12-11: Dotio's pixel font, i4sim tight.
````

Before: `CHECK(demo::theme().font == ui::FontStyle::ui);`

## Line 142

````cpp
/// The bytes of the committed still `name` (launcher/previews).
````

Before: `std::vector<std::uint8_t> committed_still(std::string_view name) {`

## Line 149

````cpp
// namespace
````

Before: `TEST_CASE("the launcher reads a committed still") {`

## Line 160

````cpp
// Demo's background, the arena's outer wall left of the middle and its middle wall above
````

Before: `CHECK(pixel(0, 0) == std::array{9, 11, 18, 255});`

## Line 161

````cpp
// the doorway; an RGB still is opaque.
````

Before: `CHECK(pixel(0, 0) == std::array{9, 11, 18, 255});`

## Line 173

````cpp
// A byte of IHDR's width.
````

Before: `bytes[18] ^= 1;`

## Line 177

````cpp
// A byte in the middle of the file, inside IDAT.
````

Before: `bytes[bytes.size() / 2] ^= 0x10;`

## Line 191

````cpp
// A space before the closing sign, or after it, keeps the sign a word.
````

Before: `CHECK(launcher::still_name("i4sim", "1680x960 +") == "i4sim-1680x960-plus");`

## Line 198

````cpp
/// Adds the still names of the cards of `entries` that start a configuration of `choice`,
````

Before: `void check_card_stills(const kinetra::LaunchChoice &choice, std::string_view lab,`

## Line 199

````cpp
/// pages' cards included, and checks that each shows its still at the still's size.
````

Before: `void check_card_stills(const kinetra::LaunchChoice &choice, std::string_view lab,`

## Line 215

````cpp
// namespace
````

Before: `TEST_CASE("every card of a lab's pages shows its own still, and every still has a card") {`

## Line 226

````cpp
// i4sim's catalog is bundled beside the test.
````

Before: `CHECK(names.size() > before);`

## Line 255

````cpp
// The difficulties alone, LEGENDARY the fourth (#941).
````

Before: `CHECK(dotio_choice.configurations == std::vector<std::string>{"EASY", "MEDIUM", "HARD", "LEGENDARY"});`

## Line 266

````cpp
// Without a person's scenes and with them, the page is the four difficulties alone.
````

Before: `for (const bool scene_files : {false, true}) {`

## Line 324

````cpp
// Its name before the seed named its founder (#1050) still starts it.
````

Before: `CHECK(launcher::evo_habitat_named("ada-s-line") == EvoHabitat::one_line);`

## Line 472

````cpp
// demo_card() names the cards the menu shows, for the capture tool's clips and tour.
````

Before: `CHECK(launcher::demo_card(demo::Scenario::terrain) == scenes.size() - 1);`

## Line 558

````cpp
// Two runs of the launcher over one data folder, as `kinetra --data DIR` twice.
````

Before: `namespace fs = std::filesystem;`

## Line 571

````cpp
// The person turns CALM MODE on and SOUND off in Demo's settings panel.
````

Before: `first.settings->accessibility()->calm = true;`

## Line 593

````cpp
/// A Demo scene file with more problems than a preview card lists: eight unknown names.
````

Before: `constexpr const char *broken_demo =`

## Line 598

````cpp
/// The row named `name` of `rows`, or none.
````

Before: `const kinetra::LaunchEntry *row_named(const std::vector<kinetra::LaunchEntry> &rows,`

## Line 605

````cpp
/// Demo's cards in `registrations`, which end with MY SCENES and SAVE AS FILE when the options list
````

Before: `const std::vector<kinetra::LaunchEntry> &`

## Line 606

````cpp
/// scene files.
````

Before: `const std::vector<kinetra::LaunchEntry> &`

## Line 615

````cpp
/// The notice that confirming configuration `index` of `registration` shows, or null for another session.
````

Before: `std::unique_ptr<kinetra::Session> start(const kinetra::ApplicationRegistration &registration,`

## Line 627

````cpp
// namespace
````

Before: `TEST_CASE("MY SCENES lists a person's scenes of Demo, a broken one with its problems") {`

## Line 644

````cpp
// Sorted by name: the broken one informs, the good one starts.
````

Before: `const auto &broken = mine->entries[0];`

## Line 657

````cpp
// The good ones start their lab from the file, named after it.
````

Before: `const auto demo_index = *demo_mine[1].configuration;`

## Line 663

````cpp
// A file broken after the launcher listed it says so instead of starting.
````

Before: `(void)store->write("demo/scenes/corridor.json", broken_demo);`

## Line 669

````cpp
// A file removed after the launcher listed it says so instead of starting.
````

Before: `store->remove("demo/scenes/corridor.json");`

## Line 681

````cpp
// A person's own file already holds CORRIDOR's entry.
````

Before: `(void)store->write("demo/scenes/corridor.json", "my own text");`

## Line 686

````cpp
// Every authored scene, Terrain having no fixed layout.
````

Before: `CHECK(save->entries.size() == demo::scenario_labels().size() - 1);`

## Line 698

````cpp
// Once more: the next free number. Each start of SAVE AS FILE ends in its notice, which a key
````

Before: `auto back = start(registrations[demo_row], *corridor->configuration);`

## Line 699

````cpp
// leaves for the lab's page.
````

Before: `auto back = start(registrations[demo_row], *corridor->configuration);`

## Line 721

````cpp
// A user name outside the code page: path::string() throws on it on Windows with libc++ (#920).
````

Before: `const kinetra_lab::FolderStore store(std::filesystem::path(u8"Zo\u00eb \u6771\u4eac") / "Kinetra-Lab");`

## Line 751

````cpp
// With a person's scenes, whose configurations follow it, too (#919).
````

Before: `options.scene_files = true;`

## Line 760

````cpp
// Two runs of the launcher over one data folder, as `kinetra --data DIR` twice.
````

Before: `namespace fs = std::filesystem;`

## Line 776

````cpp
// The notice names the file in the data folder.
````

Before: `CHECK(notice(saved)->text().find(`

## Line 798

````cpp
/// The configuration of the card under MY SCENES in `demo` whose configuration is named `name`,
````

Before: `std::optional<std::size_t> my_scene(const kinetra::LaunchChoice &demo, const std::string &name) {`

## Line 799

````cpp
/// or std::nullopt when no such card starts one.
````

Before: `std::optional<std::size_t> my_scene(const kinetra::LaunchChoice &demo, const std::string &name) {`

## Line 809

````cpp
// namespace
````

Before: `TEST_CASE("SAVE AS FILE, then Demo's page: the saved scene is listed at once and runs (#919)") {`

## Line 828

````cpp
// SAVE AS FILE's notice, left by Enter, asks for Demo's page: the host lists the scenes anew.
````

Before: `kinetra::Camera2D camera;`

## Line 835

````cpp
// The page opens on the SAVE AS FILE card that ran: its configuration did not move.
````

Before: `CHECK(menu.application() == demo_row);`

## Line 841

````cpp
// A scene listed earlier keeps its configuration; the new one comes after it, although its
````

Before: `CHECK(my_scene(after, "ZEBRA") == zebra);`

## Line 842

````cpp
// card sorts first.
````

Before: `CHECK(my_scene(after, "ZEBRA") == zebra);`

## Line 868

````cpp
// A file added in the data folder, and one broken there, show on the next opening; a file
````

Before: `(void)store->write("demo/scenes/added.json", good("Added"));`

## Line 869

````cpp
// changed there shows its new name on its old configuration.
````

Before: `(void)store->write("demo/scenes/added.json", good("Added"));`

## Line 886

````cpp
// Fixed, it starts; removed, its card goes, while its configuration stays and says so.
````

Before: `(void)store->write("demo/scenes/broken.json", good("Fixed"));`

## Line 896

````cpp
// The removed scene's card keeps its place and says the file is gone.
````

Before: `const auto &third_cards = row_named(third.entries, launcher::my_scenes_row)->entries;`

## Line 906

````cpp
// Every opening keeps the stills and the cards of the built-ins.
````

Before: `CHECK(third.preview == first.preview);`

## Line 910

````cpp
// Without scene files Demo's page never changes during a run.
````

Before: `CHECK_FALSE(launcher::applications({0, 42, 0})[demo_row].refresh);`

## Line 915

````cpp
/// A data folder that cannot be listed, read or written, as a read-only or vanished one: each
````

Before: `class FailingStore final : public kinetra_lab::Store {`

## Line 916

````cpp
/// of its operations throws, as a FolderStore's does, once its switch is on.
````

Before: `class FailingStore final : public kinetra_lab::Store {`

## Line 940

````cpp
// namespace
````

Before: `TEST_CASE("a data folder that fails gives a notice or a row that informs, never an ended launcher") {`

## Line 987

````cpp
// Dotio has no scenes at all (#941): with scene files, its page still holds the difficulties
````

Before: `options.scene_files = true;`

## Line 988

````cpp
// alone, a card each that plays.
````

Before: `options.scene_files = true;`

## Line 999

````cpp
/// A playable Demo scene file named `name`.
````

Before: `std::string demo_scene(const std::string &name) {`

## Line 1003

````cpp
/// Options that list the person's scenes of `store`.
````

Before: `launcher::Options listing(std::shared_ptr<kinetra_lab::Store> store) {`

## Line 1010

````cpp
// namespace
````

Before: `TEST_CASE("a scene removed while a later one runs leaves the menu's focus on the one that ran") {`

## Line 1026

````cpp
// As the menu key does: back to the menu, which lists the scenes anew.
````

Before: `host.return_to_menu();`

## Line 1030

````cpp
// host.choices() returns copies: keep the one the card points into.
````

Before: `const auto demo = host.choices()[demo_row];`

## Line 1056

````cpp
// The built-ins, a configuration per SAVE AS FILE row, and one per scene: never one more.
````

Before: `const auto expected = demo::scenario_labels().size() + save_rows + 2;`

## Line 1083

````cpp
// The same file in the data folder again, under another scene name: the run listed it
````

Before: `(void)store->write("demo/scenes/away.json", demo_scene("Back"));`

## Line 1084

````cpp
// before, so it takes its old configuration and none is added.
````

Before: `(void)store->write("demo/scenes/away.json", demo_scene("Back"));`

## Line 1107

````cpp
// Fixing a listed file adds no configuration: it had one from the first listing.
````

Before: `CHECK(fixed.configurations.size() == count);`

## Line 1129

````cpp
// The menu's focus follows an index: no configuration goes while the folder cannot be listed.
````

Before: `CHECK(unlisted.configurations.size() == configurations.size());`

## Line 1164

````cpp
// The person picks ZEBRA under MY SCENES and plays it.
````

Before: `menu.show_configurations({demo_row, *zebra});`

## Line 1174

````cpp
// While it runs, a file whose card sorts first comes into the data folder. The launcher's
````

Before: `(void)store->write("demo/scenes/aardvark.json", demo_scene("Aardvark"));`

## Line 1175

````cpp
// menu key ends the scene and refreshes Demo, as run_launcher() does.
````

Before: `(void)store->write("demo/scenes/aardvark.json", demo_scene("Aardvark"));`

## Line 1182

````cpp
// Enter, through the cards that led to it, starts the scene that ran, not the new one.
````

Before: `std::optional<kinetra::LaunchSelection> again;`

## Line 1204

````cpp
// A built-in still plays.
````

Before: `CHECK(demo.preview(camera, 0));`

## Line 1221

````cpp
/// The page's files as a test sees them: what was downloaded, and a picker that hands over
````

Before: `struct FakeFiles final : kinetra_lab::PageFiles {`

## Line 1222

````cpp
/// `file` (or is cancelled) once `pick` is set.
````

Before: `struct FakeFiles final : kinetra_lab::PageFiles {`

## Line 1248

````cpp
/// MY DATA over `store`, with `files` as the page's (the web build) or none, and its rows as a
````

Before: `struct DataRows {`

## Line 1249

````cpp
/// settings panel holds them.
````

Before: `struct DataRows {`

## Line 1253

````cpp
/// Presses row `index`, as the settings panel does, and returns the notice it left.
````

Before: `std::unique_ptr<kinetra::Session> create(kinetra::Camera2D &, std::size_t index) const {`

## Line 1265

````cpp
/// One frame of `session` with `input`.
````

Before: `void step(kinetra::Session &session, const kinetra::Input &input) {`

## Line 1270

````cpp
// namespace
````

Before: `TEST_CASE("MY DATA on the desktop has one row that names the data folder") {`

## Line 1280

````cpp
// Its press explains how to move the folder, and nothing waits after it.
````

Before: `kinetra::Camera2D camera;`

## Line 1290

````cpp
// A run that keeps nothing says so.
````

Before: `const auto memory = data_row(std::make_shared<kinetra_lab::MemoryStore>());`

## Line 1321

````cpp
// Another browser: IMPORT opens the picker in the frame of the click, then waits.
````

Before: `auto other = std::make_shared<kinetra_lab::MemoryStore>();`

## Line 1343

````cpp
// Leaving starts the page again, so every lab reads its settings anew.
````

Before: `step(*wait, input.tap(kinetra::Key::enter).next_frame());`

## Line 1372

````cpp
/// A browser's storage that is full: every write is refused for room.
````

Before: `class FullStore final : public kinetra_lab::Store {`

## Line 1380

````cpp
// namespace
````

Before: `TEST_CASE("MY DATA's IMPORT puts a scene file of Demo under its scenes (#502, step 6)") {`

## Line 1392

````cpp
// The same file again never replaces the first: it gets the next free name.
````

Before: `const auto again = launcher::import_file(store, demo_text);`

## Line 1397

````cpp
// Demo lists what came in as one of the person's scenes, playable.
````

Before: `const auto demo_scenes =`

## Line 1403

````cpp
// A broken scene still lands, so the lab lists it with its problems; a nameless one is "Scene".
````

Before: `const auto broken = launcher::import_file(store, R"({"format": "demo.scene", "version": 1, "data": {}})");`

## Line 1406

````cpp
// A name of only blanks is no name either.
````

Before: `const auto blank = launcher::import_file(`

## Line 1435

````cpp
// No SAVE AS FILE rows: the scene follows the built-ins.
````

Before: `CHECK(*friends == demo::scenario_labels().size());`

## Line 1442

````cpp
// Dotio's old balance file too: Dotio has no scenes (#941).
````

Before: `for (const auto *text : {R"({"format": "i4sim.blueprint", "version": 1, "name": "Line", "data": {}})",`

## Line 1489

````cpp
// A name that reads as a path stays a name: the file lands under demo/scenes/, nowhere else.
````

Before: `const auto climbing = launcher::import_file(store, scene(R"("../../settings")"));`

## Line 1493

````cpp
// A person's own file whose name shares the slug is never replaced by a friend's.
````

Before: `const auto shared = launcher::import_file(store, scene(R"("Big Maze #2")"));`

## Line 1497

````cpp
// An empty name, or one that is no text, is "Scene" in the message as in the entry.
````

Before: `for (const auto *name : {R"("")", "42", "null", R"(["Maze"])"}) {`

## Line 1507

````cpp
// Only the exact format of a lab is taken.
````

Before: `for (const auto *format : {"Demo.Scene", "demo.scene ", "dotio.scene"}) {`

## Line 1600

````cpp
// A run over a store that remembers its settings, as a person's: a preview must neither become
````

Before: `launcher::Options options{0, 42, 0};`

## Line 1601

````cpp
// Dotio's last difficulty nor write a settings file, a scene file or anything else.
````

Before: `launcher::Options options{0, 42, 0};`

## Line 1622

````cpp
// The built-ins of Demo, Dotio's difficulties and i4sim's blueprints play; a person's scenes,
````

Before: `const bool plays = (application == demo_row && index < demo::scenario_labels().size()) ||`

## Line 1623

````cpp
// SAVE AS FILE, i4sim's blueprint screen and Evo's worlds keep the still.
````

Before: `const bool plays = (application == demo_row && index < demo::scenario_labels().size()) ||`

## Line 1647

````cpp
// CALM MODE is the run's; SOUND is a copy, which the preview cannot switch for the run.
````

Before: `CHECK(preview->accessibility == run->accessibility);`

## Line 1654

````cpp
/// Every card of `registrations` that plays in the overlay, played through kinetra::SessionHost as
````

Before: `std::size_t play_every_preview(std::vector<kinetra::ApplicationRegistration> registrations, int frames) {`

## Line 1655

````cpp
/// the launcher's menu does, for `frames` frames of 1/60 s each.
````

Before: `std::size_t play_every_preview(std::vector<kinetra::ApplicationRegistration> registrations, int frames) {`

## Line 1678

````cpp
// namespace
````

Before: `TEST_CASE("previews that play for seconds in the menu leave the run's store and settings alone") {`

## Line 1681

````cpp
// Four seconds per card through the host, as a person resting the pointer on one, after the
````

Before: `launcher::Options options{0, 42, 0};`

## Line 1682

````cpp
// menu went over every card: a few frames of a session made by hand are not that.
````

Before: `launcher::Options options{0, 42, 0};`

## Line 1695

````cpp
// `kinetra --scene FILE`: a person's own scene, as MY SCENES' are, so it does not play.
````

Before: `launcher::Options options{0, 42, 0};`

## Line 1718

````cpp
// `kinetra_dotio`: the executable built the first session with the run's memory, which keeps
````

Before: `const auto store = std::make_shared<kinetra_lab::MemoryStore>();`

## Line 1719

````cpp
// its settings; the menu's overlay must neither take that session nor write the difficulty.
````

Before: `const auto store = std::make_shared<kinetra_lab::MemoryStore>();`

## Line 1748

````cpp
// The preview and the start share the blueprint files: previewing must not use them up.
````

Before: `auto registrations = launcher::applications({0, 42, 0});`

## Line 1772

````cpp
// Demo, Dotio, i4sim's factory (its blueprint screen has no panel) and Evo's first world, whose
````

Before: `const std::vector<std::pair<std::size_t, std::size_t>> starts{{std::size_t(Variant::demo), 0},`

## Line 1773

````cpp
// founders go to school first (SchoolWait), finished here.
````

Before: `const std::vector<std::pair<std::size_t, std::size_t>> starts{{std::size_t(Variant::demo), 0},`

## Line 1792

````cpp
// DATA FOLDER follows VOLUME, right below SOUND; the focus starts on none.
````

Before: `for (std::size_t row = 0; row < kinetra_lab::settings_row("VOLUME") + 2; ++row)`

## Line 1803

````cpp
// Leaving the notice, here with the gamepad's A as a player with only a gamepad does, goes
````

Before: `frame(input.next_frame());`

## Line 1804

````cpp
// back to the lab, not to its page.
````

Before: `frame(input.next_frame());`

## Line 1813

````cpp
/// The lab's own session behind a registration's `session`: past MY DATA and, for Evo, the
````

Before: `kinetra_lab::Session *lab_session(kinetra::Session &session, kinetra::Camera2D &camera) {`

## Line 1814

````cpp
/// schools' wait, which `camera` finishes. Null when it is no kinetra_lab::Session.
````

Before: `kinetra_lab::Session *lab_session(kinetra::Session &session, kinetra::Camera2D &camera) {`

## Line 1826

````cpp
/// The labs as their registrations start them, with the name their cards begin with.
````

Before: `const std::vector<std::tuple<std::size_t, std::size_t, std::string>> lab_starts{`

## Line 1829

````cpp
// namespace
````

Before: `TEST_CASE("every lab has an explain card for each row of its settings panel, VOLUME included (#355)") {`

## Line 1878

````cpp
// The focus starts on none: the first Down focuses the first row.
````

Before: `for (std::size_t row = 0; row <= kinetra_lab::settings_row("VOLUME"); ++row)`

## Line 1882

````cpp
// One notch is 0.05.
````

Before: `CHECK(first.settings->sound()->volume == doctest::Approx(0.35f));`

## Line 1884

````cpp
// Far past zero, it stops at silent and SOUND stays on.
````

Before: `for (int notch = 0; notch < 30; ++notch)`

## Line 1892

````cpp
// Another lab's VOLUME row moves the same value: one notch up from 0.15 is 0.2.
````

Before: `session = registrations[demo_row].create(camera, 0);`

## Line 1930

````cpp
// With a result, A leaves.
````

Before: `auto refused = web.create(camera, launcher::my_data_import);`

## Line 1949

````cpp
// kinetra::SettingsOverlay::scale() sizes the panel for 228 x 440 panel pixels (SMB-M87/Kinetra#411,
````

Before: `const std::vector<std::string> sim(5, "WASD / ARROWS  MOVE"), debug(3, "1 - 6  TOGGLE LAYERS");`

## Line 1950

````cpp
// SMB-M87/Kinetra#468). i4sim's panel is Lab's tallest: five lines of SIM CONTROLS, three of its own
````

Before: `const std::vector<std::string> sim(5, "WASD / ARROWS  MOVE"), debug(3, "1 - 6  TOGGLE LAYERS");`

## Line 1951

````cpp
// and five shared under DEBUG CONTROLS. With both help sections open it was 361 high before MY DATA
````

Before: `const std::vector<std::string> sim(5, "WASD / ARROWS  MOVE"), debug(3, "1 - 6  TOGGLE LAYERS");`

## Line 1952

````cpp
// and VOLUME and is at most 430 with them (DATA FOLDER's path wraps under its button), so it fits
````

Before: `const std::vector<std::string> sim(5, "WASD / ARROWS  MOVE"), debug(3, "1 - 6  TOGGLE LAYERS");`

## Line 1953

````cpp
// 440 in every window. With the sections closed, or SIM CONTROLS alone open, it fits 333.
````

Before: `const std::vector<std::string> sim(5, "WASD / ARROWS  MOVE"), debug(3, "1 - 6  TOGGLE LAYERS");`

## Line 1986

````cpp
/// A lab's session that counts its frames, asks for `asks`, and on frame `press_on` presses
````

Before: `struct FakeLab final : kinetra::Session {`

## Line 1987

````cpp
/// `row` of MY DATA, as its settings panel would.
````

Before: `struct FakeLab final : kinetra::Session {`

## Line 2004

````cpp
/// Registrations of a run a person started on the web page: MY DATA over `store` and `files`.
````

Before: `std::vector<kinetra::ApplicationRegistration> web_run(std::shared_ptr<kinetra_lab::Store> store,`

## Line 2013

````cpp
// namespace
````

Before: `TEST_CASE("WithMyData refuses a missing lab or a missing MY DATA") {`

## Line 2056

````cpp
// The frame of the press already ends with the notice in the lab's place.
````

Before: `step(with, input.next_frame());`

## Line 2060

````cpp
// The lab asking to leave does not end the notice or the run while the notice shows.
````

Before: `lab.asks = kinetra::SessionRequest::menu;`

## Line 2069

````cpp
// Escape leaves the notice for the lab, which runs on from where it stood.
````

Before: `step(with, input.tap(kinetra::Key::escape).next_frame());`

## Line 2092

````cpp
// EXPORT and IMPORT follow VOLUME, right below SOUND; the focus starts on none.
````

Before: `for (std::size_t row = 0; row < kinetra_lab::settings_row("VOLUME") + 3; ++row)`

## Line 2103

````cpp
// Escape while the picker is open: back to the lab, not to Demo's page.
````

Before: `frame(input.next_frame());`

## Line 2142

````cpp
// Evo's worlds start with their school (SchoolWait), which holds no cards: Evo is in its explain tests.
````

Before: `const std::vector<std::tuple<std::size_t, std::size_t, std::string>> labs{`

## Line 2169

````cpp
// A configuration of each lab that starts at once: Evo's OPEN WORLD needs no school.
````

Before: `const std::array<std::tuple<Variant, std::size_t, std::string_view>, 4> starts{`

## Line 2180

````cpp
// The session writes to the run's log too: its time, its swaps and its events.
````

Before: `const auto *lab = dynamic_cast<const kinetra_lab::Session *>(session.get());`

## Line 2196

````cpp
// Without a log the registrations write nowhere and start the same.
````

Before: `const auto quiet = launcher::applications({0, 42, 0});`

## Line 2209

````cpp
// Demo, Dotio, i4sim's factory and Evo's first world, whose founders go to school first.
````

Before: `const std::array<std::pair<Variant, std::size_t>, 4> starts{`

## Line 2227

````cpp
// The session's frames count from 0, one per frame, whatever wraps it. finish() builds
````

Before: `CHECK(log.time().frame == (school ? 3U : 2U));`

## Line 2228

````cpp
// Evo's world and runs its first frame (SchoolWait::found()), with the log already
````

Before: `CHECK(log.time().frame == (school ? 3U : 2U));`

## Line 2229

````cpp
// attached: that is frame 0, so the three frames here are 1 to 3.
````

Before: `CHECK(log.time().frame == (school ? 3U : 2U));`
