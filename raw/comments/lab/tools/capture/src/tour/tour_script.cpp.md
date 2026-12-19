# Comments of tools/capture/src/tour/tour_script.cpp

Raw material, not published: the comments removed from `tools/capture/src/tour/tour_script.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// What the tour shows and tells, in order: the launcher, Demo's Terrain and its other
````

Before: `#include "capture/dotio_player.h"`

## Line 2

````cpp
// scenarios, Dotio, i4sim, Evo, how the project is made, and EXIT. Every part is written in the verbs
````

Before: `#include "capture/dotio_player.h"`

## Line 3

````cpp
// of Tour: a chapter for the video's chapter list, a line for the voice, a caption for each
````

Before: `#include "capture/dotio_player.h"`

## Line 4

````cpp
// thing a viewer should notice, and the input a person would give.
````

Before: `#include "capture/dotio_player.h"`

## Line 5

````cpp
// Captions, term lines, slides and chapter titles use only the characters of the engine's
````

Before: `#include "capture/dotio_player.h"`

## Line 6

````cpp
// bitmap font: letters, digits and `/ + [ ] : - _ . , * ( ) ' " ;`.
````

Before: `#include "capture/dotio_player.h"`

## Line 48

````cpp
/// Help lines of each application's SIM CONTROLS and DEBUG CONTROLS sections, which place the
````

Before: `const std::size_t time_lines = kinetra_lab::time_controls_help.size();`

## Line 49

````cpp
/// rows of an open panel: DEBUG CONTROLS starts with the two lines every application shares and
````

Before: `const std::size_t time_lines = kinetra_lab::time_controls_help.size();`

## Line 50

````cpp
/// the time keys (kinetra_lab::time_controls_help), which act in debug mode only. The
````

Before: `const std::size_t time_lines = kinetra_lab::time_controls_help.size();`

## Line 51

````cpp
/// panel stands in the middle of the window, so a wrong count moves every row of an open section
````

Before: `const std::size_t time_lines = kinetra_lab::time_controls_help.size();`

## Line 52

````cpp
/// and the next click misses (the demo part's LAYERS click found SIM CONTROLS still open).
````

Before: `const std::size_t time_lines = kinetra_lab::time_controls_help.size();`

## Line 58

````cpp
/// Cards of the launcher's list (the four labs), of Dotio's difficulty page, of
````

Before: `constexpr std::size_t launcher_cards = 4, difficulty_cards = dotio::difficulty_presets.size(),`

## Line 59

````cpp
/// Demo's page of scenes and of Evo's page of worlds.
````

Before: `constexpr std::size_t launcher_cards = 4, difficulty_cards = dotio::difficulty_presets.size(),`

## Line 62

````cpp
/// The launcher's cards, from the first.
````

Before: `constexpr std::size_t demo_row = 0, dotio_row = 1, i4sim_row = 2, evo_row = 3;`

## Line 64

````cpp
/// The two showcase scenes and the floor the tour loads, as file names in the catalog.
````

Before: `constexpr std::string_view showcase_scene = "h-crossing.json", yield_scene = "make-way.json",`

## Line 68

````cpp
/// A point at a fraction of the window.
````

Before: `Vec2 at(const Tour &tour, float x, float y) {`

## Line 73

````cpp
/// Clicks the row `label` again `times` times where the pointer already is.
````

Before: `void click_again(Tour &tour, int times) {`

## Line 81

````cpp
/// Clicks every row of `labels` in turn, as someone who goes down a list.
````

Before: `void click_rows(Tour &tour, std::initializer_list<std::string_view> labels) {`

## Line 89

````cpp
/// World units around a clicked point that hold no agent when the click is planned, and when it
````

Before: `constexpr float ground_planned_clear = 3.f, ground_clear = 1.5f;`

## Line 90

````cpp
/// lands. A click within one unit of an agent selects it instead of reaching the ground, and
````

Before: `constexpr float ground_planned_clear = 3.f, ground_clear = 1.5f;`

## Line 91

````cpp
/// the agents walk on while the pointer travels.
````

Before: `constexpr float ground_planned_clear = 3.f, ground_clear = 1.5f;`

## Line 93

````cpp
/// Pixels between the rings of points tried around a place that holds an agent.
````

Before: `constexpr float ground_ring = 70.f;`

## Line 97

````cpp
/// Whether no awake Demo agent is within `units` of what screen point `point` shows.
````

Before: `bool demo_ground_clear(Tour &tour, Vec2 point, float units) {`

