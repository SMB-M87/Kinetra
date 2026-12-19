# Comments of labs/evo/include/evo/settling.h

Raw material, not published: the comments removed from `labs/evo/include/evo/settling.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// What lies loose in a settling world, and what a camp is built from.
````

Before: `enum class Material : std::uint8_t { wood, stone };`

## Line 17

````cpp
/// A loose piece of material on the ground, in world coordinates.
````

Before: `struct Loose {`

## Line 23

````cpp
/// What a line of descent can know how to make; each value is one bit of Creature::know_how.
````

Before: `enum class Craft : std::uint8_t {`

## Line 24

````cpp
/// Know-how is not in the genes: a creature has it from its parent at birth, finds it by
````

Before: `enum class Craft : std::uint8_t {`

## Line 25

````cpp
/// trying at a camp, or learns it in the light of a fire of its own tribe, at a camp where
````

Before: `enum class Craft : std::uint8_t {`

## Line 26

````cpp
/// that craft made something. It dies with its last knower.
````

Before: `enum class Craft : std::uint8_t {`

## Line 27

````cpp
///
````

Before: `enum class Craft : std::uint8_t {`

## Line 28

````cpp
/// Fire keeps hunters off and warms. Building raises huts, which shelter without a fire.
````

Before: `enum class Craft : std::uint8_t {`

## Line 29

````cpp
/// Farming lays out a field, where a seed sown becomes food. The wheel makes carts, which
````

Before: `enum class Craft : std::uint8_t {`

## Line 30

````cpp
/// carry more. Smelting builds a kiln, which makes metal from stone and wood and smokes. The
````

Before: `enum class Craft : std::uint8_t {`

## Line 31

````cpp
/// engine is made of metal and sows the field without a grazer. Mining opens a vein of stone.
````

Before: `enum class Craft : std::uint8_t {`

## Line 42

````cpp
/// The crafts as a ladder, from the first to find to the last: a creature tries at a craft
````

Before: `inline constexpr std::array<Craft, craft_count> ladder{Craft::fire,  Craft::building, Craft::farming,`

## Line 43

````cpp
/// only once it knows the one before it.
````

Before: `inline constexpr std::array<Craft, craft_count> ladder{Craft::fire,  Craft::building, Craft::farming,`

## Line 48

````cpp
/// Pieces of material a creature carries at most on foot, of both kinds together; with a
````

Before: `inline constexpr int carry_limit = 2;`

## Line 49

````cpp
/// cart it carries WorldSettings::cart_load.
````

Before: `inline constexpr int carry_limit = 2;`

## Line 51

````cpp
/// Huts a camp has room for.
````

Before: `inline constexpr std::size_t hut_limit = 3;`

## Line 54

````cpp
/// A camp's field: a round plot of WorldSettings::field_radius where sown seeds ripen.
````

Before: `struct Field {`

## Line 56

````cpp
/// Its center in world coordinates.
````

Before: `kinetra::Vec2 center;`

## Line 58

````cpp
/// Seeds sown and not ripe yet.
````

Before: `int seeds{};`

## Line 60

````cpp
/// Seconds until the next seed ripens into a piece of food, while seeds wait.
````

Before: `float ripe_due{};`

## Line 64

````cpp
/// A camp's kiln: it makes metal while the camp's fire burns and it has stone and wood.
````

Before: `struct Kiln {`

## Line 66

````cpp
/// Its center in world coordinates.
````

Before: `kinetra::Vec2 center;`

## Line 68

````cpp
/// Seconds of work until its next piece of metal.
````

Before: `float smelt_due{};`

## Line 70

````cpp
/// Whether it worked in the last tick, and so smokes: no food grows within
````

Before: `bool working{};`

## Line 71

````cpp
/// WorldSettings::smoke_reach of it.
````

Before: `bool working{};`

## Line 75

````cpp
/// A finite stone vein opened by a camp. Its workers carry the output by hand or cart.
````

Before: `struct Mine {`

## Line 77

````cpp
/// The entrance in world coordinates.
````

Before: `kinetra::Vec2 center;`

## Line 79

````cpp
/// Unmined pieces of stone.
````

Before: `int remaining{};`

## Line 81

````cpp
/// Simulated time in seconds when another piece can be mined.
````

Before: `double ready_at{};`

## Line 85

````cpp
/// A camp: the place the grazers of one tribe carry material to. Its pile and its hearth lie
````

Before: `struct Camp {`

## Line 86

````cpp
/// within WorldSettings::camp_radius of its center.
````

Before: `struct Camp {`

## Line 88

````cpp
/// Its center in world coordinates.
````

Before: `kinetra::Vec2 center;`

## Line 91

````cpp
/// Pieces carried in and not used yet, indexed by Material.
````

Before: `std::array<int, material_kinds> stock{};`

## Line 93

````cpp
/// Whether its ring of stones is laid, and whether a fire burns in it.
````

Before: `bool hearth{}, fire{};`

## Line 95

````cpp
/// Seconds until a burning fire takes its next piece of wood from the stock.
````

Before: `float burn_left{};`

## Line 97

````cpp
/// The crafts that made something here, a bit per Craft: what a grazer of the tribe
````

Before: `std::uint8_t shows{};`

## Line 98

````cpp
/// learns in the light of this camp's fire, besides fire.
````

Before: `std::uint8_t shows{};`

## Line 100

````cpp
/// The centers of its huts: the first `hut_count` of `huts`.
````

Before: `std::array<kinetra::Vec2, hut_limit> huts{};`

## Line 103

````cpp
/// Its field, once one is laid out.
````

Before: `std::optional<Field> field;`

## Line 105

````cpp
/// Carts that wait here for a grazer to take one.
````

Before: `int carts{};`

## Line 107

````cpp
/// Its kiln, once one is built, and the pieces of metal it made that are not used yet.
````

Before: `std::optional<Kiln> kiln;`

## Line 110

````cpp
/// Whether an engine stands by its field; seconds until its next sowing, and its sowings
````

Before: `bool engine{};`

## Line 111

````cpp
/// since it last wore out a piece of metal.
````

Before: `bool engine{};`

## Line 115

````cpp
/// The camp's mine, once opened.
````

Before: `std::optional<Mine> mine;`

## Line 119

````cpp
/// What a chronicle keeps of a settling world.
````

Before: `enum class EventKind : std::uint8_t {`

## Line 121

````cpp
/// A tribe founded a camp.
````

Before: `camp_founded,`

## Line 123

````cpp
/// A creature found Event::craft by trying.
````

Before: `craft_found,`

## Line 125

````cpp
/// A fire was lit, and a fire went out for want of wood.
````

Before: `fire_lit,`

## Line 128

````cpp
/// A hut was raised (Event::craft is building), a field laid out (farming), a kiln built
````

Before: `built,`

## Line 129

````cpp
/// (smelting) or an engine made (engine).
````

Before: `built,`

## Line 131

````cpp
/// A camp was left: the last grazer of its tribe died.
````

Before: `camp_left,`

## Line 133

````cpp
/// Night fell (NightSettings) on a tribe with a fire burning at one of its camps, or on
````

Before: `night_lit,`

## Line 134

````cpp
/// one without: then nothing keeps the night's hunters off but a hut.
````

Before: `night_lit,`

## Line 137

````cpp
/// A hunter caught the last grazer of a tribe by night.
````

Before: `died_in_night,`

## Line 141

````cpp
/// One line of the chronicle: what happened, at which tick, to which tribe, and for
````

Before: `struct Event {`

## Line 142

````cpp
/// craft_found and built with which craft.
````

Before: `struct Event {`

## Line 150

````cpp
/// How the chronicle says that a camp built something with `craft` (EventKind::built): the
````

Before: `struct BuiltWords {`

## Line 151

````cpp
/// verb, the thing and its article, as "raised", "hut" and "a". Every craft has its own words,
````

Before: `struct BuiltWords {`

## Line 152

````cpp
/// so a craft is never told as another (#1007): fire is "lit a fire", the wheel "made a cart".
````

Before: `struct BuiltWords {`

## Line 158

````cpp
// namespace evo
````
