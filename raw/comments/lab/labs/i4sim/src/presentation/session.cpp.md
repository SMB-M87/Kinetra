# Comments of labs/i4sim/src/presentation/session.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/presentation/session.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 42

````cpp
/// The settings panel's rows, with their i4sim cards. SIM CONTROLS lists i4sim's own keys;
````

Before: `std::vector<SettingsRow> settings_panel_rows(bool &statistics, bool &debug, bool &frame_times,`

## Line 43

````cpp
/// the time keys every lab shares are debug controls (kinetra_lab::settings_rows()).
````

Before: `std::vector<SettingsRow> settings_panel_rows(bool &statistics, bool &debug, bool &frame_times,`

## Line 58

````cpp
/// What the settings panel's widgets explain (labs/i4sim/docs/cards.md, "The settings panel").
````

Before: `const SettingsCards settings_cards =`

## Line 67

````cpp
/// The graphical i4sim session: it orders a frame and owns the panels. What a frame decides
````

Before: `class FactorySession final : public kinetra_lab::Session {`

## Line 68

````cpp
/// is the controller's; what it shows is drawn by the blueprint screen, the world view and
````

Before: `class FactorySession final : public kinetra_lab::Session {`

## Line 69

````cpp
/// the HUD.
````

Before: `class FactorySession final : public kinetra_lab::Session {`

## Line 89

````cpp
// Start accepting blueprint-screen input on the frame after a deferred close.
````

Before: `if (on_blueprint_screen) {`

## Line 96

````cpp
// The `?` button takes the press where it lies.
````

Before: `const Input input = guide_.world_input(pointer, settings_.visible());`

## Line 100

````cpp
// A restart that failed to replay its scene closed the blueprint.
````

Before: `if (!controller_.loaded())`

## Line 120

````cpp
// Outside debug mode the layers keep their selection but are not drawn.
````

Before: `draw_world(runtime, simulation, debug_ ? controller_.layers() : ViewLayers::none(),`

## Line 125

````cpp
// Below the panels, which cover it while they are open.
````

Before: `if (controller_.awaiting_start())`

## Line 128

````cpp
// Over the world and the HUD, under the menu and the panels.
````

Before: `controls_.draw(runtime, runtime.theme());`

## Line 148

````cpp
/// Writes the events of this frame's ticks to the attached log (`i4sim.events`), as a run
````

Before: `void log_events() {`

## Line 149

````cpp
/// without a window does, when the log takes them; each carries its own tick. The events are
````

Before: `void log_events() {`

## Line 150

````cpp
/// recorded only while it does: recording only observes. The events written are dropped, so
````

Before: `void log_events() {`

## Line 151

````cpp
/// a long run keeps none in memory.
````

Before: `void log_events() {`

## Line 158

````cpp
// Each at its own tick, as the run without a window writes them tick by tick.
````

Before: `const auto frame = log->time().frame;`

## Line 169

````cpp
/// One frame of the panels and the factory over `input`, which the guide already filtered.
````

Before: `void advance_factory(double elapsed, const Input &input, Camera2D &camera) {`

## Line 175

````cpp
// The panels come first: an open settings panel takes the whole frame, and the
````

Before: `const bool modal = settings_.update(input, camera);`

## Line 176

````cpp
// debug menu takes the pointer while it is over the menu.
````

Before: `const bool modal = settings_.update(input, camera);`

## Line 180

````cpp
// BLUEPRINTS: i4sim's configuration page is its own blueprint screen, so the
````

Before: `controller_.close_later();`

## Line 181

````cpp
// session serves the request instead of its host. The overlay outlives the
````

Before: `controller_.close_later();`

## Line 182

````cpp
// blueprint, so the request is cleared for the next one.
````

Before: `controller_.close_later();`

## Line 190

````cpp
// While a number is typed into the menu, the keys are the menu's. Behind the settings
````

Before: `if (modal) {`

## Line 191

````cpp
// panel the factory gets nothing but the pointer where it is: an empty frame's pointer
````

Before: `if (modal) {`

## Line 192

````cpp
// at the origin would read as a mouse move and hide the touch controls.
````

Before: `if (modal) {`

## Line 214

````cpp
// The debug menu and the inspector stay mouse and keyboard, but a finger that lands on
````

Before: `const ui::Rect menu_rect{menu_.origin(camera.viewport),`

## Line 215

````cpp
// one while it shows is the panel's. Their own capture (`captured`, `examination`) reads
````

Before: `const ui::Rect menu_rect{menu_.origin(camera.viewport),`

## Line 216

````cpp
// the pointer through Kinetra's actions, a tap's position included, so the tap does not
````

Before: `const ui::Rect menu_rect{menu_.origin(camera.viewport),`

## Line 217

````cpp
// reach the floor; here the finger is also kept from a touch control drawn below the
````

Before: `const ui::Rect menu_rect{menu_.origin(camera.viewport),`

## Line 218

````cpp
// panel. A finger beside them plays as everywhere else.
````

