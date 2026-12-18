# Comments of labs/evo/tests/settling_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/settling_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 29

````cpp
/// A bare meadow that settles, where moving and resting cost nothing, nobody dies of age and
````

Before: `evo::WorldSettings settlers(int grazers) {`

## Line 30

````cpp
/// a creature sees across the whole meadow: a chaser stays fed, finds every piece that lies
````

Before: `evo::WorldSettings settlers(int grazers) {`

## Line 31

````cpp
/// loose, and works on. One camp fits it, since two would lie nearer than
````

Before: `evo::WorldSettings settlers(int grazers) {`

## Line 32

````cpp
/// WorldSettings::camp_spacing.
````

Before: `evo::WorldSettings settlers(int grazers) {`

## Line 44

````cpp
/// The crafts of a village: the ladder up to the wheel.
````

Before: `constexpr int village_crafts = 4;`

## Line 48

````cpp
/// settlers() with the crafts of a village, and a fire that takes no more wood once it is
````

Before: `evo::WorldSettings villagers(int grazers) {`

## Line 49

````cpp
/// lit: what a camp is given, it holds or builds with.
````

Before: `evo::WorldSettings villagers(int grazers) {`

## Line 57

````cpp
/// villagers() with smelting and the engine.
````

Before: `evo::WorldSettings industrials(int grazers) {`

## Line 64

````cpp
/// A grazer founder of `tribe` whose line knows `know_how` from the start.
````

Before: `evo::Founder knowing(const evo::Brain &brain, std::uint8_t tribe, std::uint8_t know_how) {`

## Line 69

````cpp
/// How many events of `kind` for `craft` the chronicle of `world` holds.
````

Before: `std::size_t chronicled(const evo::World &world, evo::EventKind kind, evo::Craft craft) {`

## Line 76

````cpp
/// A chaser that brakes: a third hidden unit feels its speed and pushes back, weaker than
````

Before: `evo::Brain resting_chaser() {`

## Line 77

````cpp
/// the pull of an attractor, so it comes to rest where nothing draws it.
````

Before: `evo::Brain resting_chaser() {`

## Line 99

````cpp
/// Runs `world` until `done` holds, for `seconds` at most; whether it came to hold.
````

Before: `template <typename Done> bool run_until(evo::World &world, double seconds, Done done) {`

## Line 131

````cpp
/// fingerprint() and what the crafts after fire add to a world.
````

Before: `std::uint64_t village_fingerprint(const evo::World &world) {`

## Line 152

````cpp
/// village_fingerprint() and how much each creature works.
````

Before: `std::uint64_t industry_fingerprint(const evo::World &world) {`

## Line 153

````cpp
/// village_fingerprint() and what smelting and the engine add to a world.
````

Before: `std::uint64_t industry_fingerprint(const evo::World &world) {`

## Line 177

````cpp
// namespace
````

Before: `TEST_CASE("wood and stone appear in turn up to their limit, and only in a settling world") {`

## Line 182

````cpp
// A tenth of a piece per tick: counted between two pieces, where rounding cannot tip it.
````

Before: `settings.material_per_second = 6;`

## Line 193

````cpp
// Sixty turns: forty for wood and twenty for stone, of which five of each find room.
````

Before: `run(world, 570);`

## Line 215

````cpp
// No pile ever holds what a fire takes, so nothing is tried and nothing is used.
````

Before: `settings.fire_wood = 1000;`

## Line 224

````cpp
// The light of its fire stays inside the walls, and it stands where its founder stood.
````

Before: `CHECK(std::abs(camp.center.x) <= settings.half_extents.x - settings.fire_glow);`

## Line 228

````cpp
// Its founder laid down the two pieces it came with, at the same decision.
````

Before: `CHECK(camp.stock[wood] + camp.stock[stone] == evo::carry_limit);`

## Line 238

````cpp
// It carries on until the camp wants no more: a full pile of wood, and the stones of
````

Before: `const auto full = [&] {`

## Line 239

