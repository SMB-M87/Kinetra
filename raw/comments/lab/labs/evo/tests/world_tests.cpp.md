# Comments of labs/evo/tests/world_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/world_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 24

````cpp
/// A founder with random weights from `seed`: it moves, which a brain of zeros does not.
````

Before: `std::vector<evo::Founder> wanderers(std::uint32_t seed) {`

## Line 53

````cpp
// namespace
````

Before: `TEST_CASE("a meadow starts with its founders, food and rocks") {`

## Line 70

````cpp
// A founder is a mutated copy: no two alike.
````

Before: `CHECK(creature.brain.genome() != founders[0].brain.genome());`

## Line 84

````cpp
// A copy runs on as its original does.
````

Before: `evo::World copy = first;`

## Line 97

````cpp
// Without bodies, the meadow recorded before creatures had them (#626).
````

Before: `evo::WorldSettings ghosts;`

## Line 104

````cpp
// And among patches, which draw their own places and their pieces'.
````

Before: `evo::World patched(evo::with_patches({}), 42, founders);`

## Line 109

````cpp
// Of bodies with a heading, drag and a turn rate (#652).
````

Before: `evo::WorldSettings bodies;`

## Line 186

````cpp
// Points inside, on the edges of and far beyond the squares, visited twice each.
````

Before: `const std::vector<kinetra::Vec2> points{{3, 5},   {32, 0}, {-0.f, -32},   {31.999f, 63.99f},`

## Line 199

````cpp
// A copy looks its squares up in its own map, not in the one it was copied from.
````

Before: `auto copy = std::make_unique<evo::OpenTerrain>(one);`

## Line 235

````cpp
// A sweep may leave contact within the rounding guard.
````

Before: `const float margin = radius - 0.0001f;`

## Line 277

````cpp
// The second patch starts half a life on, and the food at the start is grown in turn.
````

Before: `CHECK(world.patches()[0].grown == 5);`

## Line 303

````cpp
// Nothing eats here: a new piece is the last one, grown where a patch stood.
````

Before: `REQUIRE(world.food().size() <= pieces + 1);`

## Line 312

````cpp
// It moved because it had grown its last piece, and starts again from none.
````

Before: `CHECK(before[patch].grown == settings.patch_pieces - 1);`

## Line 319

````cpp
// 130 pieces in turn, 65 and 75 with where the patches began: each grew its twentieth
````

Before: `CHECK(world.food().size() == 130);`

## Line 320

````cpp
// piece three times.
````

Before: `CHECK(world.food().size() == 130);`

## Line 323

````cpp
// The pieces of a wilted patch stay, so not every piece lies in a patch of now.
````

Before: `CHECK(std::ranges::any_of(world.food(),`

## Line 352

````cpp
// A creature smells food as far as it sees, and hears across most of the meadow.
````

Before: `CHECK(regime.smell_ranges == 1);`

## Line 374

````cpp
// The forward output bias alone sends the creature toward the center where it faces.
````

Before: `const std::vector<evo::Founder> founders{{straight_ahead(), 0}};`

## Line 529

````cpp
// Founders that head for food, so that some breed.
````

Before: `const std::vector<evo::Founder> founders{{chaser(), 3}};`

## Line 568

````cpp
// Two units of energy at half a unit per second last four seconds: 240 ticks.
````

Before: `run(world, 236);`

## Line 589

````cpp
// The newest creature is the child; its parent is found by its number.
````

Before: `const auto &child = world.creatures().back();`

## Line 609

````cpp
// The parent held enough to breed and paid the child's energy.
````

Before: `CHECK(parent->energy >= settings.breed_energy - settings.birth_energy);`

## Line 640

````cpp
// A hunter smells grazers, not food; a grazer smells food, and there is none.
````

Before: `REQUIRE(world.attractor_of(hunter) == grazer.position);`

## Line 644

````cpp
// On its way, the grazer feels the hunter come near in its hunter senses.
````

Before: `bool felt = false;`

## Line 694

````cpp
// The call's bias alone: it calls at 4 / (1 + 4) = 0.8 and stands still.
````

Before: `loud[evo::gene_count - 1] = 4;`

## Line 709

````cpp
// One second of calling at 0.8 costs 0.8 of call_cost more than silence.
````

Before: `CHECK(silent.energy - caller.energy == doctest::Approx(0.8f * world.settings().call_cost).epsilon(0.01));`

## Line 715

````cpp
// The call's bias alone, as above: it calls at 0.8 and stands still.
````

Before: `loud[evo::gene_count - 1] = 4;`

