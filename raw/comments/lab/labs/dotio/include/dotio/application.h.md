# Comments of labs/dotio/include/dotio/application.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/application.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 32

````cpp
/// `point` in legacy pixels (+Y down the screen) as Kinetra world units (25 pixels each, +Y
````

Before: `inline kinetra::Vec2 to_world(kinetra::Vec2 point) {`

## Line 33

````cpp
/// up). With from_world() the only place a vector changes between the two, which share a type.
````

Before: `inline kinetra::Vec2 to_world(kinetra::Vec2 point) {`

## Line 37

````cpp
/// `point` in Kinetra world units as legacy pixels; the inverse of to_world().
````

Before: `inline kinetra::Vec2 from_world(kinetra::Vec2 point) {`

## Line 42

````cpp
/// Limits of the tuning rows, as {minimum, maximum, step, whether the step is a factor}.
````

Before: `namespace tuning_step {`

## Line 43

````cpp
/// They stay within what dotio::validate() accepts for the values they change.
````

Before: `namespace tuning_step {`

## Line 49

````cpp
/// Limits of the whole-number rows: pursuit cycles, hits per enemy and the active limit.
````

Before: `inline constexpr int fewest_pursuit_cycles = 1, most_pursuit_cycles = 40, fewest_hits = 1, most_hits = 5,`

## Line 52

````cpp
// namespace tuning_step
````

Before: `struct Commands {`

## Line 54

````cpp
/// What the player asks for in one frame, in world units (Y up), mapped from input by the
````

Before: `struct Commands {`

## Line 55

````cpp
/// presentation (read_commands) or written by a tool or test.
````

Before: `struct Commands {`

## Line 57

````cpp
/// Movement direction of the player, or of the ghost camera in Ghost; at most unit length.
````

Before: `kinetra::Vec2 direction{};`

## Line 59

````cpp
/// Extra pan of the ghost camera; the session sets it to `direction`.
````

Before: `kinetra::Vec2 camera_pan{};`

## Line 61

````cpp
/// Simulation point the player aims at.
````

Before: `kinetra::Vec2 aim{};`

## Line 63

````cpp
/// Fire at `aim` this frame; ignored in Ghost.
````

Before: `bool shoot{};`

## Line 65

````cpp
/// In Debug Mode with Ghost on: move the player to `teleport_target` if it is clear.
````

Before: `bool teleport{};`

## Line 67

````cpp
/// Wheel steps of zoom this frame, positive zooms in; applied in Debug Mode only.
````

Before: `float zoom_steps{};`

## Line 69

````cpp
/// Simulation point a teleport goes to.
````

Before: `kinetra::Vec2 teleport_target{};`

## Line 73

````cpp
/// Own the ported world at a stable address: enemies and state objects reference it.
````

Before: `class Application {`

## Line 74

````cpp
/// Legacy movement uses 60-Hz frame units; AI decisions run at the original 20 Hz,
````

Before: `class Application {`

## Line 75

````cpp
/// now sequentially on the main thread rather than racing the update/render loop.
````

Before: `class Application {`

## Line 78

````cpp
/// The ticks of each frame: the UPS times time_'s speed, the pause and a single tick.
````

Before: `kinetra::RunClock run_{double(real_time_ups)};`

## Line 81

````cpp
/// The systems of one game tick, in their order; it counts the ticks to the enemies' next
````

Before: `GameTick tick_;`

## Line 82

````cpp
/// decision.
````

Before: `GameTick tick_;`

## Line 84

````cpp
/// moving_positions() before and after the last tick; presentation only.
````

Before: `std::vector<std::optional<kinetra::Vec2>> before_tick_, after_tick_;`

## Line 86

````cpp
/// The selected pool slot and lifetime. A respawn in the same slot expires it.
````

Before: `struct EnemySelection {`

## Line 92

````cpp
/// Ticks run since the start, for the trails' simulated time.
````

Before: `std::uint64_t ticks_total_{};`

## Line 94

````cpp
/// The trails of the AIDS layer.
````

Before: `AidTrails trails_{trail_seconds};`

## Line 96

````cpp
/// Whether advance() times the enemies' decisions, the times of the last tick, and the
````

Before: `bool timing_decisions_{};`

## Line 97

````cpp
/// slowest decision since they were switched on (time_decisions()).
````

Before: `bool timing_decisions_{};`

## Line 102

````cpp
/// The cells the player has seen in this life, and the reset_count() they belong to.
````

Before: `ExploredMap explored_;`

## Line 106

