# Comments of labs/evo/include/evo/ecology.h

Raw material, not published: the comments removed from `labs/evo/include/evo/ecology.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 18

````cpp
/// Where a world's food comes from (#653, `--ecology`):
````

Before: `enum class Ecology : std::uint8_t { pieces, flow };`

## Line 19

````cpp
/// - `pieces`: food appears from nothing, `food_per_second` pieces at free points or in
````

Before: `enum class Ecology : std::uint8_t { pieces, flow };`

## Line 20

````cpp
///   patches; the rule of every world before.
````

Before: `enum class Ecology : std::uint8_t { pieces, flow };`

## Line 21

````cpp
/// - `flow`: a star lights plants that grow in a layer of cells by light, soil grains and
````

Before: `enum class Ecology : std::uint8_t { pieces, flow };`

## Line 22

````cpp
///   temperature, and bear the pieces as fruit; energy and grains are kept in a ledger.
````

Before: `enum class Ecology : std::uint8_t { pieces, flow };`

## Line 25

````cpp
/// The name of `ecology` as the program's arguments spell it: `pieces` or `flow`.
````

Before: `std::string_view ecology_name(Ecology ecology);`

## Line 27

````cpp
/// The ecology that `name` spells, or nothing for any other word.
````

Before: `std::optional<Ecology> ecology_named(std::string_view name);`

## Line 30

````cpp
/// The levels of the food web above the plants, as the ledger splits the creatures' books
````

Before: `enum class Level : std::uint8_t { grazers, hunters };`

## Line 31

````cpp
/// (#653 step 3): grazers eat fruit, hunters catch grazers.
````

Before: `enum class Level : std::uint8_t { grazers, hunters };`

## Line 35

````cpp
/// Energy outside the creatures is counted in whole quanta of 2^-16 units (#653), so that its
````

Before: `inline constexpr std::int64_t quanta_per_unit = std::int64_t{1} << 16;`

## Line 36

````cpp
/// books balance exactly in integers.
````

Before: `inline constexpr std::int64_t quanta_per_unit = std::int64_t{1} << 16;`

## Line 39

````cpp
/// The rules of the `flow` ecology, in world units, seconds, kelvin, units of energy and whole
````

Before: `struct FlowSettings {`

## Line 40

````cpp
/// grains. A rate is per second and per unit (of plants or litter) at the reference
````

Before: `struct FlowSettings {`

## Line 41

````cpp
/// temperature; growth, respiration and decay scale with Arrhenius' law
````

Before: `struct FlowSettings {`

## Line 42

````cpp
/// `exp(activation (1/reference_temperature - 1/T))`.
````

Before: `struct FlowSettings {`

## Line 44

````cpp
/// Simulated seconds of one day of the star: light at noon times the larger of zero and the
````

Before: `int day_seconds{240};`

## Line 45

````cpp
/// sine of the day's phase, so the first half of a day, from tick 0, is light and the
````

Before: `int day_seconds{240};`

## Line 46

````cpp
/// second half dark.
````

Before: `int day_seconds{240};`

## Line 48

````cpp
/// The temperature follows the light's sine around its mean, an eighth of a day later.
````

Before: `float mean_temperature{293}, temperature_swing{6};`

## Line 50

````cpp
/// Arrhenius' E/R, in kelvin, and the temperature at which the rates are as given.
````

Before: `float activation{6000}, reference_temperature{293};`

## Line 52

````cpp
/// Edge of a square cell of the plant layer.
````

Before: `float cell_size{2};`

## Line 54

````cpp
/// The most plants a cell holds, and what every cell of ground starts with, in units.
````

Before: `float plant_capacity{20}, plants_at_start{14};`

## Line 56

````cpp
/// Gross growth at noon of a cell's plants, logistic toward their capacity and limited by
````

Before: `float growth_rate{0.14f};`

## Line 57

````cpp
/// the scarcer of light and soil grains (Liebig): `growth_rate * P (1 - P/K) *
````

Before: `float growth_rate{0.14f};`

## Line 58

````cpp
/// min(light, soil / (soil + soil_half))`.
````

Before: `float growth_rate{0.14f};`

## Line 60

````cpp
/// What plants burn into heat, and what of them dies into the litter.
````

Before: `float respiration_rate{0.004f}, dieback_rate{0.002f};`

## Line 62

````cpp
/// What of the litter decays into heat, its grains into the soil (rounded up, so it ends).
````

Before: `float decay_rate{0.02f};`

## Line 64

````cpp
/// Soil grains every cell of ground starts with, and the soil at which growth is half as
````

Before: `int soil_at_start{40};`

## Line 65

````cpp
/// fast as light allows.
````

Before: `int soil_at_start{40};`

## Line 68

````cpp
/// Grains a unit of plants holds; quanta_per_unit must be a whole multiple of it.
````

Before: `int grains_per_unit{4};`

## Line 70

````cpp
/// A cell's plants bear a piece of fruit with this chance a second at full capacity (in
````

Before: `float fruit_rate{0.035f};`

## Line 71

````cpp
/// proportion below it), while it holds fewer than `fruit_per_cell` pieces.
````

Before: `float fruit_rate{0.035f};`

## Line 74

````cpp
/// The share of a cell's plants (and their grains) that spreads to its four neighbors once
````

Before: `int spread_numerator{1}, spread_denominator{16};`

## Line 75

````cpp
/// a second: `spread_numerator / spread_denominator` (kinetra::spread()).
````

Before: `int spread_numerator{1}, spread_denominator{16};`

## Line 77

````cpp
/// Grains a body holds at most, and gives a child at its birth (which its parent must hold
````

Before: `float body_grains{12}, birth_grains{8};`

## Line 78

````cpp
/// to breed, and a founder brings), per unit of its mass, truncated to whole grains.
````

Before: `float body_grains{12}, birth_grains{8};`

## Line 80

````cpp
/// The share of a caught grazer's own energy and grains its hunter takes; the rest goes
````

Before: `float catch_share{0.25f};`

## Line 81

````cpp
/// with the grazer's body into the litter of its cell.
````

Before: `float catch_share{0.25f};`

## Line 83

````cpp
/// How much faster than wild ground the plants of a sown field grow (a field that holds
````

Before: `float field_growth{2};`

## Line 84

````cpp
/// seeds); a field whose engine runs grows twice as fast again.
````

Before: `float field_growth{2};`

## Line 86

````cpp
/// Grains a second that a working kiln's smoke takes from the soil of each cell in its
````

Before: `int smoke_loss{2};`

## Line 87

````cpp
/// reach, lost to the world.
````

Before: `int smoke_loss{2};`

## Line 89

````cpp
/// The share of a cell's plants in a working kiln's smoke that dies into its litter each
````

Before: `float smoke_dieback{0.03f};`

## Line 90

````cpp
/// second, besides dieback_rate: so the plants thin where the soil runs out.
````

Before: `float smoke_dieback{0.03f};`

## Line 92

````cpp
/// Bare soil erodes: a cell whose plants are below `bare_cover` units loses
````

Before: `float bare_cover{2}, erosion_rate{0.02f};`

## Line 93

````cpp
/// `erosion_rate * soil * (1 - plants / bare_cover)` grains a second, rounded up, lost.
````

Before: `float bare_cover{2}, erosion_rate{0.02f};`

## Line 95

````cpp
/// The open world's plants bear at most this many pieces of fruit a second in all, as the
````

Before: `float open_fruit_budget{19};`

## Line 96

````cpp
/// pieces world grows its food at a rate whatever the land: each second, fruit_rate is
````

Before: `float open_fruit_budget{19};`

## Line 97

````cpp
/// scaled down by the budget over the chances of every cell that could bear in the second
````

Before: `float open_fruit_budget{19};`

## Line 98

````cpp
/// before, where they exceed it. An enclosed world has no budget.
````

Before: `float open_fruit_budget{19};`

## Line 100

````cpp
/// Grains a second that every cell of ground gains from the rock beneath it, the same for
````

Before: `float weathering{0.01f};`

## Line 101

````cpp
/// every cell and exact over time: in second s, `floor((s + 1) w) - floor(s w)`.
````

Before: `float weathering{0.01f};`

## Line 105

````cpp
/// The books of energy and grains of a world of `flow` (#653), as the world keeps them: every
````

Before: `struct Ledger {`

## Line 106

````cpp
/// change to a compartment is booked where it happens, and nothing re-sums the cells in a
````

Before: `struct Ledger {`

## Line 107

````cpp
/// tick. Energy outside the creatures is in quanta (quanta_per_unit), the creatures' in units;
````

Before: `struct Ledger {`

## Line 108

````cpp
/// grains are whole.
````

Before: `struct Ledger {`

## Line 109

````cpp
///
````

Before: `struct Ledger {`

## Line 110

````cpp
/// Energy: `at_start + light + imported + explored + returned + sown == plants + fruit +
````

Before: `struct Ledger {`

## Line 111

````cpp
/// litter + heat + eaten` exactly, and `eaten / quanta_per_unit + body_imported == bodies +
````

Before: `struct Ledger {`

## Line 112

````cpp
/// body_heat + (returned + sown) / quanta_per_unit` within rounding, where `eaten` is what
````

Before: `struct Ledger {`

## Line 113

````cpp
/// fruit passed to bodies, `returned` what dead bodies passed to the litter and `sown` what
````

Before: `struct Ledger {`

## Line 114

````cpp
/// sowers passed to the plants of their fields. Grains: `soil + plant_grains + fruit_grains +
````

Before: `struct Ledger {`

## Line 115

````cpp
/// litter_grains + body_grains + lost_grains == grains_at_start + grains_arrived +
````

Before: `struct Ledger {`

## Line 116

````cpp
/// grains_explored + weathered` exactly.
````

Before: `struct Ledger {`

## Line 118

````cpp
/// Energy in quanta: the plants' at the start, taken from the light by the plants, arrived
````

Before: `std::int64_t at_start{}, light{}, imported{}, explored{}, plants{}, fruit{}, litter{}, heat{}, eaten{},`

## Line 119

````cpp
/// from outside the books (the hand's food), the plants of the open world's squares
````

Before: `std::int64_t at_start{}, light{}, imported{}, explored{}, plants{}, fruit{}, litter{}, heat{}, eaten{},`

## Line 120

````cpp
/// revealed after the start, held by plants, fruit and litter, burnt into heat, passed in
````

Before: `std::int64_t at_start{}, light{}, imported{}, explored{}, plants{}, fruit{}, litter{}, heat{}, eaten{},`

## Line 121

````cpp
/// fruit to the creatures, passed by dead creatures to the litter, and sown by creatures.
````

Before: `std::int64_t at_start{}, light{}, imported{}, explored{}, plants{}, fruit{}, litter{}, heat{}, eaten{},`

## Line 124

````cpp
/// Energy in units: held by the living, burnt or lost by them into heat (what a receiver
````

Before: `double bodies{}, body_heat{}, body_imported{};`

## Line 125

````cpp
/// did not take, metabolism, what of a death was less than a quantum), and arrived with
````

Before: `double bodies{}, body_heat{}, body_imported{};`

## Line 126

````cpp
/// founders and rescues.
````

Before: `double bodies{}, body_heat{}, body_imported{};`

## Line 128

````cpp
/// The sum of the magnitudes of every booking to the bodies, in units: the energy that
````

Before: `double body_flowed{};`

## Line 129

````cpp
/// flowed through them, against which their rounding is bounded.
````

Before: `double body_flowed{};`

## Line 131

````cpp
/// Grains in the soil, the plants, the fruit, the litter and the living; lost to smoke
````

Before: `std::int64_t soil{}, plant_grains{}, fruit_grains{}, litter_grains{}, body_grains{}, lost_grains{},`

## Line 132

````cpp
/// and erosion; at the start, arrived since (with founders, rescues and the hand's food),
````

Before: `std::int64_t soil{}, plant_grains{}, fruit_grains{}, litter_grains{}, body_grains{}, lost_grains{},`

## Line 133

````cpp
/// in the open world's squares revealed after the start, and weathered from rock.
````

Before: `std::int64_t soil{}, plant_grains{}, fruit_grains{}, litter_grains{}, body_grains{}, lost_grains{},`

## Line 136

````cpp
/// Parts of the flows above, which no equation needs but the flows panel and the
````

Before: `std::int64_t respired{}, died{};`

## Line 137

````cpp
/// observatory show (#653 step 3), in quanta: what the plants burnt into heat (the rest of
````

Before: `std::int64_t respired{}, died{};`

## Line 138

````cpp
/// `heat` is the litter's decay), and what of the plants and fruit went into the litter.
````

Before: `std::int64_t respired{}, died{};`

## Line 140

````cpp
/// Per Level, in units: the energy its creatures took from a source other than an import
````

Before: `std::array<double, level_count> intake{}, level_heat{};`

## Line 141

````cpp
/// (fruit for grazers, a catch for hunters), and what they burnt or lost into heat (a part
````

Before: `std::array<double, level_count> intake{}, level_heat{};`

## Line 142

````cpp
/// of `body_heat`); in quanta, what its dead passed to the litter (a part of `returned`).
````

Before: `std::array<double, level_count> intake{}, level_heat{};`

## Line 146

````cpp
/// `at_start + light + imported + explored + returned + sown - (plants + fruit + litter +
````

Before: `std::int64_t energy_error() const {`

## Line 147

````cpp
/// heat + eaten)`: zero when balanced.
````

Before: `std::int64_t energy_error() const {`

## Line 152

````cpp
/// `eaten / quanta_per_unit + body_imported - (bodies + body_heat + (returned + sown) /
````

Before: `double body_residual() const;`

## Line 153

````cpp
/// quanta_per_unit)`, in units.
````

Before: `double body_residual() const;`

## Line 155

````cpp
/// `soil + plant_grains + fruit_grains + litter_grains + body_grains + lost_grains -
````

Before: `std::int64_t grain_error() const {`

## Line 156

````cpp
/// (grains_at_start + grains_arrived + grains_explored + weathered)`.
````

Before: `std::int64_t grain_error() const {`

## Line 163

````cpp
/// What flowed through a world of `flow` between two states of its ledger (#653 step 3): what
````

Before: `struct Flows {`

## Line 164

````cpp
/// the flows panel draws and the observatory writes for a minute. Energy in units, grains whole.
````

Before: `struct Flows {`

## Line 166

````cpp
/// Energy the plants took from the light, burnt, and passed with their fruit into the litter.
````

Before: `double light{}, respired{}, died{};`

## Line 168

````cpp
/// Energy the litter decayed into heat.
````

Before: `double decayed{};`

## Line 170

````cpp
/// Per Level: energy taken in (fruit, catches), burnt into heat, and passed by the dead to
````

Before: `std::array<double, level_count> intake{}, heat{}, returned{};`

## Line 171

````cpp
/// the litter.
````

Before: `std::array<double, level_count> intake{}, heat{}, returned{};`

## Line 173

````cpp
/// Energy that arrived from outside the books (the hand's food), in squares revealed, and
````

Before: `double imported{}, explored{}, sown{};`

## Line 174

````cpp
/// that sowers passed to their fields.
````

Before: `double imported{}, explored{}, sown{};`

## Line 176

````cpp
/// Grains weathered from rock, and lost to smoke and erosion.
````

Before: `std::int64_t weathered{}, lost{};`

## Line 179

````cpp
/// The share of the light the plants took that the grazers took in, and of that the
````

Before: `std::optional<double> grazer_efficiency() const;`

## Line 180

````cpp
/// hunters: the trophic efficiency of each level. Nothing when the level below took none.
````

Before: `std::optional<double> grazer_efficiency() const;`

## Line 185

````cpp
/// The flows from `before` to `after`, two ledgers of one world, `before` the earlier.
````

Before: `Flows flows_between(const Ledger &before, const Ledger &after);`

## Line 188

````cpp
/// The star of a world of `flow` at one tick: its light, from 0 at night to 1 at noon, the
````

Before: `struct Star {`

## Line 189

````cpp
/// temperature in kelvin, and the factor its rates are scaled by (Arrhenius).
````

Before: `struct Star {`

## Line 194

````cpp
/// The star at tick `tick` of a world of `ticks_per_second` ticks a second: one kinetra::sin
````

Before: `Star star_at(const FlowSettings &flow, std::uint64_t tick, int ticks_per_second);`

## Line 195

````cpp
/// for its light and one for its temperature, and one kinetra::exp for its rate.
````

Before: `Star star_at(const FlowSettings &flow, std::uint64_t tick, int ticks_per_second);`

## Line 198

````cpp
/// One block of the plant layer: a grid of cells over a box that hold plants, their grains,
````

Before: `struct PlantBlock {`

## Line 199

````cpp
/// soil grains, litter and the number of pieces of fruit on them, and whether each is ground.
````

Before: `struct PlantBlock {`

## Line 200

````cpp
/// An enclosed world has one block over its box; the open world one per revealed square of
````

Before: `struct PlantBlock {`

## Line 201

````cpp
/// its terrain (OpenTerrain::tile_size), made as the square is revealed.
````

Before: `struct PlantBlock {`

## Line 203

````cpp
/// The plants of each cell in quanta and their grains, the soil grains, the litter in
````

Before: `kinetra::CellGrid<std::int64_t> plants, litter;`

## Line 204

````cpp
/// quanta and its grains, and the pieces of fruit on it.
````

Before: `kinetra::CellGrid<std::int64_t> plants, litter;`

## Line 207

````cpp
/// Whether each cell is ground (1) or rock and wall (0).
````

Before: `kinetra::CellGrid<std::uint8_t> ground;`

## Line 209

````cpp
/// The marks of each cell (PlantMark's bits): the settling that changes it this tick.
````

Before: `kinetra::CellGrid<std::uint8_t> marks;`

## Line 211

````cpp
/// Whether the block updates: an open world's square sleeps while no creature is near
````

Before: `bool awake{true};`

## Line 212

````cpp
/// (Plants::rest()), keeping its state as it stands.
````

Before: `bool awake{true};`

## Line 215

````cpp
/// Empty cells of `cell_size` over `box`, none of them ground.
````

Before: `PlantBlock(kinetra::Aabb box, float cell_size);`

## Line 219

````cpp
/// What a Plants holds beyond its settings, as a stored world keeps it (#653 step 3): its
````

Before: `struct PlantsState {`

## Line 220

````cpp
/// blocks with their cells and whether each is awake, the open world's square of each block,
````

Before: `struct PlantsState {`

## Line 221

````cpp
/// the ledger, the fruit budget's state, the counts of sleeps and wakes, and the plants' random
````

Before: `struct PlantsState {`

## Line 222

````cpp
/// stream. The marks are not part of it: the world sets them before every update.
````

Before: `struct PlantsState {`

## Line 224

````cpp
/// The blocks in the order they were made, their marks clear.
````

Before: `std::vector<PlantBlock> blocks;`

## Line 226

````cpp
/// In the open world, the square of each block as (column, row), in the blocks' order;
````

Before: `std::vector<std::pair<int, int>> squares;`

## Line 227

````cpp
/// empty in an enclosed world.
````

Before: `std::vector<std::pair<int, int>> squares;`

## Line 230

````cpp
/// The share of fruit_rate that holds this second, and the chances summed so far in it.
````

Before: `double fruit_share{1}, chances{};`

## Line 236

````cpp
/// A disc of the layer that settling changes (#653 step 2b): every cell whose center lies
````

Before: `struct PlantMark {`

## Line 237

````cpp
/// within `radius` of `center` carries `bits`.
````

Before: `struct PlantMark {`

## Line 239

````cpp
/// A field's cells: smoke stops no fruit there.
````

Before: `static constexpr std::uint8_t field = 1;`

## Line 241

````cpp
/// A field that holds seeds: its cells grow `field_growth` times as fast.
````

Before: `static constexpr std::uint8_t sown = 2;`

## Line 243

````cpp
/// A field whose engine runs: its cells grow twice as fast again.
````

Before: `static constexpr std::uint8_t engine = 4;`

## Line 245

````cpp
/// A working kiln's smoke: no fruit, and the soil loses `smoke_loss` grains a second.
````

Before: `static constexpr std::uint8_t smoke = 8;`

## Line 254

````cpp
/// The plant layer of a world of `flow` (#653): its blocks of cells (PlantBlock), the star of
````

Before: `class Plants {`

## Line 255

````cpp
/// the tick, the plants' own random stream and the ledger. A value type.
````

Before: `class Plants {`

## Line 256

````cpp
///
````

Before: `class Plants {`

## Line 257

````cpp
/// Each cell is updated once a simulated second. In an enclosed world tick t updates slice
````

Before: `class Plants {`

## Line 258

````cpp
/// `t % ticks_per_second` of `ticks_per_second` slices of its block (kinetra::CellGrid::slice()),
````

Before: `class Plants {`

## Line 259

````cpp
/// in row-major order; in the open world tick t updates every awake block whose number is
````

Before: `class Plants {`

## Line 260

````cpp
/// `t % ticks_per_second` modulo it, whole. A second of a cell is growth, respiration, dieback,
````

Before: `class Plants {`

## Line 261

````cpp
/// decay, fruit and spread. Plants spread within a block: its edge keeps the share of a
````

Before: `class Plants {`

## Line 262

````cpp
/// missing neighbor, as the grid's own edge does.
````

Before: `class Plants {`

## Line 265

````cpp
/// A layer of `flow` over `box` for a world of `ticks_per_second` whose pieces of food
````

Before: `Plants(const FlowSettings &flow, kinetra::Aabb box, int ticks_per_second, float food_energy,`

## Line 266

````cpp
/// hold `food_energy` and have `food_radius`, with its stream seeded by `seed`; `ground(center)` tells
````

Before: `Plants(const FlowSettings &flow, kinetra::Aabb box, int ticks_per_second, float food_energy,`

## Line 267

````cpp
/// whether the cell of that center is ground, where plants grow, or rock or wall, where they die. Every
````

Before: `Plants(const FlowSettings &flow, kinetra::Aabb box, int ticks_per_second, float food_energy,`

## Line 268

````cpp
/// cell of ground starts with `plants_at_start` and `soil_at_start`, booked as the start.
````

Before: `Plants(const FlowSettings &flow, kinetra::Aabb box, int ticks_per_second, float food_energy,`

## Line 271

````cpp
/// A layer of `flow` for an open world of squares of `square_size`, as the first
````

Before: `Plants(const FlowSettings &flow, float square_size, int ticks_per_second, float food_energy,`

## Line 272

````cpp
/// constructor but with no block yet: add_square() makes one per revealed square.
````

Before: `Plants(const FlowSettings &flow, float square_size, int ticks_per_second, float food_energy,`

## Line 273

````cpp
/// `square_size` must be a whole number of cells (World::validate() checks it).
````

Before: `Plants(const FlowSettings &flow, float square_size, int ticks_per_second, float food_energy,`

## Line 277

````cpp
/// A layer of `flow` as `state` holds it, for a world of `ticks_per_second` whose pieces of
````

Before: `Plants(const FlowSettings &flow, float square_size, int ticks_per_second, float food_energy,`

## Line 278

````cpp
/// food hold `food_energy` and have `food_radius`, at tick `ticks` (whose star it shines
````

Before: `Plants(const FlowSettings &flow, float square_size, int ticks_per_second, float food_energy,`

## Line 279

````cpp
/// with until the next update): of the open world for a `square_size` above zero, as the
````

Before: `Plants(const FlowSettings &flow, float square_size, int ticks_per_second, float food_energy,`

## Line 280

````cpp
/// second constructor, else of an enclosed world. Throws std::invalid_argument for a state
````

Before: `Plants(const FlowSettings &flow, float square_size, int ticks_per_second, float food_energy,`

## Line 281

````cpp
/// that is not of such a layer: no block or more than one for an enclosed world, squares
````

Before: `Plants(const FlowSettings &flow, float square_size, int ticks_per_second, float food_energy,`

## Line 282

````cpp
/// that are not one per block, twice the same square, or a block whose cells are not of
````

Before: `Plants(const FlowSettings &flow, float square_size, int ticks_per_second, float food_energy,`

## Line 283

````cpp
/// `flow`'s size.
````

Before: `Plants(const FlowSettings &flow, float square_size, int ticks_per_second, float food_energy,`

## Line 286

````cpp
/// The layer's state, as the third constructor takes it.
````

Before: `PlantsState state() const;`

## Line 289

````cpp
/// Makes the block of the open world's square `square` (rows and columns of
````

Before: `void add_square(kinetra::GridCell square, const std::function<bool(kinetra::Vec2)> &ground,`

## Line 290

````cpp
/// `square_size`, as kinetra::grid_cell() counts them), its cells of ground as
````

Before: `void add_square(kinetra::GridCell square, const std::function<bool(kinetra::Vec2)> &ground,`

## Line 291

````cpp
/// `ground(center)` says, with the plants and soil of the start; booked as the start when
````

Before: `void add_square(kinetra::GridCell square, const std::function<bool(kinetra::Vec2)> &ground,`

## Line 292

````cpp
/// `at_start`, else as explored. Does nothing for a square that has its block. Throws
````

Before: `void add_square(kinetra::GridCell square, const std::function<bool(kinetra::Vec2)> &ground,`

## Line 293

````cpp
/// std::logic_error for a layer of an enclosed world.
````

Before: `void add_square(kinetra::GridCell square, const std::function<bool(kinetra::Vec2)> &ground,`

## Line 296

````cpp
/// The open world's squares sleep while no creature is near (#653 step 2b): wakes the
````

Before: `std::vector<kinetra::GridCell> rest(const std::vector<std::pair<int, int>> &near);`

## Line 297

````cpp
/// block of every square in `near` (sorted by column, then row, as pairs) and puts every
````

Before: `std::vector<kinetra::GridCell> rest(const std::vector<std::pair<int, int>> &near);`

## Line 298

````cpp
/// other to sleep. Returns the squares that fell asleep now, in the order of the blocks:
````

Before: `std::vector<kinetra::GridCell> rest(const std::vector<std::pair<int, int>> &near);`

## Line 299

````cpp
/// the world returns the fruit lying on them with return_fruit(). A sleeping block is not
````

Before: `std::vector<kinetra::GridCell> rest(const std::vector<std::pair<int, int>> &near);`

## Line 300

````cpp
/// updated and does not catch up the time it slept.
````

Before: `std::vector<kinetra::GridCell> rest(const std::vector<std::pair<int, int>> &near);`

## Line 302

````cpp
/// Books a piece of fruit at `point` that goes back into its cell as the square falls
````

Before: `void return_fruit(kinetra::Vec2 point);`

## Line 303

````cpp
/// asleep: its energy into the cell's plants up to their capacity and the rest into its
````

Before: `void return_fruit(kinetra::Vec2 point);`

## Line 304

````cpp
/// litter, its grains into the soil.
````

Before: `void return_fruit(kinetra::Vec2 point);`

## Line 306

````cpp
/// How often a block fell asleep and woke again.
````

Before: `std::uint64_t sleeps() const { return sleeps_; }`

## Line 309

````cpp
/// Marks the cells of `marks` for this tick (PlantMark), clearing the marks of the call
````

Before: `void set_marks(const std::vector<PlantMark> &marks);`

## Line 310

````cpp
/// before; a list equal to the one before changes nothing.
````

Before: `void set_marks(const std::vector<PlantMark> &marks);`

## Line 312

````cpp
/// Scales the gross growth of the wild plants, those of a cell not sown
````

Before: `void set_wild_growth(double factor);`

## Line 313

````cpp
/// (PlantMark::sown), by `factor` from the next update() on: a drought (#694). One by
````

Before: `void set_wild_growth(double factor);`

## Line 314

````cpp
/// default and after a drought. Throws std::invalid_argument outside [0, 1].
````

Before: `void set_wild_growth(double factor);`

## Line 316

````cpp
/// Books `quanta` a creature at a field of `center` and `radius` sows: they go into the
````

Before: `std::int64_t sow_field(kinetra::Vec2 center, float radius, std::int64_t quanta);`

## Line 317

````cpp
/// plants of the field's cells of ground (whose centers lie within the radius, else the
````

Before: `std::int64_t sow_field(kinetra::Vec2 center, float radius, std::int64_t quanta);`

## Line 318

````cpp
/// cell of the center), in equal shares with the rest to the first. Returns the quanta
````

Before: `std::int64_t sow_field(kinetra::Vec2 center, float radius, std::int64_t quanta);`

## Line 319

````cpp
/// sown: none when no such cell is ground. The creature's own booking (book_body) gives
````

Before: `std::int64_t sow_field(kinetra::Vec2 center, float radius, std::int64_t quanta);`

## Line 320

````cpp
/// them as its source. Throws std::invalid_argument for a negative amount.
````

Before: `std::int64_t sow_field(kinetra::Vec2 center, float radius, std::int64_t quanta);`

## Line 323

````cpp
/// Where a piece of fruit may lie: `fits(point)` is whether a piece at `point` is clear of
````

Before: `using Fits = std::function<bool(kinetra::Vec2)>;`

## Line 324

````cpp
/// rocks and walls.
````

Before: `using Fits = std::function<bool(kinetra::Vec2)>;`

## Line 326

````cpp
/// Advances the star to `tick` and updates that tick's slice. A cell that bears draws a
````

Before: `const std::vector<kinetra::Vec2> &update(std::uint64_t tick, const Fits &fits);`

## Line 327

````cpp
/// point in it from the plants' stream, up to `bearing_tries` times, until one `fits`;
````

Before: `const std::vector<kinetra::Vec2> &update(std::uint64_t tick, const Fits &fits);`

## Line 328

````cpp
/// returns the pieces of fruit born, which the world adds to its food in this order.
````

Before: `const std::vector<kinetra::Vec2> &update(std::uint64_t tick, const Fits &fits);`

## Line 330

````cpp
/// Bears a piece of fruit on a random cell of ground that can, at a point that `fits`: the
````

Before: `std::optional<kinetra::Vec2> bear_anywhere(const Fits &fits);`

## Line 331

````cpp
/// world's food at the start. A cell where no drawn point fits is passed over for the next
````

Before: `std::optional<kinetra::Vec2> bear_anywhere(const Fits &fits);`

## Line 332

````cpp
/// draw of a cell. Returns where, or nothing when no cell could.
````

Before: `std::optional<kinetra::Vec2> bear_anywhere(const Fits &fits);`

## Line 335

````cpp
/// Adds `quanta` of plants to `cell` of the first block from outside the books, as an
````

Before: `void sow(kinetra::GridCell cell, std::int64_t quanta);`

## Line 336

````cpp
/// import; their grains come from the soil as the cell grows. Throws
````

Before: `void sow(kinetra::GridCell cell, std::int64_t quanta);`

## Line 337

````cpp
/// std::invalid_argument for a negative amount and std::out_of_range for a cell outside it.
````

Before: `void sow(kinetra::GridCell cell, std::int64_t quanta);`

## Line 339

````cpp
/// Books a piece of fruit at `point` eaten by a creature that keeps `kept` of its grains:
````

Before: `void eat_fruit(kinetra::Vec2 point, std::int32_t kept);`

## Line 340

````cpp
/// its quanta to `eaten`, the kept grains to the bodies and the rest dropped as dung into
````

Before: `void eat_fruit(kinetra::Vec2 point, std::int32_t kept);`

## Line 341

````cpp
/// the soil of its cell. Throws std::invalid_argument unless `kept` is between zero and
````

Before: `void eat_fruit(kinetra::Vec2 point, std::int32_t kept);`

## Line 342

````cpp
/// fruit_grains().
````

Before: `void eat_fruit(kinetra::Vec2 point, std::int32_t kept);`

## Line 344

````cpp
/// Books `grains` a living creature drops as dung at `point` into the soil of its cell.
````

Before: `void drop_dung(kinetra::Vec2 point, std::int32_t grains);`

## Line 345

````cpp
/// Throws std::invalid_argument for a negative amount.
````

Before: `void drop_dung(kinetra::Vec2 point, std::int32_t grains);`

## Line 347

````cpp
/// Books `grains` a creature brings from outside the books (a founder, a rescue) as arrived.
````

Before: `void import_grains(std::int32_t grains);`

## Line 348

````cpp
/// Throws std::invalid_argument for a negative amount.
````

Before: `void import_grains(std::int32_t grains);`

## Line 350

````cpp
/// Books a piece of food from outside the books (the hand, the rift's cache) at `point`
````

Before: `void import_fruit(kinetra::Vec2 point);`

## Line 351

````cpp
/// as fruit: its energy and grains imported.
````

Before: `void import_fruit(kinetra::Vec2 point);`

## Line 354

````cpp
/// Books a change of a living creature's energy from `before` to `after`, both as the
````

Before: `void book_body(float before, float after, double source, bool imported, Level level = Level::grazers);`

## Line 355

````cpp
/// float it holds: what it took or gave, with `source` the units it came from (positive)
````

Before: `void book_body(float before, float after, double source, bool imported, Level level = Level::grazers);`

## Line 356

````cpp
/// or went to (negative) other than heat: what of `source` it did not take goes to heat.
````

Before: `void book_body(float before, float after, double source, bool imported, Level level = Level::grazers);`

## Line 357

````cpp
/// `imported` books the source as an import; otherwise it comes from fruit already booked
````

Before: `void book_body(float before, float after, double source, bool imported, Level level = Level::grazers);`

## Line 358

````cpp
/// as eaten, or from (or goes to) another body, whose own booking has the opposite source.
````

Before: `void book_body(float before, float after, double source, bool imported, Level level = Level::grazers);`

## Line 359

````cpp
/// `level` is the creature's, for the ledger's split by level.
````

Before: `void book_body(float before, float after, double source, bool imported, Level level = Level::grazers);`

## Line 361

````cpp
/// Books a creature of `energy` and `grains` that dies at `point`: its energy goes to the
````

Before: `void book_death(float energy, std::int32_t grains, kinetra::Vec2 point, Level level = Level::grazers);`

## Line 362

````cpp
/// litter of its cell in whole quanta, what is less than a quantum (or below zero, for a
````

Before: `void book_death(float energy, std::int32_t grains, kinetra::Vec2 point, Level level = Level::grazers);`

## Line 363

````cpp
/// starved body) to heat, and its grains to the litter as well.
````

Before: `void book_death(float energy, std::int32_t grains, kinetra::Vec2 point, Level level = Level::grazers);`

## Line 369

````cpp
/// The blocks, in the order they were made.
````

Before: `const std::vector<PlantBlock> &blocks() const { return blocks_; }`

## Line 371

````cpp
/// A cell's capacity, a piece of fruit and the plants a grain makes, in quanta.
````

Before: `std::int64_t capacity() const { return capacity_; }`

## Line 375

````cpp
/// The grains of a piece of fruit.
````

Before: `std::int32_t fruit_grains() const { return fruit_grains_; }`

## Line 377

````cpp
/// Whether `point` lies `margin` inside a block's box.
````

Before: `bool covers(kinetra::Vec2 point, float margin = 0) const;`

## Line 379

````cpp
/// The block of the open world's square `square`, or nothing (or an enclosed world).
````

Before: `const PlantBlock *square(kinetra::GridCell square) const;`

## Line 382

````cpp
/// Writes into `ledger` every compartment re-summed from the cells, `food` (the world's
````

Before: `Ledger audited(std::size_t food, const std::vector<float> &energies,`

## Line 383

````cpp
/// pieces, as fruit), and `energies` and `grains` (the living's), keeping the flows (light,
````

Before: `Ledger audited(std::size_t food, const std::vector<float> &energies,`

## Line 384

````cpp
/// imported, explored, returned, sown, heat, eaten, start, arrived, weathered and lost) of
````

Before: `Ledger audited(std::size_t food, const std::vector<float> &energies,`

## Line 385

````cpp
/// the books: the conservation test's check of them.
````

Before: `Ledger audited(std::size_t food, const std::vector<float> &energies,`

## Line 390

````cpp
/// A cell of the layer: its block and its index there.
````

Before: `struct Place {`

## Line 394

````cpp
/// Fills `block`'s cells of ground, as `ground(center)` says, with the plants and soil of
````

Before: `std::pair<std::int64_t, std::int64_t> seed_block(PlantBlock &block,`

## Line 395

````cpp
/// the start, and returns their plants in quanta and their grains (plants' and soil's).
````

Before: `std::pair<std::int64_t, std::int64_t> seed_block(PlantBlock &block,`

## Line 398

````cpp
/// One second of one cell: growth, respiration, dieback, grains, decay and fruit.
````

Before: `void update_cell(PlantBlock &block, std::size_t index, const Fits &fits);`

## Line 400

````cpp
/// Bears a piece of fruit on cell `index` of `block` at a point that fits, if one is
````

Before: `std::optional<kinetra::Vec2> bear_on(PlantBlock &block, std::size_t index, const Fits &fits);`

## Line 401

````cpp
/// drawn; where.
````

Before: `std::optional<kinetra::Vec2> bear_on(PlantBlock &block, std::size_t index, const Fits &fits);`

## Line 403

````cpp
/// Whether cell `index` of `block` can bear a piece now: ground, room for one, plants and
````

Before: `bool can_bear(const PlantBlock &block, std::size_t index) const;`

## Line 404

````cpp
/// grains.
````

Before: `bool can_bear(const PlantBlock &block, std::size_t index) const;`

## Line 406

````cpp
/// The cell of `point`: in an enclosed world, of the nearest point of its box. Throws
````

Before: `Place place_of(kinetra::Vec2 point) const;`

## Line 407

````cpp
/// std::logic_error for a point of the open world on a square with no block.
````

Before: `Place place_of(kinetra::Vec2 point) const;`

## Line 409

````cpp
/// Calls `visit(block, index)` for every cell whose center lies within `radius` of
````

Before: `template <class Visit> void each_in(kinetra::Vec2 center, float radius, Visit visit);`

## Line 410

````cpp
/// `center`, the blocks in order and each in row-major order.
````

Before: `template <class Visit> void each_in(kinetra::Vec2 center, float radius, Visit visit);`

## Line 419

````cpp
/// The open world's square size (zero in an enclosed world), and its blocks by square.
````

Before: `float square_size_{};`

## Line 423

````cpp
/// The share of fruit_rate that holds this second, the open world's budget a second (zero
````

Before: `double fruit_share_{1}, budget_{}, chances_{};`

## Line 424

````cpp
/// in an enclosed world), and the summed chances of the cells that could bear this second.
````

Before: `double fruit_share_{1}, budget_{}, chances_{};`

## Line 426

````cpp
/// The marks of the last set_marks() and the cells they marked.
````

Before: `std::vector<PlantMark> marks_;`

## Line 429

````cpp
/// The factor of set_wild_growth().
````

Before: `double wild_growth_{1};`

## Line 431

````cpp
/// The grains every cell of ground weathers in this tick's second.
````

Before: `std::int32_t weathering_{};`

## Line 441

````cpp
// namespace evo
````
