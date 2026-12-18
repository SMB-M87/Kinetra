# Comments of labs/evo/src/presentation/presentation.cpp

Raw material, not published: the comments removed from `labs/evo/src/presentation/presentation.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 38

````cpp
/// The names of the outputs under their squares, and the line under the name field while a
````

Before: `constexpr std::array<std::string_view, output_count> action_names{"FWD", "LEFT", "CALL"};`

## Line 39

````cpp
/// name is typed.
````

Before: `constexpr std::array<std::string_view, output_count> action_names{"FWD", "LEFT", "CALL"};`

## Line 42

````cpp
/// Where a selected creature's name is drawn, in screen pixels from its center.
````

Before: `constexpr Vec2 name_offset{8, -20};`

## Line 44

````cpp
/// The ring around each listener of a selected caller and its arrow, in body radii.
````

Before: `constexpr float listener_ring = 1.65f, listener_arrow = 2.5f;`

## Line 58

````cpp
/// A calling creature's circle, in body radii: this far out when barely calling, and this
````

Before: `constexpr float call_circle = 1.6f, call_spread = 1.6f;`

## Line 59

````cpp
/// much farther at full loudness.
````

Before: `constexpr float call_circle = 1.6f, call_spread = 1.6f;`

## Line 61

````cpp
/// A hunter is a ring in its own color around a dark core, a grazer a full disc: the
````

Before: `constexpr float hunter_ring = 1.4f, hunter_hollow = 0.85f;`

## Line 62

````cpp
/// ring's outer and the core's radius, in body radii.
````

Before: `constexpr float hunter_ring = 1.4f, hunter_hollow = 0.85f;`

## Line 64

````cpp
/// A body's own color fills it within this share of its outer edge; the rim beyond is its
````

Before: `constexpr float body_fill = 0.8f, mark_radius = 0.5f, mark_brightness = 0.35f;`

## Line 65

````cpp
/// tribe's color. Its pattern is a dark mark in the middle, of this many body radii at a
````

Before: `constexpr float body_fill = 0.8f, mark_radius = 0.5f, mark_brightness = 0.35f;`

## Line 66

````cpp
/// pattern of 1 and this brightness against its color.
````

Before: `constexpr float body_fill = 0.8f, mark_radius = 0.5f, mark_brightness = 0.35f;`

## Line 68

````cpp
/// A round body walks on four legs and a long one swims with two fins, each a circle of this
````

Before: `constexpr float limb_radius = 0.24f, limb_shade = 0.55f, leg_reach = 0.4f, tail_swing = 0.6f;`

## Line 69

````cpp
/// many body radii in its rim's color at this brightness. Legs stand this far out and swing
````

Before: `constexpr float limb_radius = 0.24f, limb_shade = 0.55f, leg_reach = 0.4f, tail_swing = 0.6f;`

## Line 70

````cpp
/// this far forward and back by the gait (Application::gait_phase()); a long body's tail swings
````

Before: `constexpr float limb_radius = 0.24f, limb_shade = 0.55f, leg_reach = 0.4f, tail_swing = 0.6f;`

## Line 71

````cpp
/// sideways this many radii (body_spine()).
````

Before: `constexpr float limb_radius = 0.24f, limb_shade = 0.55f, leg_reach = 0.4f, tail_swing = 0.6f;`

## Line 73

````cpp
/// A body leaning fully into its turn (Pose::lean) shifts its body this many radii toward the
````

Before: `constexpr float lean_shift = 0.3f, tail_bend = 0.8f;`

## Line 74

````cpp
/// inside over its limbs; a tail at a full swing (Pose::swing) bends this many radii to the
````

Before: `constexpr float lean_shift = 0.3f, tail_bend = 0.8f;`

## Line 75

````cpp
/// outside of the turn, behind it (body_spine()).
````

Before: `constexpr float lean_shift = 0.3f, tail_bend = 0.8f;`

## Line 77

````cpp
/// The population graph at the bottom right: its size and its distance from the corner.
````

Before: `constexpr float history_width = 300, history_height = 48, history_pad = 10;`

## Line 79

````cpp
/// A trail's width in body radii, and its brightness against the tribe's color.
````

Before: `constexpr float trail_width = 0.5f, trail_brightness = 0.45f;`

## Line 82

````cpp
/// The tribes' colors: the default theme's categories (#629), so a creature's rim, its camp and
````

Before: `constexpr auto tribe_colors = kinetra::ui::default_theme().colors.categories;`

## Line 83

````cpp
/// its row in the census panel share one color, and Evo keeps no palette of its own.
````

Before: `constexpr auto tribe_colors = kinetra::ui::default_theme().colors.categories;`

## Line 90

````cpp
/// `from` moved toward `to` by `share`, from 0 to 1, keeping the alpha of `from`: Kinetra's
````

Before: `Color mixed(Color from, Color to, float share) {`

## Line 91

````cpp
/// lerp on the channels two at a time.
````

Before: `Color mixed(Color from, Color to, float share) {`

## Line 98

````cpp
/// By night (World::night(), #1048): the nights alternate, as the user asked, between a
````

Before: `constexpr float moonlit_floor = 0.7f, moonlit_unlit = 0.5f, dark_floor = 0.3f, dark_unlit = 0.22f;`

## Line 99

````cpp
/// moonlit night (their mockup A) and a dark one (B). The floor of a world of pieces at this
````

Before: `constexpr float moonlit_floor = 0.7f, moonlit_unlit = 0.5f, dark_floor = 0.3f, dark_unlit = 0.22f;`

## Line 100

````cpp
/// share of its daylight; outside a fire's light grazers and food at the unlit share of their
````

Before: `constexpr float moonlit_floor = 0.7f, moonlit_unlit = 0.5f, dark_floor = 0.3f, dark_unlit = 0.22f;`

## Line 101

````cpp
/// colors, so the family by the fire stands out; a hunter keeps its colors, ringed in red.
````

Before: `constexpr float moonlit_floor = 0.7f, moonlit_unlit = 0.5f, dark_floor = 0.3f, dark_unlit = 0.22f;`

## Line 103

````cpp
/// A moonlit floor takes this share of the moon's silver, so it reads as moonlight beside a dark night.
````

Before: `constexpr Color moon_silver{0.30f, 0.34f, 0.42f};`

## Line 108

````cpp
/// The fire by night is cosier than by day: its light a little brighter, and two rings of
````

Before: `constexpr float glow_by_night = 1.4f;`

## Line 109

````cpp
/// warmer ground toward the hearth that flicker with its flame.
````

Before: `constexpr float glow_by_night = 1.4f;`

## Line 113

````cpp
/// `color` as a thing at `point` shows by night: dimmed outside a fire's light, more on a
````

Before: `Color by_night(const World &world, Vec2 point, Color color) {`

## Line 114

````cpp
/// dark night than on a moonlit one.
````

Before: `Color by_night(const World &world, Vec2 point, Color color) {`

## Line 122

````cpp
/// Under the flow ecology (#653): ground paler where its soil is poor, greener where plants
````

Before: `constexpr Color poor_soil{0.17f, 0.15f, 0.10f}, plant_color{0.10f, 0.34f, 0.09f};`

## Line 123

````cpp
/// grow, and the whole floor dimmer by night down to this share of its daylight.
````

Before: `constexpr Color poor_soil{0.17f, 0.15f, 0.10f}, plant_color{0.10f, 0.34f, 0.09f};`

## Line 127

````cpp
/// A straight line between two screen points, `width` screen pixels wide.
````

Before: `void screen_line(Runtime &runtime, Vec2 from, Vec2 to, float width, Color color) {`

## Line 134

````cpp
/// How draw_camps() lays out a camp's pieces, in a creature's radius: as explain_screen()
````

Before: `namespace parts {`

## Line 135

````cpp
/// registers them.
````

Before: `namespace parts {`

## Line 137

````cpp
/// The rows of the pile show at most this many pieces each.
````

Before: `constexpr int shown = 12;`

## Line 139

````cpp
/// The hearth's stones lie on a ring this far from the camp's center, each this wide.
````

Before: `constexpr float hearth_ring = 1.1f, hearth_stone = .26f;`

## Line 141

````cpp
/// A fire's outer flame.
````

Before: `constexpr float flame = .80f;`

## Line 143

````cpp
/// A hut's walls and its roof, as half sizes, and how far the roof stands above the walls.
````

Before: `constexpr Vec2 hut_walls{1.5f, 1.2f}, hut_roof{1.7f, .7f};`

## Line 146

````cpp
/// A kiln's brick stack, a mine's entrance and an engine's body with its flywheel, as half sizes.
````

Before: `constexpr Vec2 kiln{.9f, 1.1f}, mine{1.7f, 1.25f}, engine{.9f, .7f};`

## Line 148

````cpp
/// A cart's bed, its wheels and how far they stand to either side of it: it reaches
````

Before: `constexpr float cart_bed = .40f, wheel = .20f, wheels = .42f;`

## Line 149

````cpp
/// `wheels + wheel` from its center.
````

Before: `constexpr float cart_bed = .40f, wheel = .20f, wheels = .42f;`

## Line 151

````cpp
/// On a creature: the spark and the cart, behind its back, and what it carries, above it.
````

Before: `constexpr float spark_behind = .45f, spark = .22f, cart_behind = 1.7f, carried_above = 1.4f;`

## Line 153

````cpp
/// A wedge, as a half size, and the carried stones: their radius and how far each lies to the
````

Before: `constexpr Vec2 wedge{.65f, .22f}, carried{.65f, .24f};`

## Line 154

````cpp
/// side. The box of `carried` covers either.
````

Before: `constexpr Vec2 wedge{.65f, .22f}, carried{.65f, .24f};`

## Line 157

````cpp
/// A load: its first piece lies `load_start` left of the middle, each next one `load_step`
````

Before: `constexpr float load_start = .3f, load_step = .6f, load_reach = .37f;`

## Line 158

````cpp
/// farther right; a piece of wood and of stone as half sizes. A capsule of `load_reach` around
````

Before: `constexpr float load_start = .3f, load_step = .6f, load_reach = .37f;`

## Line 159

````cpp
/// the row covers a piece's corners.
````

Before: `constexpr float load_start = .3f, load_step = .6f, load_reach = .37f;`

## Line 162

````cpp
/// Loose material on the ground, as half sizes.
````

Before: `constexpr Vec2 loose_wood{.50f, .16f}, loose_stone{.28f, .28f};`

## Line 164

````cpp
// namespace parts
````

Before: `void draw_carried(Runtime &runtime, const Creature &creature, Vec2 drawn_at, float radius) {`

## Line 181

````cpp
/// The wood and stone a settling creature carries, above its body.
````

Before: `void draw_load(Runtime &runtime, const Creature &creature, Vec2 drawn_at, float radius) {`

## Line 195

````cpp
/// The ground of the camps, below everything that lies or walks on it: the smoke of a kiln
````

Before: `void draw_camp_grounds(Runtime &runtime, const World &world) {`

## Line 196

````cpp
/// that works as gray ground inside a gray ring (under flow only the ring: the plant layer
````

Before: `void draw_camp_grounds(Runtime &runtime, const World &world) {`

## Line 197

````cpp
/// shows what the smoke does), the light of a fire as warmer ground over it, and the camp as
````

Before: `void draw_camp_grounds(Runtime &runtime, const World &world) {`

## Line 198

````cpp
/// trodden ground with a ring in its tribe's color.
````

Before: `void draw_camp_grounds(Runtime &runtime, const World &world) {`

## Line 223

````cpp
// The shelter of a hut is trodden ground like the camp's; a field is tilled soil
````

Before: `for (std::size_t hut = 0; hut < camp.hut_count; ++hut)`

## Line 224

````cpp
// inside its fence, with a sprout for each seed that waits.
````

Before: `for (std::size_t hut = 0; hut < camp.hut_count; ++hut)`

## Line 240

````cpp
/// The corner the rows of a camp's pile start from.
````

Before: `Vec2 pile_corner(const Camp &camp, const WorldSettings &settings) {`

## Line 245

````cpp
/// The pieces a row of the pile shows, by its offset from pile_corner() in a creature's radius:
````

Before: `struct PileRow {`

## Line 246

````cpp
/// wood above stone, metal on top.
````

Before: `struct PileRow {`

## Line 256

````cpp
/// How many pieces each row of the pile shows: wood, stone and metal.
````

Before: `std::array<int, 3> pile_counts(const Camp &camp) {`

## Line 262

````cpp
/// The box the pile covers; none while it is empty.
````

Before: `std::optional<kinetra::Aabb> pile_box(const Camp &camp, const WorldSettings &settings) {`

## Line 282

````cpp
/// Where a camp's engine stands, by its field; none without both.
````

Before: `std::optional<Vec2> engine_center(const Camp &camp, const WorldSettings &settings) {`

## Line 289

````cpp
/// Where the `cart`th waiting cart of a camp stands.
````

Before: `Vec2 cart_center(const Camp &camp, const WorldSettings &settings, int cart) {`

## Line 295

````cpp
/// The back of a creature's spine and the way out behind it, where its spark and cart are.
````

Before: `struct Back {`

## Line 304

````cpp
/// A cart: its bed with a wheel on either side of `along`, the way it rolls.
````

Before: `void draw_cart(Runtime &runtime, Vec2 center, Vec2 along, float unit) {`

## Line 313

````cpp
/// A kiln at `center`: a brick stack with a mouth that glows while it works, under puffs of
````

Before: `void draw_kiln(Runtime &runtime, Vec2 center, bool working, std::uint64_t ticks, float unit) {`

## Line 314

````cpp
/// smoke that rise in turn with the world's ticks.
````

Before: `void draw_kiln(Runtime &runtime, Vec2 center, bool working, std::uint64_t ticks, float unit) {`

## Line 321

````cpp
// Three puffs, each a third of a second higher than the one below it.
````

Before: `const auto phase = static_cast<float>((ticks / 20) % 3);`

## Line 330

````cpp
/// An engine at `center`: a metal body on a flywheel, with a puff above it while it runs.
````

Before: `void draw_engine(Runtime &runtime, Vec2 center, bool running, std::uint64_t ticks, float unit) {`

## Line 341

````cpp
/// A timber entrance with a dark shaft. The crossbeam dims when the vein runs out.
````

Before: `void draw_mine(Runtime &runtime, const Mine &mine, float unit) {`

## Line 352

````cpp
/// What stands in a camp: its pile, a row of wood above a row of stone and below one of
````

Before: `void draw_camps(Runtime &runtime, const World &world) {`

## Line 353

````cpp
/// metal, its hearth as a ring of stones, its fire, which flickers with the world's ticks
````

Before: `void draw_camps(Runtime &runtime, const World &world) {`

## Line 354

````cpp
/// (flame_flicker(), steady under calm mode), its
````

Before: `void draw_camps(Runtime &runtime, const World &world) {`

## Line 355

````cpp
/// huts, its kiln, the engine by its field and its waiting carts.
````

Before: `void draw_camps(Runtime &runtime, const World &world) {`

## Line 403

````cpp
/// A trail behind each creature that went farther than a body's width in the last frame,
````

Before: `void draw_trails(Runtime &runtime, const Application &application) {`

## Line 404

````cpp
/// from where it stood when the frame's ticks began: at speed a creature crosses the screen
````

Before: `void draw_trails(Runtime &runtime, const Application &application) {`

## Line 405

````cpp
/// between two frames and would seem to vanish (#627).
````

Before: `void draw_trails(Runtime &runtime, const Application &application) {`

## Line 419

````cpp
/// The plant layer of a world of flow, cell by cell within `area` (the world's walls, or the
````

Before: `void draw_plants(Runtime &runtime, const World &world, kinetra::Aabb area) {`

## Line 420

````cpp
/// open world's view), lit by its star.
````

Before: `void draw_plants(Runtime &runtime, const World &world, kinetra::Aabb area) {`

## Line 478

````cpp
// Richer ground where food grows now; a wilted patch leaves only its pieces.
````

Before: `for (const auto &patch : world.patches())`

## Line 507

````cpp
// Brighter with more energy, full at the energy that breeds, which grows with its mass.
````

Before: `const auto scale = scale_of(creature.body);`

## Line 510

````cpp
// Its tribe's color (a hunter's: the census's) as a rim around its own (evo::Body::hue),
````

Before: `const float brightness = 0.4f + 0.6f * share;`

## Line 511

````cpp
// and its pattern as a mark.
````

Before: `const float brightness = 0.4f + 0.6f * share;`

## Line 522

````cpp
// Drawn between its last two ticks, and moving its legs or its body by its gait (#652).
````

Before: `const auto pose = application.drawn(creature);`

## Line 526

````cpp
// Its size scales every part of it; an elongated body is a capsule along its facing,
````

Before: `const float radius = settings.creature_radius * creature.body.size * scale.width;`

## Line 527

````cpp
// as wide as its half width, and a round one a circle as before.
````

Before: `const float radius = settings.creature_radius * creature.body.size * scale.width;`

## Line 538

````cpp
// Beads along its bent spine, joined by quadrilaterals as wide as they are.
````

Before: `for (std::size_t bead = 0; bead < spine.size(); ++bead) {`

## Line 565

````cpp
// A creature that knows fire carries a spark on its back.
````

Before: `if ((creature.know_how & static_cast<std::uint8_t>(Craft::fire)) != 0)`

## Line 576

````cpp
/// The slot that `attention` weighs most, or nothing while every slot is empty.
````

Before: `std::optional<std::size_t> most_attended(const std::array<float, objects::slots> &attention) {`

## Line 585

````cpp
/// What the brain panel shows of a creature this frame: what it senses, the objects a mind
````

Before: `struct BrainState {`

## Line 586

````cpp
/// attends to, and what its brain makes of them.
````

Before: `struct BrainState {`

## Line 604

````cpp
/// The line in the habitat from `creature` to the object it attends to most, in world units,
````

Before: `struct AttentionLine {`

## Line 605

````cpp
/// and its weight; none while it attends to nothing.
````

Before: `struct AttentionLine {`

## Line 617

````cpp
// Back from its direction and nearness to where it lies: a body's near side, or the
````

Before: `const auto &object = objects[*most];`

## Line 618

````cpp
// point of food or fire itself (evo::sense()).
````

Before: `const auto &object = objects[*most];`

## Line 628

````cpp
/// Where the brain panel puts its senses and actions, for drawing and for explain mode.
````

Before: `struct BrainRows {`

## Line 643

````cpp
// The three actions sit above, at and below the middle of the senses.
````

Before: `const float middle = rows.first + brain_row * static_cast<float>(senses::count - 1) / 2;`

## Line 650

````cpp
/// The panel's title: BRAIN or HUNTER, the creature's id, generation and energy.
````

Before: `std::string brain_title(const Creature &creature) {`

## Line 659

````cpp
/// HEARD BY and the count of the creatures that heard `creature`, shown while it calls or was
````

Before: `std::string heard_by(const Creature &creature, std::size_t listeners) {`

## Line 660

````cpp
/// heard; empty otherwise.
````

Before: `std::string heard_by(const Creature &creature, std::size_t listeners) {`

## Line 667

````cpp
/// The temporal-difference error a mind learns from, shown while rewards are on and it is not
````

Before: `std::string surprise_text(const World &world, const Creature &creature) {`

## Line 668

````cpp
/// zero; empty otherwise.
````

Before: `std::string surprise_text(const World &world, const Creature &creature) {`

## Line 678

````cpp
/// A mind's attention: a line in the habitat from `creature` to the object it attends to most,
````

Before: `void draw_attention(Runtime &runtime, const World &world, const Creature &creature, const Objects &objects,`

## Line 679

````cpp
/// its width the weight, and the list of its slots below the brain panel (attention_panel()).
````

Before: `void draw_attention(Runtime &runtime, const World &world, const Creature &creature, const Objects &objects,`

## Line 711

````cpp
/// The brain of `creature` at work, in a panel at the right edge: its senses, hidden units
````

Before: `void draw_brain(Runtime &runtime, const Application &application, const Creature &creature,`

## Line 712

````cpp
/// and action as squares, and its heavier weights as lines; for a mind also its attention
````

Before: `void draw_brain(Runtime &runtime, const Application &application, const Creature &creature,`

## Line 713

````cpp
/// (draw_attention()).
````

Before: `void draw_brain(Runtime &runtime, const Application &application, const Creature &creature,`

## Line 753

````cpp
// A mind's units show the state they hold, and beside it what they leak toward now.
````

Before: `const auto held = mind ? hidden_values(creature.mind) : thought.hidden;`

## Line 760

````cpp
// The weights that carry most of a decision: sense to hidden, then hidden to action.
````

Before: `for (std::size_t h = 0; h < hidden_count; ++h) {`

## Line 802

````cpp
// Each action's name centered under its square.
````

Before: `for (std::size_t o = 0; o < output_count; ++o)`

## Line 810

````cpp
// Better than expected in green, worse in red, as bright as the error up to one; a
````

Before: `const auto flash = surprise_color(creature.mind.surprise, runtime.theme().motion.flashes);`

## Line 811

````cpp
// steady frame under calm mode.
````

Before: `const auto flash = surprise_color(creature.mind.surprise, runtime.theme().motion.flashes);`

## Line 818

````cpp
/// Links the selected caller to living creatures that heard it at their last decision.
````

Before: `std::size_t draw_call_listeners(Runtime &runtime, const World &world, const Creature &caller) {`

## Line 819

````cpp
/// A ring marks each listener and an arrow shows where it is moving.
````

Before: `std::size_t draw_call_listeners(Runtime &runtime, const World &world, const Creature &caller) {`

## Line 824

````cpp
// Keep the link and the arrow shaft equally readable when the habitat is zoomed out.
````

Before: `auto arrow_style = kinetra::velocity_arrow;`

## Line 841

````cpp
/// The selected creature's attractor and sense range, around where it is drawn, `at`.
````

Before: `void draw_selection(Runtime &runtime, const World &world, const Creature &creature, Vec2 at) {`

## Line 844

````cpp
// Its senses reach in its own radii (evo::BodyScale).
````

Before: `const float radius = settings.creature_radius * creature.body.size;`

## Line 876

````cpp
// Its senses reach in its own radii, and its arrow is full at its own top speed.
````

Before: `const float own = reach * creature.body.size;`

## Line 893

````cpp
/// The population over the history as bars at the bottom right, newest on the right.
````

Before: `void draw_history(Runtime &runtime, const Application &application) {`

## Line 908

````cpp
// The hunters among them, at the foot of the bar.
````

Before: `const float hunters = height * std::min(1.f, static_cast<float>(history[index].hunters) / most);`

## Line 917

````cpp
/// A flow of a minute in a few characters: 0.4, 37, 1300 as 1.3K, two million as 2.0M.
````

Before: `std::string short_amount(double amount) {`

## Line 931

````cpp
/// A share as one in so many, or a dash when there is none.
````

Before: `std::string one_in(std::optional<double> share) {`

## Line 940

````cpp
/// The flows of the last whole minute of a world of flow (FlowsPanel).
````

Before: `void draw_flows(Runtime &runtime, const Application &application, float census_top) {`

## Line 957

````cpp
// A title only, at the panel's foot, just above the statistics.
````

Before: `const Vec2 foot{corner.x, panel.bounds.max.y - 20};`

## Line 976

````cpp
// Every band of the minute on one scale.
````

Before: `const std::array<double, 3> along{flows.light, flows.intake[grazers], flows.intake[hunters]};`

## Line 997

````cpp
// The litter and the heat first, so the bands down run over the litter's bar.
````

Before: `for (const auto &[bar, color, name] : {std::tuple{panel.litter, litter_flow_color, "LITTER"},`

## Line 1022

````cpp
// A band to the next level, in the color of what it carries, its units of the minute
````

Before: `const auto &next = panel.boxes[box + 1];`

## Line 1023

````cpp
// on it, or below it where it is too thin for them.
````

Before: `const auto &next = panel.boxes[box + 1];`

## Line 1038

````cpp
// Down to the litter from the left of the box, and to the heat from its right.
````

Before: `const float wide_died = band(died[box - 1]), wide_burnt = band(burnt[box - 1]);`

## Line 1046

````cpp
// Their units: what died left of its band, above the litter; what burnt right of its
````

Before: `const auto died_text = short_amount(died[box - 1]), burnt_text = short_amount(burnt[box - 1]);`

## Line 1047

````cpp
// band, between the bars.
````

Before: `const auto died_text = short_amount(died[box - 1]), burnt_text = short_amount(burnt[box - 1]);`

## Line 1055

````cpp
// The litter decays into heat.
````

Before: `if (const float wide = band(flows.decayed); wide > 0)`

## Line 1068

````cpp
/// One line of the statistics: its text, the HUD line it is drawn on (kinetra::hud::draw_line)
````

Before: `struct StatisticsLine {`

## Line 1069

````cpp
/// and its color, and the explain card that says what it counts.
````

Before: `struct StatisticsLine {`

## Line 1077

````cpp
/// The statistics' lines that `application` shows now, lowest line first.
````

Before: `std::vector<StatisticsLine> statistics_text(const Application &application) {`

## Line 1084

````cpp
// The tribes, their counts, the food and the births and deaths per minute are the census
````

Before: `std::string hunted;`

## Line 1085

````cpp
// panel's (draw_census()); the line keeps what has no row there.
````

Before: `std::string hunted;`

## Line 1089

````cpp
// Each number with its unit or its scale: energy out of the most a creature stores.
````

Before: `std::snprintf(line, sizeof line, "GENERATION %.1f MEAN, %u HIGHEST  MEAN ENERGY %.2f OF %g  CALLING %u%s",`

## Line 1138

````cpp
/// Whether `controls` are given and shown this frame.
````

Before: `bool touch_shown(const kinetra::ui::TouchControls<PlayAction> *controls) {`

## Line 1143

````cpp
/// Where the name of the tool of `button`, a tool button of touch_controls(), stands: left of
````

Before: `kinetra::ui::Rect tool_name_rect(const kinetra::ui::Theme &theme, float scale,`

## Line 1144

````cpp
/// it, centered on its middle, in the small role of `theme` at `scale` (#1053).
````

Before: `kinetra::ui::Rect tool_name_rect(const kinetra::ui::Theme &theme, float scale,`

## Line 1153

````cpp
/// The tool buttons of `controls` (touch_controls(): the stick, then one per hand_tools) with
````

Before: `template <class Each>`

## Line 1154

````cpp
/// the name of each tool, in hand_tools' order.
````

Before: `template <class Each>`

## Line 1162

````cpp
/// The tools' names beside their buttons while the touch controls show, so a thumb finds FIRE
````

Before: `void draw_tool_names(Runtime &runtime, const kinetra::ui::TouchControls<PlayAction> &controls) {`

## Line 1163

````cpp
/// without the digit keys' order (#1053).
````

Before: `void draw_tool_names(Runtime &runtime, const kinetra::ui::TouchControls<PlayAction> &controls) {`

## Line 1182

````cpp
/// The icon of each rung of the ladder in the census panel, 5 × 7 pixels as a Glyph: a flame,
````

Before: `constexpr std::array<kinetra::Glyph, craft_count> craft_icons{{{4, 12, 14, 27, 17, 27, 14},`

## Line 1183

````cpp
/// a hut, a sown field, a wheel, a kiln with its chimney, a gear and a pick.
````

Before: `constexpr std::array<kinetra::Glyph, craft_count> craft_icons{{{4, 12, 14, 27, 17, 27, 14},`

## Line 1192

````cpp
/// The color of `tribe`'s swatch, bar and learned crafts: its category of the theme.
````

Before: `Color census_color(const kinetra::ui::Theme &theme, std::uint8_t tribe) {`

## Line 1197

````cpp
/// Where the census panel's bottom lies in `viewport`: a few pixels above the statistics'
````

Before: `float census_bottom(const World &world, Vec2 viewport) {`

## Line 1198

````cpp
/// highest line.
````

Before: `float census_bottom(const World &world, Vec2 viewport) {`

## Line 1203

````cpp
/// Draws the census panel of `application` (census_panel(), census_layout()) with the kit, in
````

Before: `float draw_census(Runtime &runtime, const Application &application) {`

## Line 1204

````cpp
/// the runtime's theme, and returns its top; a row's swatch and bar in its tribe's category, a rung its tribe
````

Before: `float draw_census(Runtime &runtime, const Application &application) {`

## Line 1205

````cpp
/// knows in that color and one it does not in the theme's border.
````

Before: `float draw_census(Runtime &runtime, const Application &application) {`

## Line 1245

````cpp
/// What the overlays show over a view: each computed only while its overlay is on.
````

Before: `struct OverlayView {`

## Line 1271

````cpp
/// The overlays' colors in `theme`: food, light, smoke and heard calls each a category of their
````

Before: `struct OverlayColors {`

## Line 1272

````cpp
/// own, and energy from `danger` (none) to `on` (full). Territory takes its tribes' census colors.
````

Before: `struct OverlayColors {`

## Line 1281

````cpp
/// The labels of the legend's rows, which Application::legend_hidden holds for a row pressed off.
````

Before: `constexpr std::string_view food_row = "Food", light_row = "Fire light", smoke_row = "Kiln smoke",`

## Line 1290

````cpp
/// `color` with the alpha `alpha`.
````

Before: `Color see_through(Color color, float alpha) {`

## Line 1295

````cpp
/// Draws each cell of `grid` with a value above zero in the color `color_of(index, value)`
````

Before: `template <typename ColorOf> void fill_cells(Runtime &runtime, const Grid &grid, ColorOf color_of) {`

## Line 1296

````cpp
/// gives; a color without alpha is left out.
````

Before: `template <typename ColorOf> void fill_cells(Runtime &runtime, const Grid &grid, ColorOf color_of) {`

## Line 1310

````cpp
/// Draws the overlays switched on over the view, in the runtime's theme: the territory in its
````

Before: `void draw_overlays(Runtime &runtime, const Application &application, const OverlayView &shown) {`

## Line 1311

````cpp
/// tribes' colors, fading over the minute; food denser where more lies; the light of fires and
````

Before: `void draw_overlays(Runtime &runtime, const Application &application, const OverlayView &shown) {`

## Line 1312

````cpp
/// the smoke of kilns; a line from each listener to the caller it heard; and a dot on each
````

Before: `void draw_overlays(Runtime &runtime, const Application &application, const OverlayView &shown) {`

## Line 1313

````cpp
/// creature from `danger` to `on` by its energy. A row pressed off in the legend draws nothing.
````

Before: `void draw_overlays(Runtime &runtime, const Application &application, const OverlayView &shown) {`

## Line 1342

````cpp
// Between the creatures where the window draws them, not where the last tick left them.
````

Before: `std::unordered_map<std::uint32_t, Vec2> drawn;`

## Line 1366

````cpp
/// The least width of the overlays' legend in panel pixels, before the scale.
````

Before: `constexpr float legend_least_width = 160;`

## Line 1368

````cpp
// namespace
````

Before: `kinetra::Color surprise_color(float surprise, bool flashes) {`

## Line 1396

````cpp
// Hue, saturation and value of the tribe's color, the hue in sixths of the wheel, turned
````

Before: `const float most = std::max({color.r, color.g, color.b}), least = std::min({color.r, color.g, color.b});`

## Line 1397

````cpp
// by the body's hue and turned back into red, green and blue.
````

Before: `const float most = std::max({color.r, color.g, color.b}), least = std::min({color.r, color.g, color.b});`

## Line 1414

````cpp
// The share of the range this channel holds at `at` sixths from its own peak.
````

Before: `const float rise = std::clamp(std::min(at, 4 - at), 0.f, 1.f);`

## Line 1499

````cpp
// The history holds a sample per simulated second: the last minute is its last 61.
````

Before: `const auto &history = application.history();`

## Line 1527

````cpp
// The rows, as kinetra::ui::panel() leaves them: below the title bar, inside the padding.
````

Before: `const float inner_left = left + pad, inner_width = width - 2 * pad;`

## Line 1531

````cpp
// The icons of the ladder, right-aligned: 5 pixels wide with 3 between, 7 high.
````

Before: `const float icon_step = 8 * scale;`

## Line 1579

````cpp
// The whole body leans into its turn, over limbs that stay (limbs()).
````

Before: `const auto middle = pose.position + left * (lean_shift * radius * pose.lean);`

## Line 1585

````cpp
// The tail swings most and the head not at all, as a fish's body beats behind its head; it
````

Before: `const auto side = left * (radius * (tail_swing * kinetra::sin(phase) - tail_bend * pose.swing));`

## Line 1586

````cpp
// trails to the outside of a turn.
````

Before: `const auto side = left * (radius * (tail_swing * kinetra::sin(phase) - tail_bend * pose.swing));`

## Line 1600

````cpp
// Fins at the shoulders, a quarter of the way from head to middle, rowing together.
````

Before: `const auto shoulder = pose.position + pose.facing * (core * 0.5f);`

## Line 1615

````cpp
// The logic layer may not include the runtime's settings_view.h, so HandToolbar keeps its own
````

Before: `static_assert(HandToolbar::left == kinetra::SettingsOverlay::debug_button_right,`

## Line 1616

````cpp
// numbers; here, where both are visible, they are held to the settings overlay's row (#714).
````

Before: `static_assert(HandToolbar::left == kinetra::SettingsOverlay::debug_button_right,`

## Line 1627

````cpp
/// The color a tool's button is filled with when selected, and its preview ring: STONE in
````

Before: `Color hand_tool_color(const kinetra::ui::Theme &theme, HandTool tool) {`

## Line 1628

````cpp
/// the color its pieces are drawn in, HUNTERS in the hunters' rim (rim_color()).
````

Before: `Color hand_tool_color(const kinetra::ui::Theme &theme, HandTool tool) {`

## Line 1645

````cpp
/// The explain card of a tool's toolbar button; HUNTERS where the world does not offer it has
````

Before: `const char *hand_tool_card(HandTool tool, bool offered) {`

## Line 1646

````cpp
/// a card of its own that says why it is dimmed.
````

Before: `const char *hand_tool_card(HandTool tool, bool offered) {`

## Line 1663

````cpp
/// The hand's toolbar on the settings overlay's row: the HAND label, then a button per tool with
````

Before: `void draw_hand_toolbar(Runtime &runtime, const Application &application) {`

## Line 1664

````cpp
/// its digit and its name (HandToolbar::named_cells) or a swatch of its color, the selected one
````

Before: `void draw_hand_toolbar(Runtime &runtime, const Application &application) {`

## Line 1665

````cpp
/// filled in the tool's color, a tool the world does not offer dimmed (FIRE and STONE where it
````

Before: `void draw_hand_toolbar(Runtime &runtime, const Application &application) {`

## Line 1666

````cpp
/// has no camps).
````

Before: `void draw_hand_toolbar(Runtime &runtime, const Application &application) {`

## Line 1695

````cpp
// The digit, and without names a swatch of the tool's color after a gap: centered together.
````

Before: `constexpr float swatch = 6, gap = 4;`

## Line 1708

````cpp
// A running drought drains along the bottom of its button.
````

Before: `if (tool == HandTool::drought && application.world().drought_ticks() > 0) {`

## Line 1722

````cpp
/// Whether the pointer is on the world, where the hand's preview shows: off the toolbar and off
````

Before: `bool pointer_on_world(Runtime &runtime, bool brain_shown) {`

## Line 1723

````cpp
/// the brain panel while that is shown.
````

Before: `bool pointer_on_world(Runtime &runtime, bool brain_shown) {`

## Line 1731

````cpp
/// The drought's mark over the whole view (drought_look): the preview while DROUGHT is
````

Before: `void draw_drought_mark(Runtime &runtime, const Application &application, bool preview) {`

## Line 1732

````cpp
/// selected and a click would start one (`preview`), and the running drought. Screen space, so
````

Before: `void draw_drought_mark(Runtime &runtime, const Application &application, bool preview) {`

## Line 1733

````cpp
/// it reads the same in every habitat, the open world's too.
````

Before: `void draw_drought_mark(Runtime &runtime, const Application &application, bool preview) {`

## Line 1753

````cpp
/// The top of a line of text at the top right: FIRE's feedback is line 0 and the drought's
````

Before: `float top_right_line(const Application &application, int line) {`

## Line 1754

````cpp
/// countdown follows it. Under the frame-time graph while that shows, which takes the corner,
````

Before: `float top_right_line(const Application &application, int line) {`

## Line 1755

````cpp
/// and in a world of one line under the top row, whose ladder reaches the right edge in a
````

Before: `float top_right_line(const Application &application, int line) {`

## Line 1756

````cpp
/// narrow window.
````

Before: `float top_right_line(const Application &application, int line) {`

## Line 1765

````cpp
/// The line of the drought's countdown at the top right: under FIRE's feedback when that shows.
````

Before: `float drought_countdown_top(const Application &application) {`

## Line 1770

````cpp
/// The running drought's countdown at the top right, under FIRE's feedback when that shows.
````

Before: `void draw_drought_countdown(Runtime &runtime, const Application &application) {`

## Line 1780

````cpp
/// HUNTERS' pack in its preview (pack_look): a hunter's ring and core per hunter in a row
````

Before: `void draw_pack(Runtime &runtime, const Application &application, const HandPreview &preview, Color color,`

## Line 1781

````cpp
/// across the ring's upper half, its size in the middle, or its size in the hint at `hint_at`.
````

Before: `void draw_pack(Runtime &runtime, const Application &application, const HandPreview &preview, Color color,`

## Line 1792

````cpp
// Above the pointer (world Y up), clear of the hint below it.
````

Before: `const Vec2 at = preview.center + Vec2{across, 0.45f * preview.radius};`

## Line 1814

````cpp
/// What the selected tool would do under the pointer: its ring in the world and, for FIRE and
````

Before: `void draw_hand_preview(Runtime &runtime, const Application &application, bool brain_shown) {`

## Line 1815

````cpp
/// STONE, the hint beside it. Not drawn while the pointer is on the toolbar or the brain panel.
````

Before: `void draw_hand_preview(Runtime &runtime, const Application &application, bool brain_shown) {`

## Line 1835

````cpp
/// The habitat's title: a small panel at the top, centered, or right of the hand's toolbar
````

Before: `kinetra::Aabb habitat_title(Vec2 viewport, std::string_view label) {`

## Line 1836

````cpp
/// where the window is too narrow for that, with the name of the world's configuration.
````

Before: `kinetra::Aabb habitat_title(Vec2 viewport, std::string_view label) {`

## Line 1855

````cpp
/// One line (#1032, look A of the plan): the ring around the creature the camera follows,
````

Before: `constexpr float line_ring_radii = 1.9f, line_ring_pixels = 3;`

## Line 1856

````cpp
/// in its radii and in screen pixels; how long the first child's mark shows, in simulated
````

Before: `constexpr float line_ring_radii = 1.9f, line_ring_pixels = 3;`

## Line 1857

````cpp
/// seconds; and the ladder's chips at the top, in screen pixels.
````

Before: `constexpr float line_ring_radii = 1.9f, line_ring_pixels = 3;`

## Line 1862

````cpp
/// The share of the energy that splits `creature` (evo::WorldSettings::breed_energy, scaled
````

Before: `float split_share(const WorldSettings &settings, const Creature &creature) {`

## Line 1863

````cpp
/// by its mass), from 0 to 1: how full its ring is.
````

Before: `float split_share(const WorldSettings &settings, const Creature &creature) {`

## Line 1868

````cpp
/// The chips of the ladder at the top, in rung order: centered, or right of the hand's
````

Before: `std::array<kinetra::Aabb, rung_count> ladder_chips(Vec2 viewport) {`

## Line 1869

````cpp
/// toolbar where the window is too narrow for that, as the habitat's title. Where the row
````

Before: `std::array<kinetra::Aabb, rung_count> ladder_chips(Vec2 viewport) {`

## Line 1870

````cpp
/// does not fit between the toolbar and the right edge, the chips narrow to fit it.
````

Before: `std::array<kinetra::Aabb, rung_count> ladder_chips(Vec2 viewport) {`

## Line 1886

````cpp
/// Whether the chips are wide enough for a rung's name and its time; narrower chips show the
````

Before: `bool chips_hold_times(const std::array<kinetra::Aabb, rung_count> &chips) {`

## Line 1887

````cpp
/// names alone, and a reached rung is still filled.
````

Before: `bool chips_hold_times(const std::array<kinetra::Aabb, rung_count> &chips) {`

## Line 1892

````cpp
/// A chip's text: the rung, and once reached its simulated time, rounded to whole seconds as
````

Before: `std::string chip_text(const Ladder &ladder, Rung rung, float tick_seconds, bool timed) {`

## Line 1893

````cpp
/// tools/evo_observe/pace.py prints them: `CAMP 0:28`. Without `timed`, the rung alone.
````

Before: `std::string chip_text(const Ladder &ladder, Rung rung, float tick_seconds, bool timed) {`

## Line 1905

````cpp
/// The explain card of the chip of `rung`.
````

Before: `std::string_view chip_card(Rung rung) {`

## Line 1912

````cpp
/// The ladder in place of the habitat's title: a reached rung's chip is filled with its time,
````

Before: `kinetra::Aabb night_clock_rect(Vec2 viewport, std::string_view text) {`

## Line 1913

````cpp
/// the next one outlined in the accent, the rest dim.
````

Before: `kinetra::Aabb night_clock_rect(Vec2 viewport, std::string_view text) {`

## Line 1914

````cpp
/// Where the clock stands: centered under the ladder's chips, as wide as `text`.
````

Before: `kinetra::Aabb night_clock_rect(Vec2 viewport, std::string_view text) {`

## Line 1923

````cpp
/// The clock under the ladder, amber by night (#1048).
````

Before: `void draw_night_clock(Runtime &runtime, const World &world) {`

## Line 1956

````cpp
/// Where a creature's name is drawn in a world of one line: centered above its ring, at twice
````

Before: `kinetra::Aabb line_name_box(const kinetra::Camera2D &camera, const WorldSettings &settings, Vec2 at,`

## Line 1957

````cpp
/// the size for the creature the camera follows. Screen pixels.
````

Before: `kinetra::Aabb line_name_box(const kinetra::Camera2D &camera, const WorldSettings &settings, Vec2 at,`

## Line 1968

````cpp
/// Where the first child's mark says FIRST CHILD, `age` from 0 to 1 through its seconds: it
````

Before: `kinetra::Aabb first_child_text(const kinetra::Camera2D &camera, Vec2 at, float age) {`

## Line 1969

````cpp
/// rises from above the child as the mark widens. Screen pixels.
````

Before: `kinetra::Aabb first_child_text(const kinetra::Camera2D &camera, Vec2 at, float age) {`

## Line 1978

````cpp
/// How far the first child's mark is through its seconds, from 0 to 1, while it shows.
````

Before: `std::optional<float> first_child_age(const Application &application) {`

## Line 1990

````cpp
/// A ring of `radius` around `at`, `width` screen pixels wide, filled clockwise from the top to
````

Before: `void draw_ring(Runtime &runtime, Vec2 at, float radius, float share, float width, Color full, Color empty) {`

## Line 1991

````cpp
/// `share` in `full` and the rest in `empty`.
````

Before: `void draw_ring(Runtime &runtime, Vec2 at, float radius, float share, float width, Color full, Color empty) {`

## Line 2004

````cpp
/// A world of one line over the meadow: the ring of the selected creature, filling toward its
````

Before: `void draw_line(Runtime &runtime, const Application &application) {`

## Line 2005

````cpp
/// split; every name the line was given, above its creature; and the first child's mark.
````

Before: `void draw_line(Runtime &runtime, const Application &application) {`

## Line 2034

````cpp
/// Where draw_history() puts the population graph.
````

Before: `kinetra::Aabb history_box(Vec2 viewport) {`

## Line 2040

````cpp
// namespace
````

Before: `void draw_hold_ring(Runtime &runtime, Vec2 at, float share) {`

## Line 2043

````cpp
// Around the finger's tip, wider than a fingertip, in screen pixels.
````

Before: `constexpr float radius_pixels = 34, width_pixels = 5;`

## Line 2064

````cpp
/// overlay_legend_rows() for the overlays `shown`.
````

Before: `std::vector<kinetra::ui::LegendRow> legend_rows(const Application &application,`

## Line 2107

````cpp
// namespace
````

Before: `std::vector<kinetra::ui::LegendRow> overlay_legend_rows(const Application &application,`

## Line 2119

````cpp
// As legend() lays a row out: padding, swatch, gap, label, gap, note, then the check's icon
````

Before: `float widest = metrics.padding + 5 + metrics.gap +`

## Line 2120

````cpp
// (five pixels wide) and padding; the title row has the fold icon before its title.
````

Before: `float widest = metrics.padding + 5 + metrics.gap +`

## Line 2142

````cpp
// As far up as the hint strip stood before #938 (34 pixels and its 22 scaled ones), so the
````

Before: `const float bottom = std::min(statistics_top(application, viewport), viewport.y - 34 - 22 * scale) - 6;`

## Line 2143

````cpp
// legend's place stays as it was and clear of the bottom-left touch controls' reach then.
````

Before: `const float bottom = std::min(statistics_top(application, viewport), viewport.y - 34 - 22 * scale) - 6;`

## Line 2151

````cpp
// The pointer's press: a left click, or a finger's tap (#1053).
````

Before: `const auto point = kinetra::ui_actions(input).point;`

## Line 2161

````cpp
// A right click on the legend drops no food under it, and changes nothing.
````

Before: `if (!point.started)`

## Line 2179

````cpp
/// Draws the overlays' legend (overlay_legend_rows() for the overlays `shown`,
````

Before: `void draw_overlay_legend(Runtime &runtime, const Application &application, const OverlayView &shown) {`

## Line 2180

````cpp
/// overlay_legend_rect()) with the kit, in the runtime's theme; nothing while no overlay shows.
````

Before: `void draw_overlay_legend(Runtime &runtime, const Application &application, const OverlayView &shown) {`

## Line 2194

````cpp
/// Draws the chronicle feed of `application` (chronicle_feed(), feed_layout()) with the kit, in
````

Before: `void draw_chronicle(Runtime &runtime, const Application &application, bool brain_shown) {`

## Line 2195

````cpp
/// the runtime's theme: each entry's time dim, its words in the theme's text, a discovery in its
````

Before: `void draw_chronicle(Runtime &runtime, const Application &application, bool brain_shown) {`

## Line 2196

````cpp
/// accent, all at the entry's alpha. Nothing outside a settling world or before the first event.
````

Before: `void draw_chronicle(Runtime &runtime, const Application &application, bool brain_shown) {`

## Line 2214

````cpp
// The time column as wide as the widest time in the feed, so a long run's times keep clear of the words.
````

Before: `float widest = 0;`

## Line 2232

````cpp
// namespace
````

Before: `kinetra::SettingsOverlay make_settings(Application &application, kinetra::Accessibility &accessibility,`

## Line 2237

````cpp
// SIM CONTROLS lists Evo's own keys; the time keys every lab shares are debug controls.
````

Before: `std::vector<std::string> sim_controls{"CLICK  FOLLOW A CREATURE", "1 / 2  PICK HAND TOOL",`

## Line 2256

````cpp
// The overlays over the view, computed once for their drawing and their legend.
````

Before: `std::optional<OverlayView> shown;`

## Line 2264

````cpp
// The creature the camera follows by itself in a world of one line is not inspected: its
````

Before: `const auto *chosen = application.chosen();`

## Line 2265

````cpp
// brain panel and senses open with a click (#1032).
````

Before: `const auto *chosen = application.chosen();`

## Line 2278

````cpp
// The drought's mark lies under the panels: its preview where the hand's preview shows.
````

Before: `const bool hand_shown = !settings.visible() && !name_draft && !explaining;`

## Line 2286

````cpp
// The panels of the bottom corners rest while the touch controls take the corners.
````

Before: `if (!touch_shown(controls)) {`

## Line 2297

````cpp
// In explain mode the pointer points at things, so the tool's ring stays away.
````

Before: `if (!explaining)`

## Line 2335

````cpp
/// The pointer's reach around a line drawn a pixel wide, in screen pixels to either side.
````

Before: `constexpr float line_reach = 3;`

## Line 2338

````cpp
/// What the debug layers and the selection draw this frame, as explain mode registers it.
````

Before: `struct Overlays {`

## Line 2340

````cpp
/// The creatures draw_debug_layers() draws a velocity, senses or goal for, the selected one
````

Before: `std::vector<const Creature *> drawn;`

## Line 2341

````cpp
/// first.
````

Before: `std::vector<const Creature *> drawn;`

## Line 2343

````cpp
/// The creatures draw_call_listeners() links to the selected caller.
````

Before: `std::vector<const Creature *> listeners;`

## Line 2345

````cpp
/// Where the selected creature is drawn; none without a selection.
````

Before: `std::optional<Vec2> at;`

## Line 2347

````cpp
/// A body radius of one's sense reach in world units.
````

Before: `float reach{};`

## Line 2376

````cpp
/// Registers the circles of the debug layers and the selection: the SENSES circles, the
````

Before: `void explain_discs(kinetra::ui::Frame &frame, const Application &application, const kinetra::Camera2D &camera,`

## Line 2377

````cpp
/// listeners' rings, the selected creature's reach and ring, and TERRAIN's outlines of the rocks. A circle
````

Before: `void explain_discs(kinetra::ui::Frame &frame, const Application &application, const kinetra::Camera2D &camera,`

## Line 2378

````cpp
/// registers filled, so they go beneath everything that lies on the ground, which keeps its own card inside
````

Before: `void explain_discs(kinetra::ui::Frame &frame, const Application &application, const kinetra::Camera2D &camera,`

## Line 2379

````cpp
/// one.
````

Before: `void explain_discs(kinetra::ui::Frame &frame, const Application &application, const kinetra::Camera2D &camera,`

## Line 2398

````cpp
// TERRAIN's outline of a rock: a disc a line's reach wider than the rock, so its rim
````

Before: `if (application.debug && application.layers.terrain && !world.open_terrain())`

## Line 2399

````cpp
// outside the rock answers TERRAIN, also inside another circle, and the rock keeps its own card.
````

Before: `if (application.debug && application.layers.terrain && !world.open_terrain())`

## Line 2405

````cpp
/// Registers the lines of the debug layers and the selection, over the ground and beneath the
````

Before: `void explain_lines(kinetra::ui::Frame &frame, const Application &application, const kinetra::Camera2D &camera,`

## Line 2406

````cpp
/// creatures' bodies, so a body keeps its card under its own lines: TERRAIN's outlines of walls
````

Before: `void explain_lines(kinetra::ui::Frame &frame, const Application &application, const kinetra::Camera2D &camera,`

## Line 2407

````cpp
/// and of the open world's squares as their edges, so what they outline keeps its card, then
````

Before: `void explain_lines(kinetra::ui::Frame &frame, const Application &application, const kinetra::Camera2D &camera,`

## Line 2408

````cpp
/// velocities, goals, the call's links and the selected creature's goal and attention.
````

Before: `void explain_lines(kinetra::ui::Frame &frame, const Application &application, const kinetra::Camera2D &camera,`

## Line 2455

````cpp
// Computed again for the attention, as draw_brain() does: one creature a frame.
````

Before: `const auto state = brain_state(application, *chosen);`

## Line 2463

````cpp
/// Registers the box `area` of the world with `card`.
````

Before: `void explain_box(kinetra::ui::Frame &frame, kinetra::Aabb area, std::string_view card) {`

## Line 2469

````cpp
/// Registers the disc of `radius` around `center` with `card`.
````

Before: `void explain_disc(kinetra::ui::Frame &frame, Vec2 center, float radius, std::string_view card) {`

## Line 2475

````cpp
/// Lists in `live`, when given, the entries `frame` registered from `first` on as pieces of the
````

Before: `void note_camp(const kinetra::ui::Frame &frame, std::vector<LiveObject> *live, std::size_t first,`

## Line 2476

````cpp
/// camp at `camp` in World::camps().
````

Before: `void note_camp(const kinetra::ui::Frame &frame, std::vector<LiveObject> *live, std::size_t first,`

## Line 2484

````cpp
/// Registers the ground of the camps as draw_camp_grounds() draws it: a working kiln's smoke,
````

Before: `void explain_camp_grounds(kinetra::ui::Frame &frame, const World &world, std::vector<LiveObject> *live) {`

## Line 2485

````cpp
/// a fire's light, then each camp's trodden ground, the shelter of its huts and its field,
````

Before: `void explain_camp_grounds(kinetra::ui::Frame &frame, const World &world, std::vector<LiveObject> *live) {`

## Line 2486

````cpp
/// each listed in `live` as its camp's.
````

Before: `void explain_camp_grounds(kinetra::ui::Frame &frame, const World &world, std::vector<LiveObject> *live) {`

## Line 2513

````cpp
/// Registers what stands in the camps as draw_camps() draws it: the pile, the hearth, the
````

Before: `void explain_camps(kinetra::ui::Frame &frame, const World &world, std::vector<LiveObject> *live) {`

## Line 2514

````cpp
/// fire, the huts, the kiln, the mine, the engine and the waiting carts, each listed in `live`
````

Before: `void explain_camps(kinetra::ui::Frame &frame, const World &world, std::vector<LiveObject> *live) {`

## Line 2515

````cpp
/// as its camp's.
````

Before: `void explain_camps(kinetra::ui::Frame &frame, const World &world, std::vector<LiveObject> *live) {`

## Line 2551

````cpp
/// Registers what `creature` carries as draw_meadow() draws it after its body, `radius` wide
````

Before: `void explain_carried(kinetra::ui::Frame &frame, const Application &application, const Creature &creature,`

## Line 2552

````cpp
/// with `core` along its spine: the spark of fire, its cart, its stones or wedge, and its load.
````

Before: `void explain_carried(kinetra::ui::Frame &frame, const Application &application, const Creature &creature,`

## Line 2579

````cpp
/// The sense groups of the brain panel, in its rows, each with its card: the rows of a group
````

Before: `struct SenseGroup {`

## Line 2580

````cpp
/// mean the same thing for another sector or axis.
````

Before: `struct SenseGroup {`

## Line 2597

````cpp
/// Registers the brain panel of `creature` as draw_brain() draws it: the panel, its title, its
````

Before: `void explain_brain(kinetra::ui::Frame &frame, const Application &application, const Creature &creature,`

## Line 2598

````cpp
/// buttons, the sense groups, the weights, the hidden units and the actions; a mind's attention,
````

Before: `void explain_brain(kinetra::ui::Frame &frame, const Application &application, const Creature &creature,`

## Line 2599

````cpp
/// and the TD error while it shows.
````

Before: `void explain_brain(kinetra::ui::Frame &frame, const Application &application, const Creature &creature,`

## Line 2632

````cpp
// The units with a mind's frame, time constant and drive square beside each.
````

Before: `const auto top = brain_unit(viewport, 0), bottom = brain_unit(viewport, hidden_count - 1);`

## Line 2642

````cpp
// Its square, and its name under it.
````

Before: `frame.explain({{at.x - width / 2, at.y - half_node}, {width, half_node + 17}}, action_cards[o]);`

## Line 2650

````cpp
// namespace
````

Before: `PlayAction tool_action(HandTool tool) {`

## Line 2673

````cpp
// A drag pans by touch only: the right button places the hand's tool (#1053).
````

Before: `result.pan = {};`

## Line 2710

````cpp
// Between the inner edges of the left corner's controls and the right corner's.
````

Before: `float left = 0, right = viewport.x;`

## Line 2717

````cpp
// The tools' names beside their buttons (#1053) are the controls' too.
````

Before: `const float name_scale = kinetra::DebugMenu::scale(viewport);`

## Line 2745

````cpp
// The census panel as the default theme lays it out (the runtime's theme by default).
````

Before: `const float census = census_layout(census_panel(application), kinetra::ui::default_theme(),`

## Line 2790

````cpp
/// The crafts in words, in the ladder's order.
````

Before: `constexpr std::array<std::string_view, craft_count> craft_words{`

## Line 2794

````cpp
/// The crafts of the bits of `known` (a bit per Craft) in words, in the ladder's order,
````

Before: `std::string crafts_in_words(std::uint8_t known, std::string_view none) {`

## Line 2795

````cpp
/// separated by commas; `none` when it holds none.
````

Before: `std::string crafts_in_words(std::uint8_t known, std::string_view none) {`

## Line 2803

````cpp
// namespace
````

Before: `std::vector<FeedEntry> chronicle_feed(std::span<const Event> chronicle, float now, float tick_seconds,`

## Line 2889

````cpp
// The rows, as kinetra::ui::panel() leaves them: below the title bar, inside the padding.
````

Before: `float top = bottom - height + row + pad;`

## Line 2958

````cpp
// As draw_meadow() draws them: the ground, which the habitat's card explains, and what lies
````

Before: `box(world.open_terrain() ? camera_view(camera) : world.bounds(), configuration_card(configuration));`

## Line 2959

````cpp
// on it, then the creatures.
````

Before: `box(world.open_terrain() ? camera_view(camera) : world.bounds(), configuration_card(configuration));`

## Line 2970

````cpp
// The overlays' cells and lines lie over the ground, beneath what stands on it.
````

Before: `if (application.debug && application.overlays.any()) {`

## Line 2999

````cpp
// The circles of the layers and the selection lie over the ground's areas and beneath what
````

Before: `const auto *chosen = application.chosen();`

## Line 3000

````cpp
// lies on them, their lines over it (explain_discs(), explain_lines()).
````

Before: `const auto *chosen = application.chosen();`

## Line 3001

````cpp
// As render(): the creature a line's camera follows by itself is not inspected.
````

Before: `const auto *chosen = application.chosen();`

## Line 3068

````cpp
// As draw_line() draws them: the ring, the names, the first child's mark.
````

Before: `if (const auto *followed = application.selected()) {`

## Line 3087

````cpp
// The screen, as render() draws it.
````

Before: `if (application.statistics) {`

## Line 3171

````cpp
// Where draw_drought_countdown() puts it: under FIRE's feedback when that shows.
````

Before: `const float width = kinetra::text_width(text);`

## Line 3180

````cpp
// The touch controls, over the statistics and under the menu, as render() draws them: the
````

Before: `if (touch_shown(controls)) {`

## Line 3181

````cpp
// move stick, then the tool buttons (touch_controls()).
````

Before: `if (touch_shown(controls)) {`

## Line 3188

````cpp
// HUNTERS' button where the world does not offer it says why, as its toolbar cell does.
````

Before: `constexpr std::size_t hunters_button = 5;`

## Line 3197

````cpp
// Each tool's name beside its button explains as the button does.
````

Before: `std::size_t button = 1;`

## Line 3218

````cpp
// namespace evo
````
