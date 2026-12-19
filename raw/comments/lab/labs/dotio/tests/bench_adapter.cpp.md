# Comments of labs/dotio/tests/bench_adapter.cpp

Raw material, not published: the comments removed from `labs/dotio/tests/bench_adapter.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 32

````cpp
// --- Access to the world. The only part that follows changes of Dotio's interface. -----
````

Before: `constexpr int rows = Grid::rows, columns = Grid::columns;`

## Line 35

````cpp
// Legacy pixels per grid cell.
````

Before: `bool wall(Application &application, int row, int column) {`

## Line 50

````cpp
// --- The cells as a graph (#248). ------------------------------------------------------
````

Before: `struct CellGraph {`

## Line 52

````cpp
/// The free cells of a rectangle of `rows` × `columns` cells as a graph, linked as plan_route
````

Before: `struct CellGraph {`

## Line 53

````cpp
/// links them: eight neighbors, a diagonal only where both cells beside it are free. Vertices
````

Before: `struct CellGraph {`

## Line 54

````cpp
/// are numbered row by row, so every link runs from the lower vertex.
````

Before: `struct CellGraph {`

## Line 57

````cpp
/// The vertex of each cell, row by row; -1 for a blocked cell.
````

Before: `std::vector<int> vertex;`

## Line 59

````cpp
/// The cell of each vertex, row and column.
````

Before: `std::vector<std::pair<int, int>> cells;`

## Line 63

````cpp
/// The place of cell (row, column) in `vertex`, which must lie in the rectangle.
````

Before: `std::size_t place(int row, int column) const {`

## Line 72

````cpp
/// The graph of the cells of a `height` × `width` rectangle that `free(row, column)` takes.
````

Before: `template <class Free> CellGraph cell_graph(int height, int width, Free free) {`

## Line 82

````cpp
// East, then the three neighbors of the next row: each link once, from the lower vertex.
````

Before: `constexpr std::array<std::pair<int, int>, 4> forward{{{0, 1}, {1, -1}, {1, 0}, {1, 1}}};`

## Line 95

````cpp
/// The vertices of `graph` that `from` reaches over its links, `from` included.
````

Before: `std::vector<std::uint8_t> reached(const CellGraph &graph, int from) {`

## Line 118

````cpp
// --- Scripted player. -----------------------------------------------------------------
````

Before: `constexpr int ticks_per_second = static_cast<int>(Application::real_time_ups);`

## Line 120

````cpp
/// Ticks per simulated second; Dotio's fixed update rate.
````

Before: `constexpr int ticks_per_second = static_cast<int>(Application::real_time_ups);`

## Line 122

````cpp
/// Distance at which the player counts a waypoint as reached, in legacy pixels.
````

Before: `constexpr float waypoint_reach = 35;`

## Line 124

````cpp
/// Ticks without getting closer to the next waypoint before the player picks a new walk.
````

Before: `constexpr int player_patience_ticks = 90;`

## Line 126

````cpp
/// Farthest enemy the player shoots at, in legacy pixels: about the normal view.
````

Before: `constexpr float shooting_range = 900;`

## Line 129

````cpp
/// Ticks between two decisions of the evader and the kiter: the enemies' 20 Hz.
````

Before: `constexpr std::uint64_t player_decision_ticks = 3;`

## Line 131

````cpp
/// Ticks the evader remembers an enemy it saw: two simulated seconds.
````

Before: `constexpr std::uint64_t evader_memory_ticks = std::uint64_t{2} * ticks_per_second;`

## Line 133

````cpp
/// Cells from the player's cell to the edge of the evader's and the kiter's window: 25 × 25
````

Before: `constexpr int window_reach = 12;`

## Line 134

````cpp
/// cells, as the pursuers' search (#248).
````

Before: `constexpr int window_reach = 12;`

## Line 136

````cpp
/// Distance at which the kiter keeps its enemy, in legacy pixels: the edge of its range.
````

Before: `constexpr float kite_distance = 0.9f * shooting_range;`

## Line 138

````cpp
/// Distance to its goal's center within which the evader or the kiter stands still.
````

Before: `constexpr float goal_reach = 5;`

## Line 141

````cpp
/// The scripted player (#248, D8). Every strategy is deterministic for a seed: its own
````

Before: `class Player {`

## Line 142

````cpp
/// generator, and the world's state. It only reads the world and answers with ordinary
````

Before: `class Player {`

## Line 143

````cpp
/// commands, and plans with kinetra::WeightedGrid and kinetra::PursuitGame, so it does not
````

Before: `class Player {`

## Line 144

````cpp
/// depend on the enemy route planning it measures.
````

Before: `class Player {`

## Line 145

````cpp
///
````

Before: `class Player {`

## Line 146

````cpp
/// The walker walks to random free cells 6 to 16 cells away and shoots at the nearest enemy in
````

Before: `class Player {`

## Line 147

````cpp
/// sight. The evader and the kiter decide every third tick, as the enemies do, on the 25 × 25
````

Before: `class Player {`

## Line 148

````cpp
/// cells around the player's cell, and walk as the walker while they have nothing to do.
````

Before: `class Player {`

## Line 160

````cpp
// The window moved or the player respawned: the route is stale.
````

Before: `const auto shift = offset - offset_;`

## Line 161

````cpp
// What the evader saw and the goal move with the window; a respawn forgets them.
````

Before: `const auto shift = offset - offset_;`

## Line 184

````cpp
// Evading or kiting: toward the goal cell's center; a later walk plans anew.
````

Before: `route_.clear();`

## Line 202

````cpp
/// The walker's step: toward the next waypoint of its walk, planning a new walk at the end
````

Before: `void walk(Application &application, kinetra::Vec2 position, Commands &commands) {`

## Line 203

````cpp
/// of one or when it stopped getting closer.
````

Before: `void walk(Application &application, kinetra::Vec2 position, Commands &commands) {`

## Line 237

````cpp
// Kinetra's cos and sin round alike on every C library, so a seed walks to the same
````

Before: `const kinetra::Vec2 direction = kinetra::unit_vector(angle);`

## Line 238

````cpp
// goal cells, and plays the same game, on Linux and on Windows.
````

Before: `const kinetra::Vec2 direction = kinetra::unit_vector(angle);`

## Line 267

````cpp
/// The cells within window_reach of the player's cell as a graph, its border cells the exits
````

Before: `static CellGraph window(Application &application, kinetra::Vec2 position, std::pair<int, int> &corner) {`

## Line 268

````cpp
/// to the rest of the maze; the window's corner cell in `corner`.
````

Before: `static CellGraph window(Application &application, kinetra::Vec2 position, std::pair<int, int> &corner) {`

## Line 284

````cpp
/// Remembers where the evader saw each enemy in sight and when, by pool slot.
````

Before: `void remember(Application &application, kinetra::Vec2 position, std::uint64_t tick) {`

## Line 298

````cpp
/// The evader's goal: the center of the linked cell, or its own, where it keeps the most
````

Before: `std::optional<kinetra::Vec2> evade(Application &application, kinetra::Vec2 position, std::uint64_t tick) {`

## Line 299

````cpp
/// territory against the enemies seen in the last two seconds, one round of #248's game
````

Before: `std::optional<kinetra::Vec2> evade(Application &application, kinetra::Vec2 position, std::uint64_t tick) {`

## Line 300

````cpp
/// without search, a cell in their sight last; none when it saw no enemy in the window.
````

Before: `std::optional<kinetra::Vec2> evade(Application &application, kinetra::Vec2 position, std::uint64_t tick) {`

## Line 308

````cpp
// The nearest four enemies seen recently, by slot on a tie, on a cell of the window.
````

Before: `std::vector<std::pair<float, std::size_t>> recent;`

## Line 339

````cpp
// In the game's order, farthest from the nearest pursuer first, so a tie runs away.
````

Before: `std::size_t best = moves.front();`

## Line 354

````cpp
/// The kiter's goal: the center of the linked cell, or its own, whose distance to the
````

Before: `std::optional<kinetra::Vec2> kite(Application &application, kinetra::Vec2 position) {`

## Line 355

````cpp
/// nearest enemy in sight is nearest kite_distance, among those that keep it in sight if
````

Before: `std::optional<kinetra::Vec2> kite(Application &application, kinetra::Vec2 position) {`

## Line 356

````cpp
/// any does; none when no enemy in the window is in sight.
````

Before: `std::optional<kinetra::Vec2> kite(Application &application, kinetra::Vec2 position) {`

## Line 367

````cpp
// Its own cell first, then the linked cells in the game's order of vertices: a tie
````

Before: `const auto self = std::size_t(graph.at(row, column));`

## Line 368

````cpp
// keeps the first.
````

Before: `const auto self = std::size_t(graph.at(row, column));`

## Line 391

````cpp
/// Where and when the evader last saw an enemy.
````

Before: `struct Seen {`

## Line 410

````cpp
// --- Observation. ---------------------------------------------------------------------
````

Before: `using State = AiState;`

## Line 414

````cpp
/// Ticks a moving enemy may stay within stuck_radius of one point before it counts as stuck.
````

Before: `constexpr std::uint64_t stuck_ticks = std::uint64_t{2} * ticks_per_second;`

## Line 416

````cpp
/// Distance an enemy must leave its anchor point by to count as moving, in legacy pixels.
````

Before: `constexpr float stuck_radius = 25;`

## Line 418

````cpp
/// Depth an enemy's body may reach into a wall cell before the tick counts as an overlap, in
````

Before: `constexpr float overlap_tolerance = 2;`

## Line 419

````cpp
/// legacy pixels. Contact pushes a body out after each move, so a small depth is normal.
````

Before: `constexpr float overlap_tolerance = 2;`

## Line 421

````cpp
/// Distance between an enemy that left and the player within which it left by touching the
````

Before: `constexpr float contact_margin = 12;`

## Line 422

````cpp
/// player, beyond two enemy radii, in legacy pixels.
````

Before: `constexpr float contact_margin = 12;`

## Line 424

````cpp
/// Most ticks a run takes.
````

Before: `constexpr std::uint64_t most_ticks = 100000000;`

## Line 426

````cpp
/// The largest budget a variant may give one search (#248, step 9): nodes or iterations.
````

Before: `constexpr long long most_budget = 1000000;`

## Line 429

````cpp
/// What the observer remembers about one enemy slot between two ticks.
````

Before: `struct Slot {`

## Line 436

````cpp
/// The velocity after the last update, and, for the path length per leg (#247), where the
````

Before: `kinetra::Vec2 velocity{}, pursuit_origin{};`

## Line 437

````cpp
/// current pursuit began and the distance travelled since, in legacy pixels.
````

Before: `kinetra::Vec2 velocity{}, pursuit_origin{};`

## Line 440

````cpp
/// Whether the enemy followed a route after the last update (#247).
````

Before: `bool on_route{};`

## Line 444

````cpp
/// Deepest overlap of `enemy`'s body with a wall cell, in legacy pixels; zero when clear.
````

Before: `float wall_overlap(Application &application, const Enemy &enemy) {`

## Line 461

````cpp
/// Mixes `value`, rounded to a sixteenth of a legacy pixel, into an FNV-1a style `hash`.
````

Before: `void mix(std::uint64_t &hash, float value) {`

## Line 466

````cpp
/// Counts what the enemies of one game do, tick by tick, from what the world shows before and
````

Before: `class Observer {`

## Line 467

````cpp
/// after each update; with an event stream, writes a line per counted event.
````

Before: `class Observer {`

## Line 477

````cpp
/// Remembers what an update changes: the player's health, kills, respawns and position, and
````

Before: `void before() {`

## Line 478

````cpp
/// the window's offset.
````

Before: `void before() {`

## Line 487

````cpp
/// Counts tick `tick` after its update.
````

Before: `void after(Application &application, std::uint64_t tick, BehaviorRun &run) {`

## Line 520

````cpp
/// Writes the path columns of the whole run (#247) into `run`, after its last update.
````

Before: `void finish(BehaviorRun &run) const {`

## Line 539

````cpp
/// Counts what enemy slot `index` did in tick `tick`.
````

Before: `void observe(Application &application, const Enemy &enemy, Slot &slot, int index, std::uint64_t tick,`

## Line 566

````cpp
// The path's shape in grid cells, above a tenth of the top speed: the speed at which
````

Before: `const auto moved = enemy.body.position - slot.position;`

## Line 567

````cpp
// the fastest state's push settles under friction (#247).
````

Before: `const auto moved = enemy.body.position - slot.position;`

## Line 569

````cpp
// How a path looks is measured where an enemy follows a route (as Demo's, settled with
````

Before: `if (slot.on_route)`

## Line 570

````cpp
// the user on 2026-12-04, #247).
````

Before: `if (slot.on_route)`

## Line 608

````cpp
/// Counts how an active enemy left: touching the player, killed by it, or otherwise.
````

Before: `void left(const Enemy &enemy, const Slot &slot, int index, std::uint64_t tick, kinetra::Vec2 shift,`

## Line 617

````cpp
// Counted in kills by after().
````

Before: `event(tick, index, "killed", name(slot.state));`

## Line 625

````cpp
/// Counts an enemy's change from its slot's state to `state`.
````

Before: `void transition(const Enemy &enemy, Slot &slot, State state, int index, std::uint64_t tick,`

## Line 633

````cpp
// A pursuit that found the player or gave up at the end of its route is a
````

Before: `if (state == State::attack || state == State::wander)`

## Line 634

````cpp
// completed leg, from where it began to where it ended.
````

Before: `if (state == State::attack || state == State::wander)`

## Line 655

````cpp
/// The largest push of any state in an update, in legacy pixels per update: the strongest
````

Before: `float top_push() {`

## Line 656

````cpp
/// state force times the difficulty's movement multiplier.
````

Before: `float top_push() {`

## Line 666

````cpp
/// The path shape of every enemy, in grid cells (#247).
````

Before: `kinetra_lab::testing::PathMeasure paths_;`

## Line 676

````cpp
/// What a scenario's name asks: `capture-1`, `capture-2`, `capture-3`, or a difficulty with an
````

Before: `BenchScenario scenario_of(const std::string &name) {`

## Line 677

````cpp
/// optional player after a colon.
````

Before: `BenchScenario scenario_of(const std::string &name) {`

## Line 714

````cpp
// --- The capture game (#248). ------------------------------------------------------------
````

Before: `constexpr int arena_size = 16;`

## Line 716

````cpp
/// Cells on a side of a capture arena.
````

Before: `constexpr int arena_size = 16;`

## Line 718

````cpp
/// Fewest cells of an arena's largest connected part.
````

Before: `constexpr std::size_t arena_least_cells = 64;`

## Line 720

````cpp
/// Cells on a side of a district of Dotio's terrain, and the districts an arena is drawn from on
````

Before: `constexpr int district_size = 32, arena_districts = 8;`

## Line 721

````cpp
/// a side.
````

Before: `constexpr int district_size = 32, arena_districts = 8;`

## Line 723

````cpp
/// Fewest rounds to capture under best play of a start.
````

Before: `constexpr std::size_t capture_least_rounds = 4;`

## Line 725

````cpp
/// Three pursuers (capture-3, #248's step 9): the fewest moves from the evader to each pursuer's
````

Before: `constexpr std::size_t three_least_distance = 6;`

## Line 726

````cpp
/// start, the evader's search budget in nodes, and the rounds after which a game ends uncaptured.
````

Before: `constexpr std::size_t three_least_distance = 6;`

## Line 730

````cpp
/// The second words of the seed sequences of the arena's and the start's streams.
````

Before: `constexpr std::uint32_t arena_stream = 0x41524E41;`

## Line 731

````cpp
// "ARNA"
````

Before: `constexpr std::uint32_t start_stream = 0x53545254;`

## Line 732

````cpp
// "STRT"
````

Before: `constexpr std::uint32_t player_stream = 0x504C5952;`

## Line 733

````cpp
// "PLYR"
````

Before: `constexpr std::uint32_t search_stream = 0x53524348;`

## Line 734

````cpp
// "SRCH", the noise of the pursuers' search
````

Before: `std::size_t rounds_of(std::size_t moves, std::size_t cycle) {`

## Line 736

````cpp
/// Rounds that `moves` moves of a cycle of `cycle` moves per round take, the last begun one
````

Before: `std::size_t rounds_of(std::size_t moves, std::size_t cycle) {`

## Line 737

````cpp
/// counted.
````

Before: `std::size_t rounds_of(std::size_t moves, std::size_t cycle) {`

## Line 742

````cpp
/// A variant's settings from its JSON object.
````

Before: `BenchVariant parse_variant(const std::string &name, const std::string &text) {`

## Line 749

````cpp
// The level's settings apply once the strength is known, whatever the keys' order.
````

Before: `std::optional<std::string> search;`

## Line 758

````cpp
// Each step of #247's plan adds its switch here, off by default, as in Demo.
````

Before: `if (!value.is_object())`

## Line 781

````cpp
// How well the enemies think (#248, D5).
````

Before: `if (!value.is_number_integer() || value.get<long long>() < 0 ||`

## Line 787

````cpp
// Step 9 of #248: alpha-beta against Monte Carlo tree search at one level.
````

Before: `if (!value.is_string() || (value != "alpha-beta" && value != "monte-carlo"))`

## Line 798

````cpp
// The state forces, the parameters kinetra_bench tune searches (#248, step 7).
````

Before: `if (!value.is_object())`

## Line 844

````cpp
/// One statistic of the behavior benchmark's table: its label, its printf format and how it
````

Before: `struct Statistic {`

## Line 845

````cpp
/// follows from a variant's runs on one difficulty.
````

Before: `struct Statistic {`

## Line 848

````cpp
/// Its column in statistics.csv.
````

Before: `const char *column;`

## Line 854

````cpp
/// Simulated ticks per minute, and per enemy-minute: one simulated enemy for 60 s.
````

Before: `constexpr double ticks_per_minute = 60.0 * ticks_per_second;`

## Line 857

````cpp
/// The statistics in the behavior benchmark's order; rates per minute of simulated time, or
````

Before: `const std::vector<Statistic> &statistics() {`

## Line 858

````cpp
/// per enemy-minute. The times come last, so that what a machine changes stays apart.
````

Before: `const std::vector<Statistic> &statistics() {`

## Line 935

````cpp
/// `value` printed by `format`, as printf() would.
````

Before: `std::string formatted(const char *format, double value) {`

## Line 947

````cpp
// namespace
````

Before: `PlayerStrategy mixed_strategy(std::uint32_t seed) {`

## Line 959

````cpp
// The arena sits in a grid of walls one cell from its corner, so the grid's own sight test
````

Before: `Grid grid;`

## Line 960

````cpp
// stops at the arena's edge.
````

Before: `Grid grid;`

## Line 973

````cpp
// The largest connected part, the first of equal ones.
````

Before: `std::vector<std::uint8_t> part, largest;`

## Line 1013

````cpp
/// The pursuers' policy in the capture game at a strength (#248). Level 0 steps along a shortest
````

Before: `class CapturePolicy {`

## Line 1014

````cpp
/// route to the evader, ties by vertex: the game's first move. Above, the pursuers play the line
````

Before: `class CapturePolicy {`

## Line 1015

````cpp
/// of best play of the level's PursuitSearch, as the game's group does but without a reaction
````

Before: `class CapturePolicy {`

## Line 1016

````cpp
/// time, which the abstract game has no clock for: a group as large as the level allows searches
````

Before: `class CapturePolicy {`

## Line 1017

````cpp
/// together from the first pursuer's move of each round and plays its line's moves to the
````

Before: `class CapturePolicy {`

## Line 1018

````cpp
/// round's end; a group of one, each pursuer alone in a game of its own. The noise draws from a
````

Before: `class CapturePolicy {`

## Line 1019

````cpp
/// stream of the seed's own.
````

Before: `class CapturePolicy {`

## Line 1036

````cpp
/// The move of the pursuer to move in `state`, one of `moves` in the game's order.
````

Before: `std::size_t move(const kinetra::PursuitState &state, const std::vector<std::size_t> &moves) {`

## Line 1042

````cpp
// Its own game, the evader just moved: the evader to its vertex, then the pursuer.
````

Before: `const auto &own = alone_[who];`

## Line 1050

````cpp
// The group's moves up to the evader's next move.
````

Before: `const auto plan = search_.search(*game_, state, level_, noise_);`

## Line 1075

````cpp
// namespace
````

Before: `namespace {`

## Line 1078

````cpp
/// capture-3: three pursuers on the arena of `seed` against an evader that searches by alpha-beta
````

Before: `BehaviorRun play_three(std::uint32_t seed, const StrengthLevel &level) {`

## Line 1079

````cpp
/// (see play_capture()).
````

Before: `BehaviorRun play_three(std::uint32_t seed, const StrengthLevel &level) {`

## Line 1088

````cpp
// Route distances from the evader: a game of one pursuer whose evaluation is its distance.
````

Before: `kinetra::PursuitRules apart_rules;`

## Line 1095

````cpp
// The start: the evader on a cell of its own, each pursuer on a cell at least
````

Before: `const std::size_t evader = std::size_t(kinetra::uniform_index(random, int(n)));`

## Line 1096

````cpp
// three_least_distance moves away and out of its sight.
````

Before: `const std::size_t evader = std::size_t(kinetra::uniform_index(random, int(n)));`

## Line 1133

````cpp
// No exact value: the gap is the rounds to capture.
````

Before: `run.capture_gap = game.captured(state) ? rounds_of(state.moves, cycle) : three_cap_rounds;`

## Line 1140

````cpp
// namespace
````

Before: `BehaviorRun play_capture(std::uint32_t seed, std::size_t pursuers, int strength,`

## Line 1154

````cpp
// The pursuers' evaluation of the game (pursuit_rules()); the table and level 0's moves do
````

Before: `const auto rules = pursuit_rules(`

## Line 1155

````cpp
// not depend on it.
````

Before: `const auto rules = pursuit_rules(`

## Line 1162

````cpp
// The starts: the evader to move at a round's start (step 0, the fastest digit of an index),
````

Before: `std::vector<std::size_t> starts;`

## Line 1163

````cpp
// captured under best play in capture_least_rounds rounds or more.
````

Before: `std::vector<std::size_t> starts;`

## Line 1188

````cpp
// The table's best move, the latest capture or none (retrograde_never, the largest
````

Before: `std::optional<std::uint16_t> best;`

## Line 1189

````cpp
// value); a tie keeps the first in the game's order.
````

Before: `std::optional<std::uint16_t> best;`

## Line 1271

````cpp
// Rounded up, so a run lasts at least the seconds asked; the tolerance keeps 180 s at 10,800
````

Before: `ticks_ = std::max<std::uint64_t>(1, std::uint64_t(std::ceil(ticks - 1e-9 * ticks)));`

## Line 1272

````cpp
// ticks.
````

Before: `ticks_ = std::max<std::uint64_t>(1, std::uint64_t(std::ceil(ticks - 1e-9 * ticks)));`

## Line 1281

````cpp
// The abstract game alone: no simulation, so its event log has no events.
````

Before: `if (event_log)`

## Line 1318

````cpp
/// The index of `name` among BenchAdapter::columns.
````

Before: `std::size_t column_index(std::string_view name) {`

## Line 1333

````cpp
/// Columns of runs.csv: the compared ones, then elapsed_ms, ticks_per_second and replay.
````

Before: `const std::size_t compared_columns =`

## Line 1338

````cpp
/// The number in the field of column `name` of a runs.csv line.
````

Before: `double number_field(std::span<const std::string> fields, std::string_view name) {`

## Line 1352

````cpp
// namespace
````

Before: `std::vector<double> BenchMetrics::values(std::span<const std::string> fields) const {`

## Line 1422

````cpp
// The behavior benchmark's combination of its seeds' fingerprints, in seed order.
````

Before: `sum.fingerprint = sum.fingerprint * 31 + r.fingerprint;`

## Line 1472

````cpp
// namespace dotio::testing
````