````cpp
/// Marks the enemies whose aids the next updates record: the selected one, or with ALL
````

Before: `void mark_aided();`

## Line 107

````cpp
/// BODIES every one, while AIDS shows.
````

Before: `void mark_aided();`

## Line 109

````cpp
/// Marks the cells of the player's normal view in a window of `viewport` pixels as seen,
````

Before: `void explore(kinetra::Vec2 viewport);`

## Line 110

````cpp
/// after forgetting them at a new life (explored()).
````

Before: `void explore(kinetra::Vec2 viewport);`

## Line 115

````cpp
/// INVULNERABLE: in Debug Mode, nothing costs the player health or mana.
````

Before: `bool invulnerable{};`

## Line 117

````cpp
/// The debug layers and their parts, which the debug menu's LAYERS rows change.
````

Before: `Layers layers = starting_layers;`

## Line 119

````cpp
/// STATISTICS and FRAME TIMES, the toggles of the settings panel: the statistics line and
````

Before: `bool statistics{}, frame_times{};`

## Line 120

````cpp
/// the frame-time graph. They show outside Debug Mode too.
````

Before: `bool statistics{}, frame_times{};`

## Line 122

````cpp
/// Whether the large map is open (#489, dotio::map_style): M or a press on the small map
````

Before: `bool large_map{};`

## Line 123

````cpp
/// opens it, M or any press closes it, and the world runs on while it shows.
````

Before: `bool large_map{};`

## Line 125

````cpp
/// The inspector's check LOCKED, for the session: while it is on, the camera is centered
````

Before: `bool camera_locked{};`

## Line 126

````cpp
/// on the selected enemy, unless the ghost camera is on (camera_target()).
````

Before: `bool camera_locked{};`

## Line 128

````cpp
/// How long a trail of the AIDS layer is, in simulated seconds.
````

Before: `static constexpr double trail_seconds = 3;`

## Line 130

````cpp
/// Ticks per elapsed second, set by the debug menu's UPS row; real_time_ups is real time.
````

Before: `std::uint64_t ups{real_time_ups};`

## Line 131

````cpp
/// The base rate that slow motion (time()) is a factor on.
````

Before: `std::uint64_t ups{real_time_ups};`

## Line 133

````cpp
/// The most ticks the next advance() may run; a longer backlog is dropped. The session
````

Before: `std::uint64_t tick_limit{default_tick_limit};`

## Line 134

````cpp
/// sets it from its kinetra::TickBudget.
````

Before: `std::uint64_t tick_limit{default_tick_limit};`

## Line 136

````cpp
/// A factor on the real time advance() runs the world for, from 1 (all of it) down to 0 (no
````

Before: `double run_factor{1};`

## Line 137

````cpp
/// tick at all, as if paused): the session's slow-down after a death (#476, D4). It scales
````

Before: `double run_factor{1};`

## Line 138

````cpp
/// the elapsed time instead of the rate, because a new rate drops the fraction of a tick
````

Before: `double run_factor{1};`

## Line 139

````cpp
/// already accumulated (kinetra::TickClock::rate), and a rate that changes every frame
````

Before: `double run_factor{1};`

## Line 140

````cpp
/// would then run no tick at all. Values outside [0, 1] are clamped.
````

Before: `double run_factor{1};`

## Line 142

````cpp
/// The debug menu's FPS row; the session applies it to the runtime once per drawn frame.
````

Before: `kinetra::FrameRateSetting frame_rate_setting;`

## Line 144

````cpp
/// Which section and which list of the debug menu are open.
````

Before: `kinetra::DebugFolds folds{"SIMULATION"};`

## Line 146

````cpp
/// The debug menu's ZOOM row and the steps its buttons asked for.
````

Before: `kinetra::ZoomControl zoom;`

## Line 148

````cpp
/// Frames, fixed updates and AI decisions per second, for the statistics line.
````

Before: `kinetra::RateCounter frame_rate, update_rate, decision_rate;`

## Line 150

````cpp
/// The rows of the debug menu in display order: the headings SIMULATION, LAYERS, ENEMIES,
````

Before: `std::vector<kinetra::DebugEntry> debug_entries();`

## Line 151

````cpp
/// SPAWNING and SYSTEMS, each followed by its rows while it is open, then, below a rule,
````

Before: `std::vector<kinetra::DebugEntry> debug_entries();`

## Line 152

````cpp
/// RESET PARAMETERS; SIMULATION ends with ZOOM and GHOST CAMERA. At most one section is
````