## Line 105

````cpp
/// The screen point nearest to `near`, on rings around it, with no awake Demo agent within
````

Before: `Vec2 demo_ground_point(Tour &tour, Vec2 near) {`

## Line 106

````cpp
/// ground_planned_clear; `near` itself when every point tried holds one.
````

Before: `Vec2 demo_ground_point(Tour &tour, Vec2 near) {`

## Line 120

````cpp
/// Clicks free ground near one of `fractions` of the window, so Demo's player walks there: the
````

Before: `void demo_walk_click(Tour &tour, std::initializer_list<Vec2> fractions) {`

## Line 121

````cpp
/// next one when no route reaches a point. The pointer picks another point when an agent walks
````

Before: `void demo_walk_click(Tour &tour, std::initializer_list<Vec2> fractions) {`

## Line 122

````cpp
/// onto the one it is heading for.
````

Before: `void demo_walk_click(Tour &tour, std::initializer_list<Vec2> fractions) {`

## Line 137

````cpp
// Every part below starts on the launcher's menu and returns to it, so each plays on its own.
````

Before: `std::size_t demo_cards() {`

## Line 138

````cpp
// A chapter starts in plain language; what is for programmers is a chapter of its own, marked.
````

Before: `std::size_t demo_cards() {`

## Line 139

````cpp
// The voice's text spells numbers and names out as they are spoken ("i four sim", "A star").
````

Before: `std::size_t demo_cards() {`

## Line 141

````cpp
/// Cards of Demo's page: a card per scene.
````

Before: `std::size_t demo_cards() {`

## Line 146

````cpp
/// Opens the settings panel of a Demo session and leaves through SCENARIOS, to Demo's page at the
````

Before: `void demo_to_scenarios(Tour &tour) {`

## Line 147

````cpp
/// scene's card.
````

Before: `void demo_to_scenarios(Tour &tour) {`

## Line 155

````cpp
// The opening, on the launcher.
````

Before: `void opening_part(Tour &tour) {`

## Line 186

````cpp
// Demo's Terrain.
````

Before: `void demo_part(Tour &tour) {`

## Line 259

````cpp
// FORCES, COLLISION SHAPES and ACTIVE AGENTS start off: all five layers on for a look, FORCES
````

Before: `click_rows(tour, {"FORCES", "COLLISION SHAPES", "ACTIVE AGENTS"});`

## Line 260

````cpp
// with its parts, then three off, so HOME RANGE shows on PATHS and ACTIVE AGENTS, as before.
````

Before: `click_rows(tour, {"FORCES", "COLLISION SHAPES", "ACTIVE AGENTS"});`

## Line 366

````cpp
// Commanded agents keep their goal for twenty seconds, so this comes last: the zoomed-out
````

Before: `tour.chapter("Demo: the whole crowd",`

## Line 367

````cpp
// view below shows the whole crowd on its way, and nothing after it needs a calm scene.
````

Before: `tour.chapter("Demo: the whole crowd",`

## Line 399

````cpp
// A blocked teleport does nothing, so try a few places until one takes the player.
````

Before: `for (const Vec2 fraction : {Vec2{.50f, .50f}, Vec2{.42f, .44f}, Vec2{.58f, .58f}, Vec2{.36f, .62f}}) {`

## Line 434

````cpp
// Demo's other scenarios.
````

Before: `struct ScenarioStop {`

## Line 436

````cpp
/// One of Demo's scenarios after Terrain, as the tour shows it.
````

Before: `struct ScenarioStop {`

## Line 438

````cpp
/// The scenario's label on Demo's LEARN page.
````

Before: `std::string_view label;`

## Line 440

````cpp
/// The caption while it plays, what the voice says about it, and the seconds it plays at least.
````

Before: `std::string_view caption, line;`

## Line 470

````cpp
/// The card of Demo's scenario `label` on Demo's page. Throws std::runtime_error when Demo has
````

Before: `std::size_t scenario_card(std::string_view label) {`

## Line 471

````cpp
/// no such scenario.
````

Before: `std::size_t scenario_card(std::string_view label) {`

## Line 480

````cpp
/// Wheel notches that bring a scenario's arena from the size a session starts at to most of the
````

Before: `constexpr int scenario_zoom = 4;`

## Line 481

````cpp
/// window.
````

Before: `constexpr int scenario_zoom = 4;`

## Line 507

````cpp
// Dotio. The player is steered by what the world shows, so it reacts to the enemies it meets.
````

