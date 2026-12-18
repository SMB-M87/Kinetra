# Comments of labs/dotio/include/dotio/simulation.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/simulation.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 30

````cpp
/// The seeded random streams of a simulation, one per purpose, so that drawing more from one
````

Before: `struct RandomStreams {`

## Line 31

````cpp
/// does not shift the others. Simulation::initialize() seeds each from the simulation's seed
````

Before: `struct RandomStreams {`

## Line 32

````cpp
/// and the stream's tag.
````

Before: `struct RandomStreams {`

## Line 34

````cpp
/// Spawning: positions, pressure and admission.
````

Before: `std::mt19937 population{0};`

## Line 36

````cpp
/// Wander headings and their drift.
````

Before: `std::mt19937 wander{0};`

## Line 38

````cpp
/// Enemy fear and path-wander targets.
````

Before: `std::mt19937 behavior{0};`

## Line 40

````cpp
/// Spawn points of the player and the ghost, and the dormant pool's first positions.
````

Before: `std::mt19937 placement{0};`

## Line 42

````cpp
/// The noise of the pursuit group's search (#248, PursuitPlanner).
````

Before: `std::mt19937 search{0};`

## Line 44

````cpp
/// Seeds every stream from `seed` and the stream's own tag.
````

Before: `void seed(std::uint32_t seed);`

## Line 48

````cpp
/// Own the streamed-world game population, projectiles and grid.
````

Before: `class Simulation {`

## Line 49

````cpp
/// Addresses stay stable because enemies and their state objects reference this world.
````

Before: `class Simulation {`

## Line 60

````cpp
/// The balance in use: the preset of its difficulty until settings() changes it.
````

Before: `Balance balance_;`

## Line 71

````cpp
/// The simulated enemies, indexed for neighbor separation at the start of every
````

Before: `Neighbors neighbors_;`

## Line 72

````cpp
/// update_enemies().
````

Before: `Neighbors neighbors_;`

## Line 76

````cpp
/// The last round that ended, in either mode; waiting_ while it is over in AfterDeath::wait.
````

Before: `std::optional<RoundEnd> last_round_;`

## Line 79

````cpp
/// The running round: bolt kills, the fastest bolt shot, the ticks finished and the health
````

Before: `int round_kills_{};`

## Line 80

````cpp
/// samples (a ring of the last RoundEnd::trace_samples - 1, `trace_count_` in all), and what
````

Before: `int round_kills_{};`

## Line 81

````cpp
/// keeps it from counting.
````

Before: `int round_kills_{};`

## Line 90

````cpp
/// Starts the running round's counters anew, for initialize() and reset().
````

Before: `void start_round();`

## Line 94

````cpp
/// Throws std::invalid_argument for a difficulty without a preset.
````

Before: `explicit Simulation(Difficulty difficulty = Difficulty::medium) : balance_(difficulty) {}`

## Line 98

````cpp
/// The neighbor index Enemy::update() pushes an enemy apart with. update_enemies()
````

Before: `Neighbors &neighbors() { return neighbors_; }`

## Line 99

````cpp
/// indexes the simulated enemies before it moves them and reports every move; a case that
````

Before: `Neighbors &neighbors() { return neighbors_; }`

## Line 100

````cpp
/// calls Enemy::update() itself indexes them first.
````

Before: `Neighbors &neighbors() { return neighbors_; }`

## Line 103

````cpp
/// Starts a new world for `seed` at `difficulty`: terrain, player, a dormant enemy pool,
````

Before: `void initialize(std::uint32_t seed, Difficulty difficulty = Difficulty::medium);`

## Line 104

````cpp
/// the preset of the difficulty as settings() and a default enemy_tuning(). The seed also
````

Before: `void initialize(std::uint32_t seed, Difficulty difficulty = Difficulty::medium);`

## Line 105

````cpp
/// seeds every random stream of the world, so the same seed and the same commands give the
````

Before: `void initialize(std::uint32_t seed, Difficulty difficulty = Difficulty::medium);`

## Line 106

````cpp
/// same run. Throws std::invalid_argument for a difficulty without a preset, before
````

Before: `void initialize(std::uint32_t seed, Difficulty difficulty = Difficulty::medium);`

## Line 107

````cpp
/// anything changes.
````

Before: `void initialize(std::uint32_t seed, Difficulty difficulty = Difficulty::medium);`

## Line 109

````cpp
/// The balance this world runs with. It starts as the preset of the difficulty and
````

Before: `const DifficultySettings &difficulty_settings() const { return balance_.settings; }`

## Line 110

````cpp
/// follows every change made through settings().
````

