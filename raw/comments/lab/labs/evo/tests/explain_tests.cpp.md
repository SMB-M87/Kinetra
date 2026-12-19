# Comments of labs/evo/tests/explain_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/explain_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests of Evo's explain cards (labs/evo/docs/cards.md): every world the
````

Before: `#include "../src/cards.h"`

## Line 2

````cpp
// launcher starts, with the statistics, every layer and the debug menu open, and with the settings
````

Before: `#include "../src/cards.h"`

## Line 3

````cpp
// panel open, shows nothing without a card and names its configuration's card; the `?` button,
````

Before: `#include "../src/cards.h"`

## Line 4

````cpp
// the hand's toolbar and the habitat's title keep apart on the top row; a first start shows
````

Before: `#include "../src/cards.h"`

## Line 5

````cpp
// neither a tour nor a hint strip; a followed grazer, mind, hunter and caller, their brain panel,
````

Before: `#include "../src/cards.h"`

## Line 6

````cpp
// the naming line and each debug layer on them show nothing without a card; a camp with every
````

Before: `#include "../src/cards.h"`

## Line 7

````cpp
// craft, a grazer that carries and the open world's shaded squares keep their cards over what
````

Before: `#include "../src/cards.h"`

## Line 8

````cpp
// lies beneath them; a rift grazer's stones and wedge keep their card; every row of the debug
````

Before: `#include "../src/cards.h"`

## Line 9

````cpp
// menu has a card.
````

Before: `#include "../src/cards.h"`

## Line 45

````cpp
/// The center of the `?` button, in the toolbar's help cell right of SETTINGS.
````

Before: `constexpr Vec2 help_button{kinetra::SettingsOverlay::settings_button_right + 12, 12};`

## Line 47

````cpp
/// Where the pointer rests between clicks: over the world, away from the panels.
````

Before: `constexpr Vec2 rest{640, 400};`

## Line 56

````cpp
/// The settings that the launcher starts `configuration` with, as launcher/src/applications.cpp
````

Before: `evo::WorldSettings settings_of(evo::Configuration configuration) {`

## Line 57

````cpp
/// does, without its schools.
````

Before: `evo::WorldSettings settings_of(evo::Configuration configuration) {`

## Line 100

````cpp
/// A session of `configuration` from random founders, a grazer's and a hunter's, or the stored
````

Before: `std::unique_ptr<evo::Session> session_of(evo::Configuration configuration,`

## Line 101

````cpp
/// open world, with the explain guide over `guide`; its hand has a hunter founder, in the stored
````

Before: `std::unique_ptr<evo::Session> session_of(evo::Configuration configuration,`

## Line 102

````cpp
/// open world the one stored with it (#910), as the launcher gives them.
````

Before: `std::unique_ptr<evo::Session> session_of(evo::Configuration configuration,`

## Line 111

````cpp
// The hand's hunter founder, as the launcher gives every habitat one; a founder of the world
````

Before: `const evo::Founder hunter{evo::Brain::random(random, 0.6f), 2, evo::Role::hunter};`

## Line 112

````cpp
// too where it has hunters.
````

Before: `const evo::Founder hunter{evo::Brain::random(random, 0.6f), 2, evo::Role::hunter};`

## Line 119

````cpp
/// Every element the last frame of `session` showed without a card of Evo's.
````

Before: `std::size_t unexplained(const kinetra_lab::Session &session) {`

## Line 128

````cpp
/// How many screen elements, not world objects, of the last frame of `session` carry `card`.
````

Before: `std::size_t count_shown(const kinetra_lab::Session &session, std::string_view card) {`

## Line 136

````cpp
/// Whether the last frame of `session` showed an element, or a world object, with `card`.
````

Before: `bool shows(const kinetra_lab::Session &session, std::string_view card, bool world = false) {`

## Line 149

````cpp
/// Runs `session` a frame at a time until `done` holds, at most `frames` frames; whether it did.
````

Before: `template <class Done>`

## Line 158