Before: `dotio::Application &dotio_application(Tour &tour) {`

## Line 513

````cpp
/// The four directions the player moves in, in turn.
````

Before: `constexpr Key dotio_route[]{Key::d, Key::s, Key::a, Key::w};`

## Line 516

````cpp
/// Whether Dotio's debug menu takes a press at `point`: Debug Mode is on and the point lies on
````

Before: `bool dotio_menu_takes(Tour &tour, Vec2 point) {`

## Line 517

````cpp
/// the panel, where a press clicks a row instead of shooting.
````

Before: `bool dotio_menu_takes(Tour &tour, Vec2 point) {`

## Line 531

````cpp
/// Plays `seconds` of Dotio: the pointer tracks the enemy the scripted player would shoot
````

Before: `void dotio_fight(Tour &tour, double seconds, bool roam) {`

## Line 532

````cpp
/// and fires in bursts; with `roam` the player also walks a square through the corridors,
````

Before: `void dotio_fight(Tour &tour, double seconds, bool roam) {`

## Line 533

````cpp
/// one second per side. An enemy behind the open debug menu is tracked but not shot at: the
````

Before: `void dotio_fight(Tour &tour, double seconds, bool roam) {`

## Line 534

````cpp
/// press would open or close a section, and the next click on a row would miss it. Leaves keys
````

Before: `void dotio_fight(Tour &tour, double seconds, bool roam) {`

## Line 535

````cpp
/// and button released.
````

Before: `void dotio_fight(Tour &tour, double seconds, bool roam) {`

## Line 542

````cpp
// Bursts leave mana for the next enemy and show the bolts in flight.
````

Before: `tour.press_mouse(frame % tour_frames_per_second < 34 && !dotio_menu_takes(tour, tour.pointer()));`

## Line 552

````cpp
/// Plays Dotio as dotio_fight() does until the voice has finished its line, and `seconds` at least.
````

Before: `void dotio_fight_through(Tour &tour, double seconds, bool roam) {`

## Line 589

````cpp
// The tour has to survive its own demonstration.
````

Before: `tour.click_row("INVULNERABLE");`

## Line 666

````cpp
// i4sim.
````

Before: `std::size_t card_of(const std::vector<i4sim::CatalogCard> &cards, std::string_view file) {`

## Line 668

````cpp
/// The card of `file` among i4sim's catalog `cards`, on the launcher's page of i4sim and on its
````

Before: `std::size_t card_of(const std::vector<i4sim::CatalogCard> &cards, std::string_view file) {`

## Line 669

````cpp
/// blueprint screen alike. Throws std::runtime_error when the catalog has no such file.
````

Before: `std::size_t card_of(const std::vector<i4sim::CatalogCard> &cards, std::string_view file) {`

## Line 678

````cpp
/// Clicks card `card` of i4sim's blueprint screen, which shows page `page` of its `cards` cards:
````

Before: `void click_catalog_card(Tour &tour, std::size_t card, std::size_t cards, std::size_t page) {`

## Line 679

````cpp
/// first `>` until the card's page shows. The screen keeps the page of the card it last loaded.
````

Before: `void click_catalog_card(Tour &tour, std::size_t card, std::size_t cards, std::size_t page) {`

## Line 691

````cpp
/// Plays until the showcase scene `scene`, which loaded at tour frame `loaded`, has run one whole
````

Before: `void finish_showcase_cycle(Tour &tour, const std::filesystem::path &scene, long loaded) {`

## Line 692

````cpp
/// cycle, so the viewer sees it to the point where it starts over. A tour frame is one of the
````

Before: `void finish_showcase_cycle(Tour &tour, const std::filesystem::path &scene, long loaded) {`

## Line 693

````cpp
/// steps showcase_cycle_steps() counts.
````

Before: `void finish_showcase_cycle(Tour &tour, const std::filesystem::path &scene, long loaded) {`

## Line 700

````cpp
/// Leaves the running i4sim blueprint through BLUEPRINTS in the settings panel, to the catalog.
````

Before: `void i4sim_to_catalog(Tour &tour) {`

## Line 710

````cpp
// The launcher's page of i4sim and its blueprint screen show the same cards: the showcase
````

Before: `const auto catalog = i4sim::catalog_cards(directory);`

## Line 711

````cpp
// scenes first, then the floors.
````

Before: `const auto catalog = i4sim::catalog_cards(directory);`

## Line 727

````cpp
// A scene loads running.
````

