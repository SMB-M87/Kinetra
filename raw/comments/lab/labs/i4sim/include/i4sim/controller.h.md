# Comments of labs/i4sim/include/i4sim/controller.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/controller.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The headless half of an i4sim session: it orders a frame over the loaded blueprint, the
````

Before: `#include "i4sim/control/blueprint_session.h"`

## Line 3

````cpp
// view and the debug menu, and turns input into commands. It needs no window, so every rule
````

Before: `#include "i4sim/control/blueprint_session.h"`

## Line 4

````cpp
// of the session's behavior is testable from plain input values. The graphical session
````

Before: `#include "i4sim/control/blueprint_session.h"`

## Line 5

````cpp
// (src/presentation/session.cpp) adds the panels and the drawing.
````

Before: `#include "i4sim/control/blueprint_session.h"`

## Line 29

````cpp
/// i4sim's own actions, beyond the Lab's move, which pans the camera. Their keys are in
````

Before: `enum class FactoryAction {`

## Line 30

````cpp
/// bindings(); the controller reads them through FactoryActions.
````

Before: `enum class FactoryAction {`

## Line 32

````cpp
/// R, or the `R` button on a touch screen: restart the blueprint.
````

Before: `restart,`

## Line 34

````cpp
/// G: switch the workload on or off.
````

Before: `workload,`

## Line 36

````cpp
/// F: fit the camera to the floor.
````

Before: `fit,`

## Line 38

````cpp
/// Q and E: halve and double the update rate.
````

Before: `slower,`

## Line 41

````cpp
/// Shift: a click with it inspects or sends the selected mover.
````

Before: `shift,`

## Line 43

````cpp
/// The right mouse button: a click with it holds or blocks what it selects.
````

Before: `hold,`

## Line 45

````cpp
/// 1 to 6: the layers grid, heatmap, paths, forces, borders and detection.
````

Before: `grid,`

## Line 55

````cpp
/// i4sim's bindings: the Lab's move (WASD or the arrow keys, kinetra_lab::bindings()) and the
````

Before: `const kinetra::Bindings<FactoryAction> &bindings();`

## Line 56

````cpp
/// keys of FactoryAction, written out so they do not follow Kinetra's defaults.
````

Before: `const kinetra::Bindings<FactoryAction> &bindings();`

## Line 59

````cpp
/// What the panels in front of the world did with a frame's input.
````

Before: `struct PanelState {`

## Line 61

````cpp
/// The pointer is on a panel or its button, so clicks and the wheel are not for the world.
````

Before: `bool pointer_captured{};`

## Line 63

````cpp
/// Debug mode is on; only then does the wheel zoom.
````

Before: `bool debug_mode{true};`

## Line 67

````cpp
/// The RUN button that a blueprint shows while it awaits its start
````

Before: `kinetra::Aabb start_button(Vec2 viewport);`

## Line 68

````cpp
/// (FactoryController::awaiting_start()): a box in screen pixels, 200 by 40, centered in
````

Before: `kinetra::Aabb start_button(Vec2 viewport);`

## Line 69

````cpp
/// `viewport` both across and down, and narrower when the viewport leaves less than 16 pixels
````

Before: `kinetra::Aabb start_button(Vec2 viewport);`

## Line 70

````cpp
/// on each side. It covers the middle of the fitted floor; a click or tap on it only starts,
````

Before: `kinetra::Aabb start_button(Vec2 viewport);`

## Line 71

````cpp
/// and reaches no mover below it.
````

Before: `kinetra::Aabb start_button(Vec2 viewport);`

## Line 74

````cpp
/// The operator's message for a refused manual goal, such as "GOAL REJECTED: MOVER HELD":
````

Before: `std::string goal_rejection_message(GoalRejection rejection);`

## Line 75

````cpp
/// one specific reason, so the operator knows whether to release the mover, wait for its
````

Before: `std::string goal_rejection_message(GoalRejection rejection);`

## Line 76

````cpp
/// product or pick another place.
````