````cpp
// a hearth. Then nothing draws it.
````

Before: `const auto full = [&] {`

## Line 269

````cpp
// Every try cost the pile the wood of a lighting, and nothing else left it.
````

Before: `CHECK(never.tally().delivered ==`

## Line 283

````cpp
// It has burned for the tick it was lit in.
````

Before: `CHECK(camp.burn_left ==`

## Line 287

````cpp
// The try that caught is the lighting: the hearth took its stones and the fire its wood.
````

Before: `CHECK(always.tally().delivered ==`

## Line 309

````cpp
// After 36 seconds a grazer is too hungry to work, and after 100 it has starved; the
````

Before: `settings.rest_cost = 0.02f;`

## Line 310

````cpp
// fire does not warm here, so that holds in its light as well.
````

Before: `settings.rest_cost = 0.02f;`

## Line 323

````cpp
// What is left of the piece that burns, and three seconds for each piece in the pile.
````

Before: `const double out_at = world.seconds() + static_cast<double>(camp.burn_left) +`

## Line 348

````cpp
// One grazer; a hunter, an exact copy of its founder, walks in after two minutes and
````

Before: `auto settings = settlers(1);`

## Line 349

````cpp
// smells across the whole meadow.
````

Before: `auto settings = settlers(1);`

## Line 367

````cpp
// The pile is full and the fire takes nothing from it, so the grazer rests in its camp.
````

Before: `REQUIRE(kinetra::distance(world.creatures()[0].position, camp.center) < settings.camp_radius);`

## Line 380

````cpp
// With the hunter in sight, the grazer keeps to the middle of its camp.
````

Before: `CHECK(world.attractor_of(grazer) == camp.center);`

## Line 386

````cpp
// Nothing drew the hunter, so it stood where it walked in, in the light or out of it.
````

Before: `const float rested = settings.rest_cost * settings.tick_seconds * ticks;`

## Line 393

````cpp
// Without fire the same hunter catches the same grazer.
````

Before: `settings.discovery_chance = 0;`

## Line 406

````cpp
// The fire burns a piece a second, so the camp always wants wood. A hunter that
````

Before: `auto settings = settlers(1);`

## Line 407

````cpp
// stands still walks in after a minute; in this meadow everything is in sight.
````

Before: `auto settings = settlers(1);`

## Line 419

````cpp
// Alone, it goes out for wood whenever it has laid down what it carried.
````

Before: `int fetching = 0;`

## Line 428

````cpp
// Now it does so only while no fire burns, or from farther off than camps lie apart.
````

Before: `const auto &grazer = world.creatures()[0];`

## Line 445

````cpp
// One grazer that rests in its lit camp, as above; no hunter founder, so only the hand
````

Before: `auto settings = settlers(1);`

## Line 446

````cpp
// brings hunters, and they smell across the whole meadow.
````

Before: `auto settings = settlers(1);`

## Line 462

````cpp
// The pack lands beside the camp, out of its light.
````

Before: `const kinetra::Vec2 beside = camp + kinetra::Vec2{settings.camp_radius + 2 * settings.hand_radius, 0};`

## Line 471

````cpp
// Without fire the same pack catches the same grazer.
````

Before: `settings.discovery_chance = 0;`

## Line 484

````cpp
// Tribe 0 holds a line that knows fire and one that does not; tribe 1 stands still.
````

Before: `int strangers_in_light = 0;`

## Line 509

````cpp
// The check on tribe 1 means something: some of it stood in that light.
````

Before: `CHECK(strangers_in_light > 0);`

## Line 532

````cpp
// No camp fits a meadow this small with a light this wide, so pieces are only carried.
````

Before: `settings.fire_glow = 50;`

## Line 538

````cpp
// Ten and a half seconds: ten pieces had their turn, and every creature died of age.
````

Before: `run(world, 630);`

## Line 581

````cpp
// The hearth, the lighting and the huts took their material, and nothing else did.
````

Before: `const auto used = settings.hearth_stones + settings.fire_wood +`