Before: `const long crossing_loaded = tour.frames();`

## Line 738

````cpp
// The blueprint screen opens on its first page.
````

Before: `click_catalog_card(tour, yield, cards, 0);`

## Line 756

````cpp
// The floor's MOTION and SIMULATION rows come later; BLUEPRINTS is no longer in the debug
````

Before: `tour.toggle_debug_menu();`

## Line 757

````cpp
// menu, so the menu is opened here.
````

Before: `tour.toggle_debug_menu();`

## Line 764

````cpp
// The floor loads paused behind its RUN button, so its movers still stand where the
````

Before: `const auto blueprint = i4sim::load_blueprint(directory / floor_blueprint);`

## Line 765

````cpp
// blueprint puts them.
````

Before: `const auto blueprint = i4sim::load_blueprint(directory / floor_blueprint);`

## Line 769

````cpp
// A point inside the footprint, whose top-left corner the blueprint gives in millimeters.
````

Before: `const Vec2 inside_footprint{120, 120};`

## Line 771

````cpp
// The mover farthest to the lower right: the debug menu covers the upper left.
````

Before: `Vec2 mover{};`

## Line 828

````cpp
// HEATMAP starts off, so hiding DETECTION, VELOCITY and FORCES leaves routes and borders.
````

Before: `click_rows(tour, {"DETECTION", "VELOCITY", "FORCES"});`

## Line 883

````cpp
// Evo.
````

Before: `constexpr auto evo_meadow = launcher::evo_card(launcher::EvoHabitat::meadow),`

## Line 885

````cpp
/// The worlds of Evo that the tour starts or points at, as cards of its page.
````

Before: `constexpr auto evo_meadow = launcher::evo_card(launcher::EvoHabitat::meadow),`

## Line 890

````cpp
/// Clicks on UPS's [+] that make a meadow run eight times as fast, each doubling it.
````

Before: `constexpr int evo_fast = 3;`

## Line 892

````cpp
/// One click more, sixteen times as fast: seven minutes of a settling meadow in half a minute.
````

Before: `constexpr int evo_faster = evo_fast + 1;`

## Line 894

````cpp
/// Pixels at the window's right edge that Evo's population graph takes, below the meadow.
````

Before: `constexpr float evo_graph_room = 320;`

## Line 896

````cpp
/// Seconds the brain panel is on screen in the tour, with room to spare: from the choice of a
````

Before: `constexpr float evo_brain_seconds = 60;`

## Line 897

````cpp
/// creature, through the three lines that explain its brain, to the click on HABITATS. The
````

Before: `constexpr float evo_brain_seconds = 60;`

## Line 898

````cpp
/// creature the tour selects lives at least this long (lasting_evo_creature).
````

Before: `constexpr float evo_brain_seconds = 60;`

## Line 900

````cpp
/// Clicks the tour gives a creature before it stops: a click selects the creature nearest to
````

Before: `constexpr int evo_select_tries = 3;`

## Line 901

````cpp
/// it, which for a moment can be one that passes over the one the pointer follows.
````

Before: `constexpr int evo_select_tries = 3;`

## Line 903

````cpp
/// Notches of the wheel that bring the selected creature close: from the whole meadow to
````

Before: `constexpr int evo_close_notches = 9;`

## Line 904

````cpp
/// about 34 by 19 units, in which the circle of its sight is a third of the window's height.
````

Before: `constexpr int evo_close_notches = 9;`

## Line 906

````cpp
/// Seconds the pointer follows a hunter of the maze.
````

Before: `constexpr double evo_hunter_seconds = 4;`

## Line 909

````cpp
/// Screen position of the living creature of `role` that `rank` puts highest, or nothing when
````

Before: `std::optional<Vec2>`

## Line 910

````cpp
/// `rank` returns nothing for all of them.
````

Before: `std::optional<Vec2>`

## Line 927

````cpp
/// Screen position of the grazer of `tribe` nearest to screen point `near`, or `near` itself
````

Before: `Vec2 evo_tribe_point(Tour &tour, std::uint8_t tribe, Vec2 near) {`

## Line 928

````cpp
/// when the tribe has no grazer left.
````

Before: `Vec2 evo_tribe_point(Tour &tour, std::uint8_t tribe, Vec2 near) {`

## Line 940

````cpp
/// The creature `id` of the running habitat, or null when it lives no more.
````

Before: `const evo::Creature *evo_creature(Tour &tour, std::uint32_t id) {`

## Line 947

