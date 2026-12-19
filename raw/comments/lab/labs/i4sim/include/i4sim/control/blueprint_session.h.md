# Comments of labs/i4sim/include/i4sim/control/blueprint_session.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/control/blueprint_session.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The loaded blueprint of an i4sim session and the run of its simulation: loading, closing,
````

Before: `#include "i4sim/blueprint/scenario.h"`

## Line 3

````cpp
// restarting and replaying a scene, the wait for RUN, the run's time (pause, one tick, slow
````

Before: `#include "i4sim/blueprint/scenario.h"`

## Line 4

````cpp
// motion) and pausing for a panel, the tick rate and step, and the operator's message.
````

Before: `#include "i4sim/blueprint/scenario.h"`

## Line 5

````cpp
// Headless, so these rules are tested without a window.
````

Before: `#include "i4sim/blueprint/scenario.h"`

## Line 25

````cpp
/// Owns the simulation of the loaded blueprint, with its scenario, and runs it.
````

Before: `class BlueprintSession {`

## Line 26

````cpp
///
````

Before: `class BlueprintSession {`

## Line 27

````cpp
/// It starts without a blueprint. load() gives it one; close_later() or a scene that cannot
````

Before: `class BlueprintSession {`

## Line 28

````cpp
/// be replayed takes it away again. Every call that reads or commands the simulation requires
````

Before: `class BlueprintSession {`

## Line 29

````cpp
/// loaded(); without a blueprint such a call is a precondition violation. load(), restart()
````

Before: `class BlueprintSession {`

## Line 30

````cpp
/// and a replay in advance() replace the simulation, and a close removes it, so whatever
````

Before: `class BlueprintSession {`

## Line 31

````cpp
/// indexes its movers or producers (the view's selection) is forgotten by the caller then.
````

Before: `class BlueprintSession {`

## Line 32

````cpp
///
````

Before: `class BlueprintSession {`

## Line 33

````cpp
/// The run's time() outlives every simulation: it is the one pause, queued tick and slow-motion
````

Before: `class BlueprintSession {`

## Line 34

````cpp
/// speed that the time keys, the toolbar's buttons, the debug menu's rows, the RUN button and
````

Before: `class BlueprintSession {`

## Line 35

````cpp
/// a modal panel write, and the simulation's run state follows it (a finished simulation stays
````

Before: `class BlueprintSession {`

## Line 36

````cpp
/// finished). Not thread-safe. Not copyable or movable, because menu entries refer to it.
````

Before: `class BlueprintSession {`

## Line 39

````cpp
/// Bounds of the update rate, in ticks per wall-clock second: Lab's limits of a UPS row.
````

Before: `static constexpr unsigned slowest_update_rate = unsigned(kinetra_lab::slowest_ups),`

## Line 44

````cpp
/// `seed` seeds every simulation it builds. `running` starts every loaded blueprint
````

Before: `BlueprintSession(std::uint32_t seed, bool running, unsigned updates_per_second);`

## Line 45

````cpp
/// unpaused; without it only a blueprint with a scenario section (a showcase scene) starts
````

Before: `BlueprintSession(std::uint32_t seed, bool running, unsigned updates_per_second);`

## Line 46

````cpp
/// so. `updates_per_second` is the tick rate of a loaded blueprint. Throws
````

Before: `BlueprintSession(std::uint32_t seed, bool running, unsigned updates_per_second);`

## Line 47

````cpp
/// std::invalid_argument for a rate outside slowest_update_rate..fastest_update_rate.
````

Before: `BlueprintSession(std::uint32_t seed, bool running, unsigned updates_per_second);`

## Line 52

````cpp
/// Loads the blueprint at `path` with its scenario section, if it has one, and replaces
````

Before: `bool load(const std::filesystem::path &path);`

## Line 53

````cpp
/// the loaded blueprint. The new simulation runs when the session was built running or the
````

Before: `bool load(const std::filesystem::path &path);`

## Line 54

````cpp
/// blueprint has a scenario, and otherwise is paused and awaits its start; the message is
````

Before: `bool load(const std::filesystem::path &path);`

## Line 55

````cpp
/// cleared and a close that close_later() requested for the old blueprint is dropped. On
````

Before: `bool load(const std::filesystem::path &path);`

## Line 56

````cpp
/// failure nothing changes except the message: report_error() gets the path and the cause,
````

Before: `bool load(const std::filesystem::path &path);`

## Line 57

````cpp
/// and the function returns false.
````

Before: `bool load(const std::filesystem::path &path);`