Before: `const DifficultySettings &difficulty_settings() const { return balance_.settings; }`

## Line 112

````cpp
/// The balance of this world, for changing it while the world runs.
````

Before: `DifficultySettings &settings() { return balance_.settings; }`

## Line 113

````cpp
///
````

Before: `DifficultySettings &settings() { return balance_.settings; }`

## Line 114

````cpp
/// The world reads the values where it uses them: movement, firing, pursuit and spawning
````

Before: `DifficultySettings &settings() { return balance_.settings; }`

## Line 115

````cpp
/// follow at once, `enemy_hits` when an enemy next spawns. Values are not checked here;
````

Before: `DifficultySettings &settings() { return balance_.settings; }`

## Line 116

````cpp
/// keep them within what validate(const DifficultySettings &) accepts. reset() keeps
````

Before: `DifficultySettings &settings() { return balance_.settings; }`

## Line 117

````cpp
/// them, reset_tuning() and initialize() restore the preset.
````

Before: `DifficultySettings &settings() { return balance_.settings; }`

## Line 119

````cpp
/// The wander mode and state forces of this world's enemies, read on every update.
````

Before: `EnemyTuning &enemy_tuning() { return balance_.tuning; }`

## Line 120

````cpp
/// Values are not checked here; keep them within what validate(const EnemyTuning &)
````

Before: `EnemyTuning &enemy_tuning() { return balance_.tuning; }`

## Line 121

````cpp
/// accepts. reset() keeps them, reset_tuning() and initialize() restore the defaults.
````

Before: `EnemyTuning &enemy_tuning() { return balance_.tuning; }`

## Line 124

````cpp
/// Restores settings() to the preset of the difficulty and enemy_tuning() to its defaults.
````

Before: `void reset_tuning();`

## Line 126

````cpp
/// Generator behind steering wander: the headings enemies start with and their drift.
````

Before: `std::mt19937 &wander_random() { return random_.wander; }`

## Line 127

````cpp
/// Seeded from the world's seed in initialize(), so the same seed and the same calls
````

Before: `std::mt19937 &wander_random() { return random_.wander; }`

## Line 128

````cpp
/// give the same wander. Only the wander code draws from it.
````

Before: `std::mt19937 &wander_random() { return random_.wander; }`

## Line 130

````cpp
/// Generator behind enemy fear (on spawn, reset and reload) and the targets and jitter of
````

Before: `std::mt19937 &behavior_random() { return random_.behavior; }`

## Line 131

````cpp
/// path-mode wander. Seeded from the world's seed in initialize().
````

Before: `std::mt19937 &behavior_random() { return random_.behavior; }`

## Line 133

````cpp
/// Generator behind the noise of the pursuit group's search (#248). Seeded from the world's
````

Before: `std::mt19937 &search_random() { return random_.search; }`

## Line 134

````cpp
/// seed in initialize(); only the search draws from it.
````

Before: `std::mt19937 &search_random() { return random_.search; }`

## Line 137

````cpp
/// Starts a new life after the player's death: respawns the player and retires every
````

Before: `void reset();`

## Line 138

````cpp
/// enemy and projectile. Difficulty, settings() and enemy_tuning() stay as they are.
````

Before: `void reset();`

## Line 140

````cpp
/// Number of reset() calls so far: the rounds that ended and were followed by a new one. A
````

Before: `std::uint64_t reset_count() const { return resets_; }`

## Line 141

````cpp
/// reset moves the player to a new spawn point, so drawing must not blend across one.
````

Before: `std::uint64_t reset_count() const { return resets_; }`

## Line 144

````cpp
/// What the world does at the player's death. A new world restarts at once
````

Before: `AfterDeath after_death() const { return after_death_; }`

## Line 145

````cpp
/// (AfterDeath::restart); Dotio's interactive session sets AfterDeath::wait. Kept across
````

Before: `AfterDeath after_death() const { return after_death_; }`

## Line 146

````cpp
/// initialize() and reset().
````

Before: `AfterDeath after_death() const { return after_death_; }`

## Line 149

````cpp
/// Ends the round at the player's death by `cause`, the hit coming from direction `from`
````

Before: `void end_round(DeathCause cause, kinetra::Vec2 from);`

## Line 150

````cpp
/// (see RoundEnd::from; it is normalized here): records last_round(), then in
````

Before: `void end_round(DeathCause cause, kinetra::Vec2 from);`

## Line 151

````cpp
/// AfterDeath::restart calls reset() at once, and in AfterDeath::wait makes round_over() the
````

Before: `void end_round(DeathCause cause, kinetra::Vec2 from);`

