# Comments of labs/i4sim/tests/controller_tests.cpp

Raw material, not published: the comments removed from `labs/i4sim/tests/controller_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests for the i4sim session's controller (labs/i4sim/include/controller.h):
````

Before: `#include "i4sim/controller.h"`

## Line 2

````cpp
// loading, keys, pointer, camera, modal pause and the debug menu's entries. The blueprints
````

Before: `#include "i4sim/controller.h"`

## Line 3

````cpp
// come from the source tree.
````

Before: `#include "i4sim/controller.h"`

## Line 34

````cpp
/// Reaches the scene a session replays. A blueprint that loads also replays, because a
````

Before: `struct SessionAccess {`

## Line 35

````cpp
/// replay builds the same blueprint with settings the simulation already accepted; so a test
````

Before: `struct SessionAccess {`

## Line 36

````cpp
/// plants a scene that cannot be replayed here.
````

Before: `struct SessionAccess {`

## Line 40

````cpp
// namespace i4sim::test
````

Before: `namespace {`

## Line 43

````cpp
/// The test environment (the reference's MAS demonstrator), a test fixture outside the catalog.
````

Before: `const auto factory = i4sim::test::fixture_blueprint("test-environment");`

## Line 45

````cpp
/// An open floor of 2400 by 1600 mm with two movers at (500, 800) and (1900, 800).
````

Before: `const auto open_floor = i4sim::test::showcase_blueprint("predictive-passing");`

## Line 57

````cpp
/// The first key of `action` in i4sim's bindings.
````

Before: `Key key_of(FactoryAction action) {`

## Line 62

````cpp
/// Presses and releases the first key of `action` in the next frame of `input`.
````

Before: `SyntheticInput &tap(SyntheticInput &input, FactoryAction action) {`

## Line 67

````cpp
/// One frame in the session's order, without panels.
````

Before: `void frame(FactoryController &controller, Camera2D &camera, const Input &input, double elapsed = 0,`

## Line 73

````cpp
/// One frame in the session's order, without panels, with the next frame of `input`.
````

Before: `void frame(FactoryController &controller, Camera2D &camera, SyntheticInput &input, double elapsed = 0,`

## Line 79

````cpp
/// Moves the pointer of `input` to factory position `point` and clicks there: with the left
````

Before: `SyntheticInput &click(SyntheticInput &input, const Camera2D &camera, Vec2 point, bool right = false) {`

## Line 80

````cpp
/// button, or with `right` the right one.
````

Before: `SyntheticInput &click(SyntheticInput &input, const Camera2D &camera, Vec2 point, bool right = false) {`

## Line 86

````cpp
/// The frame of `input` in which Shift is down while it clicks at factory position `point`,
````

Before: `Input shift_click(SyntheticInput &input, const Camera2D &camera, Vec2 point, bool right = false) {`

## Line 87

````cpp
/// with the left button or with `right` the right one; Shift goes up after it.
````

Before: `Input shift_click(SyntheticInput &input, const Camera2D &camera, Vec2 point, bool right = false) {`

## Line 109

````cpp
/// Runs the entry `label` of the current menu, as a click on its row does.
````

Before: `void choose(FactoryController &controller, std::string_view label) {`

## Line 114

````cpp
/// Opens the menu section with the heading `label`, unless it is open already.
````

Before: `void open_section(FactoryController &controller, std::string_view label) {`

## Line 122

````cpp
/// Clicks the [+] button of the number row `label`, or with `up` false its [-] button.
````

Before: `void step(FactoryController &controller, std::string_view label, bool up = true) {`

## Line 129

````cpp
/// Opens the list of the MOTION row `list` and chooses `value` from it.
````

Before: `void choose_value(FactoryController &controller, std::string_view list, std::string_view value) {`

## Line 139

````cpp
// namespace
````

Before: `TEST_CASE("a blueprint loads paused at the session's update rate with a camera fit pending") {`

## Line 166

````cpp
// 2160 by 1200 mm in 1280 by 800 pixels, of which 120 stay free for the toolbar and the
````

Before: `CHECK(camera.pixels_per_unit == doctest::Approx((800.0 - 120) / 1200 * 0.9));`

## Line 167

````cpp
// HUD: the height decides, with a tenth as margin.
````

Before: `CHECK(camera.pixels_per_unit == doctest::Approx((800.0 - 120) / 1200 * 0.9));`

## Line 255

````cpp
// At the layout tests' sizes, landscape and portrait phones included, the box's center is the
````

Before: `for (const Vec2 viewport : {Vec2{640, 480}, Vec2{1280, 800}, Vec2{1920, 1080}, Vec2{844, 390},`

## Line 256

````cpp
// viewport's.
````