## Line 723

````cpp
// Every creature of this small meadow is within hearing of every other.
````

Before: `settings.sense.hearing_radii = 100;`

## Line 733

````cpp
// The mute one pays as the silent listener does, and hears the caller as it does.
````

Before: `CHECK(mute.energy == listener.energy);`

## Line 753

````cpp
// A meadow that starts this small is below its rescue at once, so founders walk in too.
````

Before: `settings.founders = 4;`

## Line 761

````cpp
// Random brains call, so a deaf line has callers; a mute line has none to hear.
````

Before: `CHECK((evo::census(world).calling > 0) == deaf);`

## Line 809

````cpp
// Hunters need a hunter founder, and grazers a grazer founder.
````

Before: `refused([](evo::WorldSettings &s) { s.hunters = 1; });`

## Line 813

````cpp
// Patches: a count of zero or more, a piece to grow, a radius beyond a piece's and room.
````

Before: `refused([](evo::WorldSettings &s) { s.food_patches = -1; });`

## Line 826

````cpp
// Wider than a maze's narrowest lane, which is 9.6 units across.
````

Before: `s.habitat = evo::Habitat::maze;`

## Line 830

````cpp
// Without patches their other settings are not read.
````

Before: `evo::WorldSettings unused;`

## Line 837

````cpp
// Thirty random brains that neither breed, die nor pay to live, for two minutes: how much
````

Before: `const auto eaten = [](std::uint32_t seed, float rate) {`

## Line 838

````cpp
// they eat with imitation and without.
````

Before: `const auto eaten = [](std::uint32_t seed, float rate) {`

## Line 855

````cpp
// Imitation changes the brain a creature decides with, never the one it was born with.
````

Before: `std::size_t changed = 0;`

## Line 866

````cpp
// Measured with seeds 1 to 6 on 2026-12-09, with bodies: 484 to 631 pieces without, 592
````

Before: `for (std::uint32_t seed = 1; seed <= 3; ++seed) {`

## Line 867

````cpp
// to 874 with rates of 0.01 to 0.3, every seed more with imitation.
````

Before: `for (std::uint32_t seed = 1; seed <= 3; ++seed) {`

## Line 900

````cpp
// Outside a walled meadow there is no ground, and a point that is no point is ignored.
````

Before: `CHECK(world.scatter_food({500, 500}) == 0);`

## Line 907

````cpp
/// A hunter founder of a random brain, as the hand's HUNTERS takes one.
````

Before: `evo::Founder hand_hunter(std::uint32_t seed) {`

## Line 917

````cpp
// namespace
````

Before: `TEST_CASE("a hand releases a pack of hunters around a point, on free ground, counted (#694)") {`

## Line 936

````cpp
// The founder stays the hand's: the world's founders are as given.
````

Before: `CHECK(world.founders().size() == 1);`

## Line 938

````cpp
// Outside a walled meadow there is no ground, and a point that is no point is ignored.
````

Before: `CHECK(world.pack_size({500, 500}, hand_hunter(2)) == 0);`

## Line 943

````cpp
// Only a hunter founder makes a pack.
````

Before: `CHECK_THROWS_AS(world.release_hunters({0, 0}, wanderers(2).front()), std::invalid_argument);`

## Line 945

````cpp
// The same touches give the same world.
````

Before: `evo::World again(settings, 2, wanderers(2));`

## Line 954

````cpp
// A larger body keeps further from the bounds: just outside the walled meadow, where a body
````

Before: `auto large = hand_hunter(2);`

## Line 955

````cpp
// of size 1 still reaches the ground, the preview's count and the click agree on none.
````

Before: `auto large = hand_hunter(2);`

## Line 964

````cpp
// The population limit leaves room for fewer.
````

Before: `evo::WorldSettings crowded;`

## Line 1039

````cpp
/// The deepest overlap of two living creatures of `world`, in world units; zero for none.
````

Before: `float deepest_overlap(const evo::World &world) {`

## Line 1051

````cpp
/// A meadow where `count` chasers neither breed, die nor pay to live, and food falls on its
````

Before: `evo::World pressed(int count, bool bodies, std::uint32_t seed) {`

## Line 1052

````cpp
/// middle at every tick, so they all press toward one point.
````

Before: `evo::World pressed(int count, bool bodies, std::uint32_t seed) {`

## Line 1065

````cpp
// namespace
````

Before: `TEST_CASE("creatures have bodies: pressed toward one point they keep apart, without bodies they pile up") {`

## Line 1068