## Line 152

````cpp
/// round's end until continue_round(). Draws no random number before reset(). Does nothing
````

Before: `void end_round(DeathCause cause, kinetra::Vec2 from);`

## Line 153

````cpp
/// while round_over(). The arrows and kamikazes call it when health reaches zero.
````

Before: `void end_round(DeathCause cause, kinetra::Vec2 from);`

## Line 155

````cpp
/// The round's end while it is over in AfterDeath::wait, or null while a round runs. While
````

Before: `const RoundEnd *round_over() const { return waiting_ ? &*last_round_ : nullptr; }`

## Line 156

````cpp
/// it is set, the player is inert (the dying ticks): it does not move, shoot, regenerate,
````

Before: `const RoundEnd *round_over() const { return waiting_ ? &*last_round_ : nullptr; }`

## Line 157

````cpp
/// take damage or bump into enemies, its bolts still in flight earn nothing, and
````

Before: `const RoundEnd *round_over() const { return waiting_ ? &*last_round_ : nullptr; }`

## Line 158

````cpp
/// survival_seconds() stands; enemies, arrows, bolts and crates run on.
````

Before: `const RoundEnd *round_over() const { return waiting_ ? &*last_round_ : nullptr; }`

## Line 160

````cpp
/// The last round that ended, in either mode, or nothing before the first death.
````

Before: `const std::optional<RoundEnd> &last_round() const { return last_round_; }`

## Line 162

````cpp
/// Starts the next round after round_over(): calls reset(), so reset_count() counts it. Does
````

Before: `void continue_round();`

## Line 163

````cpp
/// nothing while a round runs.
````

Before: `void continue_round();`

## Line 165

````cpp
/// The end of one game tick, which dotio::ClampPlayer calls: counts the tick, takes a health
````

Before: `void finish_tick(bool invulnerable);`

## Line 166

````cpp
/// sample every sixth one (10 a second at 60 Hz) and notes whether `invulnerable` was on and
````

Before: `void finish_tick(bool invulnerable);`

## Line 167

````cpp
/// the balance left its preset. Does nothing while round_over().
````

Before: `void finish_tick(bool invulnerable);`

## Line 169

````cpp
/// Spans of the enemies' routes that path smoothing sent back to the unsmoothed route since
````

Before: `std::uint64_t smoothing_fallbacks() const { return smoothing_fallbacks_; }`

## Line 170

````cpp
/// the simulation was made (#247, kinetra::SmoothedPath::fallbacks); zero with smoothing off.
````

Before: `std::uint64_t smoothing_fallbacks() const { return smoothing_fallbacks_; }`

## Line 172

````cpp
/// Adds `fallbacks`, zero or more, to smoothing_fallbacks(); Enemy::smoothed() calls it.
````

Before: `void count_smoothing_fallbacks(int fallbacks) { smoothing_fallbacks_ += std::uint64_t(fallbacks); }`

## Line 174

````cpp
/// Simulated seconds since the start or the last reset; pauses and the dying ticks of
````

Before: `double survival_seconds() const { return survival_seconds_; }`

## Line 175

````cpp
/// round_over() do not count.
````

Before: `double survival_seconds() const { return survival_seconds_; }`

## Line 177

````cpp
/// Half extents of the spawn rectangle around the player, in legacy pixels: 1.75 times
````

Before: `kinetra::Vec2 spawn_half(kinetra::Vec2 normal_half, kinetra::Vec2 active_half) const {`

## Line 178

````cpp
/// `normal_half` at the start, growing to `active_half` after five simulated minutes.
````

Before: `kinetra::Vec2 spawn_half(kinetra::Vec2 normal_half, kinetra::Vec2 active_half) const {`

## Line 185

````cpp
/// Shifts the resident window by whole 16-cell steps when the player leaves cells 48 to
````

Before: `kinetra::Vec2 stream_around_player();`

## Line 186

````cpp
/// 106 of it on an axis, regenerates the grid, and moves every object by the shift. Returns
````

Before: `kinetra::Vec2 stream_around_player();`

## Line 187

````cpp
/// the shift in legacy pixels (zero when none), which the caller subtracts from its own
````

Before: `kinetra::Vec2 stream_around_player();`

## Line 188

````cpp
/// positions. Routes are dropped.
````

Before: `kinetra::Vec2 stream_around_player();`

## Line 190

````cpp
/// The cell of the unbounded world at the window's cell (0, 0): adding it turns a window
````

Before: `math::GridEntry window_corner() const { return {offset_row_, offset_column_}; }`

## Line 191