## Line 586

````cpp
// A camp with all its huts wants no more stone.
````

Before: `run(world, 60 * 30);`

## Line 591

````cpp
// Without a fire nothing is raised, by a line that knows building but not fire.
````

Before: `settings.discovery_chance = 0;`

## Line 599

````cpp
// With fire as the only craft, a line that knows building raises nothing either.
````

Before: `settings = villagers(3);`

## Line 615

````cpp
// No births, so the food of a field feeds the three and no child muddles the count.
````

Before: `settings.population_limit = 3;`

## Line 627

````cpp
// Every try was at building, the craft after fire, and cost what a hut takes.
````

Before: `const auto lighting = settings.hearth_stones + settings.fire_wood;`

## Line 633

````cpp
// Where every try catches, three tries climb the ladder: each craft is found once, and
````

Before: `settings.craft_chance = 1;`

## Line 634

````cpp
// the others of the tribe learn it in the light of the camp before they deliver.
````

Before: `settings.craft_chance = 1;`

## Line 649

````cpp
// The try that found building raised the first hut, and the one for farming laid the field.
````

Before: `for (std::size_t index = 0; index + 1 < always.chronicle().size(); ++index) {`

## Line 669

````cpp
// A small pile and cheap huts, so the huts stand before the hunter walks in after a
````

Before: `auto settings = villagers(1);`

## Line 670

````cpp
// minute. It stands still and smells across the meadow. The grazer then keeps to its
````

Before: `auto settings = villagers(1);`

## Line 671

````cpp
// fire and fetches nothing, so the fire burns down within half a minute.
````

Before: `auto settings = villagers(1);`

## Line 677

````cpp
// As wide as the light allows: a chaser that brakes creeps the last of the way.
````

Before: `settings.hut_shelter = settings.fire_glow - settings.site_distance;`

## Line 693

````cpp
// It walks from the dead fire to the nearest hut, and stays.
````

Before: `run(world, 60 * 30);`

## Line 709

````cpp
// Outside the shelter of a hut, the same hunter would smell it.
````

Before: `CHECK_FALSE(world.sheltered(camp.center));`

## Line 734

````cpp
// The first sowing: on the field, for the price of sowing and nothing else.
````

Before: `float energy = farmer.energy;`

## Line 745

````cpp
// Two minutes of it: the seeds ripen at their rate, lie on the field until eaten, and
````

Before: `const double start = world.seconds();`

## Line 746

````cpp
// the field never holds more seeds or food than it has room for.
````

Before: `const double start = world.seconds();`

## Line 764

````cpp
// A line that knows building but not farming, where no try catches, sows nothing.
````

Before: `settings.craft_chance = 0;`

## Line 779

````cpp
// The fire takes a piece every two seconds, so the camp keeps asking for wood. Three
````

Before: `auto settings = villagers(3);`

## Line 780

````cpp
// grazers and no births: every cart that was made waits at the camp or is out.
````

Before: `auto settings = villagers(3);`

## Line 803

````cpp
// A cart changes hands in the camp only, with empty hands: taken out for a
````

Before: `CHECK(kinetra::distance(creature.position, camp.center) <`

## Line 804

````cpp
// piece that lies within its reach, and left when none does. The creature
````

Before: `CHECK(kinetra::distance(creature.position, camp.center) <`

## Line 805

````cpp
// has since moved for a tick and may have been pushed by a neighbor's body.
````

Before: `CHECK(kinetra::distance(creature.position, camp.center) <`

## Line 820

````cpp
// All three die of age in the same tick. A cart that was out falls apart into its wood,
````

Before: `int carried = 0, out = 0;`

## Line 821

````cpp
// beside what its puller carried; a piece may appear in that tick as well.
````

Before: `int carried = 0, out = 0;`

## Line 838

````cpp
// The check on a cart's wood means something: a cart was out when its puller died.
````

Before: `CHECK(out_at_death > 0);`

## Line 846

