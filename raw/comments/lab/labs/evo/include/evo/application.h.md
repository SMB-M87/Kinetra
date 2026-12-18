# Comments of labs/evo/include/evo/application.h

Raw material, not published: the comments removed from `labs/evo/include/evo/application.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 28

````cpp
/// What a frame's input asks of the application, without keys or a window.
````

Before: `struct Commands {`

## Line 30

````cpp
/// A world point that was clicked: selects the creature there, or none.
````

Before: `std::optional<kinetra::Vec2> select{};`

## Line 32

````cpp
/// A world point the hand is used at with the selected tool (Application::hand_tool),
````

Before: `std::optional<kinetra::Vec2> hand{};`

## Line 33

````cpp
/// also while paused.
````

Before: `std::optional<kinetra::Vec2> hand{};`

## Line 35

````cpp
/// A tool the toolbar or a digit key picks (picked_tool()); applied before `hand`.
````

Before: `std::optional<HandTool> pick{};`

## Line 37

````cpp
/// Wheel steps of zoom, positive inward.
````

Before: `float zoom_steps{};`

## Line 39

````cpp
/// Direction the camera pans in, in world axes; zero stands still.
````

Before: `kinetra::Vec2 pan{};`

## Line 41

````cpp
/// How far a finger dragged the meadow this frame, in logical window pixels (Y down): the
````

Before: `kinetra::Vec2 drag{};`

## Line 42

````cpp
/// camera follows, so the ground under the finger stays under it (#1053).
````

Before: `kinetra::Vec2 drag{};`

## Line 45

````cpp
/// G, or NEXT GROUP under the map: centers the camera on the next group of creatures
````

Before: `bool next_cluster{};`

## Line 46

````cpp
/// (Application::clusters()), largest first (#631).
````

Before: `bool next_cluster{};`

## Line 48

````cpp
/// A world point the map was pressed or dragged at: centers the camera there.
````

Before: `std::optional<kinetra::Vec2> look_at{};`

## Line 56

````cpp
/// Visible world rectangle, with Y increasing upward.
````

Before: `kinetra::Aabb camera_view(const kinetra::Camera2D &camera);`

## Line 59

````cpp
/// Up to 24 displayable letters, digits, spaces or hyphens from typed text.
````

Before: `std::string creature_name(std::string_view text);`

## Line 62

````cpp
/// Where and which way the window draws a creature (Application::drawn()).
````

Before: `struct Pose {`

## Line 65

````cpp
/// Unit vector of the way it faces.
````

Before: `kinetra::Vec2 facing{1, 0};`

## Line 67

````cpp
/// How far it leans into its turn (lean_of()) and swings its tail (swing_of()), each a
````

Before: `float lean{};`

## Line 68

````cpp
/// share in [-1, 1], positive to its left; zero going straight (#652).
````

Before: `float lean{};`

## Line 73

````cpp
/// How far a body leans into a turn whose centripetal acceleration, toward its left, is
````

Before: `float lean_of(float lateral_acceleration, float largest_push);`

## Line 74

````cpp
/// `lateral_acceleration`: that as a share of its `largest_push`, within [-1, 1]. Zero going
````

Before: `float lean_of(float lateral_acceleration, float largest_push);`

## Line 75

````cpp
/// straight, growing with the turn and keeping its sign. Drawing only: no rule reads it.
````

Before: `float lean_of(float lateral_acceleration, float largest_push);`

## Line 77

````cpp
/// How far a long body's tail swings at `angular_velocity` (radians a second, positive to its
````

Before: `float swing_of(float angular_velocity, float turn_rate);`

## Line 78

````cpp
/// left): that as a share of its `turn_rate`, within [-1, 1]. Drawing only.
````

Before: `float swing_of(float angular_velocity, float turn_rate);`

## Line 80

````cpp
/// `creature`'s pose with its lean and swing (#652). Under Movement::body its centripetal
````

Before: `Pose posed(const Creature &creature, const WorldSettings &settings, const Pose *tick_before,`

## Line 81

````cpp
/// acceleration is its speed times its angular velocity, and its tail swings by that angular
````

Before: `Pose posed(const Creature &creature, const WorldSettings &settings, const Pose *tick_before,`

## Line 82

````cpp
/// velocity. Under Movement::glide both come from the change since `tick_before`, its
````

Before: `Pose posed(const Creature &creature, const WorldSettings &settings, const Pose *tick_before,`

## Line 83

````cpp
/// velocity and facing a tick earlier: the change of velocity across its facing and the turn
````

Before: `Pose posed(const Creature &creature, const WorldSettings &settings, const Pose *tick_before,`

## Line 84

````cpp
/// of its facing, over a tick; with no `tick_before` it neither leans nor swings.
````

Before: `Pose posed(const Creature &creature, const WorldSettings &settings, const Pose *tick_before,`

## Line 88

````cpp
/// The radius of the wheel that a creature's gait turns like (#652): its phase, in radians, is
````

Before: `float gait_radius(const Body &body, float creature_radius);`

## Line 89

````cpp
/// the distance it travelled divided by this, so a cycle of legs, fins or sway covers a stride
````

Before: `float gait_radius(const Body &body, float creature_radius);`

## Line 90

````cpp
/// of 2 pi times it. It follows the body's size: a larger body takes longer strides.
````

Before: `float gait_radius(const Body &body, float creature_radius);`

## Line 92

````cpp
/// A gait's phase `phase` after `distance` more at `radius` (gait_radius()), in [-pi, pi]
````

Before: `float gait_advance(float phase, float distance, float radius);`

## Line 93

````cpp
/// (kinetra::wrapped_angle). It stands still for a body at rest and turns twice as fast at
````

Before: `float gait_advance(float phase, float distance, float radius);`

## Line 94

````cpp
/// twice the speed. Drawing only: no rule reads it.
````

Before: `float gait_advance(float phase, float distance, float radius);`

## Line 97

````cpp
/// One line of a meadow's history, taken once per simulated second.
````

Before: `struct HistorySample {`

## Line 101

````cpp
/// Hunters among them.
````

Before: `std::uint16_t hunters{};`

## Line 103

````cpp
/// Births and deaths (by starving, age and hunters) since the world began (Tally).
````

Before: `std::uint64_t births{}, deaths{};`

## Line 107

````cpp
/// What the flows panel draws under Ecology::flow (#653 step 3): the flows of one whole
````

Before: `struct MinuteFlows {`

## Line 108

````cpp
/// simulated minute of the world, which minute it was (counted from the world's start, the
````

Before: `struct MinuteFlows {`

## Line 109

````cpp
/// first is 1), and the energy the grazers and hunters held at its end.
````

Before: `struct MinuteFlows {`

## Line 116

````cpp
/// A meadow that runs in a session: the world, its clock and speed, the camera's fit, pan
````

Before: `class Application {`

## Line 117

````cpp
/// and zoom, the selected creature, the history the window graphs and the rows of the debug
````

Before: `class Application {`

## Line 118

````cpp
/// menu. Headless: it needs no window, so it is tested without one.
````

Before: `class Application {`

## Line 121

````cpp
/// Ticks per second at which a meadow runs in real time: one per WorldSettings::tick_seconds.
````

Before: `static constexpr std::uint64_t real_time_ups = 60;`

## Line 123

````cpp
/// Samples the history keeps: ten simulated minutes.
````

Before: `static constexpr std::size_t history_limit = 600;`

## Line 125

````cpp
/// Screen pixels per second the camera pans at.
````

Before: `static constexpr float pan_pixels_per_second = 600;`

## Line 128

````cpp
/// A session's meadow for `seed` from `founders`; throws as World does.
````

Before: `Application(std::uint32_t seed, std::vector<Founder> founders, const WorldSettings &settings = {});`

## Line 130

````cpp
/// A session of `world` as it stands, such as World::restored() gave: it goes on from the
````

Before: `explicit Application(World world);`

## Line 131

````cpp
/// world's tick, its seed, founders and settings are the world's, and restart() goes
````

Before: `explicit Application(World world);`

## Line 132

````cpp
/// back to the world as it was given.
````

Before: `explicit Application(World world);`

## Line 137

````cpp
/// The settings panel's flags. The ticks per second the meadow runs at (the UPS row), the
````

Before: `bool statistics{true}, debug{}, frame_times{};`

## Line 138

````cpp
/// base rate that slow motion (time()) is a factor on, and the most ticks one advance() may
````

Before: `bool statistics{true}, debug{}, frame_times{};`

## Line 139

````cpp
/// run follow below.
````

Before: `bool statistics{true}, debug{}, frame_times{};`

## Line 141

````cpp
/// Whether the open world's map is folded to its title row (map_layout(), #1053).
````

Before: `bool map_folded{};`

## Line 143

````cpp
/// The hand's selected tool, which a right click uses; FOOD until another is picked.
````

Before: `HandTool hand_tool{HandTool::food};`

## Line 145

````cpp
/// Gives the hand the hunter founder its HUNTERS releases copies of (World::release_hunters),
````

Before: `void give_hunter_founder(Founder founder);`

## Line 146

````cpp
/// apart from the world's founders, so no hunter rescue starts from it (#694). Each
````

Before: `void give_hunter_founder(Founder founder);`

## Line 147

````cpp
/// program that opens a window gives the one it makes for its seed; a restart keeps it.
````

Before: `void give_hunter_founder(Founder founder);`

## Line 148

````cpp
/// Throws std::invalid_argument for a founder that is no hunter, and as World does for a
````

Before: `void give_hunter_founder(Founder founder);`

## Line 149

````cpp
/// mind in a world of reflex brains.
````

Before: `void give_hunter_founder(Founder founder);`

## Line 151

````cpp
/// The hunter founder give_hunter_founder() gave; nullopt when none was given.
````

Before: `const std::optional<Founder> &hunter_founder() const { return hunter_founder_; }`

## Line 153

````cpp
/// Whether the world offers `tool`: FIRE and STONE in a settling world, which has camps
````

Before: `bool tool_available(HandTool tool) const;`

## Line 154

````cpp
/// and hearths; HUNTERS where a hunter founder was given (give_hunter_founder()); FOOD and
````

Before: `bool tool_available(HandTool tool) const;`

## Line 155

````cpp
/// DROUGHT everywhere.
````

Before: `bool tool_available(HandTool tool) const;`

## Line 157

````cpp
/// tool_available() for each tool of hand_tools, in its order, as picked_tool() takes it.
````

Before: `HandToolFlags available_tools() const;`

## Line 159

````cpp
/// What the selected tool shows at world point `point` before a right click: for FOOD the
````

Before: `HandPreview hand_preview(kinetra::Vec2 point) const;`

## Line 160

````cpp
/// ring the food scatters in, for FIRE the camp whose cold hearth a click would light, or
````

Before: `HandPreview hand_preview(kinetra::Vec2 point) const;`

## Line 161

````cpp
/// a small ring and "NO COLD HEARTH HERE" where it would light none, for STONE the camp a
````

Before: `HandPreview hand_preview(kinetra::Vec2 point) const;`

## Line 162

````cpp
/// click would give stone to, or a small ring and "NO CAMP HERE", for DROUGHT no ring, as
````

Before: `HandPreview hand_preview(kinetra::Vec2 point) const;`

## Line 163

````cpp
/// it has no target, and "RIGHT CLICK: DROUGHT", or "A DROUGHT RUNS" while one does, for
````

Before: `HandPreview hand_preview(kinetra::Vec2 point) const;`

## Line 164

````cpp
/// HUNTERS the ring the pack lands in with its size (World::pack_size()) and "RIGHT CLICK:
````

Before: `HandPreview hand_preview(kinetra::Vec2 point) const;`

## Line 165

````cpp
/// HUNTERS", or a small ring and "NO ROOM HERE" where no hunter fits.
````

Before: `HandPreview hand_preview(kinetra::Vec2 point) const;`

## Line 167

````cpp
/// The last fire attempt's result for the HUD, FIRE LIT or FIND A COLD HEARTH, while FIRE
````

Before: `std::string_view fire_feedback() const;`

## Line 168

````cpp
/// stays selected; empty before an attempt.
````

Before: `std::string_view fire_feedback() const;`

## Line 170

````cpp
/// The running drought's countdown for the HUD, whatever tool is selected, such as
````

Before: `std::string drought_countdown() const;`

## Line 171

````cpp
/// "DROUGHT 42 S" with the seconds left rounded up; empty while none runs.
````

Before: `std::string drought_countdown() const;`

## Line 173

````cpp
/// The statistics' touched counter, naming each tool of the hand as its button does, such
````

Before: `std::string touched() const;`

## Line 174

````cpp
/// as "TOUCHED BY HAND: FOOD 12  FIRE 1  STONE 4  DROUGHT 1  HUNTERS 3"; a tool not used
````

Before: `std::string touched() const;`

## Line 175

````cpp
/// is left out, and an untouched run gives an empty string.
````

Before: `std::string touched() const;`

## Line 179

````cpp
/// The FPS row and the ZOOM row of the debug menu.
````

Before: `kinetra::FrameRateSetting frame_rate_setting;`

## Line 183

````cpp
/// The overlays the OVERLAYS rows switch on (overlays.h), and what their legend keeps: whether
````

Before: `OverlayChoice overlays;`

## Line 184

````cpp
/// it is open, and the labels of the rows pressed off, whose colors it hides. Both outlast
````

Before: `OverlayChoice overlays;`

## Line 185

````cpp
/// restart() and a world started again, as the switches of the overlays do; a tribe's row is
````

Before: `OverlayChoice overlays;`

## Line 186

````cpp
/// known by its name, so a tribe pressed off stays hidden in another world with that name.
````

Before: `OverlayChoice overlays;`

## Line 190

````cpp
/// Who was where in the last minute, observed after every tick; restart() forgets it.
````

Before: `const Territory &territory() const { return territory_; }`

## Line 192

````cpp
/// The groups of the living (creature_clusters()), as they stood at the last whole
````

Before: `const std::vector<CreatureCluster> &clusters() const { return clusters_; }`

## Line 193

````cpp
/// simulated second: advance() finds them again once a simulated second, and on its first
````

Before: `const std::vector<CreatureCluster> &clusters() const { return clusters_; }`

## Line 194

````cpp
/// call and after restart(). Nothing in the world reads them.
````

Before: `const std::vector<CreatureCluster> &clusters() const { return clusters_; }`

## Line 197

````cpp
/// One frame: applies `commands`, fits the camera on the first call, after restart(),
````

Before: `void advance(double elapsed, const Commands &commands, kinetra::Camera2D &camera);`

## Line 198

````cpp
/// when a fitted view expands through the rift, and when a lock taken from the overview of
````

Before: `void advance(double elapsed, const Commands &commands, kinetra::Camera2D &camera);`

## Line 199

````cpp
/// an enclosed habitat ends without a pan in between. Runs the ticks due in `elapsed` at
````

Before: `void advance(double elapsed, const Commands &commands, kinetra::Camera2D &camera);`

## Line 200

````cpp
/// `ups` times time()'s speed, none while time() is paused but its queued single tick, and
````

Before: `void advance(double elapsed, const Commands &commands, kinetra::Camera2D &camera);`

## Line 201

````cpp
/// moves each gait on (gait_phase()); a locked camera follows its creature where it is
````

Before: `void advance(double elapsed, const Commands &commands, kinetra::Camera2D &camera);`

## Line 202

````cpp
/// drawn (drawn()). Commands::next_cluster and Commands::look_at end a lock, as a pan does,
````

Before: `void advance(double elapsed, const Commands &commands, kinetra::Camera2D &camera);`

## Line 203

````cpp
/// and center the camera: on the next group of clusters(), largest first and around again,
````

Before: `void advance(double elapsed, const Commands &commands, kinetra::Camera2D &camera);`

## Line 204

````cpp
/// or on the point. Throws std::invalid_argument for a zero `ups` and for a negative or
````

Before: `void advance(double elapsed, const Commands &commands, kinetra::Camera2D &camera);`

## Line 205

````cpp
/// nonfinite `elapsed`.
````

Before: `void advance(double elapsed, const Commands &commands, kinetra::Camera2D &camera);`

## Line 207

````cpp
/// Ticks the last advance() ran.
````

Before: `std::uint64_t ticks_run() const { return run_.ticks(); }`

## Line 209

````cpp
/// Where the creature with `id` stood when the last advance() that ran ticks began them,
````

Before: `std::optional<kinetra::Vec2> trail_start(std::uint32_t id) const;`

## Line 210

````cpp
/// if it lived then: the start of the trail the window draws behind a creature that went
````

Before: `std::optional<kinetra::Vec2> trail_start(std::uint32_t id) const;`

## Line 211

````cpp
/// far in one frame (#627). Empty after restart() until ticks run.
````

Before: `std::optional<kinetra::Vec2> trail_start(std::uint32_t id) const;`

## Line 213

````cpp
/// Where the window draws `creature`, a living creature of world(): between its pose a tick
````

Before: `Pose drawn(const Creature &creature) const;`

## Line 214

````cpp
/// before the last and the pose the last tick left, at the share of the next tick the clock
````

Before: `Pose drawn(const Creature &creature) const;`

## Line 215

````cpp
/// has accumulated (kinetra::RunClock::interpolation()), so never ahead of the last tick;
````

Before: `Pose drawn(const Creature &creature) const;`

## Line 216

````cpp
/// its facing turns by a normalized blend. Exactly its pose at a share of one (a paused or
````

Before: `Pose drawn(const Creature &creature) const;`

## Line 217

````cpp
/// single-stepped frame) and for a creature with no earlier pose, such as one just born.
````

Before: `Pose drawn(const Creature &creature) const;`

## Line 218

````cpp
/// The earlier poses are taken just before the last tick of a frame that runs ticks, kept
````

Before: `Pose drawn(const Creature &creature) const;`

## Line 219

````cpp
/// through frames that run none, and paired with the living by id (#652). Its lean and
````

Before: `Pose drawn(const Creature &creature) const;`

## Line 220

````cpp
/// swing (posed()) blend the same way, the earlier ones from the tick before that.
````

Before: `Pose drawn(const Creature &creature) const;`

## Line 222

````cpp
/// The share of the next tick at which drawn() blends.
````

Before: `float interpolation() const { return static_cast<float>(run_.interpolation()); }`

## Line 224

````cpp
/// The phase of the gait of the creature with `id` while it lives (gait_advance()): it
````

Before: `std::optional<float> gait_phase(std::uint32_t id) const;`

## Line 225

````cpp
/// starts at zero and follows the distance between its drawn positions from frame to frame.
````

Before: `std::optional<float> gait_phase(std::uint32_t id) const;`

## Line 227

````cpp
/// The run's time: the pause, a queued single tick and the slow-motion speed, which the
````

Before: `kinetra::TimeControl &time() { return time_; }`

## Line 228

````cpp
/// time keys, the toolbar's buttons, the debug menu's RUNNING and SINGLE TICK rows and
````

Before: `kinetra::TimeControl &time() { return time_; }`

## Line 229

````cpp
/// the settings panel's pause all write. The next advance() reads it; restart()
````

Before: `kinetra::TimeControl &time() { return time_; }`

## Line 230

````cpp
/// keeps it.
````

Before: `kinetra::TimeControl &time() { return time_; }`

## Line 233

````cpp
/// Starts the meadow again: from its founders with the next seed, or, for a session of
````

Before: `void restart();`

## Line 234

````cpp
/// a world that already stood, as that world stood.
````

Before: `void restart();`

## Line 239

````cpp
/// The selected creature while it lives; a selection ends with its creature.
````

Before: `const Creature *selected() const;`

## Line 241

````cpp
/// The name of the creature with `id`, given this run, or an empty view. Valid until the
````

Before: `std::string_view name_of(std::uint32_t id) const;`

## Line 242

````cpp
/// name changes or the run restarts.
````

Before: `std::string_view name_of(std::uint32_t id) const;`

## Line 244

````cpp
/// The selected creature's name, or an empty view. Valid until the name changes, the
````

Before: `std::string_view selected_name() const;`

## Line 245

````cpp
/// creature dies or the run restarts.
````

Before: `std::string_view selected_name() const;`

## Line 247

````cpp
/// Gives the selected creature a name for this run. Filters text like creature_name()
````

Before: `void rename_selected(std::string_view text);`

## Line 248

````cpp
/// and trims spaces. A blank name clears it. Does nothing without a live selection.
````

Before: `void rename_selected(std::string_view text);`

## Line 256

````cpp
/// Selects the living creature with `id` and locks the camera on it, as a click on it does;
````

Before: `void follow(std::uint32_t id);`

## Line 257

````cpp
/// clears the selection when none lives with that id.
````

Before: `void follow(std::uint32_t id);`

## Line 260

````cpp
/// Whether this world is one line (Configuration::one_line, #1032), which the session
````

Before: `bool one_line() const;`

## Line 261

````cpp
/// follows by itself: on the first advance() it names the founder line_name(seed()), follows
````

Before: `bool one_line() const;`

## Line 262

````cpp
/// it and zooms in (line_zoom); it names its first child BO when it is born (first_child()); and
````

Before: `bool one_line() const;`

## Line 263

````cpp
/// when the creature it follows dies, it follows the oldest living grazer, named from a
````

Before: `bool one_line() const;`

## Line 264

````cpp
/// short list (TOLA first) if it has no name. A click, a pan, a jump or the lock button
````

Before: `bool one_line() const;`

## Line 265

````cpp
/// hands the camera to the user, and the session follows by itself no more.
````

Before: `bool one_line() const;`

## Line 267

````cpp
/// Whether the selected creature is followed by the session (one_line()) rather than chosen
````

Before: `bool following_line() const { return following_line_; }`

## Line 268

````cpp
/// by a click: the window then keeps its brain panel and senses closed.
````

Before: `bool following_line() const { return following_line_; }`

## Line 270

````cpp
/// The name the seed gave the line's founder (evo::line_name(), #1050) once the line is
````

Before: `std::string_view line_name() const { return line_name_; }`

## Line 271

````cpp
/// taken up, in capitals; empty before that and in other worlds.
````

Before: `std::string_view line_name() const { return line_name_; }`

## Line 273

````cpp
/// The creature the user chose with a click, whose brain panel the window shows and whose
````

Before: `const Creature *chosen() const { return following_line_ ? nullptr : selected(); }`

## Line 274

````cpp
/// area takes the pointer: selected(), or null while the session follows the line.
````

Before: `const Creature *chosen() const { return following_line_ ? nullptr : selected(); }`

## Line 276

````cpp
/// The rungs a world of one line has reached, read after every tick; empty elsewhere.
````

Before: `const Ladder &ladder() const { return ladder_; }`

## Line 278

````cpp
/// A world of one line's first child: its id, where and in which tick it was born, once born.
````

Before: `struct Birth {`

## Line 285

````cpp
/// Pixels per unit of the camera that follows a line's founder from the first frame.
````

Before: `static constexpr float line_zoom = 44;`

## Line 287

````cpp
/// The history, oldest first, at most history_limit samples.
````

Before: `const std::vector<HistorySample> &history() const { return history_; }`

## Line 289

````cpp
/// Under Ecology::flow, the flows of the last whole simulated minute that ran in this
````

Before: `const std::optional<MinuteFlows> &minute_flows() const { return minute_flows_; }`

## Line 290

````cpp
/// session; nothing before one has, after restart(), and in a world of pieces. A minute
````

Before: `const std::optional<MinuteFlows> &minute_flows() const { return minute_flows_; }`

## Line 291

````cpp
/// starts on a whole minute of the world's time, so a world restored mid-minute shows its
````

Before: `const std::optional<MinuteFlows> &minute_flows() const { return minute_flows_; }`

## Line 292

````cpp
/// first at the end of the next whole one.
````

Before: `const std::optional<MinuteFlows> &minute_flows() const { return minute_flows_; }`

## Line 294

````cpp
/// The zoom at which the whole meadow fits a window of `viewport` logical pixels, with
````

Before: `float fit_zoom(kinetra::Vec2 viewport) const;`

## Line 295

````cpp
/// room for the statistics below it.
````

Before: `float fit_zoom(kinetra::Vec2 viewport) const;`

## Line 298

````cpp
/// The current rows of the debug menu. They borrow this application.
````

Before: `std::vector<kinetra::DebugEntry> debug_entries();`

## Line 300

````cpp
/// One line on the run, for tests and diagnostics.
````

Before: `std::string status() const;`

## Line 306

````cpp
/// The hand's hunter founder (give_hunter_founder()).
````

Before: `std::optional<Founder> hunter_founder_;`

## Line 309

````cpp
/// The world a session of a standing world began with; restart() goes back to it.
````

Before: `std::optional<World> began_;`

## Line 316

````cpp
/// The lock was taken from the overview of an enclosed habitat and the user has not panned
````

Before: `bool return_to_overview_{};`

## Line 317

````cpp
/// since: when it ends, the camera goes back to the overview.
````

Before: `bool return_to_overview_{};`

## Line 323

````cpp
/// One line (one_line()): its ladder, whether the line was taken up, whether the session
````

Before: `Ladder ladder_;`

## Line 324

````cpp
/// still follows it, its founder and its name, its first child, and the names given at hand-overs.
````

Before: `Ladder ladder_;`

## Line 331

````cpp
/// Takes up a world of one line on the first advance(), names its first child once born,
````

Before: `void take_up_line(kinetra::Camera2D &camera);`

## Line 332

````cpp
/// and hands the camera on when the followed creature died (one_line()).
````

Before: `void take_up_line(kinetra::Camera2D &camera);`

## Line 334

````cpp
/// Names the founder's first child BO in the tick it is born.
````

Before: `void find_first_child();`

## Line 340

````cpp
/// The tick at which advance() finds the groups again, and the place in clusters() of the
````

Before: `std::uint64_t next_cluster_tick_{};`

## Line 341

````cpp
/// group the next jump goes to; it walks on through recomputations.
````

Before: `std::uint64_t next_cluster_tick_{};`

## Line 344

````cpp
/// Under flow, the ledger at the start of the minute running, once one started in this
````

Before: `std::optional<Ledger> minute_start_;`

## Line 345

````cpp
/// session, and the flows of the last whole one.
````

Before: `std::optional<Ledger> minute_start_;`

## Line 348

````cpp
/// At a whole minute of the world's time: closes the minute running and starts the next.
````

Before: `void turn_minute();`

## Line 350

````cpp
/// Ids and places of the living when the last advance() that ran ticks began them, in
````

Before: `std::vector<std::pair<std::uint32_t, kinetra::Vec2>> trail_starts_;`

## Line 351

````cpp
/// the world's order, which is by id (trail_start()).
````

Before: `std::vector<std::pair<std::uint32_t, kinetra::Vec2>> trail_starts_;`

## Line 353

````cpp
/// A living creature's pose and velocity at a tick, by id.
````

Before: `struct Earlier {`

## Line 359

````cpp
/// The living a tick before the last that ran, by id (drawn()), and the world's tick then.
````

Before: `std::vector<Earlier> previous_;`

## Line 362

````cpp
/// The living a tick before previous_, when a frame ran two ticks or more, so that the
````

Before: `std::vector<Earlier> older_;`

## Line 363

````cpp
/// earlier pose has its own lean and swing (posed()), and the world's tick then.
````

Before: `std::vector<Earlier> older_;`

## Line 366

````cpp
/// The gait of each living creature, by id: where it was drawn in the last frame and its
````

Before: `struct Stride {`

## Line 367

````cpp
/// phase. `gait_spare_` keeps its storage for the next frame.
````

Before: `struct Stride {`

## Line 377

````cpp
/// Takes the poses of the living as the earlier poses drawn() blends from.
````

Before: `void remember_poses();`

## Line 379

````cpp
/// Takes the velocities and facings of the living as older_, before the tick before the last.
````

Before: `void remember_older();`

## Line 381

````cpp
/// Moves each living creature's gait on by how far its drawn position went.
````

Before: `void follow_gait();`

## Line 383

````cpp
/// Where Commands::look_at or Commands::next_cluster send the camera this frame, if anywhere;
````

Before: `std::optional<kinetra::Vec2> jump_target(const Commands &commands);`

## Line 384

````cpp
/// a jump moves the place of the next one on.
````

Before: `std::optional<kinetra::Vec2> jump_target(const Commands &commands);`

## Line 388

````cpp
// namespace evo
````