````cpp
/// The first living creature of `application` for which `pick` holds, followed by the camera, or
````

Before: `template <class Pick> const evo::Creature *follow(evo::Application &application, Pick pick) {`

## Line 159

````cpp
/// null for none.
````

Before: `template <class Pick> const evo::Creature *follow(evo::Application &application, Pick pick) {`

## Line 169

````cpp
/// The rectangle of the first screen element with `card` in the last frame of `session`.
````

Before: `std::optional<kinetra::ui::Rect> rect_of(const kinetra_lab::Session &session, std::string_view card) {`

## Line 177

````cpp
/// Clicks the first screen element with `card` in the last frame of `session`, then moves the
````

Before: `void click_card(kinetra_lab::Session &session, SyntheticInput &input, kinetra::Camera2D &camera,`

## Line 178

````cpp
/// pointer away.
````

Before: `void click_card(kinetra_lab::Session &session, SyntheticInput &input, kinetra::Camera2D &camera,`

## Line 195

````cpp
/// A float as World::store() writes it: its bits in eight hexadecimal digits.
````

Before: `std::string stored_float(float value) {`

## Line 208

````cpp
/// The words of a line of a stored world.
````

Before: `std::vector<std::string> words_of(const std::string &line) {`

## Line 223

````cpp
/// Where the crafted camp of crafted_world() has its pieces, and the grazer that carries.
````

Before: `struct CraftedCamp {`

## Line 228

````cpp
/// Where the grazer stands, and its id.
````

Before: `Vec2 grazer{};`

## Line 233

````cpp
/// The pieces of a camp at `center` with every craft: three huts, a field, a kiln and a mine
````

Before: `CraftedCamp crafted_at(Vec2 center, float site) {`

## Line 234

````cpp
/// on its six sites, `site` from the center; a grazer of its tribe stands to the north-east.
````

Before: `CraftedCamp crafted_at(Vec2 center, float site) {`

## Line 250

````cpp
/// Whether `point` of the stored world `world` lies clear of its creatures, food, loose
````

Before: `bool clear_of(const evo::World &world, Vec2 point, bool rocks = true) {`

## Line 251

````cpp
/// material and, with `rocks`, its rocks, so what lies there shows its own card.
````

Before: `bool clear_of(const evo::World &world, Vec2 point, bool rocks = true) {`

## Line 273

````cpp
/// The stored open world, with one of its camps given every craft: a pile of wood, stone and
````

Before: `std::pair<evo::World, CraftedCamp> crafted_world(const evo::WorldSettings &settings) {`

## Line 274

````cpp
/// metal, a burning fire, three huts, a field with seeds, a working kiln, an engine, a mine and
````

Before: `std::pair<evo::World, CraftedCamp> crafted_world(const evo::WorldSettings &settings) {`

## Line 275

````cpp
/// two carts. A grazer of its tribe that knows every craft stands beside it with a cart and a
````

Before: `std::pair<evo::World, CraftedCamp> crafted_world(const evo::WorldSettings &settings) {`

## Line 276

````cpp
/// load. The camp is the first whose pieces lie clear of creatures, food, material and rocks.
````

Before: `std::pair<evo::World, CraftedCamp> crafted_world(const evo::WorldSettings &settings) {`

## Line 277

````cpp
/// A stored world with every craft, rather than a long run.
````

Before: `std::pair<evo::World, CraftedCamp> crafted_world(const evo::WorldSettings &settings) {`

## Line 300

````cpp
// Away from the other camps' light.
````

Before: `for (const auto &other : plain.camps())`

## Line 332

````cpp
// know-how: every craft
````

Before: `words[10] = "2";`

## Line 333

````cpp
// wood carried
````

Before: `words[11] = "1";`

## Line 334

````cpp
// stone carried
````

Before: `words[12] = "1";`

## Line 335

````cpp
// a cart
````

Before: `words[15] = stored_float(chosen->grazer.x);`

## Line 338

````cpp
// Standing still, facing east: its cart lies west of it, its load above it.
````

