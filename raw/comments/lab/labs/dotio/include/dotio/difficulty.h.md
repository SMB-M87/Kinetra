# Comments of labs/dotio/include/dotio/difficulty.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/difficulty.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// The difficulties in launcher order; LEGENDARY is the fourth, past HARD (#941).
````

Before: `enum class Difficulty { easy, medium, hard, legendary };`

## Line 13

````cpp
/// Index of MEDIUM, the default difficulty.
````

Before: `inline constexpr std::size_t default_difficulty = static_cast<std::size_t>(Difficulty::medium);`

## Line 16

````cpp
/// Session-owned balancing policy; geometry, player abilities and spawn exclusion are invariant.
````

Before: `struct DifficultySettings {`

## Line 24

````cpp
/// Whether every value matches, for example a tuned copy and its preset.
````

Before: `friend bool operator==(const DifficultySettings &, const DifficultySettings &) = default;`

## Line 60

````cpp
// HARD's steps continued (#941): more and faster
````

Before: `DifficultySettings{.name = "LEGENDARY",`

## Line 61

````cpp
// enemies that fire sooner and plan further.
````

Before: `DifficultySettings{.name = "LEGENDARY",`

## Line 73

````cpp
/// The number of difficulties, one preset each.
````

Before: `inline constexpr std::size_t difficulty_count = difficulty_presets.size();`

## Line 95

````cpp
/// How an enemy moves while it is in its WANDER state.
````

Before: `enum class WanderMode {`

## Line 97

````cpp
/// Follow a drifting heading and turn away from walls with feelers; no path is planned
````

Before: `steering,`

## Line 98

````cpp
/// (see wander.h).
````

Before: `steering,`

## Line 100

````cpp
/// Follow an A* path to a random free cell nearby, as the original game did.
````

Before: `path,`

## Line 104

````cpp
/// Largest DifficultySettings::movement_multiplier validate() accepts.
````

Before: `inline constexpr float max_movement_multiplier = 4.f;`

## Line 105

````cpp
///
````

Before: `inline constexpr float max_movement_multiplier = 4.f;`

## Line 106

````cpp
/// An enemy gains `force * movement_multiplier` legacy pixels per update of speed and loses
````

Before: `inline constexpr float max_movement_multiplier = 4.f;`

## Line 107

````cpp
/// a fifth of its speed per update, so its speed settles at four times that product. With
````

Before: `inline constexpr float max_movement_multiplier = 4.f;`

## Line 108

````cpp
/// both values at their limits that is 48 pixels per update, below half a cell (50). Wall
````

Before: `inline constexpr float max_movement_multiplier = 4.f;`

## Line 109

````cpp
/// contact is tested after the move and pushes a body out through the nearest face of the
````

Before: `inline constexpr float max_movement_multiplier = 4.f;`

## Line 110

````cpp
/// cell, so an enemy that moved further than half a cell into a wall would leave it on the
````

Before: `inline constexpr float max_movement_multiplier = 4.f;`

## Line 111

````cpp
/// far side.
````

Before: `inline constexpr float max_movement_multiplier = 4.f;`

## Line 113

````cpp
/// Largest state force validate() accepts; see max_movement_multiplier for the reason.
````

Before: `inline constexpr float max_state_force = 3.f;`

## Line 116

````cpp
/// The switches of paths and path smoothing (#247): how the routes enemies follow (pursuit,
````

Before: `struct PathSettings {`

## Line 117

````cpp
/// recovery to a shelter, path wander and a passing plan's replan) are smoothed and followed.
````

Before: `struct PathSettings {`

## Line 118

````cpp
/// Off by default, so that a game keeps today's results bit for bit, until the plan's last
````

Before: `struct PathSettings {`

## Line 119

````cpp
/// step turns smoothing on, removes the switch and records once. Set only by a bench variant's
````

Before: `struct PathSettings {`

## Line 120

````cpp
/// `paths` object; no debug row shows it.
````

Before: `struct PathSettings {`

## Line 122

````cpp
/// Step 6: how a planned route is smoothed (kinetra::smooth_path()). Off:
````

Before: `kinetra::PathSmoothing smoothing{kinetra::PathSmoothing::none};`

## Line 123

````cpp
/// kinetra::PathSmoothing::none, the planner's cell centers.
````

Before: `kinetra::PathSmoothing smoothing{kinetra::PathSmoothing::none};`

## Line 125

````cpp
/// Step 6: an enemy steers by pure pursuit along its route (kinetra::pursuit_target()) up
````

Before: `bool pursuit{};`

## Line 126

````cpp
/// to its last waypoint, which it passes as before (PassWithin). Off by default.
````

Before: `bool pursuit{};`

## Line 131

````cpp
/// The highest level EnemyTuning::strength names (#248, D5).
````

Before: `inline constexpr int max_strength = 4;`

## Line 134

````cpp
/// Enemy behavior a session can change while it runs, next to its DifficultySettings.
````

Before: `struct EnemyTuning {`

## Line 135

````cpp
/// The defaults are the values of the original game.
````

Before: `struct EnemyTuning {`

## Line 136

````cpp
///
````

Before: `struct EnemyTuning {`

## Line 137

````cpp
/// A force is the speed an enemy gains per update in that state, in legacy pixels per
````

Before: `struct EnemyTuning {`

## Line 138

````cpp
/// update, before DifficultySettings::movement_multiplier scales it. validate() states the
````

Before: `struct EnemyTuning {`

## Line 139

````cpp
/// accepted values.
````

Before: `struct EnemyTuning {`

## Line 141

````cpp
/// How the WANDER state moves.
````

Before: `WanderMode wander{WanderMode::steering};`

