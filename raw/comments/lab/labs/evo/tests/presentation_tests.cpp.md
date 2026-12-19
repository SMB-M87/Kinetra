# Comments of labs/evo/tests/presentation_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/presentation_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Tests for the Evo presentation, read back from a real OpenGL context: the meadow's parts
````

Before: `#include "evo/application.h"`

## Line 2

````cpp
// in their colors, and a click that selects a creature and opens its brain. The checks share
````

Before: `#include "evo/application.h"`

## Line 3

````cpp
// one Runtime, because only one may exist at a time. CTest labels the suite `graphics`.
````

Before: `#include "evo/application.h"`

## Line 44

````cpp
/// The frame's pixel at the screen point of world point `at`.
````

Before: `std::array<std::uint8_t, 4> pixel_at(const kinetra::Runtime &runtime, Vec2 at) {`

## Line 53

````cpp
/// Whether `pixel` is `color` at brightness `share`, within a few steps of 255.
````

Before: `bool is_color(const std::array<std::uint8_t, 4> &pixel, kinetra::Color color, float share = 1) {`

## Line 61

````cpp
/// Pixels of the frame inside the screen rectangle from `low` to `high` that are not black.
````

Before: `int lit_pixels(const kinetra::Runtime &runtime, Vec2 low, Vec2 high) {`

## Line 73

````cpp
// namespace
````

Before: `TEST_CASE("a session draws the meadow, and a click on a creature opens its brain") {`

## Line 93

````cpp
// A founder holds half the energy that breeds: its tribe's color at 0.7.
````

Before: `const auto &creature = world.creatures()[0];`

## Line 103

````cpp
// A creature or food may lie on a rock's center; the rock itself is gray.
````

Before: `bool clear = true;`

## Line 111

````cpp
// Outside the walls nothing is drawn but the background.
````

Before: `const auto outside = pixel_at(runtime, {settings.half_extents.x + 1.5f, 0});`

## Line 119

````cpp
// The panel's place lies over the meadow: count what the meadow alone lights there.
````

Before: `const int before = lit_pixels(runtime, panel_low, panel_high);`

## Line 121

````cpp
// A creature left of the panel, so the click cannot land on what the panel will cover.
````

Before: `const evo::Creature *target = nullptr;`

## Line 148

````cpp
// A mind whose first unit holds what it felt for about seventeen decisions; the second is fast.
````

Before: `auto genes = evo::Brain{}.as(evo::BrainKind::mind).genome();`

## Line 187

````cpp
// A converted mind alone in a meadow full of food: the nearest food is its one object and
````

Before: `auto settings = evo::testing::bare(1, 0);`

## Line 188

````cpp
// has all its attention, so the line is seven pixels wide.
````

Before: `auto settings = evo::testing::bare(1, 0);`

## Line 225

````cpp
// Halfway along the line, a square of eight pixels lies mostly on it.
````

Before: `const auto middle = runtime.camera.world_to_screen((creature.position + *food) * 0.5f);`

## Line 228

````cpp
// The list's first row, the food, is in the attention color; nothing else is.
````

Before: `const auto box = evo::attention_panel(runtime.camera.viewport);`

## Line 237

````cpp
// A converted mind alone in a meadow full of food, rewarded for what it eats: at its first
````

Before: `auto settings = evo::testing::bare(1, 0);`

## Line 238

````cpp
// decision after a meal it did better than its critic, still near zero, expected.
````

Before: `auto settings = evo::testing::bare(1, 0);`

## Line 267

````cpp
// The panel's left edge, below its header, is the flash's frame, as bright as the surprise.
````

Before: `const auto panel = evo::brain_panel(runtime.camera.viewport).bounds;`

## Line 285

````cpp
// With flashes, the flame takes two sizes in turn, a tenth of a second (six ticks) each.
````

Before: `CHECK(evo::flame_flicker(0, true) == 1.f);`

## Line 291

````cpp
// With flashes, the frame is as bright as the error up to one; calm, it is the sign's color.
````

Before: `const auto same = [](kinetra::Color a, kinetra::Color b) {`

## Line 311

````cpp
// A frame at sixty times real time: a simulated second.
````