Before: `std::string goal_rejection_message(GoalRejection rejection);`

## Line 79

````cpp
/// Orders a frame of the i4sim session and turns the operator's input into commands: it owns
````

Before: `class FactoryController {`

## Line 80

````cpp
/// the loaded blueprint (BlueprintSession), the view (ViewControl) and the debug menu
````

Before: `class FactoryController {`

## Line 81

````cpp
/// (ControllerMenu), maps keys and clicks to them, and forgets the view's selection whenever
````

Before: `class FactoryController {`

## Line 82

````cpp
/// the simulation it indexes is replaced or closed. Its other functions pass on to those
````

Before: `class FactoryController {`

## Line 83

````cpp
/// parts, so the session and the tools need only this class.
````

Before: `class FactoryController {`

## Line 84

````cpp
///
````

Before: `class FactoryController {`

## Line 85

````cpp
/// A controller starts without a blueprint. load() gives it one; close_later(), which the
````

Before: `class FactoryController {`

## Line 86

````cpp
/// settings panel's BLUEPRINTS calls, or a scene that cannot be replayed, takes it away again. Every call
````

Before: `class FactoryController {`

## Line 87

````cpp
/// that reads or commands the simulation requires loaded(); without a blueprint such a call is a precondition
````

Before: `class FactoryController {`

## Line 88

````cpp
/// violation. One frame of a loaded blueprint is, in this order: begin_frame(), suspend(), the actions of
````

Before: `class FactoryController {`

## Line 89

````cpp
/// clicked menu() entries, handle_input(), and update_camera() before drawing.
````

Before: `class FactoryController {`

## Line 90

````cpp
///
````

Before: `class FactoryController {`

## Line 91

````cpp
/// Positions are factory millimeters with Y down; the camera's world has Y up (kinetra::flip_y).
````

Before: `class FactoryController {`

## Line 92

````cpp
/// Not thread-safe. Not copyable or movable, because menu entries refer to the controller.
````

Before: `class FactoryController {`

## Line 93

````cpp
/// The entries follow the contract of kinetra::DebugEntry: call their functions only while
````

Before: `class FactoryController {`

## Line 94

````cpp
/// the controller is alive, and ask for new entries after any of them ran.
````

Before: `class FactoryController {`

## Line 97

````cpp
/// `seed` seeds every simulation the controller builds. `running` starts every loaded
````

Before: `FactoryController(std::uint32_t seed, bool running, unsigned updates_per_second);`

## Line 98

````cpp
/// blueprint unpaused; without it only a blueprint with a scenario section (a showcase
````

Before: `FactoryController(std::uint32_t seed, bool running, unsigned updates_per_second);`

## Line 99

````cpp
/// scene) starts so. `updates_per_second` is the tick rate of a loaded blueprint.
````

Before: `FactoryController(std::uint32_t seed, bool running, unsigned updates_per_second);`

## Line 100

````cpp
/// Throws std::invalid_argument for a rate outside 1..1,000,000 (kinetra_lab::fastest_ups).
````

Before: `FactoryController(std::uint32_t seed, bool running, unsigned updates_per_second);`

## Line 105

````cpp
/// Loads the blueprint at `path` with its scenario section, if it has one, and replaces
````

Before: `bool load(const std::filesystem::path &path);`

## Line 106

````cpp
/// the loaded blueprint. The new simulation runs when the controller was built running or
````

Before: `bool load(const std::filesystem::path &path);`

## Line 107

````cpp
/// the blueprint has a scenario, and otherwise is paused and awaits its start; the
````

Before: `bool load(const std::filesystem::path &path);`

## Line 108

````cpp
/// selection and the message are cleared, a camera fit is pending and
````

Before: `bool load(const std::filesystem::path &path);`

## Line 109

````cpp
/// a close that close_later() requested for the old blueprint is dropped.
````

Before: `bool load(const std::filesystem::path &path);`

## Line 110

````cpp
/// On failure nothing changes except the message: report_error() gets the path and the
````