## Line 143

````cpp
/// WANDER: along the wander heading, or toward the next path cell in WanderMode::path.
````

Before: `float wander_force{0.75f};`

## Line 145

````cpp
/// ATTACK: toward the player, or away from it inside the enemy's fear distance.
````

Before: `float attack_force{0.85f};`

## Line 147

````cpp
/// PURSUE: toward the next cell of the path to the player.
````

Before: `float pursue_force{0.85f};`

## Line 149

````cpp
/// RECOVER: toward the next cell of the path to shelter.
````

Before: `float recover_force{1.1f};`

## Line 151

````cpp
/// KAMIKAZE: straight at a visible player, otherwise along the path to it.
````

Before: `float kamikaze_force{1.3f};`

## Line 153

````cpp
/// Paths and their smoothing (#247), every switch off by default.
````

Before: `PathSettings paths;`

## Line 155

````cpp
/// How well the enemies think (#248), a level of dotio::strength_levels
````

Before: `int strength{};`

## Line 156

````cpp
/// (dotio/ai/pursuit_search.h): 0, the default until #248's last step, is the original
````

Before: `int strength{};`

## Line 157

````cpp
/// game's pursuit, every enemy along its own shortest route; above, the pursuers near the
````

Before: `int strength{};`

## Line 158

````cpp
/// player search one game together and cut the player off.
````

Before: `int strength{};`

## Line 160

````cpp
/// Whether the mode and every force match, for example a tuned copy and the defaults.
````

Before: `friend bool operator==(const EnemyTuning &, const EnemyTuning &) = default;`

## Line 164

````cpp
/// Throws std::invalid_argument, naming the value, unless a world can run with `settings`.
````

Before: `void validate(const DifficultySettings &settings);`

## Line 165

````cpp
///
````

Before: `void validate(const DifficultySettings &settings);`

## Line 166

````cpp
/// Every number must be finite. The limits follow from how Simulation and Enemy read each value:
````

Before: `void validate(const DifficultySettings &settings);`

## Line 167

````cpp
/// - `active_spawn_limit` >= 0: spawning stops while that many enemies are near the player.
````

Before: `void validate(const DifficultySettings &settings);`

## Line 168

````cpp
/// - `spawn_rate_multiplier`, `crowd_load_multiplier` >= 0: they scale the spawn rate and
````

Before: `void validate(const DifficultySettings &settings);`

## Line 169

````cpp
///   the load Fuzzy::spawn_rate accepts, which rejects a negative load.
````

Before: `void validate(const DifficultySettings &settings);`

## Line 170

````cpp
/// - `spawn_spacing` >= 0: a distance in legacy pixels between a spawn and other enemies.
````

Before: `void validate(const DifficultySettings &settings);`

## Line 171

````cpp
/// - `movement_multiplier` in [0, max_movement_multiplier]: zero stops the enemies, a
````

Before: `void validate(const DifficultySettings &settings);`

## Line 172

````cpp
///   negative value would make them steer backwards.
````

Before: `void validate(const DifficultySettings &settings);`

## Line 173

````cpp
/// - `fire_interval_multiplier` >= 0: scales the seconds between shots; zero fires at
````

Before: `void validate(const DifficultySettings &settings);`

## Line 174

````cpp
///   every decision tick.
````

Before: `void validate(const DifficultySettings &settings);`

## Line 175

````cpp
/// - `projectile_speed` > 0, in legacy pixels per update: aiming divides the player's speed
````

Before: `void validate(const DifficultySettings &settings);`

## Line 176

````cpp
///   by it.
````

Before: `void validate(const DifficultySettings &settings);`

## Line 177

````cpp
/// - `prediction` >= 0: the part of the lead angle an enemy aims ahead of a moving player.
````

Before: `void validate(const DifficultySettings &settings);`

## Line 178

````cpp
/// - `pursuit_cycles` >= 1 and `enemy_hits` >= 1: an enemy pursues for at least one cycle
````

Before: `void validate(const DifficultySettings &settings);`

## Line 179

````cpp
///   and takes at least one hit.
````

Before: `void validate(const DifficultySettings &settings);`

## Line 180

````cpp
/// `name` is not checked.
````

Before: `void validate(const DifficultySettings &settings);`

## Line 182

````cpp
/// Throws std::invalid_argument, naming the value, unless enemies can run with `tuning`:
````

Before: `void validate(const EnemyTuning &tuning);`

## Line 183

````cpp
/// `wander` must be a WanderMode enumerator and every force finite and in
````

Before: `void validate(const EnemyTuning &tuning);`

## Line 184

````cpp
/// [0, max_state_force]. A force of zero makes the state stand still. The path smoothing must be
````

Before: `void validate(const EnemyTuning &tuning);`

## Line 185

````cpp
/// a kinetra::PathSmoothing enumerator, and `strength` a level from 0 to max_strength.
````

Before: `void validate(const EnemyTuning &tuning);`

## Line 187

````cpp
/// The balance a simulation runs with: its difficulty, the settings that the difficulty's
````

Before: `struct Balance {`

## Line 188

````cpp
/// preset starts and the debug menu may change, and the enemy tuning.
````

Before: `struct Balance {`

## Line 194

````cpp
/// The preset of difficulty `preset` and the default tuning. Throws std::invalid_argument for a
````

Before: `explicit Balance(Difficulty preset = Difficulty::medium)`

## Line 195

````cpp
/// difficulty without a preset.
````

Before: `explicit Balance(Difficulty preset = Difficulty::medium)`

## Line 198

````cpp
/// Restores the preset of the difficulty and the default tuning.
````

Before: `void reset() {`

## Line 204

````cpp
// namespace dotio
````
