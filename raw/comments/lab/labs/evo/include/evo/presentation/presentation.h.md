# Comments of labs/evo/include/evo/presentation/presentation.h

Raw material, not published: the comments removed from `labs/evo/include/evo/presentation/presentation.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 28

````cpp
/// Evo's own actions, beyond the Lab's move, which pans the free camera, and the Lab's time
````

Before: `enum class PlayAction {`

## Line 29

````cpp
/// keys, which the session reads itself (kinetra_lab::read_time_keys()).
````

Before: `enum class PlayAction {`

## Line 31

````cpp
/// 1 to 5, or the tool buttons on a touch screen: pick FOOD, FIRE, STONE, DROUGHT or
````

Before: `food,`

## Line 32

````cpp
/// HUNTERS (the digit of hand_tools' index, tool_keys). A tap on the meadow while a finger
````

Before: `food,`

## Line 33

````cpp
/// holds a tool button uses that tool there, as a right click does.
````

Before: `food,`

## Line 39

````cpp
/// G, or the `G` button above the move stick on a touch screen: center the camera on the
````

Before: `next_cluster,`

## Line 40

````cpp
/// next group of creatures, largest first (Commands::next_cluster, #631).
````

Before: `next_cluster,`

## Line 45

````cpp
/// The action that picks `tool`.
````

Before: `PlayAction tool_action(HandTool tool);`

## Line 47

````cpp
/// How a drought shows over the whole world (#694, choice U2), the one switch point of that
````

Before: `enum class DroughtLook : std::uint8_t { frame, wash, quiet };`

## Line 48

````cpp
/// choice: `frame` draws a band of the drought's color along the window's edges, thin while
````

Before: `enum class DroughtLook : std::uint8_t { frame, wash, quiet };`

## Line 49

````cpp
/// DROUGHT is selected and ready, wider while a drought runs; `wash` tints the whole view in
````

Before: `enum class DroughtLook : std::uint8_t { frame, wash, quiet };`

## Line 50

````cpp
/// it, lightly as the preview and more while one runs; `quiet` marks the world not at all, so
````

Before: `enum class DroughtLook : std::uint8_t { frame, wash, quiet };`

## Line 51

````cpp
/// only the hint, the button's draining bar and the countdown tell. All three keep the
````

Before: `enum class DroughtLook : std::uint8_t { frame, wash, quiet };`

## Line 52

````cpp
/// countdown at the top right (Application::drought_countdown()) and the bar. `frame`,
````

Before: `enum class DroughtLook : std::uint8_t { frame, wash, quiet };`

## Line 53

````cpp
/// the user's pick of 2026-12-12: it says "everywhere" without covering the plants a viewer watches dry out.
````

Before: `enum class DroughtLook : std::uint8_t { frame, wash, quiet };`

## Line 56

````cpp
/// How HUNTERS' preview shows the pack a right click releases (#694, choice U2), the one switch
````

Before: `enum class PackLook : std::uint8_t { figures, number, hint };`

## Line 57

````cpp
/// point of that choice: `figures` draws each hunter of the pack (HandPreview::pack) as a hunter
````

Before: `enum class PackLook : std::uint8_t { figures, number, hint };`

## Line 58

````cpp
/// is drawn, a ring around a dark core, in a row across the upper half of the preview's ring; `number` writes
````

Before: `enum class PackLook : std::uint8_t { figures, number, hint };`

## Line 59

````cpp
/// the pack's size large in the ring's middle; `hint` names it beside the pointer, "RIGHT
````

Before: `enum class PackLook : std::uint8_t { figures, number, hint };`

## Line 60

````cpp
/// CLICK: 3 HUNTERS". All three draw the ring the pack lands in, in the hunters' rim color.
````

Before: `enum class PackLook : std::uint8_t { figures, number, hint };`

## Line 61

````cpp
/// `figures`, the user's pick of 2026-12-12: the pack reads as creatures before a word is read.
````

Before: `enum class PackLook : std::uint8_t { figures, number, hint };`

## Line 64

````cpp
/// The share of a long press (kinetra::LongPress) from which its ring shows: a quick tap
````

Before: `inline constexpr float hold_ring_from = 0.25f;`

## Line 65

````cpp
/// flashes none.
````

Before: `inline constexpr float hold_ring_from = 0.25f;`

## Line 67

````cpp
/// The ring around a finger held on the meadow at `at` (logical window pixels), filled to
````

Before: `void draw_hold_ring(kinetra::Runtime &runtime, kinetra::Vec2 at, float share);`

## Line 68

````cpp
/// `share` of the hold that places the hand's tool (#1053), in the accent color.
````

Before: `void draw_hold_ring(kinetra::Runtime &runtime, kinetra::Vec2 at, float share);`

## Line 70

````cpp
/// Whether the screen point `at` lies on a tool's name beside its touch button (#1053), while
````

Before: `bool on_tool_name(const kinetra::ui::TouchControls<PlayAction> &controls, const kinetra::ui::Theme &theme,`

## Line 71

````cpp
/// `controls` show in a window of `viewport` drawn in `theme`: a hold there is no placement.
````

Before: `bool on_tool_name(const kinetra::ui::TouchControls<PlayAction> &controls, const kinetra::ui::Theme &theme,`

## Line 74

````cpp
/// Evo's bindings: the Lab's move (WASD or the arrow keys, kinetra_lab::bindings()) and the
````

Before: `const kinetra::Bindings<PlayAction> &bindings();`

## Line 75

````cpp
/// keys of PlayAction, written out so they do not follow Kinetra's defaults. No mouse button
````

Before: `const kinetra::Bindings<PlayAction> &bindings();`

## Line 76

````cpp
/// pans (Bindings::pan is empty): the right button places the hand's tool, so a drag pans by
````

Before: `const kinetra::Bindings<PlayAction> &bindings();`

## Line 77

````cpp
/// one finger only (#1053).
````

Before: `const kinetra::Bindings<PlayAction> &bindings();`

## Line 79

````cpp
/// Evo's on-screen controls for touch: the move stick bottom left, which pans; bottom right
````

Before: `kinetra::ui::TouchControls<PlayAction> touch_controls();`

## Line 80

````cpp
/// FOOD `1` in the corner, then upward FIRE `2`, STONE `3`, DROUGHT `4` and HUNTERS `5` on
````

Before: `kinetra::ui::TouchControls<PlayAction> touch_controls();`

## Line 81

````cpp
/// top; NEXT GROUP `G` above the stick. The pause is the toolbar's (kinetra::SettingsOverlay).
````

Before: `kinetra::ui::TouchControls<PlayAction> touch_controls();`

## Line 82

````cpp
/// explain_screen() gives the controls their cards in this order: keep the two the same.
````

Before: `kinetra::ui::TouchControls<PlayAction> touch_controls();`

## Line 85

````cpp
/// The body color of a creature of `tribe` at full energy; one hue per tribe, the default
````

Before: `kinetra::Color tribe_color(std::uint8_t tribe);`

## Line 86

````cpp
/// theme's categories, repeating after eight.
````

Before: `kinetra::Color tribe_color(std::uint8_t tribe);`

## Line 88

````cpp
/// The rim of `creature` in `theme`: a hunter's is the theme's danger color, the census's and the
````

Before: `kinetra::Color rim_color(const kinetra::ui::Theme &theme, const Creature &creature);`

## Line 89

````cpp
/// population graph's color for hunters, whatever tribe schooled it; a grazer's is tribe_color().
````

Before: `kinetra::Color rim_color(const kinetra::ui::Theme &theme, const Creature &creature);`

## Line 91

````cpp
/// The color of a creature of `tribe` with `body` at full energy: its tribe's color turned
````

Before: `kinetra::Color creature_color(std::uint8_t tribe, const Body &body);`

## Line 92

````cpp
/// around the color wheel by its hue (evo::Body::hue), with the same saturation and value;
````

Before: `kinetra::Color creature_color(std::uint8_t tribe, const Body &body);`

## Line 93

````cpp
/// exactly its tribe's color at a hue of 0.
````

Before: `kinetra::Color creature_color(std::uint8_t tribe, const Body &body);`

## Line 96

````cpp
/// The points a creature's body is drawn through, from its head to its tail: on its facing
````

Before: `inline constexpr std::size_t spine_beads = 5;`

## Line 97

````cpp
/// for a long body, `core` (the distance from its middle to the center of each round end) each
````

Before: `inline constexpr std::size_t spine_beads = 5;`

## Line 98

````cpp
/// way of its pose, its tail bent sideways by its gait's `phase` up to tail_swing body radii
````

Before: `inline constexpr std::size_t spine_beads = 5;`

## Line 99

````cpp
/// (`radius`); all at its pose for a round body (`core` 0 or less). At phase 0 it is straight.
````

Before: `inline constexpr std::size_t spine_beads = 5;`

## Line 100

````cpp
/// The whole body shifts to its left by its lean (Pose::lean, a share of up to 0.3 radii),
````

Before: `inline constexpr std::size_t spine_beads = 5;`

## Line 101

````cpp
/// into its turn, over limbs that stay; a long body's tail also bends to its right by its
````

Before: `inline constexpr std::size_t spine_beads = 5;`

## Line 102

````cpp
/// swing (Pose::swing, a share of up to 0.8 radii), to the outside of a turn to its left.
````

Before: `inline constexpr std::size_t spine_beads = 5;`

## Line 106

````cpp
/// The centers of a creature's limbs: four legs at the edge of a round body (`core` 0 or less)
````

Before: `struct Limbs {`

## Line 107

````cpp
/// that swing forward and back by its gait's `phase`, the diagonal pairs together as in a trot,
````

Before: `struct Limbs {`

## Line 108

````cpp
/// or two fins at the shoulders of a long body that row the same way. At phase 0 they stand in
````

Before: `struct Limbs {`

## Line 109

````cpp
/// their middle place.
````

Before: `struct Limbs {`

## Line 122

````cpp
/// Screen rectangles shared by the rendered panel and its pointer controls.
````

Before: `BrainPanel brain_panel(kinetra::Vec2 viewport);`

## Line 125

````cpp
/// The screen center of hidden unit `unit`'s square in the brain panel. A mind's slow unit, of
````

Before: `kinetra::Vec2 brain_unit(kinetra::Vec2 viewport, std::size_t unit);`

## Line 126

````cpp
/// a time constant of two decisions or more, has a frame in slow_unit_color around it and its
````

Before: `kinetra::Vec2 brain_unit(kinetra::Vec2 viewport, std::size_t unit);`

## Line 127

````cpp
/// time constant beside it; a small square right of every mind's unit shows what it leaks
````

Before: `kinetra::Vec2 brain_unit(kinetra::Vec2 viewport, std::size_t unit);`

## Line 128

````cpp
/// toward, the input it trails.
````

Before: `kinetra::Vec2 brain_unit(kinetra::Vec2 viewport, std::size_t unit);`

## Line 130

````cpp
/// The color of a slow unit's frame in the brain panel.
````

Before: `inline constexpr kinetra::Color slow_unit_color{0.35f, 0.95f, 0.75f};`

## Line 133

````cpp
/// Where a mind's attention is listed, below the brain panel: a row per object slot with its
````

Before: `kinetra::Aabb attention_panel(kinetra::Vec2 viewport);`

## Line 134

````cpp
/// kind, its weight as a number and as a bar, the slot with the most attention in
````

Before: `kinetra::Aabb attention_panel(kinetra::Vec2 viewport);`

## Line 135

````cpp
/// attention_color. In the habitat a line of attention_color runs from a selected mind to the
````

Before: `kinetra::Aabb attention_panel(kinetra::Vec2 viewport);`

## Line 136

````cpp
/// object it attends to most, as wide as one pixel plus six times its weight.
````

Before: `kinetra::Aabb attention_panel(kinetra::Vec2 viewport);`

## Line 138

````cpp
/// The color of a mind's attention in the habitat and the panel: white, apart from the blue
````

Before: `inline constexpr kinetra::Color attention_color{1, 1, 1};`

## Line 139

````cpp
/// of a negative weight, which the old magenta matched for protans, and from the gold line to
````

Before: `inline constexpr kinetra::Color attention_color{1, 1, 1};`

## Line 140

````cpp
/// the selected creature's attractor, which starts at the same creature (SMB-M87/Kinetra-Lab#501).
````

Before: `inline constexpr kinetra::Color attention_color{1, 1, 1};`

## Line 141

````cpp
/// It is the white of the selection ring on purpose: the line starts inside that ring and
````

Before: `inline constexpr kinetra::Color attention_color{1, 1, 1};`

## Line 142

````cpp
/// belongs to the selected creature, and a ring and a line do not read as one another.
````

Before: `inline constexpr kinetra::Color attention_color{1, 1, 1};`

## Line 144

````cpp
/// The color of the line from a selected creature to its attractor, and of the panel's
````

Before: `inline constexpr kinetra::Color attractor_color{0.95f, 0.85f, 0.35f};`

## Line 145

````cpp
/// locked button and name field.
````

Before: `inline constexpr kinetra::Color attractor_color{0.95f, 0.85f, 0.35f};`

## Line 148

````cpp
/// The colors of a selected creature's brain panel and lines, told apart under normal,
````

Before: `namespace brain_color {`

## Line 149

````cpp
/// protan, deutan and tritan vision (kinetra::find_clash, labs/shared/tests/palette_tests.cpp):
````

Before: `namespace brain_color {`

## Line 150

````cpp
/// a positive value orange, a negative one blue, a slow unit's frame, the attention and the
````

Before: `namespace brain_color {`

## Line 151

````cpp
/// line to the attractor.
````

Before: `namespace brain_color {`

## Line 154

````cpp
/// Every color of the panel and lines: positive, negative, slow unit, attention, then attractor.
````

Before: `inline constexpr std::array all{positive, negative, slow_unit_color, attention_color, attractor_color};`

## Line 156

````cpp
// namespace brain_color
````

Before: `kinetra::Color signed_color(float value);`

## Line 158

````cpp
/// The brain panel's color of `value`: brain_color::positive for a positive value,
````

Before: `kinetra::Color signed_color(float value);`

## Line 159

````cpp
/// brain_color::negative for a negative one, brighter the nearer its size is to one.
````

Before: `kinetra::Color signed_color(float value);`

## Line 162

````cpp
/// In a world with reward (#651 step 3), the brain panel of a selected mind flashes the error
````

Before: `inline constexpr kinetra::Color surprise_better_color{0.30f, 0.95f, 0.35f};`

## Line 163

````cpp
/// of its last expectation (MindState::surprise): a frame three pixels wide around the panel,
````

Before: `inline constexpr kinetra::Color surprise_better_color{0.30f, 0.95f, 0.35f};`

## Line 164

````cpp
/// in surprise_better_color when the decision went better than its critic expected and in
````

Before: `inline constexpr kinetra::Color surprise_better_color{0.30f, 0.95f, 0.35f};`

## Line 165

````cpp
/// surprise_worse_color when worse, as bright as the error's size up to one, and the error as a
````

Before: `inline constexpr kinetra::Color surprise_better_color{0.30f, 0.95f, 0.35f};`

## Line 166

````cpp
/// number below the actions. Under calm mode (kinetra::ui::Motion::flashes off) the frame holds
````

Before: `inline constexpr kinetra::Color surprise_better_color{0.30f, 0.95f, 0.35f};`

## Line 167

````cpp
/// steady: the full color of the error's sign, whatever its size (surprise_color()).
````

Before: `inline constexpr kinetra::Color surprise_better_color{0.30f, 0.95f, 0.35f};`

## Line 171

````cpp
/// The color of the brain panel's surprise frame and number for the error `surprise`: as bright
````

Before: `kinetra::Color surprise_color(float surprise, bool flashes);`

## Line 172

````cpp
/// as its size up to one while `flashes` holds, the full color of its sign otherwise.
````

Before: `kinetra::Color surprise_color(float surprise, bool flashes);`

## Line 175

````cpp
/// The size of a camp's flame at the world's tick `ticks`, as a share of its full size: two
````

Before: `float flame_flicker(std::uint64_t ticks, bool flashes);`

## Line 176

````cpp
/// sizes in turn, a tenth of a second each, while `flashes` holds; the full size, burning
````

Before: `float flame_flicker(std::uint64_t ticks, bool flashes);`

## Line 177

````cpp
/// steady, under calm mode.
````

Before: `float flame_flicker(std::uint64_t ticks, bool flashes);`

## Line 180

````cpp
/// The flows panel of a world of flow (#653 step 3), drawn with the statistics at the bottom
````

Before: `struct FlowsPanel {`

## Line 181

````cpp
/// left, above the lines of the statistics, once a whole simulated minute has run
````

Before: `struct FlowsPanel {`

## Line 182

````cpp
/// (Application::minute_flows()): a title with the minute, the day and the temperature; a row of four boxes,
````

Before: `struct FlowsPanel {`

## Line 183

````cpp
/// light, plants, grazers and hunters, with a band between each two as tall as the energy that passed in that
````

Before: `struct FlowsPanel {`

## Line 184

````cpp
/// minute (the light the plants took, the fruit the grazers took in, the catches the hunters took in); below
````

Before: `struct FlowsPanel {`

## Line 185

````cpp
/// the last three, bands down to a bar of the litter (what died) and through it to a bar of the heat (what
````

Before: `struct FlowsPanel {`

## Line 186

````cpp
/// was burnt), and one from the litter to the heat (its decay); a line of the soil's grains with what
````

Before: `struct FlowsPanel {`

## Line 187

````cpp
/// weathered and was lost; and the trophic efficiency of each level as one in so many. Before its first
````

Before: `struct FlowsPanel {`

## Line 188

````cpp
/// minute it is a title only.
````

Before: `struct FlowsPanel {`

## Line 191

````cpp
/// Light, plants, grazers and hunters, and the litter's and the heat's bars.
````

Before: `std::array<kinetra::Aabb, 4> boxes;`

## Line 195

````cpp
/// The highest line of the statistics (kinetra::hud::draw_line, counted up from the bottom) that
````

Before: `int statistics_lines(const World &world);`

## Line 196

````cpp
/// `world` can draw on: 2, 3 with a rift, 4 with tools, 5 when it settles; the census panel keeps
````

Before: `int statistics_lines(const World &world);`

## Line 197

````cpp
/// above it, whether or not the line is drawn yet, so it does not jump.
````

Before: `int statistics_lines(const World &world);`

## Line 199

````cpp
/// The panel's rectangles, its bottom a few pixels above `bottom`, the top of the
````

Before: `inline constexpr float flows_panel_clear_top = 48;`

## Line 200

````cpp
/// census panel below it; nothing when it would reach above `clear_top`: flows_panel_clear_top,
````

Before: `inline constexpr float flows_panel_clear_top = 48;`

## Line 201

````cpp
/// the top bar that the window's tools keep, or under the open world's map (map_clear_top()).
````

Before: `inline constexpr float flows_panel_clear_top = 48;`

## Line 204

````cpp
/// The height in pixels of a band for `flow` when the largest of its minute is `largest`: by
````

Before: `float flows_band(double flow, double largest);`

## Line 205

````cpp
/// the square root of their ratio, so the hunters' catches show beside the light, from one
````

Before: `float flows_band(double flow, double largest);`

## Line 206

````cpp
/// flows_band_least up to flows_band_most pixels; none for no flow.
````

Before: `float flows_band(double flow, double largest);`

## Line 209

````cpp
/// The colors of the panel's boxes, bands and bars.
````

Before: `inline constexpr kinetra::Color light_flow_color{0.95f, 0.85f, 0.35f}, plants_flow_color{0.30f, 0.70f, 0.25f},`

## Line 214

````cpp
/// The name of origin of `tribe` in `world`: in a world of graduates (a grazer founder of a tribe
````

Before: `std::string tribe_origin(const World &world, std::uint8_t tribe);`

## Line 215

````cpp
/// past the three labs', as the open world's) the habitat whose school its founders went to,
````

Before: `std::string tribe_origin(const World &world, std::uint8_t tribe);`

## Line 216

````cpp
/// Meadow, Maze, Rift or Open; otherwise the lab whose school they went to, Demo, Dotio or i4sim;
````

Before: `std::string tribe_origin(const World &world, std::uint8_t tribe);`

## Line 217

````cpp
/// `Tribe <number>` past those.
````

Before: `std::string tribe_origin(const World &world, std::uint8_t tribe);`

## Line 219

````cpp
/// Whom a line of the chronicle is about: in a world of one line once its founder has a name,
````

Before: `std::string feed_origin(const Application &application, std::uint8_t tribe);`

## Line 220

````cpp
/// the line by that name, "Yara's line" (#1050); else tribe_origin().
````

Before: `std::string feed_origin(const Application &application, std::uint8_t tribe);`

## Line 223

````cpp
/// One living tribe in the census panel: its number, its name of origin (tribe_origin()), its
````

Before: `struct CensusTribe {`

## Line 224

````cpp
/// living grazers, and the crafts any of them knows, a bit per Craft.
````

Before: `struct CensusTribe {`

## Line 231

````cpp
/// What the census panel shows: a row per living tribe in the order of their numbers, the
````

Before: `struct CensusPanel {`

## Line 232

````cpp
/// hunters (a row only while any live), and the food lying in the world with the births and
````

Before: `struct CensusPanel {`

## Line 233

````cpp
/// deaths of the last simulated minute; `crafts` is how many rungs of the ladder each tribe's
````

Before: `struct CensusPanel {`

## Line 234

````cpp
/// row shows as icons, zero outside a settling world.
````

Before: `struct CensusPanel {`

## Line 239

````cpp
/// Per simulated minute, over the history's last minute (less while it is younger; zero
````

Before: `float births_per_minute{}, deaths_per_minute{};`

## Line 240

````cpp
/// before its second sample).
````

Before: `float births_per_minute{}, deaths_per_minute{};`

## Line 244

````cpp
/// The text of the census panel's last three rows, as kinetra::ui::named_bar_text() writes
````

Before: `std::array<std::string, 3> census_rates_text(const CensusPanel &panel);`

## Line 245

````cpp
/// them: `Food 120 pieces`, `Births 4.5 per minute`, `Deaths 3 per minute`.
````

Before: `std::array<std::string, 3> census_rates_text(const CensusPanel &panel);`

## Line 250

````cpp
/// Where the census panel draws at `scale` (kinetra::DebugMenu::scale()) with `theme`'s metrics:
````

Before: `struct CensusLayout {`

## Line 251

````cpp
/// at the left margin, its bottom at `bottom`; a title bar, then one row each for the tribes,
````

Before: `struct CensusLayout {`

## Line 252

````cpp
/// the hunters while they live and the three rates. A tribe's row has its swatch, its named bar
````

Before: `struct CensusLayout {`

## Line 253

````cpp
/// and, in a settling world, an icon per rung of the ladder.
````

Before: `struct CensusLayout {`

## Line 257

````cpp
/// Per tribe, the icon of each rung shown, in the order of the ladder.
````

Before: `std::vector<std::vector<kinetra::ui::Rect>> crafts;`

## Line 264

````cpp
/// The census panel's width in panel pixels, before the scale.
````

Before: `inline constexpr float census_width = 236;`

## Line 267

````cpp
/// The top, in screen pixels, of what the statistics take at the bottom of `viewport`: the census
````

Before: `float statistics_top(const Application &application, kinetra::Vec2 viewport,`

## Line 268

````cpp
/// panel above their highest line (statistics_lines()), the population graph and the flows panel; the bottom
````

Before: `float statistics_top(const Application &application, kinetra::Vec2 viewport,`

## Line 269

````cpp
/// of the viewport while Application::statistics is off. While `controls` show, only the
````

Before: `float statistics_top(const Application &application, kinetra::Vec2 viewport,`

## Line 270

````cpp
/// statistics' lines, between them (statistics_place()).
````

Before: `float statistics_top(const Application &application, kinetra::Vec2 viewport,`

## Line 275

````cpp
/// Where the statistics' lines are drawn: the left edge of their text and its scale. At the
````

Before: `struct StatisticsPlace {`

## Line 276

````cpp
/// left margin at kinetra::hud::text_scale; while `controls` show, centered between the left
````

Before: `struct StatisticsPlace {`

## Line 277

````cpp
/// and the right corner's controls and the tools' names beside them (drawn in `theme`), scaled
````

Before: `struct StatisticsPlace {`

## Line 278

````cpp
/// down where the widest line would not fit there.
````

Before: `struct StatisticsPlace {`

## Line 282

````cpp
/// The top of HUD line `line` (1 is the lowest) at this scale in `viewport`: exactly
````

Before: `float line_top(kinetra::Vec2 viewport, int line) const;`

## Line 283

````cpp
/// kinetra::hud::line_top() at text_scale.
````

Before: `float line_top(kinetra::Vec2 viewport, int line) const;`

## Line 290

````cpp
/// The chronicle feed (#629): how many of the newest events it shows, and how its entries fade
````

Before: `inline constexpr std::size_t feed_length = 5;`

## Line 291

````cpp
/// with age: whole for feed_hold_seconds of simulated time, then over feed_fade_seconds (times
````

Before: `inline constexpr std::size_t feed_length = 5;`

## Line 292

````cpp
/// the theme's Motion::transition_scale) down to feed_faintest, where they stay.
````

Before: `inline constexpr std::size_t feed_length = 5;`

## Line 295

````cpp
/// The alpha of a feed entry `age` simulated seconds old under `motion`; always 1 when
````

Before: `float feed_alpha(float age, const kinetra::ui::Motion &motion);`

## Line 296

````cpp
/// transitions end at once (calm motion), so nothing in the feed changes but its entries.
````

Before: `float feed_alpha(float age, const kinetra::ui::Motion &motion);`

## Line 299

````cpp
/// One entry of the chronicle feed: when the event happened in simulated seconds, its alpha
````

Before: `struct FeedEntry {`

## Line 300

````cpp
/// (feed_alpha()), its tribe, what the tribe did (`found the wheel`, without the tribe's name),
````

Before: `struct FeedEntry {`

## Line 301

````cpp
/// the card that names its kind, and whether it is a discovery, which alone stands out.
````

Before: `struct FeedEntry {`

## Line 310

````cpp
/// The feed of `chronicle` at simulated second `now`, ticks of `tick_seconds`: its last
````

Before: `std::vector<FeedEntry> chronicle_feed(std::span<const Event> chronicle, float now, float tick_seconds,`

## Line 311

````cpp
/// feed_length events, newest first.
````

Before: `std::vector<FeedEntry> chronicle_feed(std::span<const Event> chronicle, float now, float tick_seconds,`

## Line 314

````cpp
/// The card that names events of `kind`: `evo.chronicle.<kind>`.
````

Before: `std::string_view event_card(EventKind kind);`

## Line 316

````cpp
/// The time of a feed entry as the feed writes it: `125 s`.
````

Before: `std::string feed_time(float seconds);`

## Line 319

````cpp
/// The clock of a world with nights as the window says it under the ladder (#1048): NIGHT 1
````

Before: `std::string night_clock_text(const World::NightClock &clock);`

## Line 320

````cpp
/// DAWN IN 0:43 by night, DAY 2  NIGHT IN 3:20 by day.
````

Before: `std::string night_clock_text(const World::NightClock &clock);`

## Line 323

````cpp
/// Where the chronicle feed draws `entries` rows at `scale` with `theme`'s metrics: a panel at
````

Before: `struct FeedLayout {`

## Line 324

````cpp
/// the right edge, right above the population graph, a row per entry. With `brain_shown` it
````

Before: `struct FeedLayout {`

## Line 325

````cpp
/// gives way to the brain and attention panels: nothing when it would reach up into them.
````

Before: `struct FeedLayout {`

## Line 332

````cpp
/// The feed panel's width in panel pixels, before the scale.
````

Before: `inline constexpr float feed_width = 260;`

## Line 335

````cpp
/// The rows of the overlays' legend for what `application` shows over `view` (#629): for
````

Before: `std::vector<kinetra::ui::LegendRow> overlay_legend_rows(const Application &application,`

## Line 336

````cpp
/// each overlay switched on (Application::overlays) a row per color it draws, the colors from
````

Before: `std::vector<kinetra::ui::LegendRow> overlay_legend_rows(const Application &application,`

## Line 337

````cpp
/// `theme`'s categories (`danger` and `on` for energy), `on` unless the row's label is in
````

Before: `std::vector<kinetra::ui::LegendRow> overlay_legend_rows(const Application &application,`

## Line 338

````cpp
/// Application::legend_hidden, and `nothing` saying why while the overlay draws nothing there.
````

Before: `std::vector<kinetra::ui::LegendRow> overlay_legend_rows(const Application &application,`

## Line 339

````cpp
/// Territory has a row per tribe it shows, in the tribe's census color. Empty while
````

Before: `std::vector<kinetra::ui::LegendRow> overlay_legend_rows(const Application &application,`

## Line 340

````cpp
/// Application::debug is off or no overlay is on.
````

Before: `std::vector<kinetra::ui::LegendRow> overlay_legend_rows(const Application &application,`

## Line 343

````cpp
/// The width in panel pixels, before the scale, of a legend of `rows` in `theme`: room for its
````

Before: `float overlay_legend_width(const kinetra::ui::Theme &theme, std::span<const kinetra::ui::LegendRow> rows);`

## Line 344

````cpp
/// title and for each row's swatch, label, note (kinetra::ui::legend_note()) and check, as
````

Before: `float overlay_legend_width(const kinetra::ui::Theme &theme, std::span<const kinetra::ui::LegendRow> rows);`

## Line 345

````cpp
/// kinetra::ui::legend() lays them out, and never less than 160.
````

Before: `float overlay_legend_width(const kinetra::ui::Theme &theme, std::span<const kinetra::ui::LegendRow> rows);`

## Line 347

````cpp
/// Where the overlays' legend of `rows` lies in `viewport`, in screen pixels: at the left edge
````

Before: `kinetra::ui::Rect overlay_legend_rect(const Application &application, const kinetra::ui::Theme &theme,`

## Line 348

````cpp
/// below the top row, as wide as overlay_legend_width() says, its bottom above the statistics
````

Before: `kinetra::ui::Rect overlay_legend_rect(const Application &application, const kinetra::ui::Theme &theme,`

## Line 349

````cpp
/// (statistics_top()); rows that do not fit are left out.
````

Before: `kinetra::ui::Rect overlay_legend_rect(const Application &application, const kinetra::ui::Theme &theme,`

## Line 352

````cpp
/// Gives a press of `input` on the overlays' legend to it, a left click or a finger's tap: folds
````

Before: `bool press_overlay_legend(Application &application, const kinetra::Input &input,`

## Line 353

````cpp
/// or opens the legend, or hides or shows a row's colors (Application::legend_hidden). A right click on it is
````

Before: `bool press_overlay_legend(Application &application, const kinetra::Input &input,`

## Line 354

````cpp
/// taken and changes nothing, so it drops no food. Returns whether the press was the legend's.
````

Before: `bool press_overlay_legend(Application &application, const kinetra::Input &input,`

## Line 358

````cpp
/// The open world's map (#631): a panel at the left margin right below the top bar
````

Before: `struct MapLayout {`

## Line 359

````cpp
/// (flows_panel_clear_top), with the map of map_width by map_height panel pixels and the NEXT
````

Before: `struct MapLayout {`

## Line 360

````cpp
/// GROUP button under it, at kinetra::DebugMenu::scale(); in a low window the map is less
````

Before: `struct MapLayout {`

## Line 361

````cpp
/// high (down to 60 panel pixels), so that the panel keeps to the window's upper half. It keeps
````

Before: `struct MapLayout {`

## Line 362

````cpp
/// clear of the touch controls, which take the bottom corners, and of the brain panel at the
````

Before: `struct MapLayout {`

## Line 363

````cpp
/// top right; the
````

Before: `struct MapLayout {`

## Line 364

````cpp
/// overlays' legend and the flows panel start below it (map_clear_top()). None while
````

Before: `struct MapLayout {`

## Line 365

````cpp
/// Application::statistics is off or the world has walls, whose habitat fits the window. The
````

Before: `struct MapLayout {`

## Line 366

````cpp
/// title row holds the button that folds the map (`fold`, `-`, and `+` to open it again):
````

Before: `struct MapLayout {`

## Line 367

````cpp
/// while Application::map_folded the panel keeps its width and only its title row, and `map`
````

Before: `struct MapLayout {`

## Line 368

````cpp
/// and `button` are empty (#1053).
````

Before: `struct MapLayout {`

## Line 375

````cpp
/// The top, in screen pixels, below which the panels of the left column start: a few pixels
````

Before: `float map_clear_top(const Application &application, const kinetra::ui::Theme &theme, kinetra::Vec2 viewport);`

## Line 376

````cpp
/// under the map while it shows (map_layout()), flows_panel_clear_top otherwise.
````

Before: `float map_clear_top(const Application &application, const kinetra::ui::Theme &theme, kinetra::Vec2 viewport);`

## Line 379

````cpp
/// What the map shows of `application` with the camera seeing `view` (camera_view()): the
````

Before: `struct MapContent {`

## Line 380

````cpp
/// explored squares in `theme`'s band color, merged into runs along each column; each group of
````

Before: `struct MapContent {`

## Line 381

````cpp
/// Application::clusters() as a dot in its largest tribe's census color (the theme's danger
````

Before: `struct MapContent {`

## Line 382

````cpp
/// for a group of hunters alone), from 2 to 7 panel pixels by its count against the largest
````

Before: `struct MapContent {`

## Line 383

````cpp
/// group's, the largest drawn last; and the view. Its world holds the explored squares and the
````

Before: `struct MapContent {`

## Line 384

````cpp
/// view. Empty spans outside the open world.
````

Before: `struct MapContent {`

## Line 389

````cpp
/// The view kinetra::ui::minimap() takes, over this content's areas and marks: valid while
````

Before: `kinetra::ui::MinimapView view() const { return {world, areas, marks, camera}; }`

## Line 390

````cpp
/// the content lives unchanged.
````

Before: `kinetra::ui::MinimapView view() const { return {world, areas, marks, camera}; }`

## Line 394

````cpp
/// Draws the map's panel (map_layout(), map_content()) in the runtime's theme; nothing while
````

Before: `void draw_map(kinetra::Runtime &runtime, const Application &application);`

## Line 395

````cpp
/// map_layout() gives none.
````

Before: `void draw_map(kinetra::Runtime &runtime, const Application &application);`

## Line 398

````cpp
/// What a press of `input` did on the map's panel (map_layout()): a press on the map, and the
````

Before: `struct MapPress {`

## Line 399

````cpp
/// drag that follows while the button stays down, give the world point to look at; a press on
````

Before: `struct MapPress {`

## Line 400

````cpp
/// NEXT GROUP asks for the next group. `taken` for any press on the panel and through a drag
````

Before: `struct MapPress {`

## Line 401

````cpp
/// of the map, so that no creature behind it is selected. `state` is the caller's, kept from
````

Before: `struct MapPress {`

## Line 402

````cpp
/// frame to frame for the drag. `fold` when the title row's button was pressed: the caller
````

Before: `struct MapPress {`

## Line 403

````cpp
/// toggles Application::map_folded.
````

Before: `struct MapPress {`

## Line 414

````cpp
/// Builds the Evo settings panel, borrowing flags from `application` and the run's `accessibility` and
````

Before: `kinetra::SettingsOverlay make_settings(Application &application, kinetra::Accessibility &accessibility,`

## Line 415

````cpp
/// `sound` (its CALM MODE and SOUND rows) for its lifetime, with MY DATA's action rows `my_data`
````

Before: `kinetra::SettingsOverlay make_settings(Application &application, kinetra::Accessibility &accessibility,`

## Line 416

````cpp
/// (kinetra_lab::data_rows_of(); none in a test or a capture).
````

Before: `kinetra::SettingsOverlay make_settings(Application &application, kinetra::Accessibility &accessibility,`

## Line 421

````cpp
/// Draws one frame of `application`: the meadow and everything in it, the selected
````

Before: `void render(kinetra::Runtime &runtime, Application &application, const kinetra::SettingsOverlay &settings,`

## Line 422

````cpp
/// creature's senses and brain, the overlays and their legend while Application::debug is on,
````

Before: `void render(kinetra::Runtime &runtime, Application &application, const kinetra::SettingsOverlay &settings,`

## Line 423

````cpp
/// the statistics lines, the census panel and the population graph while
````

Before: `void render(kinetra::Runtime &runtime, Application &application, const kinetra::SettingsOverlay &settings,`

## Line 424

````cpp
/// Application::statistics is on, the hand's toolbar and the habitat's title at the top, the
````

Before: `void render(kinetra::Runtime &runtime, Application &application, const kinetra::SettingsOverlay &settings,`

## Line 425

````cpp
/// frame times, the debug menu and the settings panel. `name_draft`, when present, is the text
````

Before: `void render(kinetra::Runtime &runtime, Application &application, const kinetra::SettingsOverlay &settings,`

## Line 426

````cpp
/// being entered in the selected creature's name field. While `explaining` (explain mode is
````

Before: `void render(kinetra::Runtime &runtime, Application &application, const kinetra::SettingsOverlay &settings,`

## Line 427

````cpp
/// on) the hand's tool shows no ring under the pointer. `on_top`, when given, draws last, over
````

Before: `void render(kinetra::Runtime &runtime, Application &application, const kinetra::SettingsOverlay &settings,`

## Line 428

````cpp
/// everything, with the camera the frame drew with: the guide's `?` and cards.
````

Before: `void render(kinetra::Runtime &runtime, Application &application, const kinetra::SettingsOverlay &settings,`

## Line 429

````cpp
/// `controls`, when given, draw over the world and the statistics, under the menu and the
````

Before: `void render(kinetra::Runtime &runtime, Application &application, const kinetra::SettingsOverlay &settings,`

## Line 430

````cpp
/// settings panel, while touch shows them (kinetra::ui::TouchControls::shown()); the
````

Before: `void render(kinetra::Runtime &runtime, Application &application, const kinetra::SettingsOverlay &settings,`

## Line 431

````cpp
/// statistics' lines then sit in the bottom middle between them (statistics_place()), and the
````

Before: `void render(kinetra::Runtime &runtime, Application &application, const kinetra::SettingsOverlay &settings,`

## Line 432

````cpp
/// panels of the bottom corners (census, flows, population graph and chronicle) rest.
````

Before: `void render(kinetra::Runtime &runtime, Application &application, const kinetra::SettingsOverlay &settings,`

## Line 438

````cpp
/// A world object whose explain card shows what it holds now (#629): the index of its entry in
````

Before: `struct LiveObject {`

## Line 439

````cpp
/// the frame's registry, and the creature's id, or the camp's index in World::camps().
````

Before: `struct LiveObject {`

## Line 446

````cpp
/// What `object` holds now, as the first paragraph of its card. A creature: its name when it
````

Before: `std::string live_values(const Application &application, const LiveObject &object);`

## Line 447

````cpp
/// has one, its role and tribe, its generation, its age and energy with their limits, what it
````

Before: `std::string live_values(const Application &application, const LiveObject &object);`

## Line 448

````cpp
/// carries and the crafts it knows. A camp: its tribe, its hearth and fire, its store of wood,
````

Before: `std::string live_values(const Application &application, const LiveObject &object);`

## Line 449

````cpp
/// stone and metal, and the crafts that made something there. Empty once the object is gone.
````

Before: `std::string live_values(const Application &application, const LiveObject &object);`

## Line 452

````cpp
/// Registers with `frame` what render() draws for `application` through `camera`, in the same
````

Before: `void explain_screen(kinetra::ui::Frame &frame, Application &application,`

## Line 453

````cpp
/// order, each with its explain card (labs/evo/docs/cards.md): the ground with the
````

Before: `void explain_screen(kinetra::ui::Frame &frame, Application &application,`

## Line 454

````cpp
/// card of the world's configuration, what lies on it, the creatures, the statistics as
````

Before: `void explain_screen(kinetra::ui::Frame &frame, Application &application,`

## Line 455

````cpp
/// `controls` place them, the hand's toolbar unless `settings` shows or a name is typed
````

Before: `void explain_screen(kinetra::ui::Frame &frame, Application &application,`

## Line 456

````cpp
/// (`naming`), the habitat's title, the frame times, the touch controls while they show, the
````

Before: `void explain_screen(kinetra::ui::Frame &frame, Application &application,`

## Line 457

````cpp
/// debug `menu` while it shows and the settings overlay. With `live`, it also lists there, in
````

Before: `void explain_screen(kinetra::ui::Frame &frame, Application &application,`

## Line 458

````cpp
/// registry order, the creatures' bodies and the camps' pieces.
````

Before: `void explain_screen(kinetra::ui::Frame &frame, Application &application,`

## Line 464

````cpp
// namespace evo
````