Before: `const ui::Rect menu_rect{menu_.origin(camera.viewport),`

## Line 230

````cpp
// Space, T and V hold the run's time in debug mode; the ticks of handle_input() follow it.
````

Before: `kinetra_lab::read_time_keys(played, controller_.time(), debug_);`

## Line 232

````cpp
// Lit only where a click would reach it: not under the debug menu or the inspector.
````

Before: `start_lit_ = !captured && !examination.captured &&`

## Line 239

````cpp
// A restart that failed to replay its scene closed the blueprint: no ticks to count.
````

Before: `if (!controller_.loaded())`

## Line 242

````cpp
// A restart (R, or a repeating scene) starts the count again.
````

Before: `const auto last_tick = controller_.simulation().ticks();`

## Line 256

````cpp
// Only the blueprint screen asks for the menu: the settings panel's first button is
````

Before: `if (leave_)`

## Line 257

````cpp
// BLUEPRINTS, whose request the session serves itself in advance().
````

Before: `if (leave_)`

## Line 266

````cpp
// The menu belongs to a loaded blueprint; the blueprint screen has none.
````

Before: `return controller_.loaded() ? kinetra::debug_row_labels(controller_.menu())`

## Line 289

````cpp
/// The selected mover's inspector, with the check LOCKED; none while the settings panel is open.
````

Before: `std::optional<InspectorSnapshot> inspection() const {`

## Line 299

````cpp
/// The frame of the UI kit over `input`: what this frame shows, registered for explain
````

Before: `void ui_frame(const Input &input, const Camera2D &camera, double elapsed, Runtime *runtime) {`

## Line 300

````cpp
/// mode, then the guide. Draws with `runtime`, or nothing without one.
````

Before: `void ui_frame(const Input &input, const Camera2D &camera, double elapsed, Runtime *runtime) {`

## Line 307

````cpp
/// Registers what render() draws over a loaded blueprint, in its order.
````

Before: `void explain_screen(ui::Frame &frame, std::span<const DebugEntry> entries, Vec2 viewport) const {`

## Line 315

````cpp
// Where draw_inspector() puts the inspector and the frame-time graph.
````

Before: `const float scale = kinetra::inspector_graph_scale(menu_, viewport);`

## Line 338

````cpp
/// Registers the blueprint screen's rows and footer buttons. Kinetra's LaunchMenu draws a
````

Before: `void explain_blueprint_screen(const Input &input, Vec2 viewport) {`

## Line 339

````cpp
/// whole frame of its own, so the guide neither draws nor acts here; the registry still
````

Before: `void explain_blueprint_screen(const Input &input, Vec2 viewport) {`

## Line 340

````cpp
/// tells which card each element has.
````

Before: `void explain_blueprint_screen(const Input &input, Vec2 viewport) {`

## Line 381

````cpp
/// Requests from the blueprint screen: back to the launcher, and end the program.
````

Before: `bool leave_{}, exit_{};`

## Line 386

````cpp
/// The ticks a frame may run, and the ticks per second the clock reached.
````

Before: `kinetra::TickBudget budget_;`

## Line 389

````cpp
// The on-screen controls, and the actions of the frame before, which they and the device
````

Before: `kinetra::ui::TouchControls<FactoryAction> controls_{touch_controls()};`

## Line 390

````cpp
// read the next frame from.
````

Before: `kinetra::ui::TouchControls<FactoryAction> controls_{touch_controls()};`

## Line 393

````cpp
/// Whether the pointer was over the RUN button in the last advance(), which lights it.
````

Before: `bool start_lit_{};`

## Line 395

````cpp
/// The run's accessibility settings, which the CALM MODE row borrows.
````

Before: `std::shared_ptr<kinetra::Accessibility> accessibility_;`

## Line 397

````cpp
/// MY DATA's rows of the run (kinetra_lab::data_rows_of()), which the settings panel copies.
````

Before: `std::vector<kinetra::ActionRow> my_data_;`

## Line 399

````cpp
/// The run's sound settings, which the SOUND row borrows, and the clicks queued for render().
````

Before: `kinetra_lab::SoundCues sound_;`

## Line 401

````cpp
// Declared after the flags it borrows.
````

Before: `SettingsOverlay settings_{`

## Line 406

````cpp
// Explain mode and the `?` button (labs/i4sim/docs/cards.md).
````

Before: `kinetra_lab::Guide guide_;`

## Line 408

````cpp
// The blueprint screen's registry, and the frame state and theme its frame borrows.
````

Before: `ui::Theme theme_{i4sim::theme()};`

## Line 412

````cpp
// Whether the guide's registry is the newer one, so explained() is the last frame's screen
````

Before: `bool guide_registered_{};`

## Line 413

````cpp
// also on the frame a blueprint loads or closes.
````

Before: `bool guide_registered_{};`

## Line 416

````cpp
// namespace
````

Before: `std::unique_ptr<kinetra_lab::Session> create_session(std::uint32_t seed,`

## Line 425

````cpp
// namespace i4sim
````
