# Comments of labs/evo/src/settling.cpp

Raw material, not published: the comments removed from `labs/evo/src/settling.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 30

````cpp
/// A creature picks up a loose piece within this many body radii of its center.
````

Before: `constexpr float pickup_reach = 2;`

## Line 32

````cpp
/// Of every three pieces that appear, the last is stone.
````

Before: `constexpr std::uint64_t material_turn = 3;`

## Line 34

````cpp
/// Ticks between two looks at whether the tribe of each camp still lives.
````

Before: `constexpr std::uint64_t leave_ticks = 60;`

## Line 36

````cpp
/// The ground a hut needs clear of rocks and walls, as a radius, and how near the center of
````

Before: `constexpr float hut_ground = 1, site_taken = 1;`

## Line 37

````cpp
/// another hut or of the field a site counts as taken.
````

Before: `constexpr float hut_ground = 1, site_taken = 1;`

## Line 42

````cpp
/// The six directions from a camp's center in which a hut or a field can stand.
````

Before: `constexpr std::array<kinetra::Vec2, 6> sites{`

## Line 61

````cpp
/// The huts that stand at `camp`.
````

Before: `std::span<const kinetra::Vec2> huts_of(const Camp &camp) {`

## Line 65

````cpp
// namespace
````

Before: `bool World::lit(kinetra::Vec2 point) const {`

## Line 137

````cpp
// The most that one piece of work can take: a hut, a kiln, or what a kiln keeps to smelt.
````

Before: `int wanted = settings_.crafts > 1 && wants(camp, Craft::building) ? settings_.hut_stone : 0;`

## Line 139

````cpp
// A kiln's stones are wanted once a cart was made here: until then nobody could try at one.
````

Before: `if (settings_.crafts > 4 && (camp.shows & bit(Craft::wheel)) != 0 && wants(camp, Craft::smelting))`

## Line 152

````cpp
// What the camps of the tribe have room for, less what its creatures already carry.
````

Before: `std::array<int, material_kinds> demand{};`

## Line 162

````cpp
// A tribe without a camp takes what it finds: its first camp will start with it.
````

Before: `if (!settled)`

## Line 250

````cpp
// The light of its fire stays inside the outer walls; rocks and inner walls may stand in it.
````

Before: `const float glow = settings_.fire_glow;`

## Line 284

````cpp
// A tribe keeps `cart_limit` carts for each of its camps, waiting or out.
````

Before: `int fleet = 0, room = 0;`

## Line 300

````cpp
// An engine sows a field, so a camp without one has no use for it.
````

Before: `return camp.field && !camp.engine;`

## Line 303

````cpp
// A mine takes the metal it costs and keeps none back for the engine: its stone feeds
````

Before: `return camp.engine && !camp.mine && camp.metal >= mine_metal && free_site(camp, hut_ground);`

## Line 304

````cpp
// the kiln that makes more (#806).
````

Before: `return camp.engine && !camp.mine && camp.metal >= mine_metal && free_site(camp, hut_ground);`

## Line 333

````cpp
// Boldness shortens the reach at which a hunter is a threat; at boldness 1 it is today's.
````

Before: `const float sight =`

## Line 379

````cpp
// Under flow the work burns into heat.
````

Before: `if (plants_)`

## Line 392

````cpp
// With a hunter in sight, a creature goes to the fire of its camp if it knows fire, or
````

Before: `if (near && hunter_in_sight(creature)) {`

## Line 393

````cpp
// to the nearest hut there if it knows building.
````

Before: `if (near && hunter_in_sight(creature)) {`

## Line 404

````cpp
// On foot a creature fetches what it sees; with a cart it goes out for what lies as far
````

Before: `const auto demand = demand_of(creature.tribe);`

## Line 405

````cpp
// as it smells food.
````

Before: `const auto demand = demand_of(creature.tribe);`

## Line 418

````cpp
// The first of a tribe carries full hands toward the middle of the world, and founds
````

Before: `if (carrying >= carry_limit)`

## Line 419

````cpp
// the camp where one fits.
````

Before: `if (carrying >= carry_limit)`

## Line 422

````cpp
// With empty hands and nothing to fetch: a cart goes back to the camp, and a creature
````

Before: `if (creature.cart)`

## Line 423

````cpp
// that knows the wheel comes for one when a piece lies beyond its sight.
````

Before: `if (creature.cart)`

## Line 438

````cpp
// In the light of a fire of its tribe a grazer learns fire, and the crafts that made
````

Before: `for (const auto &camp : camps_)`

## Line 439

````cpp
// something at that camp, hungry or not.
````

Before: `for (const auto &camp : camps_)`

## Line 458

````cpp
// With full hands and no camp of its tribe near, it founds one where it stands.
````

Before: `const bool near =`

## Line 472

````cpp
// On its field a creature that knows farming sows, while the field has room for the seeds.
````

Before: `if (camp.field && knows(creature, Craft::farming) &&`

## Line 481

````cpp
// Under flow the sower's energy goes into the plants of its field, in whole quanta.
````

Before: `if (plants_) {`

## Line 493

````cpp
// With empty hands in its camp: a creature that knows the wheel takes a cart out
````

Before: `if (kinetra::distance(creature.position, camp.center) >= settings_.camp_radius)`

## Line 494

````cpp
// while a piece lies within a cart's reach, and leaves its cart when none does.
````

Before: `if (kinetra::distance(creature.position, camp.center) >= settings_.camp_radius)`

## Line 508

````cpp
// It lays its load down in the nearest camp of its tribe that takes a kind it carries.
````

Before: `auto &store = camps_[*camp_for(creature)];`

## Line 512

````cpp
// It lays down what this camp has room for, and what no camp of its tribe has room
````

Before: `int laid = 0;`

## Line 513

````cpp
// for; the rest it carries on to a camp that does.
````

Before: `int laid = 0;`

## Line 574

````cpp
// Lighting a fire takes its wood, whether it catches or not. A creature that knows fire
````

Before: `camp.stock[wood] -= settings_.fire_wood;`

## Line 575

````cpp
// lights it; one that does not tries, and learns fire if it catches.
````

Before: `camp.stock[wood] -= settings_.fire_wood;`

## Line 601

````cpp
// One piece of work per delivery, and the fire first. A camp makes the rest by the light
````

Before: `if (tend_fire(camp, creature) || !camp.fire)`

## Line 602

````cpp
// of its fire, from the wood beyond half a full pile, which stays for the fire.
````

Before: `if (tend_fire(camp, creature) || !camp.fire)`

## Line 615

````cpp
// As with fire: the work takes its material whether it succeeds or not, and a try
````

Before: `camp.stock[wood] -= cost.wood;`

## Line 616

````cpp
// that succeeds teaches the craft.
````

Before: `camp.stock[wood] -= cost.wood;`

## Line 719

````cpp
// A kiln works by the camp's fire, on a stone and on a piece of wood beyond the fire's
````

Before: `const int reserve = settings_.pile_limit / 2;`

## Line 720

````cpp
// reserve, until the camp holds all the metal it keeps. While it works, it smokes.
````

Before: `const int reserve = settings_.pile_limit / 2;`

## Line 748

````cpp
// It waits while the field has no room for a sowing.
````

Before: `auto &field = *camp.field;`

## Line 774

````cpp
// A ripe seed waits while the field is full of food.
````

Before: `const auto lying = std::count_if(food_.begin(), food_.end(), [&](kinetra::Vec2 piece) {`

## Line 782

````cpp
// Under flow a seed ripens into the field's plants, which grow faster while it has
````

Before: `if (!plants_) {`

## Line 783

````cpp
// seeds: no piece appears from nothing.
````

Before: `if (!plants_) {`

## Line 789

````cpp
// An engine that runs brings the next seed on sooner.
````

Before: `const bool engine = camp.engine && camp.fire && camp.metal > 0;`

## Line 813

````cpp
// A cart whose puller dies falls apart into its wood.
````

Before: `for (int piece = 0; creature.cart && piece < settings_.cart_wood; ++piece)`

## Line 818

````cpp
// namespace evo
````