Before: `words[17] = words[18] = words[20] = stored_float(0);`

## Line 345

````cpp
// Center, tribe, stock of wood and stone, hearth, fire, burn left, shows, huts.
````

Before: `line = "k " + stored_point(chosen->center) + " " + std::to_string(tribe) + " 8 6 1 1 " + one +`

## Line 349

````cpp
// Carts, metal, an engine, its due and sowings; the field, the kiln and the mine.
````

Before: `" 2 3 1 " + one + " 0 1 " + stored_point(chosen->field) + " 2 " + one + " 1 " +`

## Line 363

````cpp
/// The card on top at the world point `at` in the last frame of `session`, or empty.
````

Before: `std::string_view top_at(const kinetra_lab::Session &session, const kinetra::Camera2D &camera, Vec2 at) {`

## Line 369

````cpp
/// The screen elements of the last frame of `session` on the toolbar's row from its left edge
````

Before: `std::vector<kinetra::ui::ExplainEntry> toolbar(const kinetra_lab::Session &session) {`

## Line 370

````cpp
/// to where the DEBUG cell ends, left to right (#939).
````

Before: `std::vector<kinetra::ui::ExplainEntry> toolbar(const kinetra_lab::Session &session) {`

## Line 382

````cpp
/// Checks that the toolbar of the last frame of `session` (toolbar()) holds the buttons with
````

Before: `void check_toolbar(const kinetra_lab::Session &session, const std::vector<std::string> &cards) {`

## Line 383

````cpp
/// `cards`, in that order, side by side and none past the DEBUG cell (#939).
````

Before: `void check_toolbar(const kinetra_lab::Session &session, const std::vector<std::string> &cards) {`

## Line 398

````cpp
// namespace
````

Before: `TEST_CASE("the launcher's configurations are named, and a mix is named by the nearest") {`

## Line 407

````cpp
// A settling maze with hunters, which the program's options allow, is the maze with hunters.
````

Before: `auto mixed = settings_of(evo::Configuration::maze_with_hunters);`

## Line 427

````cpp
// The habitat's title, and the ground under the pointer, carry the world's card; in
````

Before: `if (configuration == evo::Configuration::one_line) {`

## Line 428

````cpp
// one line the ladder's chips take the title's place, and the founder's ring shows (#1032).
````

Before: `if (configuration == evo::Configuration::one_line) {`

## Line 465

````cpp
// The debug menu, with LAYERS open, every layer on and the frame times shown.
````

Before: `application.debug = application.frame_times = true;`

## Line 477

````cpp
// OVERLAYS open, every overlay on, with their legend.
````

Before: `application.overlays = {true, true, true, true, true, true};`

## Line 486

````cpp
// The settings panel, which hides the hand's toolbar.
````

Before: `click_card(*session, input, camera, "evo.settings.settings_button");`

## Line 491

````cpp
// The `?` button hides with the toolbar while the panel is open (#936).
````

Before: `CHECK_FALSE(shows(*session, "evo.hud.help"));`

## Line 546

````cpp
// The launcher's smallest window, and a large one.
````

Before: `for (const Vec2 viewport : {Vec2{640, 480}, Vec2{1280, 800}}) {`

## Line 577

````cpp
// The last tool's cell ends before the title starts.
````

Before: `CHECK(hunters->corner.x + hunters->size.x < title->corner.x);`

## Line 624

````cpp
// The release's stored world as `kinetra_evo --load-world` opens a world stored without a
````

Before: `const auto settings = settings_of(evo::Configuration::open_world);`

## Line 625

````cpp
// hunter founder, and as the launcher opens it.
````

Before: `const auto settings = settings_of(evo::Configuration::open_world);`

## Line 643

````cpp
// The touch button 5 says the same.
````

Before: `input.touch_tap(1, {640, 400});`

## Line 652

````cpp
// The toolbar's cell, the touch button and the name beside it (#1053).
````

Before: `CHECK(absent == 3);`

## Line 712