Before: `application.ups = 60 * evo::Application::real_time_ups;`

## Line 327

````cpp
// Along the trail, in the tribe's color dimmed; another creature or food may lie on a point.
````

Before: `const auto start = *application.trail_start(farthest->id);`

## Line 439

````cpp
// A line of the chronicle, such as the night's "died out in the night", is told of the line.
````

Before: `CHECK(evo::feed_origin(application, 0) + " died out in the night" == "Yara's line died out in the night");`

## Line 441

````cpp
// Other worlds keep their tribes' names.
````

Before: `evo::Application meadow(1, evo::graduate_founders(evo::stored_schools()), evo::WorldSettings{});`

## Line 518

````cpp
// A creature is drawn where the stored world left it, in its tribe's color.
````

Before: `const auto &creature = application.world().creatures()[0];`

## Line 661

````cpp
// Toward the middle of the meadow: still the patch just inside its edge, and the
````

Before: `const auto inward = kinetra::normalized(-patch.center) * settings.patch_radius;`

## Line 662

````cpp
// floor again just outside it, unless the other patch lies there.
````

Before: `const auto inward = kinetra::normalized(-patch.center) * settings.patch_radius;`

## Line 682

````cpp
// A day of four seconds: noon at the first second, midnight at the third.
````

Before: `settings.flow.day_seconds = 4;`

## Line 695

````cpp
// A cell's center, where nothing lies on it.
````

Before: `return pixel_at(runtime, {1, 1});`

## Line 699

````cpp
// Plants at 14 of 20 units: green above the bare floor's {0.07, 0.11, 0.08}.
````

Before: `CHECK(noon[1] > 0.2f * 255);`

## Line 703

````cpp
// At midnight the same ground at under half its brightness at noon, still green.
````

Before: `CHECK(midnight[1] < 0.5f * noon[1]);`

## Line 712

````cpp
// One grazer that knows the ladder up to smelting, sees every loose piece and never tires
````

Before: `auto settings = evo::testing::bare(1, 0);`

## Line 713

````cpp
// or dies: its camp builds a kiln, which smokes while it has stone and wood.
````

Before: `auto settings = evo::testing::bare(1, 0);`

## Line 736

````cpp
// Five minutes of smoke, then on to noon, when the layer shows at its brightest.
````

Before: `for (int tick = 0; tick < 60 * 300 || world.plants()->star().light < 0.95f; ++tick)`

## Line 741

````cpp
// A cell of ground in the smoke and one beyond it, with nothing lying, walking or built on
````

Before: `const auto free = [&](Vec2 at) {`

## Line 742

````cpp
// them, and outside the camp's trodden ground and its fire's light, which cover the plants.
````

Before: `const auto free = [&](Vec2 at) {`

## Line 787

````cpp
// Beyond the smoke, plants: green over red and blue. In it, thinner plants on a poorer
````

Before: `CHECK(green[1] > green[0] + 10);`

## Line 788

````cpp
// soil: less green and more of the pale soil's red.
````

Before: `CHECK(green[1] > green[0] + 10);`

## Line 797

````cpp
// Three grazers that know fire, see every loose piece and never tire; the fire, once
````

Before: `auto settings = evo::testing::bare(3, 0);`

## Line 798

````cpp
// lit, takes no more wood, so the pile fills and they drift off to the walls.
````

Before: `auto settings = evo::testing::bare(3, 0);`

## Line 830

````cpp
// Around the camp: trodden ground inside it, warmer ground in the light of its fire, and
````

Before: `constexpr std::array<Vec2, 8> around{{{1, 0},`

## Line 831

````cpp
// the meadow's floor beyond. A loose piece or the pile may cover some of the points.
````

Before: `constexpr std::array<Vec2, 8> around{{{1, 0},`

## Line 861

````cpp
// Three grazers that know every craft build all a camp has room for, and then die of
````

Before: `auto settings = evo::testing::bare(3, 0);`

## Line 862

````cpp
// age in the same tick, half a second before the camp would be left: nobody stands in
````

Before: `auto settings = evo::testing::bare(3, 0);`

## Line 863

````cpp
// the picture.
````

