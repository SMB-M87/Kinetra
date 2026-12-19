# Comments of launcher/src/applications.cpp

Raw material, not published: the comments removed from `launcher/src/applications.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 46

````cpp
/// Starts every application from the world origin at its own initial zoom.
````

Before: `void reset(kinetra::Camera2D &camera, float zoom) {`

## Line 52

````cpp
/// One of Evo's configurations: a habitat, or the world of the release.
````

Before: `struct EvoStart {`

## Line 59

````cpp
/// The world of the release: the stored open world, which the graduates of the stored
````

Before: `bool release{};`

## Line 60

````cpp
/// schools founded on the open world's own seed, whatever the launcher's.
````

Before: `bool release{};`

## Line 62

````cpp
/// The release film's settling run, on evo_settlers_seed whatever the launcher's seed.
````

Before: `bool film{};`

## Line 64

````cpp
/// One line (evo::one_line_settings()): one graduate of the stored schools founds it, so
````

Before: `bool line{};`

## Line 65

````cpp
/// it starts without a school, and the hand has no hunters.
````

Before: `bool line{};`

## Line 68

````cpp
/// Indexed by EvoHabitat.
````

Before: `constexpr EvoStart evo_starts[]{{"MEADOW", evo::Habitat::meadow, false},`

## Line 80

````cpp
// The launcher's rows are Evo's configurations, which name the window and its card.
````

Before: `static_assert(evo::configurations.size() == evo_habitat_count);`

## Line 91

````cpp
/// What the settlers' row adds to their card: that it is the film's run, and what to watch for.
````

Before: `constexpr const char *settlers_film =`

## Line 92

````cpp
// Measured with `kinetra_evo --seed 1 --settle --seconds 1800` on 2026-12-11: fire at 224 s, a
````

Before: `constexpr const char *settlers_film =`

## Line 93

````cpp
// kiln at 974 s, an engine at 1126 s and, since a mine keeps no metal back (#806), a mine at 1344 s.
````

Before: `constexpr const char *settlers_film =`

## Line 99

````cpp
/// The text of the preview card of Evo's world `habitat`: the world's explain card, what it is,
````

Before: `std::string evo_world_text(std::size_t habitat) {`

## Line 100

````cpp
/// why, and what to try, as its card says it in the world (evo::configuration_explain_card()).
````

Before: `std::string evo_world_text(std::size_t habitat) {`

## Line 109

````cpp
/// Evo's founders once they went to school: they follow from the seed alone, and the schools
````

Before: `struct EvoFounders {`

## Line 110

````cpp
/// take seconds, so the registration keeps them for its later starts.
````

Before: `struct EvoFounders {`

## Line 116

````cpp
/// An Evo session in the world of row `index` for `seed` (the settlers take their own), with
````

Before: `std::unique_ptr<kinetra::Session> start_evo(std::uint32_t seed, std::size_t index,`

## Line 117

````cpp
/// the founders that `kept` holds for that seed or that go to school now, and the launcher's
````

Before: `std::unique_ptr<kinetra::Session> start_evo(std::uint32_t seed, std::size_t index,`

## Line 118

````cpp
/// explain guide memory for Evo. The hunters' pupil of the seed is the hand's hunter founder
````

Before: `std::unique_ptr<kinetra::Session> start_evo(std::uint32_t seed, std::size_t index,`

## Line 119

````cpp
/// in every habitat (HUNTERS), and a founder of the world only in one with hunters.
````

Before: `std::unique_ptr<kinetra::Session> start_evo(std::uint32_t seed, std::size_t index,`

## Line 132

````cpp
// The world of the release is compiled in, so it starts without a school and goes on
````

Before: `if (start.release)`

## Line 133

````cpp
// from where the release stored it; its hand releases the hunter stored with it (#910).
````

Before: `if (start.release)`

## Line 136

````cpp
// One line is founded by the first graduate of the stored schools, compiled in, so it
````

Before: `if (start.line)`

## Line 137

````cpp
// starts at once, on the web too; its hand has no hunter founder, so HUNTERS is dimmed.
````

Before: `if (start.line)`

## Line 141

````cpp
// A habitat founded here moves as the program's founded worlds do (#713); the stored world
````

Before: `settings.movement = evo::default_movement;`

## Line 142

````cpp
// above keeps the movement it was stored with.
````

Before: `settings.movement = evo::default_movement;`

## Line 148

````cpp
// Every habitat's hand releases hunters (HUNTERS), so the hunters' pupil goes to school for
````

Before: `const bool hunter = !founded.hunter;`

## Line 149

````cpp
// a world without hunters too; only a world with hunters makes it a founder of the world.
````

Before: `const bool hunter = !founded.hunter;`

## Line 153

````cpp
// The world from the founders `kept` holds, once they all went to school.
````

Before: `const auto found = [seed, settings, guide, hunters = start.hunters, &founded]() {`

## Line 162

````cpp
// The schools take seconds: they run on a thread while the window shows the wait, and
````

Before: `const std::size_t pupils = (grazers ? 3U : 0U) + (hunter ? 1U : 0U);`

## Line 163

````cpp
// their founders follow from the seed alone, whatever the thread's pace.
````

Before: `const std::size_t pupils = (grazers ? 3U : 0U) + (hunter ? 1U : 0U);`

## Line 164

````cpp
// A grazer pupil per school of Schools::all, and the hunters' one.
````

Before: `const std::size_t pupils = (grazers ? 3U : 0U) + (hunter ? 1U : 0U);`

## Line 176

````cpp
// The map stays while the wait does, whatever the registration's life.
````

Before: `[grazers, hunter, kept, &founded, found](std::vector<evo::Founder> founders) {`

## Line 187

````cpp
/// Evo's configuration page: a card per world, in evo_cards' order.
````

Before: `std::vector<kinetra::LaunchEntry> evo_entries() {`

## Line 196

````cpp
/// Demo's configuration page: a card per scene, those that each show one thing of the engine
````

Before: `std::vector<kinetra::LaunchEntry> demo_entries() {`

## Line 197

````cpp
/// from Gravity on, then Terrain's streamed sandbox.
````

Before: `std::vector<kinetra::LaunchEntry> demo_entries() {`

## Line 207

````cpp
/// Demo's segment of the store: its scene files are `demo/scenes/<slug>.json`.
````

Before: `constexpr std::string_view demo_lab = demo::scene_lab;`

## Line 210

````cpp
/// What a configuration of Demo past its built-ins starts (#502).
````

Before: `struct SceneStart {`

## Line 213

````cpp
/// A person's scene file, read again from the store when it starts.
````

Before: `mine,`

## Line 215

````cpp
/// SAVE AS FILE of a built-in: writes it into the store and says where.
````

Before: `save,`

## Line 217

````cpp
/// The scene file of the options (`kinetra --scene FILE`).
````

Before: `file,`

## Line 220

````cpp
/// `mine`: the scene's store entry.
````

Before: `std::string entry{};`

## Line 222

````cpp
/// `save`: the built-in configuration it writes, and its label.
````

Before: `std::size_t builtin{};`

## Line 227

````cpp
/// A built-in that SAVE AS FILE can write: its configuration and label.
````

Before: `struct Saveable {`

## Line 233

````cpp
/// A person's scene the run has listed, in the order it first listed them: its configuration
````

Before: `struct KnownScene {`

## Line 234

````cpp
/// keeps its index for the whole run, so a refresh only appends (ApplicationRegistration::refresh).
````

Before: `struct KnownScene {`

## Line 236

````cpp
/// The scene's store entry, and the name of its configuration as last listed.
````

Before: `std::string entry, name;`

## Line 240

````cpp
/// A lab's configurations past its built-ins, and the rows that list them on its page.
````

Before: `struct SceneRows {`

## Line 242

````cpp
/// Names of the configurations past the built-ins, and what each starts, in step.
````

Before: `std::vector<std::string> configurations;`

## Line 245

````cpp
/// MY SCENES (a page of the person's scenes, or a row that informs when there are none) and
````

Before: `kinetra::LaunchEntry mine, save;`

## Line 246

````cpp
/// SAVE AS FILE (a page of the built-ins).
````

Before: `kinetra::LaunchEntry mine, save;`

## Line 250

````cpp
/// `text` in capitals (ASCII letters), as every row of the launcher is.
````

Before: `std::string capitals(std::string text) {`

## Line 258

````cpp
/// The lines of `problems`, at most listed_problems, then how many more there are.
````

Before: `std::string problem_lines(const std::vector<kinetra_lab::SceneProblem> &problems) {`

## Line 269

````cpp
/// The rows of `scenes`, a person's scene files of lab `lab` in `store` as listed now, and SAVE AS
````

Before: `SceneRows scene_rows(const kinetra_lab::Store &store, std::string_view lab,`

## Line 270

````cpp
/// FILE of `saveable`, for a lab whose first `builtins` configurations are its built-ins. The
````

Before: `SceneRows scene_rows(const kinetra_lab::Store &store, std::string_view lab,`

## Line 271

````cpp
/// configurations after them never move during a run (#919): the scene file of the options, named
````

Before: `SceneRows scene_rows(const kinetra_lab::Store &store, std::string_view lab,`

## Line 272

````cpp
/// `file_name`, when there is one; one per SAVE AS FILE row; then one per scene of `known`, which
````

Before: `SceneRows scene_rows(const kinetra_lab::Store &store, std::string_view lab,`

## Line 273

````cpp
/// gains the scenes listed for the first time at its end; MY SCENES's cards follow `known`'s order. A
````

Before: `SceneRows scene_rows(const kinetra_lab::Store &store, std::string_view lab,`

## Line 274

````cpp
/// scene listed before and gone now keeps its configuration, which says it no longer exists, and a
````

Before: `SceneRows scene_rows(const kinetra_lab::Store &store, std::string_view lab,`

## Line 275

````cpp
/// card in its place that says so. A non-empty `unlisted` is why
````

Before: `SceneRows scene_rows(const kinetra_lab::Store &store, std::string_view lab,`

## Line 276

````cpp
/// the store could not list the scenes, which MY SCENES then says; without `saveable` (the web
````

Before: `SceneRows scene_rows(const kinetra_lab::Store &store, std::string_view lab,`

## Line 277

````cpp
/// build) MY SCENES names IMPORT as the way a scene comes in.
````

Before: `SceneRows scene_rows(const kinetra_lab::Store &store, std::string_view lab,`

## Line 301

````cpp
// A scene keeps the configuration and the card place it got when first listed; a new one goes
````

Before: `for (const auto &scene : scenes) {`

## Line 302

````cpp
// at the end, so the menu's focus, which follows a configuration and a card's place, stays on
````

Before: `for (const auto &scene : scenes) {`

## Line 303

````cpp
// the scene it was on.
````

Before: `for (const auto &scene : scenes) {`

## Line 316

````cpp
// A store that cannot list shows no cards: MY SCENES says why instead.
````

Before: `for (std::size_t index = 0; unlisted.empty() && index < known.size(); ++index) {`

## Line 319

````cpp
// Gone from the store: a card that says so keeps its place, so the cards after it never
````

Before: `if (scene == scenes.end()) {`

## Line 320

````cpp
// move under the menu's focus.
````

Before: `if (scene == scenes.end()) {`

## Line 331

````cpp
// Listed but not started: a row that informs, with the file's problems.
````

Before: `rows.mine.entries.push_back({.name = known[index].name,`

## Line 360

````cpp
/// Writes the scene file `text(name)` of built-in `label` into `store` under a free entry of
````

Before: `std::unique_ptr<kinetra::Session> save_scene(kinetra_lab::Store &store, std::string_view lab,`

## Line 361

````cpp
/// lab `lab`, and says where; or that the store had no room. `window` titles the notice.
````

Before: `std::unique_ptr<kinetra::Session> save_scene(kinetra_lab::Store &store, std::string_view lab,`

## Line 366

````cpp
// A data folder that cannot be read or written throws: a notice says so, and the launcher
````

Before: `std::string name, entry;`

## Line 367

````cpp
// goes on.
````

Before: `std::string name, entry;`

## Line 387

````cpp
/// Reads entry `entry` of `store` into `text`; or, when it no longer exists or cannot be read,
````

Before: `std::unique_ptr<kinetra::Session> read_scene_text(const kinetra_lab::Store &store, const std::string &entry,`

## Line 388

````cpp
/// returns the notice that says so, titled `window`.
````

Before: `std::unique_ptr<kinetra::Session> read_scene_text(const kinetra_lab::Store &store, const std::string &entry,`

## Line 406

````cpp
/// A person's scenes of lab `lab` in `store` (kinetra_lab::user_scenes()); none, with why in
````

Before: `std::vector<kinetra_lab::UserScene>`

## Line 407

````cpp
/// `unlisted`, when the store cannot list its entries.
````

Before: `std::vector<kinetra_lab::UserScene>`

## Line 420

````cpp
/// What a person's scene file that no longer reads well says when its row is confirmed.
````

Before: `std::unique_ptr<kinetra::Session> cannot_start(const kinetra_lab::Store &store, const std::string &entry,`

## Line 430

````cpp
/// Gives each card of `entries` that starts a configuration of `choice` the still of that
````

Before: `void attach_stills(const kinetra::LaunchChoice &choice, std::string_view lab,`

## Line 431

````cpp
/// configuration in lab `lab` (launcher/stills.h), pages' cards included; a card without a
````

Before: `void attach_stills(const kinetra::LaunchChoice &choice, std::string_view lab,`

## Line 432

````cpp
/// still keeps an empty picture slot.
````

Before: `void attach_stills(const kinetra::LaunchChoice &choice, std::string_view lab,`

## Line 442

````cpp
/// Gives `choice` its stills: the card on the application list that of its configuration
````

Before: `void attach_stills(kinetra::LaunchChoice &choice, std::string_view lab, std::string_view label) {`

## Line 443

````cpp
/// `label`, and the cards of its pages theirs (attach_stills() above).
````

Before: `void attach_stills(kinetra::LaunchChoice &choice, std::string_view lab, std::string_view label) {`

## Line 449

````cpp
/// Dotio's configuration page: a row per difficulty that starts it and says in a line what it
````

Before: `std::vector<kinetra::LaunchEntry> dotio_entries() {`

## Line 450

````cpp
/// leads to.
````

Before: `std::vector<kinetra::LaunchEntry> dotio_entries() {`

## Line 458

````cpp
/// Demo's configurations past its built-ins in one run, which its registration's refresh lists
````

Before: `struct DemoScenes {`

## Line 459

````cpp
/// anew: the scenes listed so far and what each configuration starts.
````

Before: `struct DemoScenes {`

## Line 465

````cpp
/// Demo's choice with a person's scenes as `options.store` holds them now (Options::scene_files),
````

Before: `kinetra::LaunchChoice demo_choice(const Options &options, DemoScenes &scenes) {`

## Line 466

````cpp
/// which `scenes` keeps for the session factory.
````

Before: `kinetra::LaunchChoice demo_choice(const Options &options, DemoScenes &scenes) {`

## Line 469

````cpp
// SAVE AS FILE writes a file to change in a text editor: only where the store is a folder, not
````

Before: `std::vector<Saveable> saveable;`

## Line 470

````cpp
// in the browser's storage (Options::page_files), from which only EXPORT gets a file out.
````

Before: `std::vector<Saveable> saveable;`

## Line 490

````cpp
// The application list shows Doorway's still, where two groups squeeze past each other.
````

Before: `attach_stills(demo, "demo", "DOORWAY");`

## Line 500

````cpp
// namespace
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options) {`

## Line 504

````cpp
// A lab's helper memory for the run: the one in the options, or one for the lab in the
````

Before: `auto settings = options.settings;`

## Line 505

````cpp
// run's saved settings, which share one accessibility value, one sound value and the run's
````

Before: `auto settings = options.settings;`

## Line 506

````cpp
// one store, so CALM MODE and SOUND hold in every lab and outlive the run.
````

Before: `auto settings = options.settings;`

## Line 508

````cpp
// MY DATA's rows in every lab's settings panel, for a run a person started (Options::my_data).
````

Before: `const auto data = options.my_data && !options.guide`

## Line 522

````cpp
// Demo: the built-ins, then a person's scenes and SAVE AS FILE when listed (#502), listed anew
````

Before: `const auto demo_scenes = std::make_shared<DemoScenes>();`

## Line 523

````cpp
// whenever Demo's page opens or a scene returns to it (#919).
````

Before: `const auto demo_scenes = std::make_shared<DemoScenes>();`

## Line 527

````cpp
// The overlay plays a built-in scene silently, on a memory that writes nothing (preview_memory());
````

Before: `auto demo_preview =`

## Line 528

````cpp
// a person's scene and SAVE AS FILE keep the still: SAVE AS FILE writes.
````

Before: `auto demo_preview =`

## Line 539

````cpp
// One helper memory for the run: CALM MODE and SOUND hold in every scene.
````

Before: `[options, guide = memory("demo"), builtins = demo_labels.size(),`

## Line 574

````cpp
// Off without a person's scenes: Demo's page then never changes.
````

Before: `options.scene_files ? std::function<kinetra::LaunchChoice()>(`

## Line 578

````cpp
// Dotio: the difficulties alone; a pick plays (#941).
````

Before: `const auto difficulties = dotio::difficulty_names();`

## Line 585

````cpp
// As Demo's: a difficulty plays; its memory keeps no settings, so a preview never becomes the
````

Before: `auto dotio_preview = [options, guide = kinetra_lab::preview_memory(memory("dotio"))](`

## Line 586

````cpp
// difficulty last started.
````

Before: `auto dotio_preview = [options, guide = kinetra_lab::preview_memory(memory("dotio"))](`

## Line 592

````cpp
// Nobody plays a preview: its rounds start over at once instead of waiting (#476).
````

Before: `session->application().simulation().set_after_death(dotio::AfterDeath::restart);`

## Line 597

````cpp
// One helper memory for the run, as Demo's.
````

Before: `[options, guide = memory("dotio")](`

## Line 604

````cpp
// i4sim: configuration 0, which no card shows, opens its blueprint screen; then a card per
````

Before: `kinetra::LaunchChoice i4sim{`

## Line 605

````cpp
// showcase scene and blueprint of its catalog, the cards that screen shows.
````

Before: `kinetra::LaunchChoice i4sim{`

## Line 619

````cpp
// No catalog: the card starts the blueprint screen, which shows why.
````

Before: `i4sim.entries.clear();`

## Line 626

````cpp
// The application list shows the small original floor, calm and sharp at a card's size.
````

Before: `attach_stills(i4sim, "i4sim", "1680x960+");`

## Line 628

````cpp
// A card's blueprint plays, running; the blueprint screen keeps its still.
````

Before: `auto i4sim_preview = [options, guide = kinetra_lab::preview_memory(memory("i4sim")),`

## Line 639

````cpp
// One helper memory for the run, as Demo's.
````

Before: `[options, guide = memory("i4sim"), files = std::move(i4sim_files)](`

## Line 656

````cpp
// Evo opens on one line (#1032): `--variant evo` starts it, and its card is selected.
````

Before: `static_cast<std::size_t>(EvoHabitat::one_line)};`

## Line 664

````cpp
// Evo fits its camera to the meadow on its first frame.
````

Before: `camera.position = {};`

## Line 669

````cpp
// Evo's worlds keep their stills: their schools take seconds (#945 redesigns Evo).
````

Before: `[](kinetra::Camera2D &, std::size_t) -> std::unique_ptr<kinetra::Session> { return nullptr; }});`

## Line 671

````cpp
// Each start of a lab goes into the run's log, by the lab's own category, and the session
````

Before: `if (options.log) {`

## Line 672

````cpp
// writes to it (attach_log), before MY DATA wraps it. A Variant's
````

Before: `if (options.log) {`

## Line 673

````cpp
// registration is at the Variant's value, as selection() reads it.
````

Before: `if (options.log) {`

## Line 689

````cpp
// A refresh only appends, so an index the first choice lists keeps its name.
````

Before: `{"name", configuration < names.size() ? names[configuration] : std::string()},`

## Line 696

````cpp
// A press of a MY DATA row shows its notice in the lab's place (WithMyData).
````

Before: `if (data)`

## Line 710

````cpp
// Evo's schools build the world later: the wait hands the log on.
````

Before: `else if (auto *wait = dynamic_cast<SchoolWait *>(session))`

## Line 731

````cpp
// Different names can share a slug (`Maze #1`, `Maze 1`): what decides is the entry. The
````

Before: `const auto slug = kinetra_lab::scene_slug(label);`

## Line 732

````cpp
// number goes on the label's slug, shortened so that `-<number>` always fits.
````

Before: `const auto slug = kinetra_lab::scene_slug(label);`

## Line 765

````cpp
// The world of one line was called ADA'S LINE before its founder's name came from the
````

Before: `if (habitat == EvoHabitat::one_line && name == "ada-s-line")`

## Line 766

````cpp
// seed (#1050): its old name still starts it.
````

Before: `if (habitat == EvoHabitat::one_line && name == "ada-s-line")`

## Line 784

````cpp
// Evo opens on one line (#1032), unless `--habitat` names another world.
````

Before: `return {application, static_cast<std::size_t>(options.evo_habitat)};`

## Line 791

````cpp
// The file's configuration is the first after Demo's built-ins (scene_rows()).
````

Before: `if (!options.demo_file)`

## Line 800

````cpp
// namespace launcher
````