Before: `std::vector<kinetra::DebugEntry> debug_entries();`

## Line 153

````cpp
/// open; SIMULATION is at the start. PATHS lists its four parts only while it is on.
````

Before: `std::vector<kinetra::DebugEntry> debug_entries();`

## Line 154

````cpp
/// SYSTEMS has a check per system of game_systems with a row, in tick order, which
````

Before: `std::vector<kinetra::DebugEntry> debug_entries();`

## Line 155

````cpp
/// switches it off and on. DIFFICULTY is the settings panel's, not a row here.
````

Before: `std::vector<kinetra::DebugEntry> debug_entries();`

## Line 156

````cpp
///
````

Before: `std::vector<kinetra::DebugEntry> debug_entries();`

## Line 157

````cpp
/// The tuning rows change the world's balance (dotio::Simulation::settings) and its enemy
````

Before: `std::vector<kinetra::DebugEntry> debug_entries();`

## Line 158

````cpp
/// tuning in place, within tuning_step; RESET PARAMETERS restores both and the UPS, and switches every
````

Before: `std::vector<kinetra::DebugEntry> debug_entries();`

## Line 159

````cpp
/// system of game_tick() on again. The rows follow the contract of kinetra::DebugEntry: they refer to
````

Before: `std::vector<kinetra::DebugEntry> debug_entries();`

## Line 160

````cpp
/// this application, which must outlive them.
````

Before: `std::vector<kinetra::DebugEntry> debug_entries();`

## Line 162

````cpp
/// The systems of a game tick, for the SYSTEMS rows and tests. Switching one off is a
````

Before: `GameTick &game_tick() { return tick_; }`

## Line 163

````cpp
/// debug function (kinetra::Pipeline): every system is on in a new application, and a
````

Before: `GameTick &game_tick() { return tick_; }`

## Line 164

````cpp
/// result recorded with one off is not a result of the game.
````

Before: `GameTick &game_tick() { return tick_; }`

## Line 166

````cpp
/// The labels of the systems of game_systems that are off, in tick order; empty while every
````

Before: `std::vector<std::string_view> systems_off() const { return kinetra::systems_off(tick_, game_systems); }`

## Line 167

````cpp
/// one runs. The summary (status_text) and the `--inspect` trace name them.
````

Before: `std::vector<std::string_view> systems_off() const { return kinetra::systems_off(tick_, game_systems); }`

## Line 169

````cpp
/// Times every decision of the enemies (the DECIDE system) from now on, or stops, for
````

Before: `void time_decisions(bool on) { timing_decisions_ = on; }`

## Line 170

````cpp
/// #248's column `slowest_decision_ms`: a clock read around that system (kinetra::SystemTimes),
````

Before: `void time_decisions(bool on) { timing_decisions_ = on; }`

## Line 171

````cpp
/// which changes nothing in the game. Off in a new application.
````

Before: `void time_decisions(bool on) { timing_decisions_ = on; }`

## Line 173

````cpp
/// The wall time of the slowest decision of the enemies while timed, in seconds; zero before
````

Before: `double slowest_decision() const { return slowest_decision_; }`

## Line 174

````cpp
/// one.
````

Before: `double slowest_decision() const { return slowest_decision_; }`

## Line 176

````cpp
/// The run's time: the pause, a queued single tick and the slow-motion speed, which the
````

Before: `kinetra::TimeControl &time() { return time_; }`

## Line 177

````cpp
/// time keys, the toolbar's buttons, the debug menu's RUNNING and SINGLE TICK rows, the
````

Before: `kinetra::TimeControl &time() { return time_; }`

## Line 178

````cpp
/// and the settings panel's pause all write. The next advance() reads it.
````

Before: `kinetra::TimeControl &time() { return time_; }`

## Line 181

````cpp
/// Whether the world is paused; a paused world still streams and follows the camera.
````

Before: `bool paused() const { return time_.paused(); }`

## Line 183

````cpp
/// The player and every enemy, arrow and bolt slot, in a fixed order: the objects that
````

Before: `std::vector<dotio::StaticObject *> moving_objects();`

## Line 184

````cpp
/// move each tick and that drawing interpolates. Pointers stay valid as long as the world.
````

Before: `std::vector<dotio::StaticObject *> moving_objects();`

## Line 186

````cpp
/// Positions of moving_objects() including the world offset, so a streaming shift between
````

Before: `std::vector<std::optional<kinetra::Vec2>> moving_positions();`

## Line 187

````cpp
/// two snapshots cancels out; empty for an inactive slot.
````