Before: `bool load(const std::filesystem::path &path);`

## Line 111

````cpp
/// cause, and the function returns false.
````

Before: `bool load(const std::filesystem::path &path);`

## Line 113

````cpp
/// Whether a blueprint is loaded.
````

Before: `bool loaded() const { return blueprint_.loaded(); }`

## Line 115

````cpp
/// The simulation of the loaded blueprint. The reference is valid until the next
````

Before: `const Simulation &simulation() const { return blueprint_.simulation(); }`

## Line 116

````cpp
/// load(), begin_frame() or handle_input().
````

Before: `const Simulation &simulation() const { return blueprint_.simulation(); }`

## Line 118

````cpp
/// Starts or stops the event log of the loaded blueprint's simulation
````

Before: `void record_events(bool on) { blueprint_.simulation().record_events(on); }`

## Line 119

````cpp
/// (Simulation::record_events), for a session that writes the events to the run's log. A
````

Before: `void record_events(bool on) { blueprint_.simulation().record_events(on); }`

## Line 120

````cpp
/// blueprint loaded or restarted anew starts without, so call it every frame. Requires a
````

Before: `void record_events(bool on) { blueprint_.simulation().record_events(on); }`

## Line 121

````cpp
/// loaded blueprint.
````

Before: `void record_events(bool on) { blueprint_.simulation().record_events(on); }`

## Line 123

````cpp
/// Drops the events the loaded blueprint's simulation recorded (Simulation::clear_events),
````

Before: `void clear_events() { blueprint_.simulation().clear_events(); }`

## Line 124

````cpp
/// once a session wrote them. Requires a loaded blueprint.
````

Before: `void clear_events() { blueprint_.simulation().clear_events(); }`

## Line 126

````cpp
/// The scenario's description line; empty without a scenario or a description.
````

Before: `std::string_view description() const { return blueprint_.description(); }`

## Line 128

````cpp
/// Whether the blueprint waits for its first run: a load() or an R restart left it paused
````

Before: `bool awaiting_start() const { return blueprint_.awaiting_start(); }`

## Line 129

````cpp
/// and it has not run since. The session shows start_button() while it does; a left
````

Before: `bool awaiting_start() const { return blueprint_.awaiting_start(); }`

## Line 130

````cpp
/// click on the button, and running time() by Space, the toolbar's play button or the
````

Before: `bool awaiting_start() const { return blueprint_.awaiting_start(); }`

## Line 131

````cpp
/// RUNNING entry, end the wait.
````

Before: `bool awaiting_start() const { return blueprint_.awaiting_start(); }`

## Line 132

````cpp
/// A finished simulation, which nothing starts again, does not wait.
````

Before: `bool awaiting_start() const { return blueprint_.awaiting_start(); }`

## Line 135

````cpp
/// Which debug layers are selected.
````

Before: `const ViewLayers &layers() const { return view_.layers(); }`

## Line 137

````cpp
/// The mover that is inspected, by index into Simulation::fleet().movers.
````

Before: `std::optional<std::size_t> selected_mover() const { return view_.selected_mover(); }`

## Line 139

````cpp
/// Close the inspector and forget the mover targeted by the next Shift+click.
````

Before: `void clear_selected_mover() { view_.clear_selected_mover(); }`

## Line 141

````cpp
/// The inspector's check LOCKED, for the session: while it is on and a mover is selected,
````

Before: `bool camera_locked() const { return view_.camera_locked(); }`

## Line 142

````cpp
/// each frame centers the camera on where that mover is drawn. Panning by hand, F and
````

Before: `bool camera_locked() const { return view_.camera_locked(); }`

## Line 143

````cpp
/// FRAME SCENE clear it.
````

Before: `bool camera_locked() const { return view_.camera_locked(); }`

## Line 145

````cpp
/// Turns LOCKED over, as a click on the inspector's check does.
````

Before: `void toggle_camera_lock() { view_.toggle_camera_lock(); }`

## Line 147

````cpp
/// How long a trail of the AIDS layer is, in simulated seconds.
````

