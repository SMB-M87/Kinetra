# Comments of labs/demo/include/demo/application.h

Raw material, not published: the comments removed from `labs/demo/include/demo/application.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 19

````cpp
/// Orders one frame of a sandbox session without a window or renderer: the frame's commands,
````

Before: `class Application {`

## Line 20

````cpp
/// the camera and its lock, a click, the fixed ticks at the UPS, the pause and the gravity
````

Before: `class Application {`

## Line 21

````cpp
/// choice, as Dotio's application orders its frames. What drawing keeps of a frame is apart:
````

Before: `class Application {`

## Line 22

````cpp
/// the poses around the last tick (TickSnapshots) and the trails of the AIDS layer
````

Before: `class Application {`

## Line 23

````cpp
/// (AidTrails). The caller supplies elapsed time, intent and the current logical camera
````

Before: `class Application {`

## Line 24

````cpp
/// viewport, including on paused frames. Not thread-safe.
````

Before: `class Application {`

## Line 27

````cpp
/// Terrain uses `agent_count` initial agents (0 to 300) and a procedural layout from
````

Before: `Application(int agent_count, std::uint32_t seed, Scenario scenario = Scenario::terrain);`

## Line 28

````cpp
/// `seed`. An authored scenario sets its own layout and population.
````

Before: `Application(int agent_count, std::uint32_t seed, Scenario scenario = Scenario::terrain);`

## Line 29

````cpp
/// Throws std::invalid_argument for another count, and std::runtime_error when the
````

Before: `Application(int agent_count, std::uint32_t seed, Scenario scenario = Scenario::terrain);`

## Line 30

````cpp
/// agents cannot all be placed clear of each other and of terrain.
````

Before: `Application(int agent_count, std::uint32_t seed, Scenario scenario = Scenario::terrain);`

## Line 32

````cpp
/// A scene file's `layout`, shown as `name` (Simulation's constructor of a layout). With
````

Before: `Application(std::uint32_t seed, const SceneLayout &layout, std::string name);`

## Line 33

````cpp
/// GRAVITY's props, gravity is chosen and the shapes fall without Debug Mode, as in Gravity.
````

Before: `Application(std::uint32_t seed, const SceneLayout &layout, std::string name);`

## Line 35

````cpp
/// Applies one frame of intent, then runs the fixed ticks that `elapsed` seconds are
````

Before: `void advance(double elapsed, const FrameCommands &commands, kinetra::Camera2D &camera);`

## Line 36

````cpp
/// worth at `commands.ups` times time()'s speed, at most `commands.tick_limit`; none while
````

Before: `void advance(double elapsed, const FrameCommands &commands, kinetra::Camera2D &camera);`

## Line 37

````cpp
/// time() is paused, except one for its queued step. Throws std::invalid_argument, before
````

Before: `void advance(double elapsed, const FrameCommands &commands, kinetra::Camera2D &camera);`

## Line 38

````cpp
/// anything changes, for a UPS of zero.
````

Before: `void advance(double elapsed, const FrameCommands &commands, kinetra::Camera2D &camera);`

## Line 40

````cpp
/// The simulation, for drawing and inspection.
````

Before: `const Simulation &simulation() const { return simulation_; }`

## Line 42

````cpp
/// The simulation's motion and wander values, for a debug menu to change between frames.
````

Before: `Tuning &tuning() { return simulation_.tuning(); }`

## Line 43

````cpp
/// The next tick throws std::invalid_argument for values that validate() rejects.
````

Before: `Tuning &tuning() { return simulation_.tuning(); }`

## Line 45

````cpp
/// Read-only access to the simulation's motion and wander values.
````

Before: `const Tuning &tuning() const { return simulation_.tuning(); }`

## Line 47

````cpp
/// The systems of the simulation's tick, for the debug menu's SYSTEMS rows and tests
````

Before: `Simulation::TickPipeline &tick_pipeline() { return simulation_.tick_pipeline(); }`

## Line 48

````cpp
/// (Simulation::tick_pipeline()).
````

Before: `Simulation::TickPipeline &tick_pipeline() { return simulation_.tick_pipeline(); }`

## Line 50

````cpp
/// The labels of the systems of tick_systems that are off, in tick order; empty while every
````

Before: `std::vector<std::string_view> systems_off() const {`

## Line 51

````cpp
/// one runs. The summary (status_text) and the `--inspect` trace name them.
````

Before: `std::vector<std::string_view> systems_off() const {`

## Line 55

````cpp
/// Whether gravity is chosen: the debug menu's GRAVITY, which starts on in Gravity alone.
````

Before: `bool gravity() const { return gravity_; }`

## Line 56

````cpp
/// The one store of it: advance() gives the world the Demo's falling gravity while it is
````

Before: `bool gravity() const { return gravity_; }`

## Line 57

````cpp
/// chosen, in Gravity always and in every other scenario only in Debug Mode
````

Before: `bool gravity() const { return gravity_; }`

## Line 58

````cpp
/// (FrameCommands::debug), and no gravity otherwise.
````

Before: `bool gravity() const { return gravity_; }`

## Line 60

````cpp
/// Chooses gravity on or off; the next advance() gives it to the world.
````

Before: `void set_gravity(bool chosen) { gravity_ = chosen; }`

## Line 62

````cpp
/// The run's time: the pause, a queued single tick and the slow-motion speed, which the
````

Before: `kinetra::TimeControl &time() { return time_; }`

## Line 63

````cpp
/// time keys, the toolbar's buttons, the debug menu's RUNNING and SINGLE TICK rows and the
````

Before: `kinetra::TimeControl &time() { return time_; }`

## Line 64

````cpp
/// settings panel's pause all write. The next advance() reads it.
````

Before: `kinetra::TimeControl &time() { return time_; }`

## Line 67

````cpp
/// Whether the simulation is paused; a paused simulation still streams and follows the camera.
````

Before: `bool paused() const { return time_.paused(); }`

## Line 69

````cpp
/// Outcome of the most recent pointer action.
````

Before: `ActionResult last_action() const { return last_action_; }`

## Line 71

````cpp
/// How long a trail of the AIDS layer is, in simulated seconds.
````

Before: `static constexpr double trail_seconds = 3;`

## Line 73

````cpp
/// Whether the camera lock is on: the inspector's check LOCKED, which lasts for the
````

Before: `bool camera_locked() const { return camera_locked_; }`

## Line 74

````cpp
/// session. FrameCommands::toggle_lock turns it over.
````

Before: `bool camera_locked() const { return camera_locked_; }`

## Line 76

````cpp
/// The body the camera is centered on in this frame: the selected agent while the lock is
````

Before: `std::optional<kinetra::BodyHandle> camera_target() const { return camera_target_; }`

## Line 77

````cpp
/// on and the ghost camera off; empty otherwise, when the camera follows the player.
````

Before: `std::optional<kinetra::BodyHandle> camera_target() const { return camera_target_; }`

## Line 79

````cpp
/// Where body `body` was drawn in the last `trail_seconds` of simulated time, while the
````

Before: `const kinetra::Trail *trail(kinetra::BodyHandle body) const;`

## Line 80

````cpp
/// AIDS layer keeps trails for it: the selected agent, or every steered body. Null for
````

Before: `const kinetra::Trail *trail(kinetra::BodyHandle body) const;`

## Line 81

````cpp
/// another body. Valid until the next advance().
````

Before: `const kinetra::Trail *trail(kinetra::BodyHandle body) const;`

## Line 83

````cpp
/// Ticks the last advance() ran, for the session's tick budget and UPS counter.
````

Before: `std::uint64_t ticks_run() const { return run_.ticks(); }`

## Line 85

````cpp
/// Pose of world body `body` for drawing: between its states before and after the last
````

Before: `Pose presented_pose(kinetra::BodyHandle body) const;`

## Line 86

````cpp
/// fixed tick, by how much of the next tick has accumulated, so motion stays even when
````

Before: `Pose presented_pose(kinetra::BodyHandle body) const;`

## Line 87

````cpp
/// frames run different numbers of ticks. A body that changed since that tick (a
````

Before: `Pose presented_pose(kinetra::BodyHandle body) const;`

## Line 88

````cpp
/// teleport, or a removal that moved it to another index) or a paused simulation shows its
````

Before: `Pose presented_pose(kinetra::BodyHandle body) const;`

## Line 89

````cpp
/// exact state. Throws std::out_of_range for a handle that names no body.
````

Before: `Pose presented_pose(kinetra::BodyHandle body) const;`

## Line 94

````cpp
/// The ticks of each frame: the UPS times time_'s speed, the pause and a single step.
````

Before: `kinetra::RunClock run_{double(real_time_ups)};`

## Line 98

````cpp
/// Whether chosen gravity acts without Debug Mode: in Gravity and a scene file with its props.
````

Before: `bool falls_alone_{};`

## Line 101

````cpp
/// Every world body's pose before and after the last tick; presentation only.
````

Before: `TickSnapshots snapshots_;`

## Line 103

````cpp
/// Ticks run since the start, for the trails' simulated time.
````

Before: `std::uint64_t ticks_total_{};`

## Line 107

````cpp
/// The trails of the AIDS layer.
````

Before: `AidTrails trails_{trail_seconds};`

## Line 109

````cpp
/// Adds this frame's drawn positions to the trails of the bodies that `commands` aids,
````

Before: `void update_trails(const FrameCommands &commands);`

## Line 110

````cpp
/// and forgets the others.
````

Before: `void update_trails(const FrameCommands &commands);`

## Line 112

````cpp
/// Sets camera_target_ to the selected agent while the lock is on and the ghost camera
````

Before: `void choose_camera_target(bool ghost);`

## Line 113

````cpp
/// (`ghost`, in Debug Mode) off, and lets the simulation follow the player only while
````

Before: `void choose_camera_target(bool ghost);`

## Line 114

````cpp
/// neither the ghost camera nor a target moves the camera.
````

Before: `void choose_camera_target(bool ghost);`

## Line 116

````cpp
/// Places the camera on the player, or on camera_target_ while there is one.
````

Before: `void place_camera(kinetra::Camera2D &camera) const;`

## Line 118

````cpp
/// Streams the simulation around `camera` (Simulation::stream()). When that moved the
````

Before: `void stream(kinetra::Camera2D &camera);`

## Line 119

````cpp
/// simulation's origin (a floating origin), moves the
````

Before: `void stream(kinetra::Camera2D &camera);`

## Line 120

````cpp
/// camera with every other position, so that a ghost camera keeps looking at the same
````

Before: `void stream(kinetra::Camera2D &camera);`

## Line 121

````cpp
/// world, and starts the drawn poses and the trails afresh, whose points lie in the frame
````

Before: `void stream(kinetra::Camera2D &camera);`

## Line 122

````cpp
/// before.
````

Before: `void stream(kinetra::Camera2D &camera);`

## Line 125

````cpp
/// Takes the frame's lock toggle, what the simulation records, and gravity.
````

Before: `void apply_actions(const FrameCommands &commands);`

## Line 127

````cpp
/// Gives the world the gravity that gravity_ and `debug_mode` decide (gravity()).
````

Before: `void apply_gravity(bool debug_mode);`

## Line 129

````cpp
/// Runs `steps` fixed ticks with the frame's held controls (none for the player while the
````

Before: `void run_ticks(std::uint64_t steps, const FrameCommands &commands);`

## Line 130

````cpp
/// ghost camera is on), and records every body's pose around the last of them, for
````

Before: `void run_ticks(std::uint64_t steps, const FrameCommands &commands);`

## Line 131

````cpp
/// presented_pose().
````

Before: `void run_ticks(std::uint64_t steps, const FrameCommands &commands);`

## Line 133

````cpp
/// Zooms, pans the ghost camera by real time, places the camera and keeps it in range.
````

Before: `void update_camera(double elapsed, const FrameCommands &commands, kinetra::Camera2D &camera);`

## Line 135

````cpp
/// Applies a click that reaches the world (a teleport only with the ghost camera, which
````

Before: `void apply_pointer(const PointerCommand &command, const kinetra::Camera2D &camera);`

## Line 136

````cpp
/// turns every other click but clear_selection into one) at its world point under `camera`.
````

Before: `void apply_pointer(const PointerCommand &command, const kinetra::Camera2D &camera);`

## Line 140

````cpp
// namespace demo
````