## Line 59

````cpp
/// Whether a blueprint is loaded.
````

Before: `bool loaded() const { return simulation_.has_value(); }`

## Line 61

````cpp
/// The simulation of the loaded blueprint. The reference is valid until the next load(),
````

Before: `const Simulation &simulation() const { return *simulation_; }`

## Line 62

````cpp
/// begin_frame(), restart() or advance().
````

Before: `const Simulation &simulation() const { return *simulation_; }`

## Line 64

````cpp
/// The same simulation, for commands that leave its run state alone (the workload, a
````

Before: `Simulation &simulation() { return *simulation_; }`

## Line 65

````cpp
/// goal, a hold, the diagnosis, the tick rate). Running, pausing and a single tick go
````

Before: `Simulation &simulation() { return *simulation_; }`

## Line 66

````cpp
/// through time(), toggle_pause() or suspend(): the run state follows time().
````

Before: `Simulation &simulation() { return *simulation_; }`

## Line 68

````cpp
/// The run's time, which every simulation this session loads follows: whether it is
````

Before: `kinetra::TimeControl &time() { return time_; }`

## Line 69

````cpp
/// paused, a queued single tick and the slow-motion speed, a factor on the tick rate. The
````

Before: `kinetra::TimeControl &time() { return time_; }`

## Line 70

````cpp
/// next advance() reads it; toggle_pause() and suspend() apply it at once. A load or a
````

Before: `kinetra::TimeControl &time() { return time_; }`

## Line 71

````cpp
/// restart sets its pause and keeps its speed. Lives as long as the session.
````

Before: `kinetra::TimeControl &time() { return time_; }`

## Line 74

````cpp
/// The scenario's description line; empty without a scenario or a description.
````

Before: `std::string_view description() const;`

## Line 76

````cpp
/// Whether the blueprint waits for its first run: a load() or a restart() left it paused
````

Before: `bool awaiting_start() const {`

## Line 77

````cpp
/// and it has not run since. Running it, through time() or toggle_pause(), ends the wait. A
````

Before: `bool awaiting_start() const {`

## Line 78

````cpp
/// finished simulation, which nothing starts again, does not wait.
````

Before: `bool awaiting_start() const {`

## Line 83

````cpp
/// The message for the operator; empty for none. A message shown for_a_while() expires
````

Before: `const std::string &message() const { return message_; }`

## Line 84

````cpp
/// after four seconds of begin_frame() time.
````

Before: `const std::string &message() const { return message_; }`

## Line 86

````cpp
/// Shows `message` until a load, a restart or a command replaces or clears it, and
````

Before: `void report_error(const std::string &message);`

## Line 87

````cpp
/// writes it to standard error.
````

Before: `void report_error(const std::string &message);`

## Line 89

````cpp
/// Removes the message.
````

Before: `void clear_message();`

## Line 91

````cpp
/// Shows `message` for four seconds, as a rejected command does.
````

Before: `void show_for_a_while(std::string message);`

## Line 94

````cpp
/// Starts a frame: closes the blueprint on request and ages a transient message by
````

Before: `bool begin_frame(double elapsed);`

## Line 95

````cpp
/// `elapsed` seconds. Returns whether a blueprint remains loaded.
````

Before: `bool begin_frame(double elapsed);`

## Line 97

````cpp
/// Closes the blueprint at the next begin_frame(), so the frame that asked still finishes
````

Before: `void close_later() { close_requested_ = true; }`

## Line 98

````cpp
/// with its simulation. Without a blueprint, or when a load() comes first, nothing closes.
````

Before: `void close_later() { close_requested_ = true; }`

## Line 100

````cpp
/// Pauses time() while a modal panel is `open` and restores the pause it had when the
````

Before: `void suspend(bool open);`

## Line 101

````cpp
/// panel closes (kinetra::ModalPause). Call once per frame.
````

Before: `void suspend(bool open);`

## Line 103

````cpp
/// Pauses time() when it runs and runs it when paused; running ends the wait for a start.
````

Before: `void toggle_pause();`

## Line 104

````cpp
/// A finished simulation stays finished.
````

Before: `void toggle_pause();`

## Line 106

````cpp
/// The R key: builds the blueprint anew with the current tick rate, motion settings and
````

Before: `void restart();`

## Line 107

````cpp
/// motion systems switched off (Simulation::switch_system); a scene's replay keeps them
````

Before: `void restart();`

## Line 108

````cpp
/// too.
````

Before: `void restart();`

## Line 109