````cpp
// Overlap allowed after a tick's pushes, a tenth of a body's width: a push takes 60 % of a
````

Before: `constexpr float tolerance = 0.1f;`

## Line 1069

````cpp
// pair's depth, as Kinetra's contacts do, and a creature in a crowd is pressed from several
````

Before: `constexpr float tolerance = 0.1f;`

## Line 1070

````cpp
// sides at once. Measured on 2026-12-09: at most 0.002 for two, 0.058 for a hundred.
````

Before: `constexpr float tolerance = 0.1f;`

## Line 1086

````cpp
// Without bodies they stand on the food, through each other.
````

Before: `CHECK(deepest_overlap(ghosts) > 4 * tolerance);`

## Line 1089

````cpp
// A hundred bodies cover a disc of more than five units around the food; without
````

Before: `float farthest = 0, farthest_ghost = 0;`

## Line 1090

````cpp
// bodies they stand within about a unit of it.
````

Before: `float farthest = 0, farthest_ghost = 0;`

## Line 1108

````cpp
// Size and elongation act, so the meadow is no longer the one without drift; it is the
````

Before: `CHECK(world.creatures().size() == 118);`

## Line 1109

````cpp
// one recorded with it, on every platform.
````

Before: `CHECK(world.creatures().size() == 118);`

## Line 1121

````cpp
// Founders keep their founder's body; every child drifted.
````

Before: `CHECK(changed > 50);`

## Line 1141

````cpp
// Today's temperament adds no genes, so the list is the body's four as before.
````

Before: `CHECK(evo::genes_of(body).size() == evo::body_gene_count);`

## Line 1149

````cpp
// Diligence is not a gene of the line.
````

Before: `temperament.diligence = 0;`

## Line 1152

````cpp
// Fewer genes keep their defaults: a list of step 2 reads with today's temperament.
````

Before: `CHECK(evo::genes_from(std::span(genes).first(evo::body_gene_count))->temperament == evo::Temperament{});`

## Line 1171

````cpp
// Factors of 1 add no genes; others write the temperament too, at its defaults.
````

Before: `CHECK(evo::genes_of({}, {}, {}).size() == evo::body_gene_count);`

## Line 1180

````cpp
// A list of step 3 reads with factors of 1.
````

Before: `CHECK(evo::genes_from(std::span(genes).first(evo::line_gene_count - 2))->mutation == evo::Mutation{});`

## Line 1204

````cpp
// A long line of descent with nothing selected: a random walk in the logarithm, which
````

Before: `evo::Mutation line;`

## Line 1205

````cpp
// reaches both bounds and never leaves the range.
````

Before: `evo::Mutation line;`

## Line 1221

````cpp
// One step from 1, many times: its logarithm has mean 0 and standard deviation 0.2.
````

Before: `double sum = 0, squares = 0;`

## Line 1234

````cpp
// Two lines of one brain and one body: one changes 32 times as fast as the other, in
````

Before: `std::vector<evo::Founder> lines{{chaser(), 0}, {chaser(), 1}};`

## Line 1235

````cpp
// chance and in strength. Without adaptation every child keeps its line's factors.
````

Before: `std::vector<evo::Founder> lines{{chaser(), 0}, {chaser(), 1}};`

## Line 1261

````cpp
// A brain changes by chance times strength per gene and generation, a hue by strength.
````

Before: `CHECK(mean(brain_change, 0) > 100 * mean(brain_change, 1));`

## Line 1282

````cpp
// Recorded with adaptation on, held on every platform: the meadow and the factors.
````

Before: `CHECK(world.creatures().size() == 101);`

## Line 1329

````cpp
// Curiosity acts in experience mode, so the meadow is the one recorded with drift, on
````

Before: `CHECK(world.creatures().size() == 111);`

## Line 1330

````cpp
// every platform.
````

Before: `CHECK(world.creatures().size() == 111);`

## Line 1359

````cpp
// The same brain in the same meadow, in experience mode; only curiosity differs.
````

Before: `const auto explored = [](float curiosity) {`

## Line 1403

````cpp
// One drought at a time: a second start changes nothing.
````

Before: `CHECK_FALSE(dry.start_drought());`

## Line 1415

````cpp
// Over after its minute: the food grows as before, and another drought can start.
````

Before: `CHECK(dry.drought_ticks() == 0);`

## Line 1421

````cpp
// A drought lasts some time and slows the growth at most to nothing; one far too long for a
````

Before: `auto wrong = settings;`

## Line 1422

````cpp
// run never ends, without an overflow (kinetra::ticks_in).
````

Before: `auto wrong = settings;`
