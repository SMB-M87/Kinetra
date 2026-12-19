# Comments of labs/evo/include/evo/world.h

Raw material, not published: the comments removed from `labs/evo/include/evo/world.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 29

````cpp
/// Terrain for a new world, from enclosed habitats to a procedurally generated open world.
````

Before: `enum class Habitat { meadow, maze, rift, open };`

## Line 31

````cpp
/// Every habitat, in the order of the enumeration.
````

Before: `inline constexpr std::array<Habitat, 4> habitats{Habitat::meadow, Habitat::maze, Habitat::rift,`

## Line 35

````cpp
/// The name of `habitat` as the program's arguments and the lab's files spell it: `meadow`,
````

Before: `std::string_view habitat_name(Habitat habitat);`

## Line 36

````cpp
/// `maze`, `rift` or `open`. Throws std::invalid_argument for a value outside the enumeration.
````

Before: `std::string_view habitat_name(Habitat habitat);`

## Line 38

````cpp
/// The habitat that `name` spells, or nothing for any other word.
````

Before: `std::optional<Habitat> habitat_named(std::string_view name);`

## Line 41

````cpp
/// How a creature carries out its two movement outputs (#652, `--movement`), which keep one
````

Before: `enum class Movement : std::uint8_t { glide, body };`

## Line 42

````cpp
/// meaning under both: an acceleration in its own frame, forward and to the left, as shares of
````

Before: `enum class Movement : std::uint8_t { glide, body };`

## Line 43

````cpp
/// the largest its body has.
````

Before: `enum class Movement : std::uint8_t { glide, body };`

## Line 44

````cpp
/// - `glide`: it pushes in its own frame up to a hard top speed and faces where it travels.
````

Before: `enum class Movement : std::uint8_t { glide, body };`

## Line 45

````cpp
/// - `body`: it thrusts along a heading of its own against drag, stronger sideways than
````

Before: `enum class Movement : std::uint8_t { glide, body };`

## Line 46

````cpp
///   forward, and turns that heading within a turn rate (kinetra::step_heading_body, with the
````

Before: `enum class Movement : std::uint8_t { glide, body };`

## Line 47

````cpp
///   limits of its BodyScale); it coasts, slips and carves.
````

Before: `enum class Movement : std::uint8_t { glide, body };`

## Line 50

````cpp
/// The movement of a world that the program or the launcher founds, unless `--movement` says
````

Before: `inline constexpr Movement default_movement = Movement::body;`

## Line 51

````cpp
/// otherwise: `body` from v0.3.0 (#644, B3; #713). WorldSettings itself keeps `glide`, so a
````

Before: `inline constexpr Movement default_movement = Movement::body;`

## Line 52

````cpp
/// school's classes, its exams and a stored world of gliders move as they did.
````

Before: `inline constexpr Movement default_movement = Movement::body;`

## Line 55

````cpp
/// The name of `movement` as the program's arguments spell it: `glide` or `body`.
````

Before: `std::string_view movement_name(Movement movement);`

## Line 57

````cpp
/// The movement that `name` spells, or nothing for any other word.
````

Before: `std::optional<Movement> movement_named(std::string_view name);`

## Line 60

````cpp
/// Separate approaches that must strike the rift gate before it opens.
````

Before: `inline constexpr int rift_hits_to_open = 12;`

## Line 63

````cpp
/// Learning rate for the experience preset in the standalone app and launcher.
````

Before: `inline constexpr float experience_learning_rate = 0.1f;`

## Line 66

````cpp
/// What a mind is rewarded for when WorldSettings::reward_rate is above zero (#651 step 3): a
````

Before: `namespace rewards {`

## Line 67

````cpp
/// piece of food eaten (for a hunter a grazer caught) and a child born, each once, and the
````

Before: `namespace rewards {`

## Line 68

````cpp
/// warmth of a burning fire's light, per second spent in it. Bonds wait for #638.
````

Before: `namespace rewards {`

## Line 71

````cpp
// namespace rewards
````

Before: `enum class Role : std::uint8_t { grazer, hunter };`

## Line 73

````cpp
/// How a creature feeds, which its children inherit: a grazer eats the food that grows, a
````

Before: `enum class Role : std::uint8_t { grazer, hunter };`

## Line 74

````cpp
/// hunter catches grazers. Both have the same body and the same brain layout; a hunter's
````

Before: `enum class Role : std::uint8_t { grazer, hunter };`

## Line 75

````cpp
/// attractor is the nearest grazer it smells, and every creature senses hunters apart from
````

Before: `enum class Role : std::uint8_t { grazer, hunter };`

## Line 76

````cpp
/// other bodies (evo::senses::hunters).
````

Before: `enum class Role : std::uint8_t { grazer, hunter };`

## Line 79

````cpp
/// The level of the food web that a creature of `role` feeds at, as the ledger of `flow` splits
````

Before: `constexpr Level level_of(Role role) {`

## Line 80

````cpp
/// the creatures' books (#653).
````

Before: `constexpr Level level_of(Role role) {`

## Line 85

````cpp
/// What a line of descent lacks, inherited like its tribe and its role: a control for
````

Before: `enum class Handicap : std::uint8_t { none, deaf, mute };`

## Line 86

````cpp
/// measuring what calls are worth. A deaf creature hears no call: its three hearing senses
````

Before: `enum class Handicap : std::uint8_t { none, deaf, mute };`

## Line 87

````cpp
/// stay zero. A mute one never calls: its Action::call is zero, so it pays nothing for it.
````

Before: `enum class Handicap : std::uint8_t { none, deaf, mute };`

## Line 88

````cpp
/// Both keep the brain layout of every other creature.
````

Before: `enum class Handicap : std::uint8_t { none, deaf, mute };`

## Line 91

````cpp
/// The rules of a meadow, in world units, seconds and units of energy; one piece of food is
````

Before: `struct NightSettings {`

## Line 92

````cpp
/// `food_energy`. Defaults are the lab's own game.
````

Before: `struct NightSettings {`

## Line 93

````cpp
/// Night and day (#1048): a world turns day into night and back on a clock of whole ticks from
````

Before: `struct NightSettings {`

## Line 94

````cpp
/// tick 0, `day_seconds` of light and then `night_seconds` of night. At each nightfall a pack of
````

Before: `struct NightSettings {`

## Line 95

````cpp
/// hunters walks in: `pack` when above zero, else one draw of `pack_share` for each grazer then
````

Before: `struct NightSettings {`

## Line 96

````cpp
/// living, at least one and at most `pack_limit`, so a larger family draws a larger pack. They
````

Before: `struct NightSettings {`

## Line 97

````cpp
/// are mutated copies of the hunter stored with the release's open world
````

Before: `struct NightSettings {`

## Line 98

````cpp
/// (evo::stored_open_world_hunter()), each at a free point within `edge` of the world's edge;
````

Before: `struct NightSettings {`

## Line 99

````cpp
/// by night a hunter neither pays energy nor has children, and at dawn every hunter leaves
````

Before: `struct NightSettings {`

## Line 100

````cpp
/// (Cause::left). Off by default; a world of one line has it (evo::found_one_line()). It needs
````

Before: `struct NightSettings {`

## Line 101

````cpp
/// no hunters of the world's own (no `hunters`, no `hunter_rescue_below`) and food in pieces,
````

Before: `struct NightSettings {`

## Line 102

````cpp
/// since a hunter that leaves takes its energy out of a world of `flow`'s ledger.
````

Before: `struct NightSettings {`

## Line 110

````cpp
/// Whether the light of a burning fire and a hut keep the night's hunters off, as they
````

Before: `bool shelter{true};`

## Line 111

````cpp
/// keep off every hunter. Off only to measure a line without that shelter
````

Before: `bool shelter{true};`

## Line 112

````cpp
/// (`kinetra_evo --night unsheltered`): then a hunter smells and catches a grazer anywhere.
````

Before: `bool shelter{true};`

## Line 117

````cpp
/// Half the starting meadow's width and height; its center is the origin.
````

Before: `kinetra::Vec2 half_extents{32, 20};`

## Line 119

````cpp
/// Seconds per tick, and ticks between two decisions of a creature: it holds an action
````

Before: `float tick_seconds{1.f / 60};`

## Line 120

````cpp
/// for that long, as its teachers were watched over that long.
````

Before: `float tick_seconds{1.f / 60};`

## Line 124

````cpp
/// Body radius, top speed and largest acceleration of every creature.
````

Before: `float creature_radius{0.5f}, max_speed{4}, max_acceleration{12};`

## Line 126

````cpp
/// Under Movement::body, for the round body of size 1 (BodyScale scales them): the time,
````

Before: `float turn_time{0.1f}, turn_rate{6};`

## Line 127

````cpp
/// in seconds, in which its turn follows the asked one, and its largest turn at rest, in
````

Before: `float turn_time{0.1f}, turn_rate{6};`

## Line 128

````cpp
/// radians per second. Its largest turn halves at its top speed.
````

Before: `float turn_time{0.1f}, turn_rate{6};`

## Line 130

````cpp
/// Reach of the neighbor and obstacle senses, and of hearing, in body radii.
````

Before: `SenseRange sense{};`

## Line 132

````cpp
/// A creature smells food, as its attractor, up to this many sense ranges away.
````

Before: `float smell_ranges{3};`

## Line 135

````cpp
/// Terrain used for movement, sensing and placement from the first tick.
````

Before: `Habitat habitat{Habitat::meadow};`

## Line 137

````cpp
/// Round rocks placed at random in the meadow, and the range their radius is drawn from.
````

Before: `int rocks{7};`

## Line 138

````cpp
/// They keep a creature's width from each other and from the walls; a rock that finds no
````

Before: `int rocks{7};`

## Line 139

````cpp
/// such place in 64 draws is left out.
````

Before: `int rocks{7};`

## Line 143

````cpp
/// Food grows at `food_per_second` pieces, at random free points, up to `food_limit`
````

Before: `float food_per_second{14};`

## Line 144

````cpp
/// pieces; the meadow starts with `food_at_start`. A piece has radius `food_radius`.
````

Before: `float food_per_second{14};`

## Line 148

````cpp
/// Food in patches. Zero lets food grow at any free point. Otherwise it grows only inside
````

Before: `int food_patches{0};`

## Line 149

````cpp
/// this many round patches of `patch_radius`, a piece for each patch in turn, at the same
````

Before: `int food_patches{0};`

## Line 150

````cpp
/// `food_per_second` and up to the same `food_limit` for the whole world. A patch that has
````

Before: `int food_patches{0};`

## Line 151

````cpp
/// grown `patch_pieces` pieces wilts: it grows nothing more where it stood, the pieces it
````

Before: `int food_patches{0};`

## Line 152

````cpp
/// left stay until they are eaten, and it sprouts again at a random free point, clear of
````

Before: `int food_patches{0};`

## Line 153

````cpp
/// rocks and walls. The food at the start is grown the same way.
````

Before: `int food_patches{0};`

## Line 157

````cpp
/// The hand of someone who watches (World::scatter_food): one scatter is this many pieces
````

Before: `int hand_pieces{12};`

## Line 158

````cpp
/// of food, within `hand_radius` of the point.
````

Before: `int hand_pieces{12};`

## Line 161

````cpp
/// Pieces of stone the hand gives a camp (World::give_stone): four, a kiln's
````

Before: `int hand_stones{4};`

## Line 162

````cpp
/// `kiln_stone`, the largest single need, or a hearth and change.
````

Before: `int hand_stones{4};`

## Line 164

````cpp
/// A drought the hand starts (World::start_drought): for `drought_seconds`, above zero, the wild
````

Before: `float drought_seconds{60};`

## Line 165

````cpp
/// growth runs at `drought_factor` of its rate, the world over; a field's seeds ripen as
````

Before: `float drought_seconds{60};`

## Line 166

````cpp
/// before. The issue's "half the rate for a minute" (#694).
````

Before: `float drought_seconds{60};`

## Line 169

````cpp
/// Hunters the hand releases (World::release_hunters): a pack of three, mutated copies of
````

Before: `int hand_hunters{3};`

## Line 170

````cpp
/// the hunter founder the program gives the hand, within `hand_radius` of the point.
````

Before: `int hand_hunters{3};`

## Line 173

````cpp
/// Grazers and hunters at the start, each made in turn from the founders of its role
````

Before: `int founders{48}, hunters{0};`

## Line 174

````cpp
/// given to the World: mutated copies, or exact ones with `mutate_founders` off, as for a
````

Before: `int founders{48}, hunters{0};`

## Line 175

````cpp
/// stored generation that is looked at again. A rescued founder is always a mutated copy.
````

Before: `int founders{48}, hunters{0};`

## Line 178

````cpp
/// Night and day, with the hunters that come by night (#1048).
````

Before: `NightSettings night{};`

## Line 180

````cpp
/// A creature starts with `birth_energy`, which its parent pays, and has a child as soon
````

Before: `float birth_energy{2}, breed_energy{4}, energy_limit{5};`

## Line 181

````cpp
/// as it holds `breed_energy`. It stores at most `energy_limit` and eats nothing beyond.
````

Before: `float birth_energy{2}, breed_energy{4}, energy_limit{5};`

## Line 183

````cpp
/// Energy a creature uses per second: always, on top of it at top speed (the cost grows
````

Before: `float rest_cost{0.06f}, speed_cost{0.1f}, call_cost{0.03f};`

## Line 184

````cpp
/// with the square of the speed), and while it calls at full loudness (in proportion).
````

Before: `float rest_cost{0.06f}, speed_cost{0.1f}, call_cost{0.03f};`

## Line 186

````cpp
/// Energy a hunter gains for a grazer it catches; the grazer dies. Little of what the
````

Before: `float prey_energy{0.6f};`

## Line 187

````cpp
/// grazer ate reaches its hunter: at 0.6, hunters and grazers lived side by side for
````

Before: `float prey_energy{0.6f};`

## Line 188

````cpp
/// twenty minutes on seeds 1 to 3, where at 2 the hunters ate the meadow empty.
````

Before: `float prey_energy{0.6f};`

## Line 190

````cpp
/// Seconds after which a creature dies of age.
````

Before: `float lifespan{90};`

## Line 192

````cpp
/// Whether creatures have bodies (#626): after the moves of a tick, two that overlap are
````

Before: `bool bodies{true};`

## Line 193

````cpp
/// pushed apart as Kinetra's controlled bodies are, without bounce or friction, so they
````

Before: `bool bodies{true};`

## Line 194

````cpp
/// slide past each other and a crowd spreads out. Off, they pass through each other.
````

Before: `bool bodies{true};`

## Line 196

````cpp
/// No child is born while this many creatures live.
````

Before: `int population_limit{320};`

## Line 198

````cpp
/// Below this many grazers, a mutated grazer founder walks in every `rescue_seconds`, so a
````

Before: `int rescue_below{6}, hunter_rescue_below{2};`

## Line 199

````cpp
/// meadow never stays empty; below `hunter_rescue_below` hunters, a hunter founder does,
````

Before: `int rescue_below{6}, hunter_rescue_below{2};`

## Line 200

````cpp
/// when the World has one. Zero switches rescue off.
````

Before: `int rescue_below{6}, hunter_rescue_below{2};`

## Line 204

````cpp
/// Per gene of a child: the chance it changes and the standard deviation of the change.
````

Before: `float mutation_chance{0.08f}, mutation_strength{0.12f};`

## Line 206

````cpp
/// The kind of every brain in the world (#651, `--brain-kind`). A founder of a reflex
````

Before: `BrainKind brain_kind{BrainKind::reflex};`

## Line 207

````cpp
/// brain in a world of minds becomes the mind that decides as it does (Brain::as()).
````

Before: `BrainKind brain_kind{BrainKind::reflex};`

## Line 209

````cpp
/// How every creature moves (#652, `--movement`); glide is the rule of every world before
````

Before: `Movement movement{Movement::glide};`

## Line 210

````cpp
/// and of the school. A founded world takes default_movement instead.
````

Before: `Movement movement{Movement::glide};`

## Line 212

````cpp
/// Where food comes from (#653, `--ecology`): pieces that appear, or the fruit of plants
````

Before: `Ecology ecology{Ecology::pieces};`

## Line 213

````cpp
/// that a star lights, under the rules of `flow`. A world of `flow` needs a whole number of
````

Before: `Ecology ecology{Ecology::pieces};`

## Line 214

````cpp
/// ticks to the second (evo::ticks_per_second()) and refuses patches, settling and the open
````

Before: `Ecology ecology{Ecology::pieces};`

## Line 215

````cpp
/// habitat, which plants do not reach yet.
````

Before: `Ecology ecology{Ecology::pieces};`

## Line 218

````cpp
/// Learning within a lifetime: at each decision a creature takes a step of gradient
````

Before: `float imitation_rate{0};`

## Line 219

````cpp
/// descent of this rate (Brain::learn) toward what its most energetic neighbor of the
````

Before: `float imitation_rate{0};`

## Line 220

````cpp
/// same role within sight sensed and did, if that neighbor holds more energy than it.
````

Before: `float imitation_rate{0};`

## Line 221

````cpp
/// What it learns is not inherited. Zero switches imitation off.
````

Before: `float imitation_rate{0};`

## Line 223

````cpp
/// Step toward an exploratory move after finding food or catching prey. Zero disables
````

Before: `float experience_rate{0};`

## Line 224

````cpp
/// exploration and reinforcement. Applies to the creature's learned brain only.
````

Before: `float experience_rate{0};`

## Line 226

````cpp
/// Reward learning within a lifetime in a world of minds (#651 step 3, `--reward`): the
````

Before: `float reward_rate{0};`

## Line 227

````cpp
/// rate of Brain::reinforce() at each decision, from what the creature was rewarded for
````

Before: `float reward_rate{0};`

## Line 228

````cpp
/// since its last one (evo::rewards). It changes the output weights of the learned brain
````

Before: `float reward_rate{0};`

## Line 229

````cpp
/// only, so it is not inherited. Zero switches it off, and the world is then exactly the
````

Before: `float reward_rate{0};`

## Line 230

````cpp
/// world without it; above zero it needs a world of minds.
````

Before: `float reward_rate{0};`

## Line 232

````cpp
/// Enables material gathering, wedge crafting and placement in the rift habitat.
````

Before: `bool tools{};`

## Line 235

````cpp
/// Settling (evo/settling.h): wood and stone appear, well-fed grazers carry them to a camp
````

Before: `bool settling{};`

## Line 236

````cpp
/// of their tribe, and a creature that knows fire lays a hearth there and lights one.
````

Before: `bool settling{};`

## Line 238

````cpp
/// Loose pieces appear at this rate at random free points, two of wood and then one of
````

Before: `float material_per_second{1.5f};`

## Line 239

````cpp
/// stone in turn. A piece whose kind already lies loose `material_limit` times is left out.
````

Before: `float material_per_second{1.5f};`

## Line 242

````cpp
/// A creature delivers within `camp_radius` of the center of the nearest camp of its
````

Before: `float camp_radius{2}, camp_spacing{16};`

## Line 243

````cpp
/// tribe. Camps keep `camp_spacing` between their centers: a grazer with full hands and no
````

Before: `float camp_radius{2}, camp_spacing{16};`

## Line 244

````cpp
/// camp of its tribe that near founds one where it stands, if one fits there. A camp takes
````

Before: `float camp_radius{2}, camp_spacing{16};`

## Line 245

````cpp
/// wood until its pile holds `pile_limit` pieces.
````

Before: `float camp_radius{2}, camp_spacing{16};`

## Line 248

````cpp
/// A fire takes `hearth_stones` stones once, for its hearth, and `fire_wood` pieces of
````

Before: `int hearth_stones{3}, fire_wood{3};`

## Line 249

````cpp
/// wood to light; a burning fire takes one piece every `fire_wood_seconds` and goes out
````

Before: `int hearth_stones{3}, fire_wood{3};`

## Line 250

````cpp
/// when the pile is empty. Its light reaches `fire_glow` from the camp's center: there no
````

Before: `int hearth_stones{3}, fire_wood{3};`

## Line 251

````cpp
/// hunter smells or catches a grazer, and a creature pays `fire_rest_share` of `rest_cost`.
````

Before: `int hearth_stones{3}, fire_wood{3};`

## Line 254

````cpp
/// A delivery by a creature that does not know fire, to a camp without a fire that holds
````

Before: `float discovery_chance{0.05f};`

## Line 255

````cpp
/// what one takes, is a try: it uses the wood of a lighting and catches with this chance.
````

Before: `float discovery_chance{0.05f};`

## Line 256

````cpp
/// A try that catches teaches the creature fire. The later crafts are tried the same way.
````

Before: `float discovery_chance{0.05f};`

## Line 258

````cpp
/// How many crafts of the ladder (evo/settling.h) can be found, from fire up: 1 is fire
````

Before: `int crafts{static_cast<int>(craft_count)};`

## Line 259

````cpp
/// alone. A camp makes what the later crafts make only while its fire burns, and from the
````

Before: `int crafts{static_cast<int>(craft_count)};`

## Line 260

````cpp
/// wood beyond half of `pile_limit`, which stays for the fire. A hut and a field stand
````

Before: `int crafts{static_cast<int>(craft_count)};`

## Line 261

````cpp
/// `site_distance` from the camp's center, in one of six directions that is clear of
````

Before: `int crafts{static_cast<int>(craft_count)};`

## Line 262

````cpp
/// rocks and walls. A try at one of them catches with `craft_chance`: such tries are
````

Before: `int crafts{static_cast<int>(craft_count)};`

## Line 263

````cpp
/// rarer than tries at fire, since each waits for a pile beyond half full.
````

Before: `int crafts{static_cast<int>(craft_count)};`

## Line 266

````cpp
/// Building: a hut takes `hut_wood` wood and `hut_stone` stone. Within `hut_shelter` of a
````

Before: `int hut_wood{4}, hut_stone{2};`

## Line 267

````cpp
/// hut no hunter smells or catches a grazer, whether a fire burns or not.
````

Before: `int hut_wood{4}, hut_stone{2};`

## Line 270

````cpp
/// Farming: a field takes `field_wood` wood and is a round plot of `field_radius`. A fed
````

Before: `int field_wood{4};`

## Line 271

````cpp
/// grazer that knows farming sows there: it pays `sow_cost` energy for `sow_seeds` seeds,
````

Before: `int field_wood{4};`

## Line 272

````cpp
/// while the field then holds `field_seeds` at most. A seed ripens every `ripen_seconds`
````

Before: `int field_wood{4};`

## Line 273

````cpp
/// into a piece of food on the field, while fewer than `field_pieces` lie there.
````

Before: `int field_wood{4};`

## Line 278

````cpp
/// The wheel: a cart takes `cart_wood` wood, and a camp makes one while its tribe has
````

Before: `int cart_wood{4}, cart_limit{2}, cart_load{6};`

## Line 279

````cpp
/// fewer than `cart_limit` for each of its camps, waiting or out. A grazer that knows the
````

Before: `int cart_wood{4}, cart_limit{2}, cart_load{6};`

## Line 280

````cpp
/// wheel takes one out at its camp when a piece its tribe wants lies within smell's reach.
````

Before: `int cart_wood{4}, cart_limit{2}, cart_load{6};`

## Line 281

````cpp
/// With the cart it goes for pieces that far off, where on foot it fetches what it sees,
````

Before: `int cart_wood{4}, cart_limit{2}, cart_load{6};`

## Line 282

````cpp
/// and carries `cart_load` of them. It leaves the cart at its camp when nothing is left to
````

Before: `int cart_wood{4}, cart_limit{2}, cart_load{6};`

## Line 283

````cpp
/// fetch. A cart whose puller dies falls apart into its wood.
````

Before: `int cart_wood{4}, cart_limit{2}, cart_load{6};`

## Line 285

````cpp
/// Smelting: a kiln takes `kiln_wood` wood and `kiln_stone` stone and stands on a site of
````

Before: `int kiln_wood{2}, kiln_stone{4}, metal_limit{4}, smelt_stones{2};`

## Line 286

````cpp
/// the camp, one per camp. While the camp's fire burns it makes a piece of metal every
````

Before: `int kiln_wood{2}, kiln_stone{4}, metal_limit{4}, smelt_stones{2};`

## Line 287

````cpp
/// `smelt_seconds` from one stone and one piece of wood beyond the fire's reserve, until
````

Before: `int kiln_wood{2}, kiln_stone{4}, metal_limit{4}, smelt_stones{2};`

## Line 288

````cpp
/// the camp holds `metal_limit` pieces; a camp with a kiln keeps `smelt_stones` stones for
````

Before: `int kiln_wood{2}, kiln_stone{4}, metal_limit{4}, smelt_stones{2};`

## Line 289

````cpp
/// it. A kiln that works smokes: within `smoke_reach` of it no food grows, except on a field.
````

Before: `int kiln_wood{2}, kiln_stone{4}, metal_limit{4}, smelt_stones{2};`

## Line 292

````cpp
/// The engine: it takes `engine_metal` metal and `engine_wood` wood and stands by the
````

Before: `int engine_metal{2}, engine_wood{2}, engine_wear{4};`

## Line 293

````cpp
/// camp's field, one per camp. It runs while the fire burns and the camp holds metal:
````

Before: `int engine_metal{2}, engine_wood{2}, engine_wear{4};`

## Line 294

````cpp
/// then it sows the field without a grazer, `sow_seeds` seeds every `engine_seconds`
````

Before: `int engine_metal{2}, engine_wood{2}, engine_wear{4};`

## Line 295

````cpp
/// while the field has room, and a seed ripens in `engine_ripen` of `ripen_seconds`.
````

Before: `int engine_metal{2}, engine_wood{2}, engine_wear{4};`

## Line 296

````cpp
/// Every `engine_wear` of its sowings wear out a piece of metal.
````

Before: `int engine_metal{2}, engine_wood{2}, engine_wear{4};`

## Line 299

````cpp
/// How much a grazer of a settling world works is a trait of its line, its diligence,
````

Before: `float diligence{0.675f}, diligence_drift{0.05f};`

## Line 300

````cpp
/// from 0 to 1: it works while it holds at least `breed_energy * (1 - diligence)`, so
````

Before: `float diligence{0.675f}, diligence_drift{0.05f};`

## Line 301

````cpp
/// at 0 it never works and at 1 it works however hungry. A founder has `diligence`; the
````

Before: `float diligence{0.675f}, diligence_drift{0.05f};`

## Line 302

````cpp
/// default is the 1.3 units of energy every grazer worked from before lines differed. A
````

Before: `float diligence{0.675f}, diligence_drift{0.05f};`

## Line 303

````cpp
/// child has its parent's, changed by a normal step with a standard deviation of
````

Before: `float diligence{0.675f}, diligence_drift{0.05f};`

## Line 304

````cpp
/// `diligence_drift` and kept within [0, 1]. With a drift of zero no line ever differs.
````

Before: `float diligence{0.675f}, diligence_drift{0.05f};`

## Line 306

````cpp
/// How far a child's hue and pattern stray from its parent's (evo::drifted): the standard
````

Before: `float body_drift{0};`

## Line 307

````cpp
/// deviation of each step, times the child's mutation strength factor. Zero, the default, keeps
````

Before: `float body_drift{0};`

## Line 308

````cpp
/// every body as its founder's. No rule reads hue or pattern, so their drift is neutral: what a
````

Before: `float body_drift{0};`

## Line 309

````cpp
/// viewer sees of a line.
````

Before: `float body_drift{0};`

## Line 311

````cpp
/// How far a child's boldness, curiosity and sociability stray from its parent's
````

Before: `float temperament_drift{0};`

## Line 312

````cpp
/// (evo::drifted), the standard deviation of each step times the child's mutation strength
````

Before: `float temperament_drift{0};`

## Line 313

````cpp
/// factor, from the same stream as its body's and drawn after them. Zero, the default, keeps
````

Before: `float temperament_drift{0};`

## Line 314

````cpp
/// every temperament as its founder's.
````

Before: `float temperament_drift{0};`

## Line 316

````cpp
/// How fast a line's mutation factors change at birth (evo::adapted, `--evolve-mutation`):
````

Before: `float mutation_adaptation{0};`

## Line 317

````cpp
/// the standard deviation of the log-normal step of each, drawn from the stream of its
````

Before: `float mutation_adaptation{0};`

## Line 318

````cpp
/// body and temperament, before them, so that a child's brain, body and temperament all
````

Before: `float mutation_adaptation{0};`

## Line 319

````cpp
/// change by its own factors. Zero, the default, keeps every line's factors at its
````

Before: `float mutation_adaptation{0};`

## Line 320

````cpp
/// founder's, so that its brain mutates with mutation_chance and mutation_strength.
````

Before: `float mutation_adaptation{0};`

## Line 324

````cpp
/// Throws std::invalid_argument unless the settings describe a meadow that can run: finite
````

Before: `void validate(const WorldSettings &settings);`

## Line 325

````cpp
/// values, positive sizes, times, speeds and energies, counts of zero or more, at least one
````

Before: `void validate(const WorldSettings &settings);`

## Line 326

````cpp
/// decision tick, a meadow larger than its largest rock and chances within [0, 1]. A maze
````

Before: `void validate(const WorldSettings &settings);`

## Line 327

````cpp
/// also needs room for its creatures and food in every passage. Patches need a radius larger
````

Before: `void validate(const WorldSettings &settings);`

## Line 328

````cpp
/// than a piece of food, at least one piece each, and room: a diameter below the meadow's
````

Before: `void validate(const WorldSettings &settings);`

## Line 329

````cpp
/// smaller half extent, and in a maze a patch that fits its narrowest lane. Settling needs
````

Before: `void validate(const WorldSettings &settings);`

## Line 330

````cpp
/// positive sizes and times, counts of one or more, a light that reaches past the camp, camps
````

Before: `void validate(const WorldSettings &settings);`

## Line 331

````cpp
/// spaced at least two lights apart, shares and chances within [0, 1], no `tools`, a ladder of
````

Before: `void validate(const WorldSettings &settings);`

## Line 332

````cpp
/// one craft or more, huts and a field that lie in the camp's light, a cart that carries no
````

Before: `void validate(const WorldSettings &settings);`

## Line 333

````cpp
/// less than a creature on foot, a diligence within [0, 1] and a drift that is not negative.
````

Before: `void validate(const WorldSettings &settings);`

## Line 334

````cpp
/// Any world needs a body drift that is finite and not negative. A world of `flow` needs a
````

Before: `void validate(const WorldSettings &settings);`

## Line 335

````cpp
/// whole number of ticks to the second, positive sizes, times, temperatures and capacities, a
````

Before: `void validate(const WorldSettings &settings);`

## Line 336

````cpp
/// cell wider than a piece of food and plants that hold one, rates whose second leaves plants
````

Before: `void validate(const WorldSettings &settings);`

## Line 337

````cpp
/// and litter, grains per unit that divide evo::quanta_per_unit, food energy of whole quanta
````

Before: `void validate(const WorldSettings &settings);`

## Line 338

````cpp
/// and a spread share within [0, 1]; it refuses patches, settling and the open habitat.
````

Before: `void validate(const WorldSettings &settings);`

## Line 341

````cpp
/// The ticks of a simulated second when `1 / tick_seconds` is a whole number n, in float:
````

Before: `int ticks_per_second(const WorldSettings &settings);`

## Line 342

````cpp
/// when `tick_seconds` is exactly `1.f / n` for one of the two whole numbers around
````

Before: `int ticks_per_second(const WorldSettings &settings);`

## Line 343

````cpp
/// `1 / tick_seconds`; zero otherwise. A world of `flow` updates its plants in that many slices, one a tick.
````

Before: `int ticks_per_second(const WorldSettings &settings);`

## Line 346

````cpp
/// `settings` with the lab's patch regime, where a call could carry news: three patches, a
````

Before: `WorldSettings with_patches(WorldSettings settings);`

## Line 347

````cpp
/// sense of smell that reaches as far as sight and no farther, and hearing across most of
````

Before: `WorldSettings with_patches(WorldSettings settings);`

## Line 348

````cpp
/// the default meadow, so a creature that has lost its patch hears others long before it
````

Before: `WorldSettings with_patches(WorldSettings settings);`

## Line 349

````cpp
/// smells food. Everything else stays as given.
````

Before: `WorldSettings with_patches(WorldSettings settings);`

## Line 352

````cpp
/// A brain to start a meadow with, the tribe its descendants belong to, and their role.
````

Before: `struct Founder {`

## Line 355

````cpp
/// A number the caller gives a line of descent, such as the school a founder went to.
````

Before: `std::uint8_t tribe{};`

## Line 358

````cpp
/// What its whole line lacks; none outside an experiment.
````

Before: `Handicap handicap{Handicap::none};`

## Line 360

````cpp
/// The crafts every creature made from it knows from the start, a bit per Craft; none
````

Before: `std::uint8_t know_how{};`

## Line 361

````cpp
/// outside an experiment.
````

Before: `std::uint8_t know_how{};`

## Line 363

````cpp
/// The body every creature made from it is born with.
````

Before: `Body body{};`

## Line 365

````cpp
/// The temperament every creature made from it is born with, but for its diligence,
````

Before: `Temperament temperament{};`

## Line 366

````cpp
/// which a creature takes from WorldSettings::diligence.
````

Before: `Temperament temperament{};`

## Line 368

````cpp
/// The mutation factors every creature made from it is born with.
````

Before: `Mutation mutation{};`

## Line 372

````cpp
/// A place where food grows while WorldSettings::food_patches is above zero.
````

Before: `struct Patch {`

## Line 374

````cpp
/// Its center in world coordinates; food grows within WorldSettings::patch_radius of it.
````

Before: `kinetra::Vec2 center;`

## Line 376

````cpp
/// Pieces it has grown since it sprouted here, below WorldSettings::patch_pieces.
````

Before: `int grown{};`

## Line 380

````cpp
/// One creature. Positions in world units, velocity in units per second.
````

Before: `struct Creature {`

## Line 383

````cpp
/// Unit vector of the way it faces: under Movement::glide where it travels, under
````

Before: `kinetra::Vec2 facing{1, 0};`

## Line 384

````cpp
/// Movement::body its heading, which only its turn changes.
````

Before: `kinetra::Vec2 facing{1, 0};`

## Line 386

````cpp
/// How fast its heading turns, in radians per second, counterclockwise; always zero under
````

Before: `float angular_velocity{};`

## Line 387

````cpp
/// Movement::glide.
````

Before: `float angular_velocity{};`

## Line 389

````cpp
/// What it sensed at its last decision, and what it decided, held until its next one.
````

Before: `Senses felt{};`

## Line 393

````cpp
/// The brain it was born with: what it passes on, mutated, to its children, and what a
````

Before: `Brain brain;`

## Line 394

````cpp
/// stored generation and a creature code keep.
````

Before: `Brain brain;`

## Line 396

````cpp
/// The brain it decides with: its brain as born, shaped by learning during its life.
````

Before: `Brain learned;`

## Line 398

````cpp
/// What its mind holds from one decision to the next; at rest at birth, and untouched in
````

Before: `MindState mind{};`

## Line 399

````cpp
/// a world of reflex brains.
````

Before: `MindState mind{};`

## Line 401

````cpp
/// The objects near it at its last decision, which a mind attends to (evo::objects); empty
````

Before: `Objects seen{};`

## Line 402

````cpp
/// in a world of reflex brains.
````

Before: `Objects seen{};`

## Line 404

````cpp
/// Whether a meal can still reward the current exploratory action.
````

Before: `bool exploring{};`

## Line 406

````cpp
/// Contact with the rift gate, rearmed after moving a body radius away.
````

Before: `bool at_rift_gate{};`

## Line 408

````cpp
/// Tools and their learned use belong to the creature during its lifetime.
````

Before: `Crafting crafting;`

## Line 410

````cpp
/// Pieces of material it carries, indexed by Material; carry_limit at most together, or
````

Before: `std::array<std::uint8_t, material_kinds> carried{};`

## Line 411

````cpp
/// WorldSettings::cart_load with a cart.
````

Before: `std::array<std::uint8_t, material_kinds> carried{};`

## Line 413

````cpp
/// Whether it pulls a cart.
````

Before: `bool cart{};`

## Line 415

````cpp
/// Its genes beside the brain (evo/genes.h): its body, its parent's or its founder's,
````

Before: `Body body;`

## Line 416

````cpp
/// changed at birth by WorldSettings::body_drift; and its temperament, its parent's or its
````

Before: `Body body;`

## Line 417

````cpp
/// founder's, whose boldness, curiosity and sociability change at birth by
````

Before: `Body body;`

## Line 418

````cpp
/// WorldSettings::temperament_drift and whose diligence is how much it works in a settling
````

Before: `Body body;`

## Line 419

````cpp
/// world (WorldSettings::diligence), its parent's changed a little at birth; and its
````

Before: `Body body;`

## Line 420

````cpp
/// mutation factors, its parent's or its founder's, changed at birth by
````

Before: `Body body;`

## Line 421

````cpp
/// WorldSettings::mutation_adaptation, with which its own brain mutated and its body and
````

Before: `Body body;`

## Line 422

````cpp
/// temperament drifted.
````

Before: `Body body;`

## Line 426

````cpp
/// The crafts it knows, a bit per Craft (evo/settling.h).
````

Before: `std::uint8_t know_how{};`

## Line 428

````cpp
/// Its own number, unique in a world, and its parent's; a founder is its own parent.
````

Before: `std::uint32_t id{}, parent{};`

## Line 430

````cpp
/// Births between a founder and this creature; zero for a founder.
````

Before: `std::uint32_t generation{};`

## Line 434

````cpp
/// What its line lacks (Founder::handicap).
````

Before: `Handicap handicap{Handicap::none};`

## Line 436

````cpp
/// Pieces of food it ate, or for a hunter grazers it caught, and children it had.
````

Before: `std::uint32_t eaten{}, children{};`

## Line 438

````cpp
/// Grains of the nutrient its body holds under Ecology::flow (#653), always zero under
````

Before: `std::int32_t grains{};`

## Line 439

````cpp
/// pieces; stored only in a world of flow.
````

Before: `std::int32_t grains{};`

## Line 441

````cpp
/// The caller whose signal supplied the hearing input at the last decision, if any.
````

Before: `std::optional<std::uint32_t> heard_from{};`

## Line 442

````cpp
/// For inspection only. Empty at birth and after restore, until a decision hears a call.
````

Before: `std::optional<std::uint32_t> heard_from{};`

## Line 446

````cpp
/// Why a creature died.
````

Before: `enum class Cause : std::uint8_t { starved, aged, caught, left };`

## Line 447

````cpp
/// Why a creature left the world: it starved, died of age, was caught by a hunter, or, a
````

Before: `enum class Cause : std::uint8_t { starved, aged, caught, left };`

## Line 448

````cpp
/// hunter of the night, left at dawn (NightSettings).
````

Before: `enum class Cause : std::uint8_t { starved, aged, caught, left };`

## Line 451

````cpp
/// Who died in a world's last tick and why, for an observer: what the creature was when it
````

Before: `struct Death {`

## Line 452

````cpp
/// died. Its body, brain and load are gone.
````

Before: `struct Death {`

## Line 460

````cpp
/// The crafts it knew, a bit per Craft.
````

Before: `std::uint8_t know_how{};`

## Line 464

````cpp
/// What happened in a world since it began.
````

Before: `struct Tally {`

## Line 466

````cpp
/// Births, deaths by starving and by age, pieces of food eaten, grazers caught by hunters
````

Before: `std::uint64_t births{}, starved{}, aged{}, eaten{}, caught{}, rescued{};`

## Line 467

````cpp
/// (which die of that), and founders that walked in.
````

Before: `std::uint64_t births{}, starved{}, aged{}, eaten{}, caught{}, rescued{};`

## Line 469

````cpp
/// Loose stones gathered, wedges crafted, placement attempts, and placements that damaged the gate.
````

Before: `std::uint64_t stones_collected{}, wedges_crafted{}, wedges_used{}, useful_wedges{};`

## Line 471

````cpp
/// Settling: loose pieces picked up, pieces delivered to a camp, tries at a craft nobody
````

Before: `std::uint64_t gathered{}, delivered{}, tries{}, found{}, fires_lit{};`

## Line 472

````cpp
/// there knew, tries that found it, and fires lit; huts raised, fields laid out, carts
````

Before: `std::uint64_t gathered{}, delivered{}, tries{}, found{}, fires_lit{};`

## Line 473

````cpp
/// made, sowings by grazers, and seeds that ripened into food.
````

Before: `std::uint64_t gathered{}, delivered{}, tries{}, found{}, fires_lit{};`

## Line 476

````cpp
/// Kilns built, pieces of metal smelted, engines made, sowings by engines, and pieces of
````

Before: `std::uint64_t kilns{}, smelted{}, engines{}, engine_sown{}, smothered{};`

## Line 477

````cpp
/// food that did not grow because their place lay in a kiln's smoke.
````

Before: `std::uint64_t kilns{}, smelted{}, engines{}, engine_sown{}, smothered{};`

## Line 479

````cpp
/// Mines opened and pieces of stone workers extracted.
````

Before: `std::uint64_t mines{}, mined{};`

## Line 481

````cpp
/// Pieces of food a hand scattered (World::scatter_food). Above zero marks a world that
````

Before: `std::uint64_t scattered{};`

## Line 482

````cpp
/// was touched: what is counted in it is no longer the lab's own measurement.
````

Before: `std::uint64_t scattered{};`

## Line 484

````cpp
/// Camp fires lit by the hand. These also count in fires_lit.
````

Before: `std::uint64_t hand_fires{};`

## Line 486

````cpp
/// Pieces of stone the hand gave camps (World::give_stone).
````

Before: `std::uint64_t hand_stones{};`

## Line 488

````cpp
/// Droughts the hand started (World::start_drought).
````

Before: `std::uint64_t droughts{};`

## Line 490

````cpp
/// Hunters the hand released (World::release_hunters).
````

Before: `std::uint64_t hand_hunters{};`

## Line 492

````cpp
/// Nights that fell, and hunters that came at nightfall (NightSettings).
````

Before: `std::uint64_t nights{}, night_hunters{};`

## Line 495

````cpp
/// Whether a hand touched the world with any tool: what is counted in it is then no longer
````

Before: `bool touched() const {`

## Line 496

````cpp
/// the lab's own measurement.
````

Before: `bool touched() const {`

## Line 502

````cpp
/// A meadow: a walled rectangle with rocks, food that grows, and creatures that sense, decide
````

Before: `class World {`

## Line 503

````cpp
/// with their brain, move, eat, breed and die. No fitness is computed anywhere: a creature
````

Before: `class World {`

## Line 504

````cpp
/// that gathers enough energy has a mutated child, and one that runs out, or that a hunter
````

Before: `class World {`

## Line 505

````cpp
/// catches, dies.
````

Before: `class World {`

## Line 506

````cpp
///
````

Before: `class World {`

## Line 507

````cpp
/// Headless and deterministic: the same settings, seed and founders give the same world after
````

Before: `class World {`

## Line 508

````cpp
/// every tick, on every platform (Kinetra's portable math and random draws, and a brain
````

Before: `class World {`

## Line 509

````cpp
/// without C library functions). Creatures have bodies that part after the moves, unless
````

Before: `class World {`

## Line 510

````cpp
/// WorldSettings::bodies is off; rocks and walls stop them. A value type: a copy runs on
````

Before: `class World {`

## Line 511

````cpp
/// independently.
````

Before: `class World {`

## Line 514

````cpp
/// A meadow of `settings` for `seed`, with `settings.founders` grazers and
````

Before: `World(const WorldSettings &settings, std::uint32_t seed, std::span<const Founder> founders);`

## Line 515

````cpp
/// `settings.hunters` hunters, each made in turn from the `founders` of its role, a
````

Before: `World(const WorldSettings &settings, std::uint32_t seed, std::span<const Founder> founders);`

## Line 516

````cpp
/// mutated copy at a random free point, its brain of WorldSettings::brain_kind. Throws
````

Before: `World(const WorldSettings &settings, std::uint32_t seed, std::span<const Founder> founders);`

## Line 517

````cpp
/// std::invalid_argument for invalid settings, for a mind among the founders of a world of
````

Before: `World(const WorldSettings &settings, std::uint32_t seed, std::span<const Founder> founders);`

## Line 518

````cpp
/// reflex brains, and for no grazer founder when the settings ask for grazers or their rescue,
````

Before: `World(const WorldSettings &settings, std::uint32_t seed, std::span<const Founder> founders);`

## Line 519

````cpp
/// or no hunter founder when they ask for hunters.
````

Before: `World(const WorldSettings &settings, std::uint32_t seed, std::span<const Founder> founders);`

## Line 522

````cpp
/// Advances the world by one tick of WorldSettings::tick_seconds.
````

Before: `void tick();`

## Line 525

````cpp
/// The hand of someone who watches: scatters `settings.hand_pieces` pieces of food at
````

Before: `int scatter_food(kinetra::Vec2 center);`

## Line 526

````cpp
/// free points within `settings.hand_radius` of `center`, above `food_limit` too, and
````

Before: `int scatter_food(kinetra::Vec2 center);`

## Line 527

````cpp
/// counts them in tally().scattered. Returns how many it placed: fewer where rocks, walls
````

Before: `int scatter_food(kinetra::Vec2 center);`

## Line 528

````cpp
/// or the bounds leave no room, and none for a point outside a walled world or one that
````

Before: `int scatter_food(kinetra::Vec2 center);`

## Line 529

````cpp
/// is not finite. The places come from the world's own random stream, so a touched world
````

Before: `int scatter_food(kinetra::Vec2 center);`

## Line 530

````cpp
/// goes on another way than the untouched one, and the same touches give the same world.
````

Before: `int scatter_food(kinetra::Vec2 center);`

## Line 533

````cpp
/// Lights the cold hearth of the nearest camp under this world point. The hand provides
````

Before: `bool light_camp_fire(kinetra::Vec2 point);`

## Line 534

````cpp
/// one normal charge of fuel. Returns false if there is no camp within the camp radius,
````

Before: `bool light_camp_fire(kinetra::Vec2 point);`

## Line 535

````cpp
/// the camp has no hearth or it is already lit, or the point is not finite.
````

Before: `bool light_camp_fire(kinetra::Vec2 point);`

## Line 537

````cpp
/// The camp whose cold hearth light_camp_fire(point) would light, or nullptr where it
````

Before: `const Camp *hearth_to_light(kinetra::Vec2 point) const;`

## Line 538

````cpp
/// would return false. Changes nothing, so the hand can show it before a click (#628).
````

Before: `const Camp *hearth_to_light(kinetra::Vec2 point) const;`

## Line 540

````cpp
/// Gives `settings.hand_stones` pieces of stone to the stock of the camp under this world
````

Before: `bool give_stone(kinetra::Vec2 point);`

## Line 541

````cpp
/// point, the nearest within the camp radius, and counts them in tally().hand_stones; above
````

Before: `bool give_stone(kinetra::Vec2 point);`

## Line 542

````cpp
/// what the camp asks for too. Returns false where there is no such camp, the world does
````

Before: `bool give_stone(kinetra::Vec2 point);`

## Line 543

````cpp
/// not settle, or the point is not finite. Stone is no energy, so under Ecology::flow there
````

Before: `bool give_stone(kinetra::Vec2 point);`

## Line 544

````cpp
/// is nothing to book.
````

Before: `bool give_stone(kinetra::Vec2 point);`

## Line 546

````cpp
/// The camp give_stone(point) would give stone to, or nullptr where it would return false.
````

Before: `const Camp *camp_for_stone(kinetra::Vec2 point) const;`

## Line 547

````cpp
/// Changes nothing, so the hand can show it before a click.
````

Before: `const Camp *camp_for_stone(kinetra::Vec2 point) const;`

## Line 549

````cpp
/// Starts a drought of `settings.drought_seconds` in whole ticks (kinetra::ticks_in): until it ends,
````

Before: `bool start_drought();`

## Line 550

````cpp
/// the wild growth runs at `settings.drought_factor` of its rate, `food_per_second` under
````

Before: `bool start_drought();`

## Line 551

````cpp
/// Ecology::pieces and the plants' growth outside a sown field under Ecology::flow; a
````

Before: `bool start_drought();`

## Line 552

````cpp
/// field's seeds ripen as before. Counts it in tally().droughts. Returns false, changing
````

Before: `bool start_drought();`

## Line 553

````cpp
/// nothing, while a drought runs.
````

Before: `bool start_drought();`

## Line 555

````cpp
/// The ticks the running drought has left, zero when none runs; each tick() takes one.
````

Before: `std::uint64_t drought_ticks() const { return drought_ticks_; }`

## Line 557

````cpp
/// drought_ticks() in simulated seconds.
````

Before: `double drought_left() const { return static_cast<double>(drought_ticks_) * settings_.tick_seconds; }`

## Line 559

````cpp
/// Releases a pack of up to `settings.hand_hunters` hunters at free points within
````

Before: `int release_hunters(kinetra::Vec2 center, const Founder &founder);`

## Line 560

````cpp
/// `settings.hand_radius` of `center`, as scatter_food() places its pieces, from the world's
````

Before: `int release_hunters(kinetra::Vec2 center, const Founder &founder);`

## Line 561

````cpp
/// own random stream: each a mutated copy of `founder`, which arrives from outside the
````

Before: `int release_hunters(kinetra::Vec2 center, const Founder &founder);`

## Line 562

````cpp
/// books as a rescued founder does (under Ecology::flow its body and grains are imports).
````

Before: `int release_hunters(kinetra::Vec2 center, const Founder &founder);`

## Line 563

````cpp
/// Counts them in tally().hand_hunters. `founder` is not added to founders(), so no hunter
````

Before: `int release_hunters(kinetra::Vec2 center, const Founder &founder);`

## Line 564

````cpp
/// rescue starts from it: the pack lives or dies by itself. Returns how many it placed:
````

Before: `int release_hunters(kinetra::Vec2 center, const Founder &founder);`

## Line 565

````cpp
/// pack_size(center, founder) at most, fewer where rocks, walls or the bounds leave no room. Throws
````

Before: `int release_hunters(kinetra::Vec2 center, const Founder &founder);`

## Line 566

````cpp
/// std::invalid_argument for a founder that is no hunter, and as the constructor does for
````

Before: `int release_hunters(kinetra::Vec2 center, const Founder &founder);`

## Line 567

````cpp
/// a mind in a world of reflex brains.
````

Before: `int release_hunters(kinetra::Vec2 center, const Founder &founder);`

## Line 569

````cpp
/// How many hunters release_hunters(center, founder) would try to place: `settings.hand_hunters`,
````

Before: `int pack_size(kinetra::Vec2 center, const Founder &founder) const;`

## Line 570

````cpp
/// fewer where the population limit or the supply of creature IDs leaves less room, and
````

Before: `int pack_size(kinetra::Vec2 center, const Founder &founder) const;`

## Line 571

````cpp
/// none for a point that is not finite or where a body of `founder`'s size has no ground
````

Before: `int pack_size(kinetra::Vec2 center, const Founder &founder) const;`

## Line 572

````cpp
/// within reach in a walled world. From the same inputs as release_hunters(), and changes
````

Before: `int pack_size(kinetra::Vec2 center, const Founder &founder) const;`

## Line 573

````cpp
/// nothing, so the hand can show the pack before a click.
````

Before: `int pack_size(kinetra::Vec2 center, const Founder &founder) const;`

## Line 576

````cpp
/// Appends living copies of the given founders at the world's usual start positions.
````

Before: `void admit_founders(std::span<const Founder> arrivals);`

## Line 577

````cpp
/// Consumes the same placement stream as initial founders and counts each arrival in
````

Before: `void admit_founders(std::span<const Founder> arrivals);`

## Line 578

````cpp
/// tally().rescued. Throws std::runtime_error before adding any if the population limit
````

Before: `void admit_founders(std::span<const Founder> arrivals);`

## Line 579

````cpp
/// or the supply of creature IDs cannot fit the whole group.
````

Before: `void admit_founders(std::span<const Founder> arrivals);`

## Line 582

````cpp
/// Writes the world as it stands, whole, as text: its creatures with their brains, places
````

Before: `void store(std::ostream &out) const;`

## Line 583

````cpp
/// and traits, its founders, the food and the material, the camps and what stands there,
````

Before: `void store(std::ostream &out) const;`

## Line 584

````cpp
/// the chronicle, the terrain, the tally and the state of its random streams. Every float
````

Before: `void store(std::ostream &out) const;`

## Line 585

````cpp
/// is written as the hexadecimal digits of its bits. Not written: the settings, which are
````

Before: `void store(std::ostream &out) const;`

## Line 586

````cpp
/// the rules of the program that reads the world, except those that are the world's own
````

Before: `void store(std::ostream &out) const;`

## Line 587

````cpp
/// shape (see restored()). A world of Ecology::flow adds its plant layer, its books and its
````

Before: `void store(std::ostream &out) const;`

## Line 588

````cpp
/// plants' random stream (version 8); its FlowSettings are rules too.
````

Before: `void store(std::ostream &out) const;`

## Line 590

````cpp
/// The world store() wrote, to live on under `rules`. The stored world's own shape
````

Before: `static World restored(std::istream &in, const WorldSettings &rules);`

## Line 591

````cpp
/// replaces that of `rules`: its habitat, the half extents it started with, whether it
````

Before: `static World restored(std::istream &in, const WorldSettings &rules);`

## Line 592

````cpp
/// settles and has tools, and the number of its patches. A world of minds stays one; a world
````

Before: `static World restored(std::istream &in, const WorldSettings &rules);`

## Line 593

````cpp
/// of reflex brains becomes one when `rules` ask for minds, each brain the mind that decides
````

Before: `static World restored(std::istream &in, const WorldSettings &rules);`

## Line 594

````cpp
/// as it did, at rest (Brain::as()). Under the settings it was stored with, the world goes
````

Before: `static World restored(std::istream &in, const WorldSettings &rules);`

## Line 595

````cpp
/// on tick for tick as the stored one would have, on every platform. A stored world keeps
````

Before: `static World restored(std::istream &in, const WorldSettings &rules);`

## Line 596

````cpp
/// its Ecology, whatever `rules` say: a world of flow is refused unless its plants, food
````

Before: `static World restored(std::istream &in, const WorldSettings &rules);`

## Line 597

````cpp
/// and bodies hold what its ledger says and the ledger balances.
````

Before: `static World restored(std::istream &in, const WorldSettings &rules);`

## Line 598

````cpp
/// Throws std::runtime_error that says what is wrong for anything that is not a stored
````

Before: `static World restored(std::istream &in, const WorldSettings &rules);`

## Line 599

````cpp
/// world of this program's brains (another format, version or layout, a missing or
````

Before: `static World restored(std::istream &in, const WorldSettings &rules);`

## Line 600

````cpp
/// malformed line, a number out of range, a value that is not finite), and
````

Before: `static World restored(std::istream &in, const WorldSettings &rules);`

## Line 601

````cpp
/// std::invalid_argument as the constructor does for settings it refuses.
````

Before: `static World restored(std::istream &in, const WorldSettings &rules);`

## Line 603

````cpp
/// A hash of everything store() writes (kinetra::Fingerprint over its text): equal for a
````

Before: `std::uint64_t fingerprint() const;`

## Line 604

````cpp
/// world and the one restored() makes of it, and for two runs that went alike. It stores
````

Before: `std::uint64_t fingerprint() const;`

## Line 605

````cpp
/// the world to hash it, so it costs as much as store().
````

Before: `std::uint64_t fingerprint() const;`

## Line 608

````cpp
/// The seed the world was made for.
````

Before: `std::uint32_t seed() const { return seed_; }`

## Line 610

````cpp
/// The founders the world was given, which a rescue draws from.
````

Before: `std::span<const Founder> founders() const { return founders_; }`

## Line 614

````cpp
/// The living creatures, oldest first.
````

Before: `std::span<const Creature> creatures() const { return creatures_; }`

## Line 616

````cpp
/// The centers of the pieces of food.
````

Before: `std::span<const kinetra::Vec2> food() const { return food_; }`

## Line 618

````cpp
/// The patches food grows in, in the order they take their turn; empty without patches.
````

Before: `std::span<const Patch> patches() const { return patches_; }`

## Line 620

````cpp
/// The rocks: centers and radii.
````

Before: `std::span<const Neighbor> rocks() const { return rocks_; }`

## Line 622

````cpp
/// Interior walls in world coordinates.
````

Before: `std::span<const kinetra::Aabb> walls() const { return walls_; }`

## Line 624

````cpp
/// Playable walls in enclosed habitats, or the starting rectangle in an open world.
````

Before: `kinetra::Aabb bounds() const { return bounds_; }`

## Line 626

````cpp
/// The plant layer of a world of `flow`, or null in a world of `pieces`.
````

Before: `const Plants *plants() const { return plants_ ? &*plants_ : nullptr; }`

## Line 628

````cpp
/// The open world's generated terrain, or null in an enclosed habitat.
````

Before: `const OpenTerrain *open_terrain() const { return open_ ? &*open_ : nullptr; }`

## Line 630

````cpp
/// Reveals the squares in the camera's world-space view in the open habitat.
````

Before: `void explore(kinetra::Aabb view);`

## Line 632

````cpp
/// The rift gate's wall segment, present while closed.
````

Before: `std::optional<kinetra::Aabb> rift_gate() const { return rift_gate_; }`

## Line 634

````cpp
/// The new biome's rectangle after the rift opens.
````

Before: `std::optional<kinetra::Aabb> beyond_rift() const { return beyond_rift_; }`

## Line 636

````cpp
/// Count of separate physical impacts on the gate.
````

Before: `int rift_hits() const { return rift_hits_; }`

## Line 638

````cpp
/// Damage from impacts and useful wedges, capped at rift_hits_to_open.
````

Before: `int rift_damage() const;`

## Line 640

````cpp
/// Loose materials that creatures can pick up, in world coordinates.
````

Before: `std::span<const kinetra::Vec2> stones() const { return stones_; }`

## Line 642

````cpp
/// Target points at the gate and solid wall, in world coordinates, while tool work is available.
````

Before: `std::optional<std::array<kinetra::Vec2, 2>> work_sites() const { return work_sites_; }`

## Line 644

````cpp
/// Loose wood and stone in a settling world.
````

Before: `std::span<const Loose> materials() const { return materials_; }`

## Line 646

````cpp
/// The camps, oldest first.
````

Before: `std::span<const Camp> camps() const { return camps_; }`

## Line 648

````cpp
/// What happened in a settling world, oldest first (EventKind).
````

Before: `std::span<const Event> chronicle() const { return chronicle_; }`

## Line 650

````cpp
/// The creatures that died in the last tick, in the order they left: the caught first.
````

Before: `std::span<const Death> deaths() const { return deaths_; }`

## Line 651

````cpp
/// Not stored: a restored world has had no tick yet, so it has none.
````

Before: `std::span<const Death> deaths() const { return deaths_; }`

## Line 653

````cpp
/// Whether `point` lies in the light of a burning fire.
````

Before: `bool lit(kinetra::Vec2 point) const;`

## Line 655

````cpp
/// Whether a grazer at `point` is out of a hunter's reach: in the light of a fire, or by a
````

Before: `bool sheltered(kinetra::Vec2 point) const;`

## Line 656

````cpp
/// hut; nowhere in a world whose night's hunters ignore shelter (NightSettings::shelter).
````

Before: `bool sheltered(kinetra::Vec2 point) const;`

## Line 658

````cpp
/// Whether it is night now (NightSettings): never in a world without nights.
````

Before: `bool night() const;`

## Line 660

````cpp
/// The clock of a world with nights (NightSettings), nothing without: whether it is night,
````

Before: `struct NightClock {`

## Line 661

````cpp
/// which day or night it is, counted from 1, and the whole seconds until the next nightfall or
````

Before: `struct NightClock {`

## Line 662

````cpp
/// dawn, rounded up; and whether the night is moonlit: every other night, the first of them
````

Before: `struct NightClock {`

## Line 663

````cpp
/// set by the seed, so a seed's nights alternate between moonlit and dark (the user, #1048).
````

Before: `struct NightClock {`

## Line 664

````cpp
/// The moon is for the eye: it changes no rule.
````

Before: `struct NightClock {`

## Line 672

````cpp
/// Whether `point` lies in the smoke of a kiln that works: no food grows there.
````

Before: `bool smoky(kinetra::Vec2 point) const;`

## Line 675

````cpp
/// What `creature`, one of creatures(), perceives as the world stands: what its brain is
````

Before: `Senses senses_of(const Creature &creature, std::optional<std::uint32_t> *heard_from = nullptr,`

## Line 676

````cpp
/// given at a decision. If `heard_from` is given, it receives the caller's ID.
````

Before: `Senses senses_of(const Creature &creature, std::optional<std::uint32_t> *heard_from = nullptr,`

## Line 677

````cpp
/// A deaf creature's hearing senses are zero and it has no caller. If `objects` is given, it
````

Before: `Senses senses_of(const Creature &creature, std::optional<std::uint32_t> *heard_from = nullptr,`

## Line 678

````cpp
/// receives the objects a mind attends to (evo::objects): its attractor, the creatures it
````

Before: `Senses senses_of(const Creature &creature, std::optional<std::uint32_t> *heard_from = nullptr,`

## Line 679

````cpp
/// senses (kin of its tribe, strangers of another, hunters) and the burning fires of camps.
````

Before: `Senses senses_of(const Creature &creature, std::optional<std::uint32_t> *heard_from = nullptr,`

## Line 682

````cpp
/// The current work target of a grazer, or the nearest food within smell range.
````

Before: `std::optional<kinetra::Vec2> attractor_of(const Creature &creature) const;`

## Line 683

````cpp
/// A hunter tracks the nearest grazer within its smell range.
````

Before: `std::optional<kinetra::Vec2> attractor_of(const Creature &creature) const;`

## Line 685

````cpp
/// Ticks so far, and the simulated seconds they make.
````

Before: `std::uint64_t ticks() const { return ticks_; }`

## Line 690

````cpp
/// An empty world of `settings`, for restored() to fill.
````

Before: `struct Restored {};`

## Line 693

````cpp
/// Makes obstacles_ again from the rocks, the walls and the bounds, in the order the
````

Before: `void rebuild_obstacles();`

## Line 694

````cpp
/// world made them.
````

Before: `void rebuild_obstacles();`

## Line 702

````cpp
/// Whether each piece of food_ came from the hand (scatter_food()): one per piece, in its
````

Before: `std::vector<std::uint8_t> food_by_hand_;`

## Line 703

````cpp
/// order. The open world moves food that lies far from every creature, but not these.
````

Before: `std::vector<std::uint8_t> food_by_hand_;`

## Line 706

````cpp
/// The patch that grows the next piece.
````

Before: `std::size_t next_patch_{};`

## Line 712

````cpp
/// Pieces due to appear, and how many have had their turn, which decides the next kind.
````

Before: `float material_due_{};`

## Line 719

````cpp
/// The plant layer, its star and its books under Ecology::flow (#653).
````

Before: `std::optional<Plants> plants_;`

## Line 724

````cpp
/// The rocks and walls as the shapes sense() takes.
````

Before: `std::vector<kinetra::ConvexShape> obstacles_;`

## Line 727

````cpp
/// The hunter whose copies come by night, in a world with nights (NightSettings).
````

Before: `std::optional<Founder> night_hunter_;`

## Line 729

````cpp
/// The ids of the pack out tonight, night_pack_ from night_first_ on; none by day. A hunter
````

Before: `std::uint32_t night_first_{}, night_pack_{};`

## Line 730

````cpp
/// the hand releases is no part of it (night_hunter()).
````

Before: `std::uint32_t night_first_{}, night_pack_{};`

## Line 734

````cpp
/// The founder each role takes next, in turn.
````

Before: `std::array<std::size_t, 2> next_founder_{};`

## Line 737

````cpp
/// Ticks left of the drought the hand started (start_drought()); zero when none runs.
````

Before: `std::uint64_t drought_ticks_{};`

## Line 739

````cpp
/// Seconds toward the next rescue, per role.
````

Before: `std::array<float, 2> rescue_due_{};`

## Line 741

````cpp
/// Separate streams, so that a draw for one purpose shifts no other: where things appear,
````

Before: `std::mt19937 placement_, mutation_, exploration_, tool_choice_, discovery_, trait_, genome_;`

## Line 742

````cpp
/// how genes change, which moves a creature tries, which work site it chooses, whether a
````

Before: `std::mt19937 placement_, mutation_, exploration_, tool_choice_, discovery_, trait_, genome_;`

## Line 743

````cpp
/// try at a craft succeeds, how a child's diligence steps, and how the genes of its body
````

Before: `std::mt19937 placement_, mutation_, exploration_, tool_choice_, discovery_, trait_, genome_;`

## Line 744

````cpp
/// drift (evo/genes.h).
````

Before: `std::mt19937 placement_, mutation_, exploration_, tool_choice_, discovery_, trait_, genome_;`

## Line 746

````cpp
/// The seed of genome_ is the world's plus this. A world stored before genome_ existed
````

Before: `static constexpr std::uint32_t genome_stream = 0x47454e45u;`

## Line 747

````cpp
/// never drew from it, so it is restored freshly seeded.
````

Before: `static constexpr std::uint32_t genome_stream = 0x47454e45u;`

## Line 749

````cpp
/// The seed of the plants' stream (Plants) is the world's plus this.
````

Before: `static constexpr std::uint32_t plants_stream = 0x504c4e54u;`

## Line 752

````cpp
/// Draws a point for a body of radius `margin`; the maze falls back to its clear center.
````

Before: `kinetra::Vec2 free_point(float margin);`

## Line 754

````cpp
/// Draws a free point within a specific part of the world.
````

Before: `kinetra::Vec2 free_point(float margin, kinetra::Aabb region);`

## Line 765

````cpp
/// Settling, in settling.cpp. A creature's turn at a decision: it learns at a fire of its
````

Before: `void settle(Creature &creature);`

## Line 766

````cpp
/// tribe, picks up, founds a camp, delivers and uses what the camp holds.
````

Before: `void settle(Creature &creature);`

## Line 769

````cpp
/// Lays the hearth and lights the fire, or tries to; whether it lit or tried.
````

Before: `bool tend_fire(Camp &camp, Creature &creature);`

## Line 771

````cpp
/// Starts a fire on an existing hearth with its first charge already supplied.
````

Before: `void start_fire(Camp &camp);`

## Line 773

````cpp
/// Whether `camp` has use and room for one more of what `craft` makes.
````

Before: `bool wants(const Camp &camp, Craft craft) const;`

## Line 776

````cpp
/// A place for a hut or a field of `radius` at `camp`, clear of rocks, walls and what stands there.
````

Before: `std::optional<kinetra::Vec2> free_site(const Camp &camp, float radius) const;`

## Line 780

````cpp
/// The nearest usable mine of the creature's tribe within `reach`, as a camp index.
````

Before: `std::optional<std::size_t> mine_for(const Creature &creature, float reach, int stone_needed) const;`

## Line 782

````cpp
/// Tries to extract a piece of needed stone and carry it home.
````

Before: `bool mine_stone(Creature &creature, int stone_needed);`

## Line 785

````cpp
/// How far a creature with a cart goes for a piece: as far as it smells food.
````

Before: `float haul_reach() const;`

## Line 787

````cpp
/// How far from its camp `creature` counts as near home: WorldSettings::camp_spacing
````

Before: `float home_range(const Creature &creature) const;`

## Line 788

````cpp
/// scaled by its sociability.
````

Before: `float home_range(const Creature &creature) const;`

## Line 793

````cpp
/// The kilns' work of one tick: metal from stone and wood, and whether each smokes.
````

Before: `void smelt();`

## Line 795

````cpp
/// The engines' work of one tick: sowings without a grazer, and their wear.
````

Before: `void run_engines();`

## Line 797

````cpp
/// What a piece of work of `craft` takes from a camp.
````

Before: `struct Cost {`

## Line 805

````cpp
/// Where settling draws `creature`: a piece its camp wants, its camp, or nowhere.
````

Before: `std::optional<kinetra::Vec2> settle_target(const Creature &creature, float reach) const;`

## Line 807

````cpp
/// The nearest camp of its tribe, as an index into camps_.
````

Before: `std::optional<std::size_t> home_of(const Creature &creature) const;`

## Line 809

````cpp
/// A point in the disc of `radius` around `center` for a piece of food, clear of rocks and walls.
````

Before: `kinetra::Vec2 disc_point(kinetra::Vec2 center, float radius);`

## Line 811

````cpp
/// Whether `camp` takes more of the material `kind`, an index by Material.
````

Before: `bool takes(const Camp &camp, std::size_t kind) const;`

## Line 813

````cpp
/// How many more pieces of each kind `tribe` has use for: what its camps have room for,
````

Before: `std::array<int, material_kinds> demand_of(std::uint8_t tribe) const;`

## Line 814

````cpp
/// less what its creatures carry. Above zero for every kind while it has no camp.
````

Before: `std::array<int, material_kinds> demand_of(std::uint8_t tribe) const;`

## Line 816

````cpp
/// Counts what the grazers of each tribe carry into carried_by_tribe_, for demand_of().
````

Before: `void count_carried();`

## Line 818

````cpp
/// Adds `sign` times what `creature`, if a grazer, carries to its tribe's count.
````

Before: `void count_carried(const Creature &creature, int sign);`

## Line 820

````cpp
/// The camp `creature` carries its load to: the nearest of its tribe that takes a kind it
````

Before: `std::optional<std::size_t> camp_for(const Creature &creature) const;`

## Line 821

````cpp
/// carries, or else the nearest of its tribe.
````

Before: `std::optional<std::size_t> camp_for(const Creature &creature) const;`

## Line 823

````cpp
/// The nearest loose piece within `reach` of a kind that `demand` is above zero for.
````

Before: `std::optional<std::size_t> wanted_piece(kinetra::Vec2 position, float reach,`

## Line 827

````cpp
/// Whether a hunter is within `creature`'s sight of threat: two body radii beyond its
````

Before: `bool hunter_in_sight(const Creature &creature) const;`

## Line 828

````cpp
/// senses, scaled by (2 - boldness).
````

Before: `bool hunter_in_sight(const Creature &creature) const;`

## Line 833

````cpp
/// Clips a single-axis displacement against the maze walls.
````

Before: `kinetra::Vec2 clear_maze_step(kinetra::Vec2 position, kinetra::Vec2 step, float radius) const;`

## Line 836

````cpp
/// Whether this creature is a hunter of tonight's pack, which pays no energy, has no children
````

Before: `bool night_hunter(const Creature &creature) const;`

## Line 837

````cpp
/// and leaves at dawn.
````

Before: `bool night_hunter(const Creature &creature) const;`

## Line 841

````cpp
/// Under Ecology::flow: the plants' slice of this tick, and the fruit they bore as food.
````

Before: `void grow_plants();`

## Line 843

````cpp
/// Whether a piece of fruit fits at `point`: clear of rocks, walls and the rift's gate,
````

Before: `bool fruit_fits(kinetra::Vec2 point) const;`

## Line 844

````cpp
/// and inside the plant layer.
````

Before: `bool fruit_fits(kinetra::Vec2 point) const;`

## Line 846

````cpp
/// Under Ecology::flow in the open world: gives every revealed square without plants its
````

Before: `void cover_revealed(bool at_start = false);`

## Line 847

````cpp
/// block, booked as explored (or as the start, from the constructor).
````

Before: `void cover_revealed(bool at_start = false);`

## Line 849

````cpp
/// Under Ecology::flow in the open world, once a second: the squares a living creature sees
````

Before: `void rest_squares();`

## Line 850

````cpp
/// into wake, every other sleeps, and the fruit lying on a square that fell
````

Before: `void rest_squares();`

## Line 851

````cpp
/// asleep goes back into its plants (Plants::rest()); the hand's food stays.
````

Before: `void rest_squares();`

## Line 853

````cpp
/// Under Ecology::flow with settling: the marks of the plant layer this tick, from the
````

Before: `std::vector<PlantMark> plant_marks() const;`

## Line 854

````cpp
/// camps' fields, engines and kilns (PlantMark).
````

Before: `std::vector<PlantMark> plant_marks() const;`

## Line 856

````cpp
/// Whether `point` lies within `margin` of the rift's closed gate.
````

Before: `bool in_gate(kinetra::Vec2 point, float margin) const;`

## Line 858

````cpp
/// Adds one piece of food: at a free point, or in the patch whose turn it is.
````

Before: `void grow_piece();`

## Line 860

````cpp
/// A point for a piece of food inside `patch`.
````

Before: `kinetra::Vec2 patch_point(const Patch &patch);`

## Line 863

````cpp
/// The creatures and the food indexed by place for one decision (#649): what a creature
````

Before: `struct Places {`

## Line 864

````cpp
/// senses, smells and imitates is looked up among those near it, not among all of them.
````

Before: `struct Places {`

## Line 865

````cpp
/// Each lookup visits its matches in the order of creatures_ and food_, as a pass over all
````

Before: `struct Places {`

## Line 866

````cpp
/// of them does, so a decision is the same with the index as without, bit for bit.
````

Before: `struct Places {`

## Line 869

````cpp
/// The bounds of obstacles_, in an enclosed habitat; the open one finds its rocks by tile.
````

Before: `kinetra::SpatialGrid obstacles{places_cell};`

## Line 871

````cpp
/// The indices of the last lookup, kept for their storage.
````

Before: `std::vector<std::size_t> found;`

## Line 873

````cpp
/// The largest radius alive at the decision, which the sensing lists reach from.
````

Before: `float largest{};`

## Line 875

````cpp
/// Each creature's neighbors within the reach of its senses, widened as a lookup
````

Before: `kinetra::PointIndex heard{creatures_cell};`

## Line 876

````cpp
/// widens it, from one pass over `heard` (#649): those of creature i are
````

Before: `kinetra::PointIndex heard{creatures_cell};`

## Line 877

````cpp
/// heard_near[heard_starts[i]] up to heard_near[heard_starts[i + 1]], ascending.
````

Before: `kinetra::PointIndex heard{creatures_cell};`

## Line 880

````cpp
/// The neighbors and obstacles of the creature being sensed, kept for their storage.
````

Before: `std::vector<Neighbor> near;`

## Line 883

````cpp
/// The centers of the camps whose fire burns, which a mind can attend to.
````

Before: `std::vector<kinetra::Vec2> fires;`

## Line 886

````cpp
/// World units per cell of the indices: about the reach of sight, so that a lookup of
````

Before: `static constexpr float places_cell = 6;`

## Line 887

````cpp
/// sight or hearing covers a few cells and each cell holds a few creatures.
````

Before: `static constexpr float places_cell = 6;`

## Line 889

````cpp
/// Cells of the point indices (kinetra::PointIndex), in world units, as measured fastest
````

Before: `static constexpr float creatures_cell = 4, touch_cell = 2;`

## Line 890

````cpp
/// at 1,000 creatures (#649): a lookup of sight or hearing over several small cells tests
````

Before: `static constexpr float creatures_cell = 4, touch_cell = 2;`

## Line 891

````cpp
/// fewer points than over a few large ones, and one of a touch mostly stays in one cell.
````

Before: `static constexpr float creatures_cell = 4, touch_cell = 2;`

## Line 893

````cpp
/// Indexes the food, the rocks and, with hunters, the creatures as a tick finds them, for
````

Before: `void index_tick();`

## Line 894

````cpp
/// its moves: food_at_tick_, rocks_at_tick_ and creatures_at_tick_.
````

Before: `void index_tick();`

## Line 896

````cpp
/// Indexes the creatures and the food where they stand now, into places_.
````

Before: `void index_places();`

## Line 898

````cpp
/// The centers of the camps whose fire burns.
````

Before: `std::vector<kinetra::Vec2> fires() const;`

## Line 900

````cpp
/// senses_of() and attractor_of(), looking up neighbors and food in `places` when given,
````

Before: `Senses senses_near(const Creature &creature, std::optional<std::uint32_t> *heard_from, Places *places,`

## Line 901

````cpp
/// which must hold the world as it stands, and among all of them otherwise.
````

Before: `Senses senses_near(const Creature &creature, std::optional<std::uint32_t> *heard_from, Places *places,`

## Line 906

````cpp
/// Each creature's step toward its model, after every creature has decided.
````

Before: `void imitate();`

## Line 908

````cpp
/// Pushes overlapping creatures apart after the moves of a tick (WorldSettings::bodies),
````

Before: `void part();`

## Line 909

````cpp
/// in up to `part_passes` passes, until no pair overlaps by more than Kinetra's slop.
````

Before: `void part();`

## Line 911

````cpp
/// What part() keeps over its passes: where parted_ holds each creature, who takes part
````

Before: `struct Parting {`

## Line 912

````cpp
/// in a pass and who touched another in it, the farthest a creature was pushed from where
````

Before: `struct Parting {`

## Line 913

````cpp
/// parted_ holds it, and whether a pair still pressed into each other.
````

Before: `struct Parting {`

## Line 917

````cpp
/// The longest touch, twice the largest radius alive, and how far the lists reach.
````

Before: `float touch{}, listed{}, pushed{};`

## Line 921

````cpp
/// How far apart part()'s lists hold pairs for bodies of size 1: below the cells of parted_.
````

Before: `static constexpr float parting_listed = touch_cell * 0.98f;`

## Line 923

````cpp
/// A creature's radius, by its size (BodyScale), and the largest of those alive; the
````

Before: `float radius_of(const Creature &creature) const;`

## Line 924

````cpp
/// largest is never below WorldSettings::creature_radius, so that the lookups of a world of
````

Before: `float radius_of(const Creature &creature) const;`

## Line 925

````cpp
/// small bodies reach as far as those of a world of size 1.
````

Before: `float radius_of(const Creature &creature) const;`

## Line 928

````cpp
/// Takes the pair of `first` and `second` if they are both in the pass and touch: pushes
````

Before: `void part_pair(Parting &parting, std::size_t first, std::size_t second);`

## Line 929

````cpp
/// them apart and counts them as touched.
````

Before: `void part_pair(Parting &parting, std::size_t first, std::size_t second);`

## Line 931

````cpp
/// Takes the pairs of `first` that a lookup in parted_ finds.
````

Before: `void part_by_lookup(Parting &parting, std::size_t first);`

## Line 933

````cpp
/// Whether part()'s lists still hold every pair a lookup would find, at the current push.
````

Before: `bool part_lists_hold(const Parting &parting) const;`

## Line 935

````cpp
/// One pass of part(): from the lists while they hold, by lookups after.
````

Before: `void part_pass(Parting &parting);`

## Line 937

````cpp
/// Accelerates `creature` as it decided and lets it travel for a tick.
````

Before: `void move(Creature &creature);`

## Line 939

````cpp
/// move() under Movement::body: one kinetra::step_heading_body() with the limits of its
````

Before: `void move_body(Creature &creature, const BodyScale &scale);`

## Line 940

````cpp
/// `scale`, then travel().
````

Before: `void move_body(Creature &creature, const BodyScale &scale);`

## Line 942

````cpp
/// Moves `creature` by `step` as far as the maze's walls let it, then puts it back at the
````

Before: `void travel(Creature &creature, kinetra::Vec2 step);`

## Line 943

````cpp
/// surface of a rock it entered and inside the bounds, keeping only the part of its velocity
````

Before: `void travel(Creature &creature, kinetra::Vec2 step);`

## Line 944

````cpp
/// along what stopped it; it counts a hit on the rift's gate and turns it to its velocity.
````

Before: `void travel(Creature &creature, kinetra::Vec2 step);`

## Line 948

````cpp
/// Under Ecology::flow: `hunter` takes FlowSettings::catch_share of what the caught `prey`
````

Before: `void take_share(Creature &hunter, Creature &prey);`

## Line 949

````cpp
/// holds, energy and grains, up to its limits (the energy beyond to heat, the grains as
````

Before: `void take_share(Creature &hunter, Creature &prey);`

## Line 950

````cpp
/// dung); the rest stays with the prey until it dies into the litter.
````

Before: `void take_share(Creature &hunter, Creature &prey);`

## Line 953

````cpp
/// Keeps `creature`, which dies of `cause` in this tick, in deaths_.
````

Before: `void record_death(const Creature &creature, Cause cause);`

## Line 955

````cpp
/// Whether a founder of `role` was given.
````

Before: `bool has_founder(Role role) const;`

## Line 958

````cpp
/// The margin a body of `founder`'s size keeps from walls and bounds, for the hand's pack.
````

Before: `float pack_margin(const Founder &founder) const;`

## Line 960

````cpp
/// A creature of `founder`, at `at` or else at a free point of the world.
````

Before: `Creature make_founder_creature(const Founder &founder, bool mutate, std::optional<kinetra::Vec2> at = {});`

## Line 962

````cpp
/// The square within `radius` of the hand's `center` where a disc of `margin` may stand,
````

Before: `std::optional<kinetra::Aabb> hand_square(kinetra::Vec2 center, float radius, float margin) const;`

## Line 963

````cpp
/// clipped to a walled world's bounds; nullopt where none is left or `center` is not finite.
````

Before: `std::optional<kinetra::Aabb> hand_square(kinetra::Vec2 center, float radius, float margin) const;`

## Line 965

````cpp
/// A free point within `radius` of `center` in `square` (hand_square()) for a disc of
````

Before: `std::optional<kinetra::Vec2> hand_point(kinetra::Vec2 center, kinetra::Aabb square, float radius,`

## Line 966

````cpp
/// `margin`, drawn from the placement stream as scatter_food() draws; nullopt when no try
````

Before: `std::optional<kinetra::Vec2> hand_point(kinetra::Vec2 center, kinetra::Aabb square, float radius,`

## Line 967

````cpp
/// found one.
````

Before: `std::optional<kinetra::Vec2> hand_point(kinetra::Vec2 center, kinetra::Aabb square, float radius,`

## Line 970

````cpp
/// `brain` as a brain of the world's kind (Brain::as()); refuses a mind in a world of
````

Before: `Brain kind_of_world(const Brain &brain) const;`

## Line 971

````cpp
/// reflex brains with std::invalid_argument.
````

Before: `Brain kind_of_world(const Brain &brain) const;`

## Line 973

````cpp
/// Grazers caught this tick, by index into creatures_; they die at its end.
````

Before: `std::vector<bool> caught_;`

## Line 975

````cpp
/// During a decision with reward on: each creature's mind as it was before it decided.
````

Before: `std::vector<MindState> earlier_minds_;`

## Line 977

````cpp
/// Who died in the last tick (deaths()).
````

Before: `std::vector<Death> deaths_;`

## Line 979

````cpp
/// Settling, during a decision: what the grazers of each tribe carry, by tribe and kind,
````

Before: `std::array<std::array<int, material_kinds>, 256> carried_by_tribe_{};`

## Line 980

````cpp
/// so that demand_of() need not count every creature for each one that asks (#649). Valid
````

Before: `std::array<std::array<int, material_kinds>, 256> carried_by_tribe_{};`

## Line 981

````cpp
/// while `carried_counted_`; it leaves out `settling_`, the grazer settle() is at, whose
````

Before: `std::array<std::array<int, material_kinds>, 256> carried_by_tribe_{};`

## Line 982

````cpp
/// load changes while it settles and is read as it stands.
````

Before: `std::array<std::array<int, material_kinds>, 256> carried_by_tribe_{};`

## Line 986

````cpp
/// The index of the last decision; see Places.
````

Before: `Places places_;`

## Line 988

````cpp
/// The food as it lay at the start of this tick's moves, for eat(): during the moves food
````

Before: `kinetra::PointIndex food_at_tick_{touch_cell};`

## Line 989

````cpp
/// is only eaten, never added, so a creature with no piece of it in reach eats nothing.
````

Before: `kinetra::PointIndex food_at_tick_{touch_cell};`

## Line 991

````cpp
/// The rocks of an enclosed habitat, for move(): a creature with no rock in reach as the
````

Before: `kinetra::SpatialGrid rocks_at_tick_{places_cell};`

## Line 992

````cpp
/// tick moves it is stopped by none.
````

Before: `kinetra::SpatialGrid rocks_at_tick_{places_cell};`

## Line 994

````cpp
/// In a world with hunters, the creatures where the tick found them, for hunt(), and the
````

Before: `kinetra::PointIndex creatures_at_tick_{touch_cell};`

## Line 995

````cpp
/// farthest any of them has moved since: a grazer in a hunter's touch stood within that
````

Before: `kinetra::PointIndex creatures_at_tick_{touch_cell};`

## Line 996

````cpp
/// much more of it.
````

Before: `kinetra::PointIndex creatures_at_tick_{touch_cell};`

## Line 999

````cpp
/// The largest radius alive as the tick starts, for hunt().
````

Before: `float largest_at_tick_{};`

## Line 1001

````cpp
/// The creatures where the moves of the tick left them, for part().
````

Before: `kinetra::PointIndex parted_{touch_cell};`

## Line 1003

````cpp
/// The indices of the last lookup in food_at_tick_, rocks_at_tick_ or creatures_at_tick_.
````

Before: `std::vector<std::size_t> found_at_tick_;`

## Line 1005

````cpp
/// Each creature's neighbors as part() lists them: those of creature i are
````

Before: `std::vector<std::uint32_t> near_starts_, near_at_tick_;`

## Line 1006

````cpp
/// near_at_tick_[near_starts_[i]] up to near_at_tick_[near_starts_[i + 1]]. Kept for
````

Before: `std::vector<std::uint32_t> near_starts_, near_at_tick_;`

## Line 1007

````cpp
/// their storage.
````

Before: `std::vector<std::uint32_t> near_starts_, near_at_tick_;`

## Line 1009

````cpp
/// The creatures with a neighbor in part()'s lists, ascending.
````

Before: `std::vector<std::uint32_t> crowded_at_tick_;`

## Line 1011

````cpp
/// During the moves of a tick: where each piece of food_at_tick_ lies now in food_, or
````

Before: `std::vector<std::size_t> food_now_, food_first_;`

## Line 1012

````cpp
/// past the end once it is eaten, and the reverse, which piece of the tick's start lies
````

Before: `std::vector<std::size_t> food_now_, food_first_;`

## Line 1013

````cpp
/// at each place of food_.
````

Before: `std::vector<std::size_t> food_now_, food_first_;`

## Line 1017

````cpp
/// A count of a world at one moment.
````

Before: `struct Census {`

## Line 1020

````cpp
/// Mean and largest generation, and mean energy, of the living; zero for none.
````

Before: `float mean_generation{}, mean_energy{};`

## Line 1023

````cpp
/// The living grazers per tribe, indexed by tribe; as long as the largest tribe alive
````

Before: `std::vector<std::size_t> tribes;`

## Line 1024

````cpp
/// needs. Hunters are counted apart, all tribes together.
````

Before: `std::vector<std::size_t> tribes;`

## Line 1027

````cpp
/// The living that call (Action::call above zero), hunters included.
````

Before: `std::size_t calling{};`

## Line 1029

````cpp
/// Settling: the grazers that know each craft, in the order of the ladder; the camps, the
````

Before: `std::array<std::size_t, craft_count> knowing{};`

## Line 1030

````cpp
/// fires that burn, the huts and fields that stand, and the grazers that pull a cart; the
````

Before: `std::array<std::size_t, craft_count> knowing{};`

## Line 1031

````cpp
/// kilns and engines that stand, the kilns that smoke, and the metal the camps hold.
````

Before: `std::array<std::size_t, craft_count> knowing{};`

## Line 1035

````cpp
/// The mean diligence of the grazers, and the lowest and highest among them; zero without any.
````

Before: `float diligence{}, least_diligence{}, most_diligence{};`

## Line 1037

````cpp
/// The mean mutation factors of the living, hunters included (Creature::mutation); 1
````

Before: `float mutation_chance{1}, mutation_strength{1};`

## Line 1038

````cpp
/// without any.
````

Before: `float mutation_chance{1}, mutation_strength{1};`

## Line 1042

````cpp
/// Counts `world` as it stands.
````

Before: `Census census(const World &world);`

## Line 1045

````cpp
// namespace evo
````