Before: `auto settings = evo::testing::bare(3, 0);`

## Line 872

````cpp
// The ladder up to the wheel: a kiln's smoke would lie over the ground that is looked at.
````

Before: `settings.crafts = 4;`

## Line 899

````cpp
// The roof over the upper part of the wall, and trodden ground in the hut's shelter.
````

Before: `CHECK(is_color(pixel_at(runtime, hut + Vec2{0, 0.7f * unit}), roof));`

## Line 904

````cpp
// Tilled soil; a piece of food or a sprout may cover some of the points.
````

Before: `constexpr std::array<Vec2, 8> around{{{1, 0},`

## Line 918

````cpp
// The first waiting cart: its bed between its two wheels.
````

Before: `const auto cart = camp.center + Vec2{settings.camp_radius * 0.6f, settings.camp_radius * 0.55f};`

## Line 928

````cpp
// Three grazers that know every craft build a kiln and an engine. Their fire burns its
````

Before: `auto settings = evo::testing::bare(3, 0);`

## Line 929

````cpp
// wood, so deliveries, and with them the work, go on. The picture is taken while the kiln
````

Before: `auto settings = evo::testing::bare(3, 0);`

## Line 930

````cpp
// works and no grazer stands on the engine; a grazer may stand in the kiln.
````

Before: `auto settings = evo::testing::bare(3, 0);`

## Line 975

````cpp
// Its smoke lies as gray ground around it, outside the light of the fire; a loose piece
````

Before: `constexpr std::array<Vec2, 8> around{{{1, 0},`

## Line 976

````cpp
// may cover some of the points.
````

Before: `constexpr std::array<Vec2, 8> around{{{1, 0},`

## Line 997

````cpp
// The engine: its metal body, and its flywheel at the lower left.
````

Before: `const auto engine = engine_of(camp);`

## Line 1032

````cpp
// A founder holds half the energy that breeds: the census's hunter color at 0.7, not its
````

Before: `const auto danger = runtime.theme().colors.danger;`

## Line 1033

````cpp
// tribe's (#846).
````

Before: `const auto danger = runtime.theme().colors.danger;`

## Line 1054

````cpp
// Two simulated seconds at four per second of film, ten frames a second: five frames
````

Before: `CHECK(evo::record(runtime, *session, recording, out) == 6);`

## Line 1055

````cpp
// after the opening one.
````

Before: `CHECK(evo::record(runtime, *session, recording, out) == 6);`

## Line 1064

````cpp
// Half the drawable, which is at least the window's logical size.
````

Before: `CHECK(word(6) >= 320);`

## Line 1071

````cpp
// A film with a brain keeps a creature selected.
````

Before: `CHECK(application.selected() != nullptr);`

## Line 1087

````cpp
// The middle of the window lies over the meadow: food falls there, though the run is paused.
````

Before: `const kinetra::Vec2 middle = runtime.camera.viewport / 2;`

## Line 1121

````cpp
// The feedback is right-aligned 12 pixels before the window's edge, in the flame's core.
````

Before: `const auto &frame = runtime.reader().frame();`

## Line 1171

````cpp
// A click on FOOD's button picks it and selects no creature under the toolbar.
````

Before: `const auto food_button = evo::HandToolbar::button(0);`

## Line 1206

````cpp
// Inside each button, left of its text and below its outline.
````

Before: `const auto inside = [](float left) { return Vec2{left + 3 + 2, 12}; };`

## Line 1208

````cpp
// Kinetra draws SETTINGS and DEBUG in its button color up to where DEBUG ends. SETTINGS
````

Before: `CHECK(is_color(screen_pixel(Vec2{3 + 2, 3 + 2}), kinetra::overlay::button_color));`

## Line 1209

````cpp
// carries a gear left of its label (SMB-M87/Kinetra#346), so its probe sits above both,
````

Before: `CHECK(is_color(screen_pixel(Vec2{3 + 2, 3 + 2}), kinetra::overlay::button_color));`

## Line 1210

````cpp
// below the outline.
````

Before: `CHECK(is_color(screen_pixel(Vec2{3 + 2, 3 + 2}), kinetra::overlay::button_color));`

## Line 1214

