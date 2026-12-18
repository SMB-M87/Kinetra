# Comments of labs/i4sim/src/presentation/world_view.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/presentation/world_view.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 20

````cpp
/// Heatmap weight that tints a cell fully; a large mover adds 16 per corner.
````

Before: `constexpr float full_heat_weight = 16;`

## Line 22

````cpp
/// Held movers and movers in contact.
````

Before: `constexpr Color mover_alert_color = mover_color::alert;`

## Line 35

````cpp
/// The ring around the selected mover that shows where an arrow at its limit ends.
````

Before: `constexpr Color limit_ring_color{1, 1, 1, 0.35f};`

## Line 39

````cpp
/// The HEATMAP's color at the full weight.
````

Before: `constexpr Color heat_color = force_color::categories[0];`

## Line 42

````cpp
/// Color of a producer by model (producer_color).
````

Before: `Color model_color(Model model) {`

## Line 56

````cpp
/// Half the larger cell side: the radius of a producer's symbol.
````

Before: `float producer_radius(const Blueprint &blueprint) {`

## Line 75

````cpp
// The top and left edge of every cell make the grid; the floor's far edges
````

Before: `const auto corner = grid.center(id) - blueprint.cell_size / 2,`

## Line 76

````cpp
// stay open.
````

Before: `const auto corner = grid.center(id) - blueprint.cell_size / 2,`

## Line 98

````cpp
// The processing place, darker, with a dot while a product is being processed.
````

Before: `const auto processing = flip_y(definition.processing_position + extent / 2);`

## Line 106

````cpp
/// Which arrows of a mover draw_mover_arrows() draws: the target arrows of PATHS, which go
````

Before: `enum class MoverArrows { targets, motion };`

## Line 107

````cpp
/// under the movers as routes do, or the arrows of its motion, which go over them.
````

Before: `enum class MoverArrows { targets, motion };`

## Line 110

````cpp
/// The arrows of one mover's debug layers, from `position` (factory space). The targets: the
````

Before: `void draw_mover_arrows(Runtime &runtime, const Simulation &simulation, std::size_t index, Vec2 position,`

## Line 111

````cpp
/// arrows of PATHS, which end at their target. The motion: the velocity as its share of SPEED,
````

Before: `void draw_mover_arrows(Runtime &runtime, const Simulation &simulation, std::size_t index, Vec2 position,`

## Line 112

````cpp
/// the parts of FORCES as their shares of FORCE, the result widest and first, so its parts are
````

Before: `void draw_mover_arrows(Runtime &runtime, const Simulation &simulation, std::size_t index, Vec2 position,`

## Line 113

````cpp
/// drawn inside it, and the velocity AIDS says it wants. With `start` set, only the part of
````

Before: `void draw_mover_arrows(Runtime &runtime, const Simulation &simulation, std::size_t index, Vec2 position,`

## Line 114

````cpp
/// each that lies within `start` of the mover's center, which draw_movers() draws again over
````

Before: `void draw_mover_arrows(Runtime &runtime, const Simulation &simulation, std::size_t index, Vec2 position,`

## Line 115

````cpp
/// the mover.
````

Before: `void draw_mover_arrows(Runtime &runtime, const Simulation &simulation, std::size_t index, Vec2 position,`

## Line 128

````cpp
// A target arrow shows a place, not a share of a limit: it is as long as the way there.
````

Before: `if (which == MoverArrows::targets) {`

## Line 164

````cpp
/// Where a mover is drawn: between its last two ticks, so motion stays even when a frame
````

Before: `Vec2 shown_position(const Mover &mover, float blend) {`

## Line 165

````cpp
/// runs three ticks and the next one four.
````

Before: `Vec2 shown_position(const Mover &mover, float blend) {`

## Line 170

````cpp
/// Lines from `start` through `route` (factory space) in the route color.
````

Before: `void draw_route(Runtime &runtime, Vec2 start, std::span<const Vec2> route) {`

## Line 175

````cpp
/// What AIDS draws under the movers for every aided mover: its trail, what its steering
````

Before: `void draw_aids_under(Runtime &runtime, const Simulation &simulation, const ViewLayers &layers,`

## Line 176

````cpp
/// took, and the line to the neighbor its steering answers.
````

Before: `void draw_aids_under(Runtime &runtime, const Simulation &simulation, const ViewLayers &layers,`

## Line 209

````cpp
/// What AIDS draws over the movers: both movers of each encounter where they are predicted
````

Before: `void draw_aids_over(Runtime &runtime, const Simulation &simulation, const ViewLayers &layers) {`

## Line 210

````cpp
/// to touch, and the seconds until then beside the aided one.
````

Before: `void draw_aids_over(Runtime &runtime, const Simulation &simulation, const ViewLayers &layers) {`

## Line 225

````cpp
// Beside the aided mover's outline, above and to the right of it.
````

Before: `const auto corner = half * runtime.camera.pixels_per_unit;`

## Line 235

````cpp
// The detection ranges, every route and the target arrows go under the movers, so none hides
````

Before: `if (layers.shows(Layer::detection)) {`

## Line 236

````cpp
// a mover; the start of a mover's own route and target arrows is drawn over that mover
````

Before: `if (layers.shows(Layer::detection)) {`

## Line 237

````cpp
// alone, right after it, so the movers drawn later cover it again where they overlap.
````

Before: `if (layers.shows(Layer::detection)) {`

## Line 262

````cpp
// Less half the line's width, so the line's edge stays on the mover.
````

Before: `const auto start = kinetra::polyline_within(`

## Line 271

````cpp
// Where an arrow of the selected mover ends at its limit, while one shows.
````

Before: `if (layers.shows(Layer::velocity) || layers.shows(Layer::forces) || layers.shows(Layer::wanted))`

## Line 278

````cpp
// The arrows of the motion go over every mover: they are short, and one that ends under a
````

Before: `for (std::size_t i = 0; i < simulation.fleet().movers.size(); ++i)`

## Line 279

````cpp
// neighbor would not say how it ends. Routes and target arrows stay under.
````

Before: `for (std::size_t i = 0; i < simulation.fleet().movers.size(); ++i)`

## Line 290

````cpp
/// Junctions and corridors under traffic control, each with the exit space it reserved.
````

Before: `void draw_traffic_zones(Runtime &runtime, const Simulation &simulation) {`

## Line 307

````cpp
// namespace
````

Before: `Color heatmap_color(float share) {`

## Line 350

````cpp
// A tint, or several colors: the heatmap, the layers with parts and the traffic zones.
````

Before: `return std::nullopt;`

## Line 356

````cpp
/// Registers the box around `center` (camera space) with half extents `half` as a world object.
````

Before: `void explain_box(kinetra::ui::Frame &frame, Vec2 center, Vec2 half, std::string_view card) {`

## Line 363

````cpp
/// The card of a mover by who chose its goal (labs/i4sim/docs/cards.md, "The objects").
````

Before: `std::string_view mover_card(const Mover &mover) {`

## Line 377

````cpp
// namespace
````

Before: `void explain_world(kinetra::ui::Frame &frame, const Simulation &simulation) {`

## Line 390

````cpp
// Drawn after the symbol, so it lies on top where they overlap.
````

Before: `if (definition.rectangular)`

## Line 417

````cpp
// Names in screen space above their bodies, each moved up until it is clear of the
````

Before: `DebugLabels labels(runtime);`

## Line 418

````cpp
// earlier ones, so dense parking rows stay readable. Kinetra's defaults are i4sim's look.
````

Before: `DebugLabels labels(runtime);`

## Line 425

````cpp
// namespace i4sim
````
