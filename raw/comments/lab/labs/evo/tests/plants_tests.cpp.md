# Comments of labs/evo/tests/plants_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/plants_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 24

````cpp
/// A founder with random weights from `seed`: it moves, which a brain of zeros does not.
````

Before: `std::vector<evo::Founder> wanderers(std::uint32_t seed) {`

## Line 30

````cpp
/// A meadow of flow at the default settings.
````

Before: `evo::WorldSettings flow_meadow() {`

## Line 37

````cpp
/// Plants over a square of `cells` by `cells` cells of ground.
````

Before: `evo::Plants layer(const evo::FlowSettings &flow, int cells) {`

## Line 44

````cpp
/// The plants' total in quanta.
````

Before: `std::int64_t total(const evo::Plants &plants) {`

## Line 52

````cpp
/// Updates `plants` from tick `first` for `seconds`, bearing nowhere.
````

Before: `void grow(evo::Plants &plants, std::uint64_t first, int seconds) {`

## Line 59

````cpp
/// Checks that the books of `world` balance: every compartment the world keeps equals the cells,
````

Before: `void check_books(const evo::World &world) {`

## Line 60

````cpp
/// food and bodies summed again, the nutrient and the energy outside bodies exactly, and the
````

Before: `void check_books(const evo::World &world) {`

## Line 61

````cpp
/// bodies' energy within 1e-9 of what flowed through them.
````

Before: `void check_books(const evo::World &world) {`

## Line 90

````cpp
// namespace
````

Before: `TEST_CASE("an ecology is named pieces or flow, and pieces is the default") {`

## Line 140

````cpp
// The warmest moment is an eighth of a day after noon.
````

Before: `const auto warmest = day / 4 + day / 8;`

## Line 146

````cpp
// The days repeat.
````

Before: `CHECK(evo::star_at(flow, 1234, ticks_per_second).temperature ==`

## Line 178

````cpp
// A second around noon, far below the plants' capacity and with soil to spare.
````

Before: `grow(cool_plants, day / 4, 1);`

## Line 192

````cpp
// In its first second the middle cell spreads to its four neighbors; the cells before it
````

Before: `grow(plants, day / 4, 1);`

## Line 193

````cpp
// in row-major order spread one step a second, so in two more it reaches two rows up.
````

Before: `grow(plants, day / 4, 1);`

## Line 238

````cpp
// Rocks leave cells that are not ground.
````

Before: `std::int64_t barren = 0;`

## Line 258

````cpp
// Bodies died into the litter, and hunters caught grazers.
````

Before: `CHECK(world.plants()->ledger().returned > 0);`

## Line 261

````cpp
// The hand's food is booked as fruit from outside.
````

Before: `const auto arrived = world.plants()->ledger().imported;`

## Line 267

````cpp
// So are the hand's hunters: their bodies and grains arrive from outside (#694).
````

Before: `const auto bodies = world.plants()->ledger().body_imported;`

## Line 303

````cpp
// Squares fell asleep and woke again on the way, and the books held through both.
````

Before: `CHECK(sleeps > 0);`

## Line 320

````cpp
// Every square fell asleep at once, and only the hand's food still lies.
````

Before: `const auto &plants = *world.plants();`

## Line 454

````cpp
// A founder arrives from outside the books with its energy and grains.
````

Before: `plants.book_body(0, 2.5f, 2.5, true);`

## Line 458

````cpp
// A starved body returns its grains and no energy.
````

Before: `plants.book_body(0, 0.25f, 0.25, true);`

## Line 497

````cpp
// A poor soil, so that the grains the litter gives it are what grows.
````

Before: `flow.soil_at_start = 1;`

## Line 514

````cpp
// Only the cell of positive x and y has room for a piece.
````

Before: `const auto fits = [](kinetra::Vec2 point) { return point.x > 0 && point.y > 0; };`

## Line 519

````cpp
// That cell now holds its one piece, so no cell can bear another.
````

Before: `CHECK_FALSE(plants.bear_anywhere(fits));`

## Line 525

````cpp
// A piece of fruit carries one grain, so grains, not energy, limit a second birth.
````

Before: `settings.flow.grains_per_unit = 1;`

## Line 538

````cpp
// Below the population limit, only a lack of grains keeps it from breeding.
````

Before: `CHECK(creature.grains < static_cast<std::int32_t>(settings.flow.birth_grains * mass));`

## Line 552

````cpp
// A small box, in which the hunter, steering to what it smells, soon catches the standing grazer.
````

Before: `settings.rock_radius_min = settings.rock_radius_max = 0.1f;`

## Line 571

````cpp
// A quarter of the grazer's eight grains; the other six lie in the litter.
````

Before: `CHECK(hunter.grains == 8 + 2);`

## Line 575

````cpp
// A quarter of its energy fed the hunter; three quarters went to the litter.
````

Before: `const double returned = static_cast<double>(ledger.returned) / static_cast<double>(evo::quanta_per_unit);`

## Line 601

````cpp
// Only the cells whose centers lie in the field gained.
````

Before: `const auto &cells = plants.blocks().front().plants;`

## Line 609

````cpp
// A field on rock sows nothing.
````

Before: `const float half = flow.cell_size * 2;`

## Line 624

````cpp
// One second at noon, a quarter of the day in.
````

Before: `grow(plants, std::uint64_t{60} * ticks_per_second, 1);`

## Line 644

````cpp
// One second at noon, a quarter of the day in.
````

Before: `grow(plants, std::uint64_t{60} * ticks_per_second, 1);`

## Line 671

````cpp
// In the first second every cell grows once from the same plants: half as much.
````

Before: `const double wet_first = grown(wet, 1), dry_first = grown(dry, 1);`

## Line 675

````cpp
// Over the minute thinner plants are less crowded and make up part of it (logistic growth).
````

Before: `const double wet_rest = grown(wet, 59), dry_rest = grown(dry, 59);`

## Line 679

````cpp
// After it the plants grow at their full rate again, and more while they fill up.
````

Before: `const double wet_after = grown(wet, 60), dry_after = grown(dry, 60);`

## Line 705

````cpp
// Clearing the marks lifts the smoke.
````

Before: `auto plants = layer(flow, 2);`

## Line 734

````cpp
/// The settling open world of flow with hunters that the books' test runs.
````

Before: `evo::WorldSettings flow_open() {`

## Line 743

````cpp
/// `text` with the first line that starts with `key` and a space replaced by `edit` of it.
````

Before: `template <class Edit> std::string with_line(const std::string &text, const std::string &key, Edit edit) {`

## Line 759

````cpp
/// The words of `line`, and the line they make.
````

Before: `std::vector<std::string> words_of(const std::string &line) {`

## Line 774

````cpp
/// The message with which restoring `text` under `rules` is refused, or empty.
````

Before: `std::string refusal(const std::string &text, const evo::WorldSettings &rules) {`

## Line 784

````cpp
// namespace
````

Before: `TEST_CASE("a flow meadow stored mid-life goes on tick for tick as it would have, and stores the same bytes") {`

## Line 790

````cpp
// Past second 100, when the first grain weathers from the rock.
````

Before: `run(world, 130 * ticks_per_second);`

## Line 865

````cpp
// The light the plants took is the second number of the ledger.
````

Before: `refused(with_line(text, "ledger", changed(2, 1)), "does not balance");`

## Line 982

````cpp
// Grazers took in the fruit they ate; hunters what they caught.
````

Before: `CHECK(ledger.intake[0] == doctest::Approx(static_cast<double>(ledger.eaten) / unit).epsilon(1e-12));`