````cpp
// The selected FIRE is filled orange and FOOD has the button color; drawn after the hand's
````

Before: `const auto fire = screen_pixel(inside(evo::HandToolbar::button(1).min.x));`

## Line 1215

````cpp
// row, a settings button that reached into it would cover these pixels.
````

Before: `const auto fire = screen_pixel(inside(evo::HandToolbar::button(1).min.x));`

## Line 1221

````cpp
// Between the HAND label and FOOD the insets stay dark: a label drawn as a button, or a
````

Before: `for (const float x : {evo::HandToolbar::button(0).min.x - 1, evo::HandToolbar::button(0).min.x + 1})`

## Line 1222

````cpp
// FOOD that started left of its cell, would fill them.
````

Before: `for (const float x : {evo::HandToolbar::button(0).min.x - 1, evo::HandToolbar::button(0).min.x + 1})`

## Line 1225

````cpp
// With narrow cells an unselected FIRE shows its orange swatch beside its digit.
````

Before: `if (!evo::HandToolbar::named_cells) {`

## Line 1237

````cpp
// The selected STONE is filled grey, as loose stone is drawn; the row ends after its cell,
````

Before: `session->advance(0, input.tap(kinetra::Key::three).next_frame(), runtime.camera);`

## Line 1238

````cpp
// dark before the habitat's title.
````

Before: `session->advance(0, input.tap(kinetra::Key::three).next_frame(), runtime.camera);`

## Line 1271

````cpp
// A newborn holds half the energy that breeds: its colors at 0.7.
````

Before: `const auto grazer_color = evo::creature_color(1, striped);`

## Line 1278

````cpp
// Its pattern is a dark mark in the middle.
````

Before: `CHECK(is_color(pixel_at(runtime, grazer.position), grazer_color, 0.7f * 0.35f));`

## Line 1280

````cpp
// A hunter's ring is its own color inside the census's hunter color (#846).
````

Before: `CHECK(is_color(pixel_at(runtime, hunter.position - hunter.facing * (1.0f * radius)),`

## Line 1292

````cpp
// Half a turn is the opposite hue: the largest and smallest channel trade places.
````

Before: `const auto opposite = evo::creature_color(0, {.hue = 0.5f});`

## Line 1296

````cpp
// A full turn in three thirds comes back.
````

Before: `const auto third = evo::creature_color(0, {.hue = 1.f / 3});`

## Line 1309

````cpp
// The first seed that places the three well apart.
````

Before: `const auto apart = [](const evo::World &world) {`

## Line 1334

````cpp
// Each founder holds half the energy that breeds for its mass: its color at 0.7.
````

Before: `const auto color = evo::creature_color(1, {});`

## Line 1341

````cpp
// A body of size 2 is filled at one and a half plain radii from its center.
````

Before: `CHECK(filled(big, side(big) * 1.5f));`

## Line 1344

````cpp
// A body of size 0.5 is filled at its center and not at 0.7 plain radii, where a plain one is.
````

Before: `CHECK(filled(little, {}));`

## Line 1347

````cpp
// An elongated body reaches one and a half radii behind its center, but not 0.7 to its side.
````

Before: `CHECK(filled(long_one, -long_one.facing * 1.5f));`

## Line 1356

````cpp
// At phase zero a round body's legs stand in their middle place, and a long body is straight.
````

Before: `const auto rest = evo::limbs(pose, 0, 1, 0), swung = evo::limbs(pose, 0, 1, 1.2f);`

## Line 1360

````cpp
// Diagonal legs swing the same way, the legs of one side against each other.
````

Before: `const auto along = [&](std::size_t leg) {`

## Line 1375

````cpp
// In a frame: the legs of a walker are drawn where its gait swung them.
````

Before: `kinetra::Runtime runtime("Evo gait", 1280, 800);`

## Line 1403

````cpp
// The legs are the rim's color at 0.55 of the body's brightness.
````

Before: `const auto leg = evo::tribe_color(1);`

## Line 1421

````cpp
// A round body moves toward the inside of its turn, its legs stay where they are.
````

Before: `const auto round = evo::body_spine(leaning, 0, 1, 0);`

## Line 1428

