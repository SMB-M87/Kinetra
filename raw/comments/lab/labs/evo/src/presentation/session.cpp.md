# Comments of labs/evo/src/presentation/session.cpp

Raw material, not published: the comments removed from `labs/evo/src/presentation/session.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 34

````cpp
/// Whether the rift stood open at the last frame, for log_rift(); none before the first.
````

Before: `std::optional<bool> rift_open_;`

## Line 37

````cpp
// Declared after the application whose flags and time it borrows.
````

Before: `std::shared_ptr<kinetra::Accessibility> accessibility_;`

## Line 38

````cpp
/// The run's accessibility settings, which the CALM MODE row borrows.
````

Before: `std::shared_ptr<kinetra::Accessibility> accessibility_;`

## Line 40

````cpp
/// MY DATA's rows of the run (kinetra_lab::data_rows_of()), which the settings panel copies.
````

Before: `std::vector<kinetra::ActionRow> my_data_;`

## Line 42

````cpp
/// The run's sound settings, which the SOUND row borrows, and the clicks queued for render().
````

Before: `kinetra_lab::SoundCues sound_;`

## Line 49

````cpp
// Explain mode and the `?` button (labs/evo/docs/cards.md).
````

Before: `kinetra_lab::Guide guide_;`

## Line 51

````cpp
/// The creatures and camps the last frame registered, for their cards' live values.
````

Before: `std::vector<LiveObject> live_;`

## Line 53

````cpp
/// The runtime's theme as of the last render(), which lays out the overlays' legend for a
````

Before: `ui::Theme theme_{evo::theme()};`

## Line 54

````cpp
/// press between two frames.
````

Before: `ui::Theme theme_{evo::theme()};`

## Line 56

````cpp
// The on-screen controls, and the actions of the frame before, which they and the pan
````

Before: `kinetra::ui::TouchControls<PlayAction> controls_{touch_controls()};`

## Line 57

````cpp
// read the next frame from.
````

Before: `kinetra::ui::TouchControls<PlayAction> controls_{touch_controls()};`

## Line 59

````cpp
/// The map's widget state from frame to frame: which widget holds a drag (press_map()).
````

Before: `kinetra::ui::FrameState map_state_;`

## Line 62

````cpp
/// One finger held still on the meadow places the picked tool there (#1053).
````

Before: `kinetra::LongPress long_press_;`

## Line 64

````cpp
/// The touches (kinetra::Press::touch, their Finger::went_down) that placed, by a long press
````

Before: `std::vector<std::uint64_t> placing_touches_;`

## Line 65

````cpp
/// or by landing beside a held tool button, each from that frame through the frame its finger
````

Before: `std::vector<std::uint64_t> placing_touches_;`

## Line 66

````cpp
/// lifts: the world reads those fingers no more, so they neither drag the camera, nor press
````

Before: `std::vector<std::uint64_t> placing_touches_;`

## Line 67

````cpp
/// long again, nor tap when they lift. One per finger, as two fingers may place in turn.
````

Before: `std::vector<std::uint64_t> placing_touches_;`

## Line 70

````cpp
/// Whether the screen point `at` lies on the meadow, where a long press places: below the
````

Before: `bool on_meadow(kinetra::Vec2 at, const kinetra::Camera2D &camera) {`

## Line 71

````cpp
/// top bar (SETTINGS, `?`, the HAND toolbar), off the map, the overlays' legend, the tools'
````

Before: `bool on_meadow(kinetra::Vec2 at, const kinetra::Camera2D &camera) {`

## Line 72

````cpp
/// names beside their touch buttons, the brain panel and the debug menu while they show.
````

Before: `bool on_meadow(kinetra::Vec2 at, const kinetra::Camera2D &camera) {`

## Line 82

````cpp
/// Whether the screen point `at` lies on the debug menu's panel while it shows.
````

Before: `bool on_debug_menu(kinetra::Vec2 at, kinetra::Vec2 viewport) {`

## Line 93

````cpp
/// The frame of the UI kit over `input`, with `camera` as render() draws: what this frame
````

Before: `void ui_frame(const kinetra::Input &input, const kinetra::Camera2D &camera, double elapsed,`

## Line 94

````cpp
/// shows, registered for explain mode, then the guide. Draws with `runtime`, or nothing
````

Before: `void ui_frame(const kinetra::Input &input, const kinetra::Camera2D &camera, double elapsed,`

## Line 95

````cpp
/// without one.
````

Before: `void ui_frame(const kinetra::Input &input, const kinetra::Camera2D &camera, double elapsed,`

## Line 133

````cpp
/// Whether the screen point `at` lies on the overlays' legend while it shows.
````

Before: `bool on_legend(kinetra::Vec2 at, const kinetra::Camera2D &camera) const {`

## Line 139

````cpp
/// The commands of this frame's `actions` (read through bindings(), with the touch
````

Before: `Commands play_input(const PlayActions &actions, const kinetra::Input &input,`

## Line 140

````cpp
/// controls); `input` is the frame's own, for the overlays' legend, the map and the fingers.
````

Before: `Commands play_input(const PlayActions &actions, const kinetra::Input &input,`

## Line 157

````cpp
// The pointer: the mouse, or a finger's tap. A press on the overlays' legend is the
````

Before: `const auto at = actions.point.position;`

## Line 158

````cpp
// legend's (press_overlay_legend()) and reaches nothing behind it.
````

Before: `const auto at = actions.point.position;`

## Line 163

````cpp
// The brain panel takes the pointer only while it shows: not while the session follows a
````

Before: `const bool over_brain = application_.chosen() && panel.bounds.overlaps(pointer);`

## Line 164

````cpp
// line by itself (Application::chosen()).
````

Before: `const bool over_brain = application_.chosen() && panel.bounds.overlaps(pointer);`

## Line 171

````cpp
// A finger dragging the meadow moves the camera with it (#1053); a finger on an
````

Before: `const auto drags_meadow = [&](const kinetra::Finger &finger) {`

## Line 172

````cpp
// on-screen control never drags, and two fingers pinch. A drag that starts on the map,
````

Before: `const auto drags_meadow = [&](const kinetra::Finger &finger) {`

## Line 173

````cpp
// the top bar, the legend or the brain panel is theirs, not the meadow's.
````

Before: `const auto drags_meadow = [&](const kinetra::Finger &finger) {`

## Line 179

````cpp
// One finger held still on the meadow drops the picked tool there, as a right click
````

Before: `if (long_pressed && on_meadow(long_pressed->at, camera)) {`

## Line 180

````cpp
// (#1053): a tap selects, a drag pans, a hold places.
````

Before: `if (long_pressed && on_meadow(long_pressed->at, camera)) {`

## Line 195

````cpp
// While a finger holds a tool button, another finger that lands on the meadow drops
````

Before: `std::optional<HandTool> held;`

## Line 196

````cpp
// that tool there, as a right click. Not a tap: Kinetra's gestures read no tap while
````

Before: `std::optional<HandTool> held;`

## Line 197

````cpp
// a second finger touches.
````

Before: `std::optional<HandTool> held;`

## Line 208

````cpp
// The last tool held wins, as FIRE won over FOOD when both were held.
````

Before: `for (std::size_t index = 0; index < hand_tools.size(); ++index)`

## Line 214

````cpp
// One finger, one placement: the landing finger is read no more, so its rest
````

Before: `placing_touches_.push_back(landing_touch);`

## Line 215

````cpp
// presses no long press that would place again.
````

Before: `placing_touches_.push_back(landing_touch);`

## Line 254

````cpp
/// Writes `evo.world` `rift opened` to the attached log when the world's rift opens, as the
````

Before: `void log_rift() {`

## Line 255

````cpp
/// meadow without a window does, at the world's tick; again after a RESTART whose world opens
````

Before: `void log_rift() {`

## Line 256

````cpp
/// it anew. Not for a stored world whose rift stood open when the session started.
````

Before: `void log_rift() {`

## Line 269

````cpp
// The `?` button takes the press where it lies.
````

Before: `const kinetra::Input world = guide_.world_input(pointer, settings_.visible());`

## Line 272

````cpp
// A touch that placed is dropped once no finger carries it any more.
````

Before: `std::erase_if(placing_touches_, [&](std::uint64_t touch) {`

## Line 289

````cpp
// A settings modal takes the frame, and the debug menu takes its own pointer input.
````

Before: `modal = settings_.update(input, camera);`

## Line 295

````cpp
// Against the world's input before the placing fingers left it: the lift of a hold
````

Before: `sound_.click_if(kinetra_lab::pointer_pressed(pointer) &&`

## Line 296

````cpp
// that placed is a press on the world, which plays nothing.
````

Before: `sound_.click_if(kinetra_lab::pointer_pressed(pointer) &&`

## Line 299

````cpp
// While a name is typed or a number into the menu, the keys are theirs. Behind the
````

Before: `kinetra::Input idle;`

## Line 300

````cpp
// settings panel the world gets nothing but the pointer where it is: an empty frame's
````

Before: `kinetra::Input idle;`

## Line 301

````cpp
// pointer at the origin would read as a mouse move and hide the touch controls.
````

Before: `kinetra::Input idle;`

## Line 308

````cpp
// A free finger at rest (beside a held control too) presses long after 0.4 s.
````

Before: `const auto long_pressed = long_press_.update(actions_.press, elapsed);`

## Line 313

````cpp
// Space, T and V hold the run's time in debug mode; then the world waits
````

Before: `auto &time = application_.time();`

## Line 314

````cpp
// behind the settings panel and while a name is typed.
````

Before: `auto &time = application_.time();`

## Line 339

````cpp
// The ring shows only where the hold will place: on the meadow, outside explain mode.
````

Before: `if (const auto &pressing = long_press_.pressing();`

## Line 361

````cpp
// namespace
````

Before: `std::unique_ptr<Session> create_session(std::uint32_t seed, std::vector<Founder> founders,`

## Line 375

````cpp
// namespace evo
````
