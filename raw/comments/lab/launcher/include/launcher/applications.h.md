# Comments of launcher/include/launcher/applications.h

Raw material, not published: the comments removed from `launcher/include/launcher/applications.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 19

````cpp
/// Composition of the bundled `kinetra` launcher: which applications it offers, in which
````

Before: `namespace launcher {`

## Line 20

````cpp
/// order, and how each one starts.
````

Before: `namespace launcher {`

## Line 23

````cpp
/// The bundled applications in menu order; the value is the registration index.
````

Before: `enum class Variant { demo, dotio, i4sim, evo };`

## Line 26

````cpp
/// What Evo's row starts; the value is the configuration index (evo::Configuration). The
````

Before: `enum class EvoHabitat {`

## Line 27

````cpp
/// meadow and maze have hunter variants, the rift has a tools variant, and grazers settle in
````

Before: `enum class EvoHabitat {`

## Line 28

````cpp
/// the meadow with camps, among hunters, and as the settlers, without; the open world is the
````

Before: `enum class EvoHabitat {`

## Line 29

````cpp
/// world of the release. The settlers start on seed 1 whatever the launcher's seed: the
````

Before: `enum class EvoHabitat {`

## Line 30

````cpp
/// settling run of the release film, in which a tribe climbs from fire to an engine. One line
````

Before: `enum class EvoHabitat {`

## Line 31

````cpp
/// is the settlers' meadow founded by one grazer, the first step of Evo's redesign (#945).
````

Before: `enum class EvoHabitat {`

## Line 44

````cpp
/// Number of Evo's configurations.
````

Before: `inline constexpr auto evo_habitat_count = static_cast<std::size_t>(EvoHabitat::one_line) + 1;`

## Line 46

````cpp
/// The name `kinetra --habitat` takes for `habitat`: its label's words in lower case, joined by
````

Before: `std::string evo_habitat_name(EvoHabitat habitat);`

## Line 47

````cpp
/// '-' as still_name() joins them: "meadow", "meadow-with-hunters", "one-line".
````

Before: `std::string evo_habitat_name(EvoHabitat habitat);`

## Line 49

````cpp
/// The habitat named `name` (evo_habitat_name()); throws std::invalid_argument, naming them
````

Before: `EvoHabitat evo_habitat_named(std::string_view name);`

## Line 50

````cpp
/// all, for any other name.
````

Before: `EvoHabitat evo_habitat_named(std::string_view name);`

## Line 52

````cpp
/// The seed the settlers start on: the release film's (SMB-M87/Kinetra-Lab#636).
````

Before: `inline constexpr std::uint32_t evo_settlers_seed = 1;`

## Line 54

````cpp
/// Evo's configuration page, a card per world, in order: one line first, where Evo starts
````

Before: `inline constexpr std::array<EvoHabitat, evo_habitat_count> evo_cards{`

## Line 55

````cpp
/// (#1032), then the open world and the two worlds of camps, where the release's story is, then
````

Before: `inline constexpr std::array<EvoHabitat, evo_habitat_count> evo_cards{`

## Line 56

````cpp
/// the meadow, maze and rift with their variants.
````

Before: `inline constexpr std::array<EvoHabitat, evo_habitat_count> evo_cards{`

## Line 63

````cpp
/// The card of `habitat` on Evo's configuration page.
````

Before: `constexpr std::size_t evo_card(EvoHabitat habitat) {`

## Line 70

````cpp
/// The cards of Demo's MY SCENES or SAVE AS FILE page, which follow its built-ins when
````

Before: `inline constexpr const char *my_scenes_row = "MY SCENES";`

## Line 71

````cpp
/// Options::scene_files lists them.
````

Before: `inline constexpr const char *my_scenes_row = "MY SCENES";`

## Line 74

````cpp
/// The most problems a broken scene's preview card lists before "and n more".
````

Before: `inline constexpr std::size_t listed_problems = 5;`

## Line 76

````cpp
/// The card of Demo's scene `scenario`, an index into demo::scenario_labels(), on Demo's page:
````

Before: `std::size_t demo_card(std::size_t scenario);`

## Line 77

````cpp
/// the scenes from Gravity on, each built around one mechanism, then Terrain. Throws
````

Before: `std::size_t demo_card(std::size_t scenario);`

## Line 78

````cpp
/// std::out_of_range when Demo has no such scene.
````

Before: `std::size_t demo_card(std::size_t scenario);`

## Line 80

````cpp
/// The card of Demo's scene `scenario`.
````

Before: `std::size_t demo_card(demo::Scenario scenario);`

## Line 83

````cpp
/// Choices that apply to every launch of one program run.
````

Before: `struct Options {`

## Line 85

````cpp
/// Number of initial Demo terrain agents, 0..300.
````

Before: `int agents{};`

## Line 87

````cpp
/// World seed shared by all applications.
````

Before: `std::uint32_t seed{};`

## Line 89

````cpp
/// Default Dotio difficulty, an index into dotio::difficulty_names().
````

Before: `std::size_t dotio_difficulty{};`

## Line 91

````cpp
/// Default Demo scenario, an index into demo::scenario_labels().
````

Before: `std::size_t demo_scenario{};`

## Line 93

````cpp
/// The world `--variant evo` starts (`kinetra --habitat`): one line unless given (#1032).
````

Before: `EvoHabitat evo_habitat{EvoHabitat::one_line};`

## Line 95

````cpp
/// The helper memory (the run's CALM MODE, SOUND and store) of every start of the lab, for a
````

Before: `std::shared_ptr<kinetra_lab::GuideMemory> guide{};`

## Line 96

````cpp
/// lab started alone, whose first session the executable built with it (alone.h).
````

Before: `std::shared_ptr<kinetra_lab::GuideMemory> guide{};`

## Line 97

````cpp
/// Null gives each of them a memory of its own for the run, as the launcher does, all
````

Before: `std::shared_ptr<kinetra_lab::GuideMemory> guide{};`

## Line 98

````cpp
/// sharing the run's settings (`settings`): CALM MODE and SOUND hold in every lab.
````

Before: `std::shared_ptr<kinetra_lab::GuideMemory> guide{};`

## Line 100

````cpp
/// The run's store, put into the memory of every lab (GuideMemory::store) where `guide` is
````

Before: `std::shared_ptr<kinetra_lab::Store> store{std::make_shared<kinetra_lab::MemoryStore>()};`

## Line 101

````cpp
/// null; a given `guide` keeps its own. A MemoryStore unless the program a person started
````

Before: `std::shared_ptr<kinetra_lab::Store> store{std::make_shared<kinetra_lab::MemoryStore>()};`

## Line 102

````cpp
/// sets the store of its data folder (kinetra_lab::run_store): captures and tests keep this
````

Before: `std::shared_ptr<kinetra_lab::Store> store{std::make_shared<kinetra_lab::MemoryStore>()};`

## Line 103

````cpp
/// one, so a person's saved data never changes them. Never null.
````

Before: `std::shared_ptr<kinetra_lab::Store> store{std::make_shared<kinetra_lab::MemoryStore>()};`

## Line 105

````cpp
/// The run's saved settings (CALM MODE and SOUND), which every
````

Before: `std::shared_ptr<kinetra_lab::RunSettings> settings{};`

## Line 106

````cpp
/// lab's memory shares where `guide` is null. Null reads them from `store` in applications();
````

Before: `std::shared_ptr<kinetra_lab::RunSettings> settings{};`

## Line 107

````cpp
/// the launcher reads them itself first, to give its menu's clicks the saved SOUND.
````

Before: `std::shared_ptr<kinetra_lab::RunSettings> settings{};`

## Line 109

````cpp
/// Demo's scene file read from disk to start at once (`kinetra --scene FILE`), playable. It is
````

Before: `std::optional<demo::SceneFile> demo_file{};`

## Line 110

````cpp
/// a configuration of Demo that no row lists (scene_selection()).
````

Before: `std::optional<demo::SceneFile> demo_file{};`

## Line 112

````cpp
/// Whether Demo's page ends with MY SCENES and SAVE AS FILE. Off: the launcher's
````

Before: `bool scene_files{};`

## Line 113

````cpp
/// pages hold the built-ins alone until the `+` card brings a person's scenes back (#919, #502
````

Before: `bool scene_files{};`

## Line 114

````cpp
/// step 6); the scene files of the code and `--scene` stay.
````

Before: `bool scene_files{};`

## Line 116

````cpp
/// The web page's download, file picker and reload (kinetra_lab::page_files()): with them MY
````

Before: `std::shared_ptr<kinetra_lab::PageFiles> page_files{};`

## Line 117

````cpp
/// DATA offers EXPORT and IMPORT of `store`; null (the desktop, captures and tests) gives it
````

Before: `std::shared_ptr<kinetra_lab::PageFiles> page_files{};`

## Line 118

````cpp
/// one row that names the data folder (my_data.h, #475 step 5).
````

Before: `std::shared_ptr<kinetra_lab::PageFiles> page_files{};`

## Line 120

````cpp
/// Whether every lab's settings panel has MY DATA's rows over `store` and `page_files`, and its
````

Before: `bool my_data{};`

## Line 121

````cpp
/// sessions show their notices (MyData and WithMyData in my_data.h, #937): on in the program a
````

Before: `bool my_data{};`

## Line 122

````cpp
/// person starts. Off (captures and tests), the sessions are the labs' own and their panels have
````

Before: `bool my_data{};`

## Line 123

````cpp
/// no MY DATA. Only for the memories applications() makes itself: with a given `guide`, which
````

Before: `bool my_data{};`

## Line 124

````cpp
/// keeps its own rows, the flag does nothing, and the sessions are not wrapped either.
````

Before: `bool my_data{};`

## Line 126

````cpp
/// The run's log (kinetra_lab::RunLog), which the program owns and keeps alive for the run:
````

Before: `kinetra::Log *log{};`

## Line 127

````cpp
/// every lab session applications() starts writes `<lab>.session` `started` with its
````

Before: `kinetra::Log *log{};`

## Line 128

````cpp
/// configuration and the seed. Null logs nothing.
````

Before: `kinetra::Log *log{};`

## Line 132

````cpp
/// Lab's launcher keys: no menu action and no Escape shutdown. Sessions leave through their
````

Before: `inline const kinetra::LauncherBindings bindings{.menu_action = false, .escape_closes_menu = false};`

## Line 133

````cpp
/// settings panel (SCENARIOS, DIFFICULTY or BLUEPRINTS, and EXIT), the LAUNCHER button of
````

Before: `inline const kinetra::LauncherBindings bindings{.menu_action = false, .escape_closes_menu = false};`

## Line 134

````cpp
/// the top bar's LAUNCHER, and the window's close button.
````

Before: `inline const kinetra::LauncherBindings bindings{.menu_action = false, .escape_closes_menu = false};`

## Line 137

````cpp
/// Registrations of the bundled applications, indexed by Variant, then MY DATA (my_data.h), the
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 138

````cpp
/// row for what the launcher keeps between runs. Each lab's factory resets the
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 139

````cpp
/// camera to the application's initial view before creating the session.
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 140

````cpp
///
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 141

````cpp
/// Evo's founders go to school before its first meadow shows: a pupil of Demo's, of Dotio's
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 142

````cpp
/// and of i4sim's AI (evo::school::grazer_founders with every school), and for a habitat with
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 143

````cpp
/// hunters a pupil of Demo as their founder. That takes about two seconds in a Release build,
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 144

````cpp
/// in which the window stands still. The registrations keep the founders, which follow from
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 145

````cpp
/// the seed alone, so a later start of Evo on the same seed from the same registrations is
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 146

````cpp
/// immediate; the settlers, on a seed of their own, go to school once more.
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 147

````cpp
///
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 148

````cpp
/// Dotio's page holds its difficulties alone, a pick plays (#941). With Options::scene_files, Demo
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 149

````cpp
/// lists a person's scene files of `store` (kinetra_lab::user_scenes(): `demo/scenes/*.json`) under
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 150

````cpp
/// MY SCENES, anew whenever Demo's page opens and whenever a session of Demo returns to the menu
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 151

````cpp
/// (ApplicationRegistration::refresh, #919), so a scene SAVE AS FILE wrote, or a file added or changed
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 152

````cpp
/// in the data folder, shows at once: a playable one starts from the file as it is then, a broken one
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 153

````cpp
/// only shows its problems. SAVE AS FILE shows only on a store that is a folder, not with
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 154

````cpp
/// Options::page_files (the web build). The configurations after the built-ins keep their indices for
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 155

````cpp
/// the run: the scene file of the options, if any, then one per SAVE AS FILE row, then one per scene
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 156

````cpp
/// in the order the run first listed them, which MY SCENES's cards follow too; a scene gone from the store
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 157

````cpp
/// keeps its configuration, which then says so, and its card's place, where a card says so.
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 158

````cpp
///
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 159

````cpp
/// Every registration has a preview factory for the menu's overlay (README, "How it works"): on
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 160

````cpp
/// kinetra_lab::preview_memory(), silent and writing nothing; null for Evo's worlds, MY DATA, a
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 161

````cpp
/// person's scenes, SAVE AS FILE and i4sim's blueprint screen, which keep their stills.
````

Before: `std::vector<kinetra::ApplicationRegistration> applications(const Options &options);`

## Line 164

````cpp
/// Gives `session`, when it is a lab's (kinetra_lab::Session), the run's `log`
````

Before: `void attach_log(kinetra::Session *session, kinetra::Log *log);`

## Line 165

````cpp
/// (kinetra_lab::Session::attach_log()), and when it is Evo's SchoolWait, the world it builds
````

Before: `void attach_log(kinetra::Session *session, kinetra::Log *log);`

## Line 166

````cpp
/// (SchoolWait::attach_log()); nothing for null or another session.
````

Before: `void attach_log(kinetra::Session *session, kinetra::Log *log);`

## Line 169

````cpp
/// The name and store entry under which SAVE AS FILE writes the built-in `label` of lab `lab`:
````

Before: `std::pair<std::string, std::string> free_scene_entry(const kinetra_lab::Store &store, std::string_view lab,`

## Line 170

````cpp
/// `label` and kinetra_lab::scene_entry(), or, when `store` holds that entry already, `label 2`,
````

Before: `std::pair<std::string, std::string> free_scene_entry(const kinetra_lab::Store &store, std::string_view lab,`

## Line 171

````cpp
/// `label 3` and so on until the entry is free, so a person's file is never written over: the
````

Before: `std::pair<std::string, std::string> free_scene_entry(const kinetra_lab::Store &store, std::string_view lab,`

## Line 172

````cpp
/// entry of `label n` is the label's slug, shortened when needed, then `-n`, so it always ends.
````

Before: `std::pair<std::string, std::string> free_scene_entry(const kinetra_lab::Store &store, std::string_view lab,`

## Line 173

````cpp
/// Throws what reading `store` throws.
````

Before: `std::pair<std::string, std::string> free_scene_entry(const kinetra_lab::Store &store, std::string_view lab,`

## Line 176

````cpp
/// Where entry `entry` of `store` is, in words for a person: the file's path in a data folder,
````

Before: `std::string scene_place(const kinetra_lab::Store &store, const std::string &entry);`

## Line 177

````cpp
/// or that a memory store keeps it until the program ends.
````

Before: `std::string scene_place(const kinetra_lab::Store &store, const std::string &entry);`

## Line 180

````cpp
/// The selection that starts `variant` directly with its configured scenario or difficulty;
````

Before: `kinetra::LaunchSelection selection(Variant variant, const Options &options);`

## Line 181

````cpp
/// Evo with Options::evo_habitat, one line unless given; i4sim with its blueprint screen.
````

Before: `kinetra::LaunchSelection selection(Variant variant, const Options &options);`

## Line 183

````cpp
/// The selection that starts the scene file of `options` (Options::demo_file) in `registrations`, those of
````

Before: `kinetra::LaunchSelection scene_selection(const Options &options,`

## Line 184

````cpp
/// applications(options); throws std::invalid_argument without one.
````

Before: `kinetra::LaunchSelection scene_selection(const Options &options,`

## Line 188

````cpp
// namespace launcher
````