Before: `static constexpr double trail_seconds = ViewControl::trail_seconds;`

## Line 149

````cpp
/// Where mover `index` was drawn in the last trail_seconds of simulated time, while the
````

Before: `const kinetra::Trail *trail(std::size_t index) const { return view_.trail(index); }`

## Line 150

````cpp
/// AIDS layer keeps its trail in debug mode: the selected mover's, or with ALL BODIES every
````

Before: `const kinetra::Trail *trail(std::size_t index) const { return view_.trail(index); }`

## Line 151

````cpp
/// mover's. Null for another mover. Valid until the next handle_input().
````

Before: `const kinetra::Trail *trail(std::size_t index) const { return view_.trail(index); }`

## Line 153

````cpp
/// The producer that is inspected, by index into Simulation::production().producers().
````

Before: `std::optional<std::size_t> selected_producer() const { return view_.selected_producer(); }`

## Line 156

````cpp
/// The message for the operator; empty for none. A rejected command sets one that
````

Before: `const std::string &message() const { return blueprint_.message(); }`

## Line 157

````cpp
/// expires after four seconds of begin_frame() time.
````

Before: `const std::string &message() const { return blueprint_.message(); }`

## Line 159

````cpp
/// Shows `message` until a load, a restart or a command replaces or clears it, and
````

Before: `void report_error(const std::string &message) { blueprint_.report_error(message); }`

## Line 160

````cpp
/// writes it to standard error.
````

Before: `void report_error(const std::string &message) { blueprint_.report_error(message); }`

## Line 162

````cpp
/// Removes the message.
````

Before: `void clear_message() { blueprint_.clear_message(); }`

## Line 165

````cpp
/// Starts a frame: closes the blueprint on request and ages any transient message by
````

Before: `bool begin_frame(double elapsed);`

## Line 166

````cpp
/// `elapsed` seconds. Returns whether a blueprint remains loaded for simulation input.
````

Before: `bool begin_frame(double elapsed);`

## Line 168

````cpp
/// Closes the blueprint at the next begin_frame(), so the frame that asked still
````

Before: `void close_later() { blueprint_.close_later(); }`

## Line 169

````cpp
/// finishes with its simulation. The settings panel's BLUEPRINTS asks for it. Without a
````

Before: `void close_later() { blueprint_.close_later(); }`

## Line 170

````cpp
/// blueprint, or when a load() comes first, nothing closes.
````

Before: `void close_later() { blueprint_.close_later(); }`

## Line 172

````cpp
/// Pauses time() while a modal panel is `open` and restores the pause it had when the
````

Before: `void suspend(bool open) { blueprint_.suspend(open); }`

## Line 173

````cpp
/// panel closes (kinetra::ModalPause). Call once per frame.
````

Before: `void suspend(bool open) { blueprint_.suspend(open); }`

## Line 175

````cpp
/// The run's time: the pause, a queued single tick and the slow-motion speed (a factor on
````

Before: `kinetra::TimeControl &time() { return blueprint_.time(); }`

## Line 176

````cpp
/// the UPS), which the shared time keys (in debug mode), the debug menu's
````

Before: `kinetra::TimeControl &time() { return blueprint_.time(); }`

## Line 177

````cpp
/// RUNNING and SINGLE TICK rows, the RUN button and suspend() write. Every loaded
````

Before: `kinetra::TimeControl &time() { return blueprint_.time(); }`

## Line 178

````cpp
/// simulation follows it at the next handle_input(). It outlives every loaded blueprint.
````

Before: `kinetra::TimeControl &time() { return blueprint_.time(); }`

## Line 181

````cpp
/// The rows of the debug menu, in display order: the headings SIMULATION, LAYERS, MOTION
````

Before: `std::vector<kinetra::DebugEntry> menu(const LayerColors &colors = {});`

## Line 182

````cpp
/// and TRAFFIC, each followed by its rows while it is open; SIMULATION ends with ZOOM
````