````cpp
/// cell into one that streaming does not change.
````

Before: `math::GridEntry window_corner() const { return {offset_row_, offset_column_}; }`

## Line 193

````cpp
/// Legacy position of the window's corner in the unbounded world: adding it turns a
````

Before: `kinetra::Vec2 world_offset() const {`

## Line 194

````cpp
/// window position into one that streaming does not change.
````

Before: `kinetra::Vec2 world_offset() const {`

## Line 198

````cpp
/// Terrain of window cell (row, column), resident or not: 1 for a wall.
````

Before: `int terrain_cell(int row, int column) const {`

## Line 202

````cpp
/// What a teleport to window cell (row, column) meets: the grid inside the resident
````

Before: `int teleport_cell(int row, int column) const {`

## Line 203

````cpp
/// area, the terrain outside it (any row and column).
````

Before: `int teleport_cell(int row, int column) const {`

## Line 211

````cpp
/// Keeps the population around `center` (the player): updates the resident cells to the
````

Before: `void stream_enemies(kinetra::Vec2 center, kinetra::Vec2 normal_half, kinetra::Vec2 active_half,`

## Line 212

````cpp
/// `retained_half` rectangle, retires enemies outside it, freezes those outside
````

Before: `void stream_enemies(kinetra::Vec2 center, kinetra::Vec2 normal_half, kinetra::Vec2 active_half,`

## Line 213

````cpp
/// `active_half`, and spawns at most one enemy per call outside the view (`normal_half`)
````

Before: `void stream_enemies(kinetra::Vec2 center, kinetra::Vec2 normal_half, kinetra::Vec2 active_half,`

## Line 214

````cpp
/// when the fuzzy spawn rate has earned a credit. Half extents in legacy pixels;
````

Before: `void stream_enemies(kinetra::Vec2 center, kinetra::Vec2 normal_half, kinetra::Vec2 active_half,`

## Line 215

````cpp
/// `elapsed` is simulated seconds, zero while paused. Throws std::invalid_argument for a
````

Before: `void stream_enemies(kinetra::Vec2 center, kinetra::Vec2 normal_half, kinetra::Vec2 active_half,`

## Line 216

````cpp
/// negative or nonfinite `elapsed`.
````

Before: `void stream_enemies(kinetra::Vec2 center, kinetra::Vec2 normal_half, kinetra::Vec2 active_half,`

## Line 219

````cpp
/// Moves the crates over `delta` updates and resolves their contacts with the player,
````

Before: `void update_objects(float delta);`

## Line 220

````cpp
/// the enemies, each other and the walls.
````

Before: `void update_objects(float delta);`

## Line 222

````cpp
/// The crates: dynamic bodies without AI, one per loaded room.
````

Before: `const auto &get_objects() const { return crates_.all(); }`

## Line 225

````cpp
/// Seconds per decision tick: 1/20.
````

Before: `float get_tick_rate() const;`

## Line 234

````cpp
/// The ghost: the free camera of Debug Mode, moved like a player but not simulated.
````

Before: `dotio::Player &get_ghost();`

## Line 237

````cpp
/// Fills the next pool slot (see Tracker::add_instance).
````

Before: `void add_enemy(kinetra::Vec2 position, kinetra::Vec2 target, const float fear);`

## Line 242

````cpp
/// Fills the next bolt slot. Every bolt counts as shot by the player: the fastest one of the
````

Before: `void add_bolt(const kinetra::Vec2 position, const kinetra::Vec2 velocity);`

## Line 243

````cpp
/// round is RoundNumbers::highest_bolt_speed.
````

Before: `void add_bolt(const kinetra::Vec2 position, const kinetra::Vec2 velocity);`

## Line 246

````cpp
/// The passing step of one update, which runs before update_enemies(): forgets the passing
````

Before: `void pass_enemies();`

## Line 247

````cpp
/// events of the last update and, while passing() is on, hands every pool slot and the
````

Before: `void pass_enemies();`

## Line 248

````cpp
/// player to the coordinator, sets every enemy's passing target and plans again the route
````

Before: `void pass_enemies();`

## Line 249

````cpp
/// of every enemy whose plan ended. It moves no enemy. While passing() is off it does
````

Before: `void pass_enemies();`

## Line 250

````cpp
/// nothing else, so the setting is the switch of this step.
````

Before: `void pass_enemies();`

## Line 252

````cpp
/// One update of every simulated enemy: target, movement, wall collision. The simulated
````

Before: `void update_enemies(const float delta, const bool invulnerable);`

## Line 253

````cpp
/// enemies are indexed in neighbors() first, so each separates from every other it
````