Before: `for (const Vec2 viewport : {Vec2{640, 480}, Vec2{1280, 800}, Vec2{1920, 1080}, Vec2{844, 390},`

## Line 272

````cpp
// Pan so that mover 0 sits under the middle of the button.
````

Before: `const auto box = i4sim::start_button(camera.viewport);`

## Line 314

````cpp
/// Whether two simulations stand at the same tick with every mover at the same position and
````

Before: `bool same_state(const i4sim::Simulation &a, const i4sim::Simulation &b) {`

## Line 315

````cpp
/// velocity, bit for bit.
````

Before: `bool same_state(const i4sim::Simulation &a, const i4sim::Simulation &b) {`

## Line 379

````cpp
// While running, T pauses and runs one tick in the same frame.
````

Before: `frame(controller, camera, input.tap(Key::space));`

## Line 394

````cpp
// 1/16 s is 12.5 ticks: the fraction of a tick carries over the pause too.
````

Before: `constexpr double step = 0.0625;`

## Line 423

````cpp
// 1/16 s is 12.5 ticks at 200 UPS and 3.125 at 1/4 of it, both exact.
````

Before: `constexpr double step = 0.0625;`

## Line 433

````cpp
// V from 1/8 comes back to real time.
````

Before: `frame(slowed, slowed_camera, slowed_input.tap(Key::v));`

## Line 488

````cpp
// AIDS starts off with its parts on, but ALL BODIES, so the parts show only once it is on.
````

Before: `const bool off = layer == Layer::heatmap || layer == Layer::contact_shapes || layer == Layer::aids ||`

## Line 548

````cpp
// A second at a million ticks per second is a backlog the limit cuts to 50 ticks.
````

Before: `controller.limit_ticks(50);`

## Line 628

````cpp
// 400 ticks per second
````

Before: `const Vec2 start = mover_position(controller, 0);`

## Line 636

````cpp
// A frame of 0.01 s runs four ticks, so the restart comes within a frame of the pause.
````

Before: `std::uint64_t ticks_at_settle = 0;`

## Line 645

````cpp
// The pause is 400 ticks, 100 frames; give it twice that before calling it missing.
````

Before: `for (int f = 0; f < 200 && controller.simulation().ticks() >= ticks_at_settle; ++f)`

## Line 677

````cpp
// SINGLE TICK advances the pause tick by tick; the frame after it lets the scene restart.
````

Before: `const auto ticks_before = controller.simulation().ticks();`

## Line 703

````cpp
// With the trails of every mover and a locked selection, the rest of the frame reads the
````

Before: `open_section(controller, "LAYERS");`

## Line 704

````cpp
// simulation (ViewControl::update_trails, follow_selected); the sanitizers catch a read
````

Before: `open_section(controller, "LAYERS");`

## Line 705

````cpp
// of the closed one.
````

Before: `open_section(controller, "LAYERS");`

## Line 715

````cpp
// The scene settles and, after its pause, replays on its own: that replay fails.
````

Before: `for (int f = 0; f < 20000 && controller.loaded(); ++f) {`

## Line 724

````cpp
// R fails the same way, in the frame's keys.
````

Before: `REQUIRE(controller.load(i4sim::test::showcase_blueprint("corridor-recovery")));`

## Line 736

````cpp
// Space, T and V are every lab's time keys (kinetra_lab::bindings()); none of i4sim's own
````

Before: `for (const auto action :`

## Line 737

````cpp
// actions takes them, and P no longer pauses.
````

Before: `for (const auto action :`

## Line 787

````cpp
// Producer 0 is the Kuka at (360, 120); its symbol has a radius of half a cell, 120 mm.
````

Before: `frame(controller, camera, click(input, camera, {360 + 100, 120}));`

## Line 827

````cpp
// On until several movers steer.
````

Before: `const auto moving = [&] {`

## Line 889

````cpp
// Dotio inspects with Shift+right-click, so the same gesture must not stop a mover here.
````

Before: `SyntheticInput input;`

## Line 936

````cpp
// The reported case: a click on free floor within half a mover of the wall was refused.
````

Before: `FactoryController controller(42, false, 200);`

## Line 957

````cpp
// On the Kuka producer's cell the goal stays refused, now with its reason.
````

Before: `frame(controller, camera, shift_click(input, camera, {120, 120}));`

## Line 991

````cpp
// Held keys pan; the frame they go down in pans too.
````

Before: `frame(controller, camera, input.press(Key::d), 0.05);`

## Line 1088

````cpp
// VELOCITY is a layer of its own, as in Demo and Dotio; RESULT is a part of FORCES.
````

Before: `const auto velocity = entry(controller, "VELOCITY");`

## Line 1105