Before: `std::vector<kinetra::DebugEntry> menu(const LayerColors &colors = {});`

## Line 183

````cpp
/// and FRAME SCENE. At most one section is open; SIMULATION is open at the
````

Before: `std::vector<kinetra::DebugEntry> menu(const LayerColors &colors = {});`

## Line 184

````cpp
/// start. A click on a heading opens that section and closes the other, or closes it
````

Before: `std::vector<kinetra::DebugEntry> menu(const LayerColors &colors = {});`

## Line 185

````cpp
/// when it was open (kinetra::DebugFolds). PROFILE and PLANNER open a list of their
````

Before: `std::vector<kinetra::DebugEntry> menu(const LayerColors &colors = {});`

## Line 186

````cpp
/// values below them; choosing a value closes the list. A layer row gets the swatch
````

Before: `std::vector<kinetra::DebugEntry> menu(const LayerColors &colors = {});`

## Line 187

````cpp
/// `colors` gives for its layer; without `colors` no row has one.
````

Before: `std::vector<kinetra::DebugEntry> menu(const LayerColors &colors = {});`

## Line 189

````cpp
/// The most ticks the next handle_input() may run; a longer backlog is dropped. The
````

Before: `void limit_ticks(std::uint64_t ticks) { blueprint_.limit_ticks(ticks); }`

## Line 190

````cpp
/// session sets it from its kinetra::TickBudget; default_tick_limit until then.
````

Before: `void limit_ticks(std::uint64_t ticks) { blueprint_.limit_ticks(ticks); }`

## Line 192

````cpp
/// The FPS row's setting, in the SIMULATION section after UPS; the session applies it to
````

Before: `kinetra::FrameRateSetting &frame_rate() { return menu_.frame_rate(); }`

## Line 193

````cpp
/// the runtime once per drawn frame. It outlives every loaded blueprint.
````

Before: `kinetra::FrameRateSetting &frame_rate() { return menu_.frame_rate(); }`

## Line 195

````cpp
/// Applies a frame of input and then advances the simulation by `elapsed` seconds.
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 196

````cpp
///
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 197

````cpp
/// Pausing, a single tick and slow motion are time()'s, which the frame's ticks follow
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 198

````cpp
/// (the shared time keys are read by the Input overload). R restarts the blueprint with the current tick
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 199

````cpp
/// rate, motion settings and motion systems switched off: a blueprint with a scenario replays its goals
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 200

````cpp
/// and runs, any other waits paused for its start. G toggles the workload, F fits the camera, and 1 to 6
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 201

````cpp
/// toggle grid, heatmap, paths, forces, borders and detection. Q and E halve and double the update rate
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 202

````cpp
/// within 1..1,000,000. The simulation runs at most the ticks that limit_ticks() allowed, at the update
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 203

````cpp
/// rate times time()'s speed. The camera pans with WASD or the arrows, and zooms with the wheel as
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 204

````cpp
/// `panels` allows and by the steps the menu's ZOOM row collected. While the blueprint awaits its start,
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 205

````cpp
/// a click on start_button() is the button's: a left click runs the blueprint and neither click reaches
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 206

````cpp
/// the floor. Otherwise a click selects the mover or producer under it. On empty ground, a left click
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 207

````cpp
/// clears only the producer selection. Right-click also holds or blocks the target; with Shift held it
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 208

````cpp
/// selects as a left click does, holding and blocking nothing. Shift+left-click sends the selected mover
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 209

````cpp
/// there. Pointer commands are skipped while `panels.pointer_captured`.
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 210

````cpp
///
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 211

````cpp
/// A scene with `ScenarioRepeat::restart` replays once its movers have stood still for the
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 212

````cpp
/// pause (RestartTimer) and keeps its run state. If either restart fails to replay a
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 213

````cpp
/// scenario, the blueprint closes and displays the cause, and the frame ends there: it
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 214

````cpp
/// reads nothing of the closed simulation, and loaded() is false on return. Throws
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 215

````cpp
/// std::invalid_argument for a negative or non-finite `elapsed`, before any input is applied.
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 216