````cpp
// Leaning the other way, the other way; straight, not at all.
````

Before: `leaning.lean = -0.5f;`

## Line 1433

````cpp
// A long body's whole spine moves with its lean.
````

Before: `leaning.lean = 1;`

## Line 1439

````cpp
// Its tail swings to the outside of its turn, more for a faster turn; its head stays.
````

Before: `auto swinging = pose;`

## Line 1451

````cpp
// On top of the gait's sway.
````

Before: `const auto swayed = evo::body_spine(pose, 2, 1, 1.2f), both = evo::body_spine(swinging, 2, 1, 1.2f);`

## Line 1464

````cpp
// A round body turning left at full thrust, and a long one turning left slowly, which
````

Before: `const evo::Body round{.hue = 0.5f}, long_body{.elongation = 3, .hue = 0.5f};`

## Line 1465

````cpp
// turns at its fastest; each in a hue of its own, so its fill is not its tribe's rim.
````

Before: `const evo::Body round{.hue = 0.5f}, long_body{.elongation = 3, .hue = 0.5f};`

## Line 1492

````cpp
// The round body: its middle beside its limbs, to the inside of its turn.
````

Before: `const auto &turner = creatures[0];`

## Line 1504

````cpp
// Where its rim would be on the outside if it stood upright, it is not.
````

Before: `CHECK_FALSE(is_color(pixel_at(runtime, pose.position - left * (0.95f * radius)), rim, brightness));`

## Line 1507

````cpp
// The long body: its tail where its swing bent it, not where the opposite swing would.
````

Before: `const auto &swimmer = creatures[1];`

## Line 1528

````cpp
// The panel keeps above what lies below it (the census panel), and hides in a window too
````

Before: `CHECK_FALSE(evo::flows_panel(100));`

## Line 1529

````cpp
// low for it.
````

Before: `CHECK_FALSE(evo::flows_panel(100));`

## Line 1536

````cpp
// Where render() draws the panel of `application`: above its census panel.
````

Before: `const auto drawn = [&](const evo::Application &application) {`

## Line 1549

````cpp
// The rows between box and the next with a pixel of `color`: the band, whose units are
````

Before: `const auto &frame = runtime.reader().frame();`

## Line 1550

````cpp
// written on it.
````

Before: `const auto &frame = runtime.reader().frame();`

## Line 1584

````cpp
// Before its first whole minute the panel is its title only.
````

Before: `CHECK(band_rows(drawn(application), 0, evo::light_flow_color) == 0);`

## Line 1597

````cpp
// Each band as tall as its energy says, on the scale of the minute's largest.
````

Before: `const auto panel = drawn(application);`

## Line 1606

````cpp
// The litter's and the heat's bars, below the levels.
````

Before: `CHECK(lit_pixels(runtime, panel.litter.min, panel.litter.max) > 0);`

## Line 1609

````cpp
// A restart starts the minutes again.
````

Before: `application.restart();`

## Line 1639

````cpp
// A row per living tribe, in the order of their numbers, named by the lab whose school its
````

Before: `std::size_t grazers = 0;`

## Line 1640

````cpp
// founders went to; the hunters apart.
````

Before: `std::size_t grazers = 0;`

## Line 1665

````cpp
// The rates of the history's last minute, as the tally counts them.
````

Before: `const auto &history = application.history();`

## Line 1684

````cpp
// In the open world the tribes are the habitats' schools, and their rows show the ladder.
````

Before: `evo::Application open(evo::stored_open_world());`

## Line 1694

````cpp
// The layout: inside its bounds, its bottom where asked, its rows apart, the icons right of
````

Before: `const auto &theme = kinetra::ui::default_theme();`

## Line 1695

````cpp
// the bars, and clear of the hand's toolbar and the brain panel.
````

Before: `const auto &theme = kinetra::ui::default_theme();`

## Line 1754

````cpp
// The panel's body, in the theme's surface, where the old lines of text were.
````

Before: `CHECK(lit_pixels(runtime, layout.bounds.corner, layout.bounds.corner + layout.bounds.size) > 0);`

## Line 1774

````cpp
// Food dropped near a corner, and the middle of the square that holds the most of it, as the
````