Before: `std::vector<std::optional<kinetra::Vec2>> moving_positions();`

## Line 189

````cpp
/// moving_positions() before and after the last tick, for drawing between them.
````

Before: `const std::vector<std::optional<kinetra::Vec2>> &before_tick() const { return before_tick_; }`

## Line 192

````cpp
/// Fraction of the next tick already accumulated, in [0, 1); one while paused, so a
````

Before: `double interpolation() const { return paused() ? 1.0 : run_.interpolation(); }`

## Line 193

````cpp
/// paused frame shows the exact state.
````

Before: `double interpolation() const { return paused() ? 1.0 : run_.interpolation(); }`

## Line 195

````cpp
/// A world for `seed` at `difficulty`; the same seed and the same commands give the same run.
````

Before: `explicit Application(std::uint32_t seed, dotio::Difficulty difficulty = dotio::Difficulty::medium) {`

## Line 199

````cpp
/// A world for `seed` that runs with `balance`: its difficulty's world, then its settings and
````

Before: `Application(std::uint32_t seed, const dotio::Balance &balance) : Application(seed, balance.difficulty) {`

## Line 200

````cpp
/// enemy tuning, unchecked (see dotio::validate). The debug menu's reset restores the preset.
````

Before: `Application(std::uint32_t seed, const dotio::Balance &balance) : Application(seed, balance.difficulty) {`

## Line 205

````cpp
/// Starts over in a fresh world for `seed` with `balance`, as a new Application(seed, balance)
````

Before: `void restart(std::uint32_t seed, const dotio::Balance &balance) noexcept;`

## Line 206

````cpp
/// would (#477, same maze again): a new Simulation at the same address, so simulation() stays
````

Before: `void restart(std::uint32_t seed, const dotio::Balance &balance) noexcept;`

## Line 207

````cpp
/// valid (reset_count() back to zero), and the tick count, the run clock, the selection, the
````

Before: `void restart(std::uint32_t seed, const dotio::Balance &balance) noexcept;`

## Line 208

````cpp
/// trails, the explored map and the decision timings of the old world dropped. The viewer's settings
````

Before: `void restart(std::uint32_t seed, const dotio::Balance &balance) noexcept;`

## Line 209

````cpp
/// stay: debug flags, layers, UPS, speed and pause, the systems switched off in the debug menu's SYSTEMS
````

Before: `void restart(std::uint32_t seed, const dotio::Balance &balance) noexcept;`

## Line 210

````cpp
/// rows, and the world's after_death(). The same seed and
````

Before: `void restart(std::uint32_t seed, const dotio::Balance &balance) noexcept;`

## Line 211

````cpp
/// balance then give the same run for the same commands. References to enemies, the player
````

Before: `void restart(std::uint32_t seed, const dotio::Balance &balance) noexcept;`

## Line 212

````cpp
/// and other parts of the old world are invalid afterwards. `balance.difficulty` must be a
````

Before: `void restart(std::uint32_t seed, const dotio::Balance &balance) noexcept;`

## Line 213

````cpp
/// difficulty of difficulty_presets: the program ends otherwise.
````

Before: `void restart(std::uint32_t seed, const dotio::Balance &balance) noexcept;`

## Line 219

````cpp
/// Count resident live enemies, including frozen residents; unused pool slots are excluded.
````

Before: `AgentCounts agent_counts() const;`

## Line 222

````cpp
/// Select the nearest live enemy under a camera-world point, preserving the current selection on a miss.
````

Before: `void select_enemy(kinetra::Vec2 point);`

## Line 224

````cpp
/// Close the inspector and forget the selected enemy.
````

Before: `void clear_selected_enemy() { selected_enemy_.reset(); }`

## Line 226

````cpp
/// The live selection, borrowed until the next simulation update, or null if it expired.
````

Before: `const Enemy *selected_enemy() const;`

## Line 228

````cpp
/// The enemy the camera is centered on: the selected one while LOCKED is on and the ghost
````

Before: `const Enemy *camera_target() const { return camera_locked && !ghost ? selected_enemy() : nullptr; }`

## Line 229

````cpp
/// camera off; null otherwise, when the camera follows the player or the ghost.
````

Before: `const Enemy *camera_target() const { return camera_locked && !ghost ? selected_enemy() : nullptr; }`

## Line 231

````cpp
/// Where the enemy in pool slot `slot` was drawn in the last trail_seconds of simulated
````

Before: `const kinetra::Trail *trail(std::size_t slot) const { return trails_.find(slot); }`