````cpp
/// A scene replays its goals and runs; any other blueprint waits paused for its start. A
````

Before: `void restart();`

## Line 110

````cpp
/// scene that cannot be replayed closes the blueprint and reports the cause.
````

Before: `void restart();`

## Line 112

````cpp
/// Advances the simulation by `elapsed` seconds as time() holds it (Simulation::advance with
````

Before: `bool advance(double elapsed);`

## Line 113

````cpp
/// its mode and speed), at most the ticks limit_ticks() allowed, and replays a scene with
````

Before: `bool advance(double elapsed);`

## Line 114

````cpp
/// `ScenarioRepeat::restart` once its movers have stood still for the pause (RestartTimer),
````

Before: `bool advance(double elapsed);`

## Line 115

````cpp
/// keeping its run state; a replay that fails closes the blueprint and reports the cause.
````

Before: `bool advance(double elapsed);`

## Line 116

````cpp
/// Returns whether it replayed (or tried to).
````

Before: `bool advance(double elapsed);`

## Line 118

````cpp
/// The most ticks the next advance() may run; a longer backlog is dropped.
````

Before: `void limit_ticks(std::uint64_t ticks) { tick_limit_ = ticks; }`

## Line 119

````cpp
/// default_tick_limit until set.
````

Before: `void limit_ticks(std::uint64_t ticks) { tick_limit_ = ticks; }`

## Line 121

````cpp
/// Halves the tick rate, down to slowest_update_rate.
````

Before: `void halve_update_rate();`

## Line 123

````cpp
/// Doubles the tick rate, up to fastest_update_rate.
````

Before: `void double_update_rate();`

## Line 125

````cpp
/// Sets the step to `steps_per_second` with the rest of `settings`, and scales the tick
````

Before: `void change_step(MotionSettings settings, unsigned steps_per_second);`

## Line 126

````cpp
/// rate by the same factor within its bounds, so the factory plays at the same speed on
````

Before: `void change_step(MotionSettings settings, unsigned steps_per_second);`

## Line 127

````cpp
/// screen. Shows a message and changes nothing when the simulation refuses the settings.
````

Before: `void change_step(MotionSettings settings, unsigned steps_per_second);`

## Line 129

````cpp
/// The menu's way to the motion settings: a copy from the simulation, and a changed copy
````

Before: `kinetra::DebugSetter<MotionSettings> motion_setter();`

## Line 130

````cpp
/// back through Simulation::configure_motion(), with the simulation's message when it
````

Before: `kinetra::DebugSetter<MotionSettings> motion_setter();`

## Line 131

````cpp
/// refuses one. The setter refers to this session.
````

Before: `kinetra::DebugSetter<MotionSettings> motion_setter();`

## Line 135

````cpp
/// Tests plant a scene that cannot be replayed, which no blueprint that loads makes.
````

Before: `friend struct test::SessionAccess;`

## Line 139

````cpp
/// Builds the blueprint anew and runs it when `running`. Leaves awaiting_start() false;
````

Before: `void rebuild(bool running);`

## Line 140

````cpp
/// restart() sets it for a blueprint it restarted paused.
````

Before: `void rebuild(bool running);`

## Line 142

````cpp
/// Sets time()'s pause to `paused`, keeping a queued tick, and lets the simulation follow.
````

Before: `void hold(bool paused);`

## Line 144

````cpp
/// Gives the simulation time()'s pause: runs it or pauses it, and ends the wait for a start
````

Before: `void follow_time();`

## Line 145

````cpp
/// once it runs.
````

Before: `void follow_time();`

## Line 147

````cpp
/// Replays a restarting scene when its RestartTimer says so; see advance().
````

Before: `bool restart_when_due();`

## Line 152

````cpp
/// Set while a simulation that a load or a restart left paused has not run yet.
````

Before: `bool awaiting_start_{};`

## Line 157

````cpp
/// Setup of the loaded blueprint; R replays it.
````

Before: `std::optional<Scenario> scenario_;`

## Line 159

````cpp
/// When a restarting scene starts again; replaced with every new simulation.
````

Before: `RestartTimer restart_timer_;`

## Line 162

````cpp
/// Seconds until the message expires; zero for a message that stays.
````

Before: `double message_remaining_{};`

## Line 164

````cpp
/// Set by close_later(); the next begin_frame() closes the blueprint.
````

Before: `bool close_requested_{};`

## Line 166

````cpp
/// The run's time; see time().
````

Before: `kinetra::TimeControl time_;`

## Line 170

````cpp
// namespace i4sim
````