````cpp
// The usual senses: sight reaches 6 units and smell 18. The fire keeps asking for wood.
````

Before: `auto settings = villagers(3);`

## Line 882

````cpp
// Tribe 0 holds a line that knows every craft and one that knows none; tribe 1 stands
````

Before: `auto settings = villagers(8);`

## Line 883

````cpp
// still. No try catches, so what the second line knows it has seen.
````

Before: `auto settings = villagers(8);`

## Line 901

````cpp
// Never more than fire and what the camp shows by then.
````

Before: `const std::uint8_t shown = world.camps().empty() ? std::uint8_t{0} : world.camps()[0].shows;`

## Line 915

````cpp
/// What `world`, with one camp, no try and a fire that takes no wood after its lighting, used
````

Before: `std::uint64_t used(const evo::World &world) {`

## Line 916

````cpp
/// of what was delivered: the lighting, and what each thing that was made takes.
````

Before: `std::uint64_t used(const evo::World &world) {`

## Line 935

````cpp
// No births, so nobody dies with pieces in its hands and the count of them stays whole.
````

Before: `settings.population_limit = 1;`

## Line 954

````cpp
// It works while the fire burns and the camp holds a stone and wood beyond the fire's
````

Before: `const int reserve = settings.pile_limit / 2;`

## Line 955

````cpp
// reserve, a piece of metal for every `smelt_seconds` of work, until the store is full.
````

Before: `const int reserve = settings.pile_limit / 2;`

## Line 971

````cpp
// Each piece took one stone and one piece of wood: nothing delivered is unaccounted for.
````

Before: `CHECK(world.tally().delivered ==`

## Line 975

````cpp
// With a full store the kiln stands still, and takes nothing more.
````

Before: `run(world, 60 * 20);`

## Line 982

````cpp
// A line that knows the wheel but not smelting, where no try catches, builds none.
````

Before: `settings.craft_chance = 0;`

## Line 1000

````cpp
// Food grows fast all over the meadow, and nobody is hungry enough to clear it.
````

Before: `settings.food_per_second = 10;`

## Line 1003

````cpp
// A kiln that never fills its store smokes for as long as it has stone and wood.
````

Before: `settings.metal_limit = 1000;`

## Line 1011

````cpp
// Over two minutes: every piece that appears while the kiln smokes lies outside its
````

Before: `const auto grown_in_reach = [&](evo::World &meadow, const evo::Kiln &stack, int ticks, bool allowed) {`

## Line 1012

````cpp
// smoke or on the field. Eating moves the last piece into the eaten one's place, so
````

Before: `const auto grown_in_reach = [&](evo::World &meadow, const evo::Kiln &stack, int ticks, bool allowed) {`

## Line 1013

````cpp
// the pieces of this tick are the last of the list.
````

Before: `const auto grown_in_reach = [&](evo::World &meadow, const evo::Kiln &stack, int ticks, bool allowed) {`

## Line 1041

````cpp
// The smoke is the kiln's work and not its place: with its store full after one
````

Before: `settings.metal_limit = settings.engine_metal = 1;`

## Line 1042

````cpp
// piece, it stands still, and food grows around it again.
````

Before: `settings.metal_limit = settings.engine_metal = 1;`

## Line 1053

````cpp
// Without a kiln, the same meadow loses nothing.
````

Before: `settings.crafts = village_crafts;`

## Line 1066

````cpp
// A fire that burns its wood: a camp works at a delivery, and a pile that nothing
````

Before: `settings.fire_wood_seconds = evo::WorldSettings{}.fire_wood_seconds;`

## Line 1067

````cpp
// takes from would leave no room for one.
````

Before: `settings.fire_wood_seconds = evo::WorldSettings{}.fire_wood_seconds;`

## Line 1069

````cpp
// Nobody here is hungry, so the field takes more food than it would hold: its seeds
````

Before: `settings.field_pieces = 100000;`

## Line 1070

````cpp
// always ripen, and the engine always finds room to sow.
````

Before: `settings.field_pieces = 100000;`