## Line 232

````cpp
/// time, in legacy pixels with the world offset, while the AIDS layer keeps its trail; null
````

Before: `const kinetra::Trail *trail(std::size_t slot) const { return trails_.find(slot); }`

## Line 233

````cpp
/// for another slot. Valid until the next advance().
````

Before: `const kinetra::Trail *trail(std::size_t slot) const { return trails_.find(slot); }`

## Line 235

````cpp
/// Read the current selection's details without advancing the simulation.
````

Before: `std::optional<kinetra::InspectorSnapshot> inspect_enemy() const;`

## Line 237

````cpp
/// Snapshot of a particular slot and lifetime, or empty when it is absent.
````

Before: `std::optional<kinetra::InspectorSnapshot> inspect_enemy(std::size_t slot, std::uint64_t generation) const;`

## Line 239

````cpp
/// Simulated seconds per update in a running world, the same at every UPS.
````

Before: `static constexpr double tick_seconds = 1.0 / 60;`

## Line 241

````cpp
/// The UPS at which the world runs in real time.
````

Before: `static constexpr std::uint64_t real_time_ups = 60;`

## Line 243

````cpp
/// Speed of the ghost camera in screen pixels per second, so panning feels the same at
````

Before: `static constexpr float ghost_pan_pixels_per_second = 400;`

## Line 244

````cpp
/// every zoom.
````

Before: `static constexpr float ghost_pan_pixels_per_second = 400;`

## Line 246

````cpp
/// Most ticks a frame runs when nothing else limits it: the backlog cap of Dotio's clock
````

Before: `static constexpr std::uint64_t default_tick_limit = 8;`

## Line 247

````cpp
/// before its UPS could be set.
````

Before: `static constexpr std::uint64_t default_tick_limit = 8;`

## Line 249

````cpp
/// The cells the player has seen in this life, for the minimap (#489): every advance() marks
````

Before: `const ExploredMap &explored() const { return explored_; }`

## Line 250

````cpp
/// the cells of the player's normal view, the rectangle of the window's size around the
````

Before: `const ExploredMap &explored() const { return explored_; }`

## Line 251

````cpp
/// player at the outermost zoom of play (zoom_limits), not the zoomed or Ghost camera. A
````

Before: `const ExploredMap &explored() const { return explored_; }`

## Line 252

````cpp
/// death forgets them; a new world starts with a new application.
````

Before: `const ExploredMap &explored() const { return explored_; }`

## Line 254

````cpp
/// Half the normal view in a window of `viewport` pixels, in whole cells, rounded up so the
````

Before: `static math::GridEntry explored_half(kinetra::Vec2 viewport) {`

## Line 255

````cpp
/// view's edge cells count: what explored() marks on each side of the player's cell.
````

Before: `static math::GridEntry explored_half(kinetra::Vec2 viewport) {`

## Line 261

````cpp
/// Ticks the last advance() ran, for the session's tick budget; a single tick counts.
````

Before: `std::uint64_t ticks_run() const { return run_.ticks(); }`

## Line 263

````cpp
/// Reject destinations overlapping terrain, physical props or active enemies. `point` and
````

Before: `bool teleport_clear(kinetra::Vec2 point, float radius);`

## Line 264

````cpp
/// `radius` are in legacy pixels of the resident window, not world units.
````

Before: `bool teleport_clear(kinetra::Vec2 point, float radius);`

## Line 267

````cpp
/// Applies one frame of intent, then runs the ticks that `elapsed` seconds are worth at `ups`
````

Before: `void advance(double elapsed, const Commands &commands, kinetra::Camera2D &camera);`

## Line 268

````cpp
/// times time()'s speed, at most `tick_limit`; none while time() is paused, except one for
````

Before: `void advance(double elapsed, const Commands &commands, kinetra::Camera2D &camera);`

## Line 269

````cpp
/// its queued step. Each tick applies `commands`, so a held key acts on every tick a frame
````

Before: `void advance(double elapsed, const Commands &commands, kinetra::Camera2D &camera);`

## Line 270

````cpp
/// runs, a stepped one included, and in slow motion the player slows with everything else.
````

Before: `void advance(double elapsed, const Commands &commands, kinetra::Camera2D &camera);`

## Line 271

````cpp
/// Throws std::invalid_argument, before anything changes, for a UPS of zero.
````

Before: `void advance(double elapsed, const Commands &commands, kinetra::Camera2D &camera);`

## Line 274

````cpp
// namespace dotio
````