Before: `void update_enemies(const float delta, const bool invulnerable);`

## Line 254

````cpp
/// overlaps, in pool order. `invulnerable` is the invulnerable debug mode. A game update
````

Before: `void update_enemies(const float delta, const bool invulnerable);`

## Line 255

````cpp
/// runs pass_enemies() first (dotio::GameTick).
````

Before: `void update_enemies(const float delta, const bool invulnerable);`

## Line 258

````cpp
/// The pursuit group's step of a decision tick, before the enemies decide (#248): at a
````

Before: `void plan_pursuits() { pursuit_.plan(*this); }`

## Line 259

````cpp
/// strength above 0 it forms the group and gives its members their pursuit goals
````

Before: `void plan_pursuits() { pursuit_.plan(*this); }`

## Line 260

````cpp
/// (PursuitPlanner); at 0 it does nothing. dotio::Decide runs it.
````

Before: `void plan_pursuits() { pursuit_.plan(*this); }`

## Line 262

````cpp
/// The pursuit group of the last decision tick, none at strength 0 or without one.
````

Before: `const std::optional<PursuitGroup> &pursuit_group() const { return pursuit_.group(); }`

## Line 264

````cpp
/// For experiments that compare a level's settings (#248, step 9): the strength level the
````

Before: `void override_strength_level(std::optional<StrengthLevel> level) { pursuit_.override_level(level); }`

## Line 265

````cpp
/// pursuit group plays instead of strength_levels[enemy_tuning().strength], or none for that
````

Before: `void override_strength_level(std::optional<StrengthLevel> level) { pursuit_.override_level(level); }`

## Line 266

````cpp
/// one again. Kept until changed, across initialize() and reset().
````

Before: `void override_strength_level(std::optional<StrengthLevel> level) { pursuit_.override_level(level); }`

## Line 269

````cpp
/// Whether enemies that follow a route (pursue, recover, path wander) pass each other
````

Before: `bool passing() const { return passing_.on(); }`

## Line 270

````cpp
/// head-on in agreed side lanes (kinetra::PassingCoordinator). Off in a new world;
````

Before: `bool passing() const { return passing_.on(); }`

## Line 271

````cpp
/// the player's death keeps it.
````

Before: `bool passing() const { return passing_.on(); }`

## Line 273

````cpp
/// Turns passing on or off from the next pass_enemies(). Turning it off ends every plan,
````

Before: `void set_passing(bool passing);`

## Line 274

````cpp
/// and its participants plan their routes again.
````

Before: `void set_passing(bool passing);`

## Line 276

````cpp
/// The active passing plans. Mover indices are pool slots; the player is the index
````

Before: `std::vector<kinetra::PassingPlanState> passing_plans() const { return passing_.plans(); }`

## Line 277

````cpp
/// after the last slot.
````

Before: `std::vector<kinetra::PassingPlanState> passing_plans() const { return passing_.plans(); }`

## Line 279

````cpp
/// What happened to passing plans in the last pass_enemies(), or in a set_passing(false)
````

Before: `std::span<const kinetra::PassingEvent> passing_events() const { return passing_.events(); }`

## Line 280

````cpp
/// since, in order, with the indices of passing_plans().
````

Before: `std::span<const kinetra::PassingEvent> passing_events() const { return passing_.events(); }`

## Line 283

````cpp
/// Moves the arrows and stops each at the first wall, crate or player hit; a player hit
````

Before: `void update_arrows(const float delta, const bool invulnerable);`

## Line 284

````cpp
/// costs 10 health (none when `invulnerable` or round_over()), and ends the round at zero
````

Before: `void update_arrows(const float delta, const bool invulnerable);`

## Line 285

````cpp
/// (end_round()).
````

Before: `void update_arrows(const float delta, const bool invulnerable);`

## Line 288

````cpp
/// Moves the bolts and stops each at the first wall, crate or enemy hit, sweeping the
````

Before: `void update_bolts(const float delta);`

## Line 289

````cpp
/// enemies' own movement since the last update; a lethal hit rewards the player and counts
````

Before: `void update_bolts(const float delta);`

## Line 290

````cpp
/// as a kill of the round, except while round_over().
````

Before: `void update_bolts(const float delta);`

## Line 299

````cpp
/// The occupancy raster of this world's resident window. initialize() generates it and
````

Before: `dotio::Grid &grid() { return grid_; }`

## Line 300

````cpp
/// streaming keeps it current; tests may write it to build an arena.
````

Before: `dotio::Grid &grid() { return grid_; }`

## Line 304

````cpp
// namespace dotio
````