````cpp
// `?` turns explain mode on and starts nothing else: the world keeps running.
````

Before: `input.move_to(help_button).click();`

## Line 781

````cpp
// The layers hang under the bodies: a creature keeps its card under its own lines.
````

Before: `const auto &registry = session->explained();`

## Line 790

````cpp
// A creature followed with SENSES on, and TERRAIN too.
````

Before: `application.time().set_paused(true);`

## Line 798

````cpp
// Away from every body, and from the followed creature's goal line.
````

Before: `const auto clear = [&](Vec2 piece, const evo::Creature &chosen) {`

## Line 835

````cpp
// TERRAIN outlines a rock, which keeps its card inside the outline.
````

Before: `for (const auto &rock : world.rocks()) {`

## Line 847

````cpp
// Just outside it, the outline answers.
````

Before: `const auto rim = rock.position + Vec2{rock.radius + camera.world_length(1.5f), 0};`

## Line 911

````cpp
// A point of a creature's reach inside a patch, clear of food, bodies and the goal line.
````

Before: `const auto clear = [&](Vec2 point, const evo::Creature &chosen) {`

## Line 971

````cpp
// Paused, so the camp stays as stored: its kiln works and its fire burns.
````

Before: `application.time().set_paused(true);`

## Line 990

````cpp
// The ground: the smoke beyond the light, the light beyond the camp, the camp's ring
````

Before: `CHECK(top_at(*session, camera, camp.kiln + Vec2{-.5f * rules.smoke_reach, -3}) == "evo.camp.smoke");`

## Line 991

````cpp
// beside its pile, the shelter beside a hut and the field beside the engine.
````

Before: `CHECK(top_at(*session, camera, camp.kiln + Vec2{-.5f * rules.smoke_reach, -3}) == "evo.camp.smoke");`

## Line 999

````cpp
// What stands on it: the fire inside its hearth, inside the camp's ring.
````

Before: `CHECK(top_at(*session, camera, camp.center) == "evo.camp.fire");`

## Line 1066

````cpp
// A name given while it was followed stays on its card after the selection ends.
````

Before: `application.follow(grazer->id);`

## Line 1083

````cpp
// Off every creature and camp, the card is the docs' own.
````

Before: `input.move_to(rest);`

## Line 1091

````cpp
// Zoomed out, where squares lie clear of the camps' light.
````

Before: `camera.pixels_per_unit = 8;`

## Line 1123

````cpp
// A grazer clear of the others, of food and of rocks.
````

Before: `const auto clear = [&](const evo::Creature &grazer) {`

## Line 1143

````cpp
// The grazer's line, as World::store() writes it, with what it carries: the first word
````

Before: `std::ostringstream out;`

## Line 1144

````cpp
// after its facing that is not a run of eight-digit floats.
````

Before: `std::ostringstream out;`

## Line 1208

````cpp
// Follow one mind after another until one is surprised.
````

Before: `REQUIRE(run_until(*session, input, camera, [&] {`

## Line 1242

````cpp
// A large, a phone-landscape and a portrait window.
````

Before: `for (const Vec2 viewport : {Vec2{1280, 800}, Vec2{844, 390}, Vec2{390, 844}}) {`

## Line 1250

````cpp
// The mouse rests away from the origin, where an empty frame would put the pointer.
````

Before: `input.move_to(viewport / 2);`

## Line 1255

````cpp
// A first touch shows the controls from the next frame.
````

Before: `input.touch_tap(1, viewport / 2);`

## Line 1267

````cpp
// Every element with the control's card: the button, and a tool's name beside it.
````

Before: `for (const auto &shown : session->explained().entries()) {`

## Line 1281

````cpp
// A key hides them again, and the corner panels come back.
````

Before: `input.tap(kinetra::Key::w);`

## Line 1421

````cpp
// The brain panel's place at the top right, while a creature is followed.
````

Before: `const auto brain = evo::brain_panel(viewport).bounds;`

## Line 1425

````cpp
// Touch: the controls keep to the bottom corners, the map stays where it was.
````