````cpp
// Stand-in for layer_color: the layer's number as red, and no color for PATHS.
````

Before: `const auto menu = controller.menu([](Layer layer) -> std::optional<kinetra::Color> {`

## Line 1153

````cpp
// FORCES off
````

Before: `choose(controller, "BORDERS");`

## Line 1159

````cpp
// The velocity is no part of FORCES: it shows on with FORCES off.
````

Before: `CHECK(controller.layers().shows(Layer::velocity));`

## Line 1178

````cpp
// PATHS off with the key
````

Before: `CHECK_FALSE(layers.shows(Layer::routes));`

## Line 1220

````cpp
// HEATMAP and CONTACT SHAPES start off, so the click turned them on.
````

Before: `CHECK(layers.selected(layer) == (layer == Layer::heatmap || layer == Layer::contact_shapes));`

## Line 1237

````cpp
// A row acts on the run's time at once; the simulation follows at the frame's ticks.
````

Before: `choose(controller, "SINGLE TICK");`

## Line 1282

````cpp
// A motion change would replan every route and clear the message; the message shows that
````

Before: `controller.report_error("KEEP");`

## Line 1283

````cpp
// no change ran.
````

Before: `controller.report_error("KEEP");`

## Line 1405

````cpp
// 0.16 s are 512 steps at 3,200 per second, within the limit of 1024: the row reaches its
````

Before: `for (int i = 0; i < 4; ++i)`

## Line 1406

````cpp
// finest step with the default horizon and stops there.
````

Before: `for (int i = 0; i < 4; ++i)`

## Line 1414

````cpp
// A horizon of 513 steps at 400 per second would span 1026 at 800: the row refuses it.
````

Before: `for (int i = 0; i < 449; ++i)`

## Line 1459

````cpp
// Original has no predictive passing.
````

Before: `open_section(controller, "TRAFFIC");`

## Line 1487

````cpp
// R builds the run anew with the switches, as with the settings, and so does a scene's
````

Before: `auto camera = camera_for(controller);`

## Line 1488

````cpp
// replay; a new blueprint is a new run, with every system on.
````

Before: `auto camera = camera_for(controller);`

## Line 1529

````cpp
// Speed grows by a quarter per step until it leaves the range of a float.
````

Before: `int steps = 0;`

## Line 1566

````cpp
// Two controllers driven with the same input: one by run_frame, one by the frame order
````

Before: `FactoryController helper(42, false, 200), by_hand(42, false, 200);`

## Line 1567

````cpp
// the class comment gives.
````

Before: `FactoryController helper(42, false, 200), by_hand(42, false, 200);`

## Line 1574

````cpp
// A panel paused the simulation on the frame before: suspend(false) must resume it.
````

Before: `helper.suspend(true);`

## Line 1607

````cpp
// Run until a mover is on its way, and select it.
````

Before: `frame(controller, camera, input.tap(Key::space));`

## Line 1630

````cpp
// Only the selected mover is aided, and only it keeps a trail.
````

Before: `bool selected_aided = false;`

## Line 1658

````cpp
// Outside debug mode nothing is drawn, so nothing is recorded or kept.
````

Before: `frame(controller, camera, input, 1.0 / 60, {.debug_mode = false});`

## Line 1685

````cpp
// Panning by hand takes the camera back.
````

Before: `const auto before = camera.position;`

## Line 1691

````cpp
// So do F and FRAME SCENE.
````

Before: `controller.toggle_camera_lock();`

## Line 1698

````cpp
// Without a selection the lock waits: the camera stays where it is.
````

Before: `controller.toggle_camera_lock();`

## Line 1708

````cpp
// The controller's parts on their own: the loaded blueprint, the view and the menu, without a
````

Before: `TEST_CASE("a BlueprintSession loads, waits for its start, restarts and closes on its own") {`

## Line 1709

````cpp
// FactoryController ordering them.
````

Before: `TEST_CASE("a BlueprintSession loads, waits for its start, restarts and closes on its own") {`

## Line 1730

````cpp
// R: a floor is built anew and waits for RUN again, with its rate.
````

Before: `session.double_update_rate();`

## Line 1738

````cpp
// A message shown for a while expires; a reported error stays.
````

Before: `session.show_for_a_while("REFUSED");`

## Line 1747

````cpp
// An open panel pauses, and its close restores the run.
````

Before: `session.toggle_pause();`

## Line 1793

````cpp
// The AIDS layer decides whose aids and trails show: none outside debug mode.
````

Before: `CHECK(view.aided_movers(true) == kinetra::AidedBodies::none);`

## Line 1831

````cpp
// The simulation follows the run's time at the frame's ticks.
````

Before: `session.advance(0);`