Before: `application.advance(0, {.hand = world.bounds().max - Vec2{4, 4}}, runtime.camera);`

## Line 1775

````cpp
// window draws it without overlays.
````

Before: `application.advance(0, {.hand = world.bounds().max - Vec2{4, 4}}, runtime.camera);`

## Line 1783

````cpp
// FOOD on: the square takes the food's color, and the legend shows its row.
````

Before: `application.debug = true;`

## Line 1799

````cpp
// A press on the row hides the food's color; another shows it again.
````

Before: `const kinetra::ui::LegendState open{};`

## Line 1817

````cpp
// A right click on the row changes nothing and drops no food under the legend.
````

Before: `const auto scattered = world.tally().scattered;`

## Line 1824

````cpp
// With a creature drawn under the row, a press on the row selects none; without the legend
````

Before: `const auto &creature = world.creatures().front();`

## Line 1825

````cpp
// the same press selects it.
````

Before: `const auto &creature = world.creatures().front();`

## Line 1842

````cpp
// A press on the title folds the legend.
````

Before: `input.move_to({legend.corner.x + legend.size.x / 2, legend.corner.y + 2}).click();`

## Line 1858

````cpp
// Every overlay on in a meadow without camps, food or calls yet: most rows have a note.
````

Before: `application.debug = true;`

## Line 1869

````cpp
// The notes are drawn in the theme's warning color: some inside the legend, none to its right.
````

Before: `const auto warning = [&](int x, int y) {`

## Line 1933

````cpp
// A short chronicle shows all of it.
````

Before: `CHECK(evo::chronicle_feed(std::span(chronicle).first(2), 6, 0.1f, kinetra::ui::Motion{}).size() == 2);`

## Line 1949

````cpp
// In the feed: the old entry faded, the new one whole; under calm motion both whole.
````

Before: `const std::vector<evo::Event> chronicle{{0, evo::EventKind::camp_founded, 0},`

## Line 1974

````cpp
// With a creature chosen it gives way where the brain and attention panels reach down to it.
````

Before: `const auto beside = evo::feed_layout(5, theme, scale, viewport, true);`

## Line 1977

````cpp
// On a taller window it shows again, below them.
````

Before: `const Vec2 tall{1280, 1400};`

## Line 2008

````cpp
// The statistics' lines sit between the stick and the buttons, inside the window.
````

Before: `auto shown = evo::touch_controls();`

## Line 2024

````cpp
// A mouse move hides them, and pans nothing under the button.
````

Before: `frame_at(input.move_to({430, 195}).next_frame());`

## Line 2041

````cpp
// The drought's color in a row of the frame, from x0 to x1 in window pixels.
````

Before: `const auto drawn_in = [&](float y, float x0, float x1) {`

## Line 2060

````cpp
// Whatever tool is picked: the countdown at the top right, 12 pixels before the edge, and
````

Before: `session->advance(0, input.tap(kinetra::Key::one).next_frame(), runtime.camera);`

## Line 2061

````cpp
// the unselected button drains at its foot.
````

Before: `session->advance(0, input.tap(kinetra::Key::one).next_frame(), runtime.camera);`

## Line 2089

````cpp
// The hunters' red in a row of the frame, from x0 to x1 in window pixels.
````

Before: `const auto drawn_in = [&](float y, float x0, float x1) {`

## Line 2106

````cpp
// The button's fill. The preview's ring follows the window's own pointer (runtime.input()),
````

Before: `CHECK(drawn_in(middle, button.min.x + 4, button.min.x + 8));`

## Line 2107

````cpp
// which a test does not move, so Application::hand_preview's tests hold the ring.
````

Before: `CHECK(drawn_in(middle, button.min.x + 4, button.min.x + 8));`

## Line 2122

````cpp
// UI sounds are on by default since the user chose the felt set (SoundSettings::ui,
````

Before: `auto quiet_memory = std::make_shared<kinetra_lab::GuideMemory>();`

## Line 2123

````cpp
// SMB-M87/Kinetra-Lab#946); a run that switches them off hears no UI click.
````

Before: `auto quiet_memory = std::make_shared<kinetra_lab::GuideMemory>();`