## Line 1085

````cpp
// It took its metal from the camp's store.
````

Before: `const auto metal_used = [&] {`

## Line 1092

````cpp
// Four minutes of it: sowings at its pace at most, each of `sow_seeds` seeds, a piece
````

Before: `const double start = world.seconds();`

## Line 1093

````cpp
// of metal for every `engine_wear` of them, and a field that never holds more than
````

Before: `const double start = world.seconds();`

## Line 1094

````cpp
// it has room for. Some of its sowings happen with no grazer on the field.
````

Before: `const double start = world.seconds();`

## Line 1111

````cpp
// While it ran, the field ripened faster than a field without one can, and no
````

Before: `const double elapsed = world.seconds() - start,`

## Line 1112

````cpp
// faster than the engine brings a seed on.
````

Before: `const double elapsed = world.seconds() - start,`

## Line 1132

````cpp
// A kiln that makes nothing leaves the camp without metal: no engine is made.
````

Before: `settings.smelt_seconds = 1e6f;`

## Line 1172

````cpp
// Three bodies take turns at the mine's mouth: on 2026-12-09 the vein was empty after
````

Before: `REQUIRE(run_until(world, 600, [&] { return camp.mine->remaining == 0; }));`

## Line 1173

````cpp
// 332, 564 and 480 simulated seconds of the run on seeds 1 to 3.
````

Before: `REQUIRE(run_until(world, 600, [&] { return camp.mine->remaining == 0; }));`

## Line 1182

````cpp
// A camp that holds at most the two pieces a mine costs opens one all the same: the mine
````

Before: `constexpr auto mining = static_cast<std::uint8_t>(evo::Craft::mining);`

## Line 1183

````cpp
// keeps no piece back for the engine (#806), whose camp's kiln smelts more.
````

Before: `constexpr auto mining = static_cast<std::uint8_t>(evo::Craft::mining);`

## Line 1202

````cpp
// A grazer of this meadow holds its two units of energy: it works when its diligence
````

Before: `for (const float diligence : {0.f, 0.45f, 0.5f, 0.9f}) {`

## Line 1203

````cpp
// puts the energy to work from at or below them, which is from a diligence of one half.
````

Before: `for (const float diligence : {0.f, 0.45f, 0.5f, 0.9f}) {`

## Line 1247

````cpp
// A step is a normal value: beyond six standard deviations it is not one.
````

Before: `CHECK(std::abs(creature.temperament.diligence - parent->temperament.diligence) <= 6 * drift);`

## Line 1251

````cpp
// With no drift nobody differs; with one, nearly every child does, and a wide one
````

Before: `CHECK((changed == 0) == (drift == 0));`

## Line 1252

````cpp
// leaves some at a bound.
````

Before: `CHECK((changed == 0) == (drift == 0));`

## Line 1268

````cpp
// Without drift, lines work as much as each other: the worlds recorded before lines differed.
````

Before: `settings.diligence_drift = 0;`

## Line 1280

````cpp
// Recorded on Linux with GCC; the same on every platform CI builds.
````

Before: `CHECK(fingerprint(first) == 11097120170584809417u);`

## Line 1283

````cpp
// The ladder up to the wheel, with tries that catch often enough to climb it in three minutes.
````

Before: `settings.crafts = village_crafts;`

## Line 1286

````cpp
// The worlds below run once each: a world that came out differently from the same seed
````

Before: `evo::World village(settings, 12, founders);`

## Line 1287

````cpp
// would not keep its recorded fingerprint, and a second run of each costs the suite a minute.
````

Before: `evo::World village(settings, 12, founders);`

## Line 1288

````cpp
// Seed 12: of seeds 10 to 20, 7 make a cart in three minutes since creatures have bodies;
````

Before: `evo::World village(settings, 12, founders);`

## Line 1289

````cpp
// seed 11, recorded before, no longer does.
````

Before: `evo::World village(settings, 12, founders);`

## Line 1297

