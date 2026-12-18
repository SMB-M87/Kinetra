# Comments of labs/demo/src/presentation/session.cpp

Raw material, not published: the comments removed from `labs/demo/src/presentation/session.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 30

````cpp
/// The SIM CONTROLS lines of Demo's settings panel: its own keys. The shared time keys are
````

Before: `std::vector<std::string> sim_controls() {`

## Line 31

````cpp
/// debug controls (kinetra_lab::settings_rows()).
````

Before: `std::vector<std::string> sim_controls() {`

## Line 38

````cpp
/// The graphical Demo session: it orders a frame and owns the panels. What the debug menu
````

Before: `class DemoSession final : public Session {`

## Line 39

````cpp
/// has chosen and decides is the DebugChoices'; its rows are debug_menu()'s; the simulation is
````

Before: `class DemoSession final : public Session {`

## Line 40

````cpp
/// drawn by the renderer.
````

Before: `class DemoSession final : public Session {`

## Line 43

````cpp
// The debug menu's rows borrow it and the application.
````

Before: `demo::DebugChoices choices_;`

## Line 48

````cpp
/// The run's accessibility settings, which the CALM MODE row borrows.
````

Before: `std::shared_ptr<kinetra::Accessibility> accessibility_;`

## Line 50

````cpp
/// MY DATA's rows of the run (kinetra_lab::data_rows_of()), which the settings panel copies.
````

Before: `std::vector<kinetra::ActionRow> my_data_;`

## Line 52

````cpp
// The run's sound settings, which the SOUND row borrows, and the clicks queued for render().
````

Before: `kinetra_lab::SoundCues sound_;`

## Line 54

````cpp
// Declared after the flags it borrows.
````

Before: `kinetra::SettingsOverlay settings_{`

## Line 65

````cpp
// Explain mode and the `?` button (labs/demo/docs/cards.md).
````

Before: `kinetra_lab::Guide guide_;`

## Line 67

````cpp
// advance() has no runtime, so explain_screen() is told by this stand-in that the graph shows.
````

Before: `kinetra::FrameTimes frame_time_stand_in_;`

## Line 69

````cpp
// The on-screen controls, and the actions of the frame before, which they and the pan
````

Before: `kinetra::ui::TouchControls<demo::Action> controls_{demo::touch_controls()};`

## Line 70

````cpp
// read the next frame from.
````

Before: `kinetra::ui::TouchControls<demo::Action> controls_{demo::touch_controls()};`

## Line 73

````cpp
/// The ticks the session has run, for the log's time.
````

Before: `std::uint64_t ticks_{};`

## Line 79

````cpp
/// The selected agent's inspector, with the check LOCKED.
````

Before: `std::optional<kinetra::InspectorSnapshot> inspection() const {`

## Line 87

````cpp
/// What render() draws over the world, for this frame's rows and inspection.
````

Before: `FrameOverlays overlays(std::span<const kinetra::DebugEntry> entries,`

## Line 103

````cpp
/// The frame of the UI kit over `input`: what this frame shows, registered for explain mode,
````

Before: `void ui_frame(const kinetra::Input &input, const kinetra::Camera2D &camera, double elapsed,`

## Line 104

````cpp
/// then the guide. Draws with `runtime`, or nothing without one.
````

Before: `void ui_frame(const kinetra::Input &input, const kinetra::Camera2D &camera, double elapsed,`

## Line 116

````cpp
/// A session of the application that `make` builds: a built-in scene's or a scene file's.
````

Before: `template <class Make>`

## Line 126

````cpp
// The `?` button takes the press where it lies.
````

Before: `const kinetra::Input input = guide_.world_input(pointer, settings_.visible());`

## Line 129

````cpp
// A wheel over the open settings panel zooms nothing.
````

Before: `fps_.count();`

## Line 133

````cpp
// The panels come first: an open settings panel takes the whole frame, and the debug
````

Before: `const bool modal = settings_.update(input, camera);`

## Line 134

````cpp
// menu takes the pointer while it is over the menu.
````

Before: `const bool modal = settings_.update(input, camera);`

## Line 147

````cpp
// While a number is typed into the menu, the keys are the menu's. Behind the settings
````

Before: `kinetra::Input idle;`

## Line 148

````cpp
// panel the world gets nothing but the pointer where it is: an empty frame's pointer at
````

Before: `kinetra::Input idle;`

## Line 149

````cpp
// the origin would read as a mouse move and hide the touch controls after the panel.
````

Before: `kinetra::Input idle;`

## Line 157

````cpp
// Space, T and V hold the run's time in debug mode; then the panel's pause, which keeps
````

Before: `auto &time = application_.time();`

## Line 158

````cpp
// the scene still while the panel is open.
````

Before: `auto &time = application_.time();`

## Line 177

````cpp
// The camera render() draws with, so a card rests on what the pointer is over there.
````

Before: `kinetra::Camera2D drawn = camera;`

## Line 196

````cpp
/// The settings panel's SCENARIOS, which asks for the launcher's page of scenarios, and
````

Before: `kinetra::SessionRequest request() const override { return settings_.request(); }`

## Line 197

````cpp
/// EXIT.
````

Before: `kinetra::SessionRequest request() const override { return settings_.request(); }`

## Line 212

````cpp
// namespace
````

Before: `std::unique_ptr<Session> create_session(int count, std::uint32_t seed, Scenario scenario,`

## Line 224

````cpp
// namespace demo
````