````cpp
///
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 217

````cpp
/// The keys and buttons named here are those of bindings(); the pointer's click is
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 218

````cpp
/// FactoryActions::point, a left click or a tap, and the right click is FactoryAction::hold
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 219

````cpp
/// at FactoryActions::mouse. The camera pans by FactoryActions::move and zooms by
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 220

````cpp
/// FactoryActions::zoom, the wheel or a pinch.
````

Before: `void handle_input(double elapsed, const FactoryActions &actions, kinetra::Camera2D &camera,`

## Line 223

````cpp
/// handle_input() over the actions of `input` alone, read through bindings(), after the
````

Before: `void handle_input(double elapsed, const kinetra::Input &input, kinetra::Camera2D &camera,`

## Line 224

````cpp
/// shared time keys of `input` (Space, T and V: kinetra_lab::read_time_keys()) acted on
````

Before: `void handle_input(double elapsed, const kinetra::Input &input, kinetra::Camera2D &camera,`

## Line 225

````cpp
/// time() while `panels.debug_mode` is on.
````

Before: `void handle_input(double elapsed, const kinetra::Input &input, kinetra::Camera2D &camera,`

## Line 228

````cpp
/// Fits the camera to the floor when a fit is pending: after a load and after the
````

Before: `void update_camera(kinetra::Camera2D &camera);`

## Line 229

````cpp
/// FRAME SCENE entry.
````

Before: `void update_camera(kinetra::Camera2D &camera);`

## Line 231

````cpp
/// One frame of a loaded blueprint with no panel in front of it, in the order above:
````

Before: `bool run_frame(double elapsed, const kinetra::Input &input, kinetra::Camera2D &camera,`

## Line 232

````cpp
/// begin_frame(`elapsed`), suspend(false), then handle_input() with `input`, `camera` and
````

Before: `bool run_frame(double elapsed, const kinetra::Input &input, kinetra::Camera2D &camera,`

## Line 233

````cpp
/// `panels`. For headless drivers, such as tests and the capture tool's measurements,
````

Before: `bool run_frame(double elapsed, const kinetra::Input &input, kinetra::Camera2D &camera,`

## Line 234

````cpp
/// that must step the controller as the session does; the session orders its own frame
````

Before: `bool run_frame(double elapsed, const kinetra::Input &input, kinetra::Camera2D &camera,`

## Line 235

````cpp
/// around its panels and menu clicks. Returns false, and applies no input, when
````

Before: `bool run_frame(double elapsed, const kinetra::Input &input, kinetra::Camera2D &camera,`

## Line 236

````cpp
/// begin_frame() closed the blueprint; a scene whose replay fails inside handle_input()
````

Before: `bool run_frame(double elapsed, const kinetra::Input &input, kinetra::Camera2D &camera,`

## Line 237

````cpp
/// closes after a true return, so check loaded() before reading the simulation. Throws
````

Before: `bool run_frame(double elapsed, const kinetra::Input &input, kinetra::Camera2D &camera,`

## Line 238

````cpp
/// as handle_input() does.
````

Before: `bool run_frame(double elapsed, const kinetra::Input &input, kinetra::Camera2D &camera,`

## Line 243

````cpp
/// Tests reach the BlueprintSession to plant a scene that cannot be replayed.
````

Before: `friend struct test::SessionAccess;`

## Line 250

````cpp
/// The loaded blueprint, its simulation's run and the operator's message.
````

Before: `BlueprintSession blueprint_;`

## Line 252

````cpp
/// The layers, the selection, the camera's fit, zoom row and lock, and the trails.
````

Before: `ViewControl view_;`

## Line 254

````cpp
/// The debug menu's rows over both, its open sections and the FPS setting. Declared
````

Before: `ControllerMenu menu_{blueprint_, view_};`

## Line 255

````cpp
/// after the two it refers to.
````

Before: `ControllerMenu menu_{blueprint_, view_};`

## Line 258

````cpp
// namespace i4sim
````