````cpp
// The whole ladder, in the world of seed 12, where a camp has room for a kiln: its
````

Before: `settings.crafts = industry_crafts;`

## Line 1298

````cpp
// metal, an engine and smoke.
````

Before: `settings.crafts = industry_crafts;`

## Line 1305

````cpp
// Recorded on Linux with GCC; the same on every platform CI builds.
````

Before: `CHECK(industry_fingerprint(industry) == 17720167984072613433u);`

## Line 1309

````cpp
// And with lines that come to differ in how much they work.
````

Before: `settings.diligence_drift = 0.05f;`

## Line 1316

````cpp
// Recorded on Linux with GCC; the same on every platform CI builds.
````

Before: `CHECK(drifting_fingerprint(drifting) == 2487457704009452263u);`

## Line 1345

````cpp
// A hut's shelter and a field lie in the light of the camp's fire.
````

Before: `refused([](evo::WorldSettings &s) { s.hut_shelter = s.fire_glow - s.site_distance + 0.1f; });`

## Line 1365

````cpp
// An engine is made from what a camp can hold.
````

Before: `refused([](evo::WorldSettings &s) { s.engine_metal = s.metal_limit + 1; });`

## Line 1381

````cpp
// What a later craft makes must fit the half of a pile it may spend, unless fire is all.
````

Before: `refused([](evo::WorldSettings &s) { s.cart_wood = s.pile_limit - s.pile_limit / 2 + 1; });`

## Line 1387

````cpp
// Tools carry stones of their own; the two do not share a creature's hands yet.
````

Before: `evo::WorldSettings both;`

## Line 1393

````cpp
// Settings that are wrong for settling pass while it is off.
````

Before: `evo::WorldSettings off;`

## Line 1400

````cpp
/// One grazer of `temperament` that knows fire, with the camp's fire asking for a piece of
````

Before: `template <typename Look>`

## Line 1401

````cpp
/// wood a second, and a hunter that stands still and walks in after a minute, as in "a grazer
````

Before: `template <typename Look>`

## Line 1402

````cpp
/// that knows fire heads for the fire of its camp while a hunter is in sight". Calls
````

Before: `template <typename Look>`

## Line 1403

````cpp
/// `look(world, grazer, hunter, camp)` at each tick of the hour after the hunter came while
````

Before: `template <typename Look>`

## Line 1404

````cpp
/// its fire burns.
````

Before: `template <typename Look>`

## Line 1419

````cpp
// A hunter that catches the grazer ends the look.
````

Before: `for (int tick = 0; tick < 60 * 60 && world.creatures().size() == 2; ++tick) {`

## Line 1427

````cpp
// namespace
````

Before: `TEST_CASE("a bold grazer works on with a hunter in sight where a shy one with its brain walks to the fire "`

## Line 1431

````cpp
// Sight of a threat is two body radii beyond the senses, 9 units here, scaled by
````

Before: `constexpr float radii = 16;`

## Line 1432

````cpp
// (2 - boldness): 13.5 units for the shy, 4.5 for the bold.
````

Before: `constexpr float radii = 16;`

## Line 1463

````cpp
// Where the shy one walks to its fire, the bold one fetches wood.
````

Before: `CHECK(shy_fled > 0);`

## Line 1469

````cpp
// A hunter in sight (within 9 units here) sends a grazer to its fire from within its home
````

Before: `constexpr float radii = 16;`

## Line 1470

````cpp
// range: camp_spacing (16) times its sociability, 32 for the sociable and 8 for the solitary.
````

Before: `constexpr float radii = 16;`

## Line 1502

````cpp
// Where the sociable one walks home, the solitary one works on.
````

Before: `CHECK(sociable_fled > 0);`

## Line 1511

````cpp
// A kiln that never fills its store smokes for as long as it has stone and wood.
````

Before: `settings.metal_limit = 1000;`

## Line 1570

````cpp
// The marks are not stored: the restored layer has none until its first tick sets them.
````

Before: `const auto smoked = [](const evo::World &of) {`