````cpp
/// The grazer whose brain the tour explains: the best fed one in the middle of the window,
````

Before: `std::uint32_t evo_subject(Tour &tour) {`

## Line 948

````cpp
/// away from the panels at its edges, that lives for evo_brain_seconds more. Throws
````

Before: `std::uint32_t evo_subject(Tour &tour) {`

## Line 949

````cpp
/// std::runtime_error when the meadow holds none.
````

Before: `std::uint32_t evo_subject(Tour &tour) {`

## Line 968

````cpp
/// Stops the tour unless the brain panel shows creature `id`: the voice explains that brain, so
````

Before: `void require_evo_brain(Tour &tour, std::uint32_t id, std::string_view when) {`

## Line 969

````cpp
/// it has to be on screen. `when` names the moment for the message.
````

Before: `void require_evo_brain(Tour &tour, std::uint32_t id, std::string_view when) {`

## Line 980

````cpp
/// Clicks on creature `id` until Evo has selected it, which opens its brain panel and locks
````

Before: `void select_evo_creature(Tour &tour, std::uint32_t id) {`

## Line 981

````cpp
/// the camera on it. Throws std::runtime_error when the creature is gone, or when
````

Before: `void select_evo_creature(Tour &tour, std::uint32_t id) {`

## Line 982

````cpp
/// evo_select_tries clicks each selected another one.
````

Before: `void select_evo_creature(Tour &tour, std::uint32_t id) {`

## Line 998

````cpp
/// Screen position of what `pick` chooses at a camp of the settling meadow, taken from the
````

Before: `Vec2 evo_camp_point(Tour &tour, const std::function<std::optional<Vec2>(const evo::Camp &)> &pick,`

## Line 999

````cpp
/// first camp it returns a point for. Throws std::runtime_error with `what` when no camp has it.
````

Before: `Vec2 evo_camp_point(Tour &tour, const std::function<std::optional<Vec2>(const evo::Camp &)> &pick,`

## Line 1010

````cpp
/// Leaves the running habitat through HABITATS in the settings panel, to Evo's page of the
````

Before: `void evo_to_habitats(Tour &tour) {`

## Line 1011

````cpp
/// launcher. Every habitat's panel has the same rows; the hand's tools are on its toolbar.
````

Before: `void evo_to_habitats(Tour &tour) {`

## Line 1024

````cpp
// Evo's page: a card per world, the film's settlers among the first.
````

Before: `const auto worlds = tour.menu_layout(evo_cards);`

## Line 1028

````cpp
// The graph of the meadow that starts takes the corner the chapter's name is in.
````

Before: `tour.keep_corner_free(evo_graph_room);`

## Line 1071

````cpp
// The voice said who wins; a tour whose meadow went otherwise stops here.
````

Before: `if (const auto count = evo::census(evo_application(tour).world());`

## Line 1088

````cpp
// The voice explains the brain in the panel for three lines; a tour in which the panel
````

Before: `const auto subject = evo_subject(tour);`

## Line 1089

````cpp
// closed, or shows another creature, stops at the end of the line.
````

Before: `const auto subject = evo_subject(tour);`

## Line 1092

````cpp
// The click locked the camera on the creature. The tour keeps the lock and comes closer,
````

Before: `tour.pause(0.4, 0.7);`

## Line 1093

````cpp
// so the creature stays in the middle with what it senses around it.
````

Before: `tour.pause(0.4, 0.7);`

## Line 1122

````cpp
// The pointer follows a hunter and leaves it unclicked: a click locks the camera on it, and
````

Before: `tour.play(evo_hunter_seconds, [&](int) {`

## Line 1123

````cpp
// the maze, which fits the window, would slide out of it and stay there.
````

Before: `tour.play(evo_hunter_seconds, [&](int) {`

## Line 1179

````cpp
// The voice named what stands in a camp; a tour whose meadow went otherwise stops here.
````

Before: `tour.caption("A HUT: SHELTER WITHOUT A FIRE");`

## Line 1210

````cpp
// How the project is made, and the end.
````

Before: `void closing_part(Tour &tour) {`

## Line 1257

````cpp
/// The tour's parts in the order they play.
````

Before: `struct Part {`

## Line 1271

````cpp
// namespace
````

Before: `const demo::Application &demo_application(Tour &tour) {`

## Line 1299

````cpp
// The world draws from generators it holds, so a copy that runs on is its future.
````

Before: `evo::World later = world;`

## Line 1334

````cpp
// namespace capture
````