Before: `input.touch_tap(1, viewport / 2);`

## Line 1439

````cpp
// The G button above the stick: the second rectangle with NEXT GROUP's card.
````

Before: `std::size_t next_buttons = 0;`

## Line 1450

````cpp
// A press on the map looks there; NEXT GROUP and G go to the largest group first.
````

Before: `const auto &application = session->application();`

## Line 1463

````cpp
// Within a few of the map's pixels: the explored ground, and so the map's scale, can grow
````

Before: `CHECK(kinetra::distance(camera.position, target) < 3 / fit.pixels_per_unit);`

## Line 1464

````cpp
// while the frames run.
````

Before: `CHECK(kinetra::distance(camera.position, target) < 3 / fit.pixels_per_unit);`

## Line 1491

````cpp
// The launcher's smallest window, and a large one.
````

Before: `for (const Vec2 viewport : {Vec2{640, 480}, Vec2{1280, 800}}) {`

## Line 1503

````cpp
// The hand's row, whose first cell is its HAND label, starts right of every toolbar button.
````

Before: `const auto check_hand = [&] {`

## Line 1540

````cpp
// The founder's name is drawn above it from the first frame: seed 1's YARA.
````

Before: `REQUIRE(application.selected());`

## Line 1545

````cpp
// The chronicle, whose lines feed_origin() tells of "Yara's line", is drawn in this world.
````

Before: `REQUIRE(`

## Line 1564

````cpp
// The camera's own follow keeps the brain panel closed; a click on the founder opens it.
````

Before: `CHECK_FALSE(shows(*session, "evo.brain.panel"));`

## Line 1588

````cpp
// A frame of 1/60 s: 0.4 s are 24 frames.
````

Before: `constexpr int hold_frames = 30, short_frames = 12;`

## Line 1621

````cpp
// FOOD, which lands on a creature too; a camp fire wants free ground.
````

Before: `const auto food = rect_of(*session, "evo.hand.food_button");`

## Line 1662

````cpp
// Held still at the end of the drag for longer than a hold: a drag stays a drag.
````

Before: `run(*session, input, camera, hold_frames);`

## Line 1666

````cpp
// The first tap slop's 10 pixels are no drag yet (kinetra::GestureThresholds).
````

Before: `CHECK(camera.position.x == doctest::Approx(start.x - 0.9f * units).epsilon(0.01));`

## Line 1684

````cpp
// FOOD, which lands anywhere: the stick pans the camera off the hearths meanwhile.
````

Before: `application.hand_tool = evo::HandTool::food;`

## Line 1717

````cpp
// The name explains as its button does: the second element with the button's card.
````

Before: `std::vector<kinetra::ui::Rect> food;`

## Line 1756

````cpp
// A finger's tap as a thumb makes it: down in one frame, up in a later one.
````

Before: `const auto tap = [&](Vec2 at) {`

## Line 1778

````cpp
// The meadow the map covered takes a hold now.
````

Before: `application.hand_tool = evo::HandTool::food;`

## Line 1798

````cpp
// The title row, at the legend's top.
````

Before: `tap(legend->corner + Vec2{legend->size.x / 2, 6});`

## Line 1832

````cpp
/// A session of the stored open world on a phone, paused, whose first tap made the device touch,
````

Before: `struct PhoneHand {`

## Line 1833

````cpp
/// with FOOD in the hand: each placement scatters food (World::Tally::scattered), wherever it lands.
````

Before: `struct PhoneHand {`

## Line 1841

````cpp
/// 1/60 s frames: more than the 0.4 s of a hold.
````

Before: `static constexpr int hold_frames = 30;`

## Line 1853

````cpp
/// One finger down at `from`, dragged 60 pixels right and down, then lifted.
````

Before: `void drag_from(Vec2 from) {`

## Line 1865

````cpp
// namespace
````

Before: `TEST_CASE("on a phone a drag that starts on the map, the HAND toolbar or the brain panel moves no camera "`
