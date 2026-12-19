# Comments of tools/capture/src/scenes/ui_clips.cpp

Raw material, not published: the comments removed from `tools/capture/src/scenes/ui_clips.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 31

````cpp
/// Cards of the launcher's list: DEMO, DOTIO, I4SIM and EVO.
````

Before: `constexpr std::size_t launcher_cards = 4;`

## Line 33

````cpp
/// Help lines of Demo's SIM CONTROLS and DEBUG CONTROLS sections, the latter with the two
````

Before: `constexpr std::size_t demo_sim_lines = 4, demo_debug_lines = 3;`

## Line 34

````cpp
/// lines every application shares; they place the rows of an open settings panel.
````

Before: `constexpr std::size_t demo_sim_lines = 4, demo_debug_lines = 3;`

## Line 36

````cpp
/// Tour frames per clip frame: the tour plays at 60 frames per second, the clips at 15.
````

Before: `constexpr int keep_every = tour_frames_per_second / Stage::clip_fps;`

## Line 39

````cpp
/// Where a clip's pointer rests when nothing is clicked, as a fraction of the window: low on
````

Before: `constexpr float rest_x = .8f, rest_y = .78f;`

## Line 40

````cpp
/// the right, away from the menus and the inspector.
````

Before: `constexpr float rest_x = .8f, rest_y = .78f;`

## Line 42

````cpp
/// Distance from the inspector's top-right corner to the middle of its X button, in logical
````

Before: `constexpr float inspector_close_inset = 12;`

## Line 43

````cpp
/// pixels: the button's margin and half its side (Kinetra's inspector_view.cpp).
````

Before: `constexpr float inspector_close_inset = 12;`

## Line 45

````cpp
/// The layers the layers clip toggles and toggles back, in the menu's order: VELOCITY and PATHS
````

Before: `constexpr std::string_view demo_layers[]{"VELOCITY", "FORCES", "PATHS", "COLLISION SHAPES", "ACTIVE AGENTS"};`

## Line 46

````cpp
/// start on, the others off. HOME RANGE, which starts off too, comes after them.
````

Before: `constexpr std::string_view demo_layers[]{"VELOCITY", "FORCES", "PATHS", "COLLISION SHAPES", "ACTIVE AGENTS"};`

## Line 49

````cpp
/// A point at a fraction of the window.
````

Before: `Vec2 at(const Tour &tour, float x, float y) {`

## Line 54

````cpp
/// Plays `script` in a Tour on the stage's window and records it as the stage's clip, from
````

Before: `void record_ui_clip(Stage &stage, const std::function<void(Tour &, ClipRecorder &)> &script) {`

## Line 55

````cpp
/// the moment the script calls ClipRecorder::start().
````

Before: `void record_ui_clip(Stage &stage, const std::function<void(Tour &, ClipRecorder &)> &script) {`

## Line 65

````cpp
/// Goes through the launcher to Demo's `scenario`, as a person would: DEMO, then the scene's card
````

Before: `void start_demo(Tour &tour, demo::Scenario scenario) {`

## Line 66

````cpp
/// on its page. Throws std::runtime_error when a menu page, another application
````

Before: `void start_demo(Tour &tour, demo::Scenario scenario) {`

## Line 67

````cpp
/// or another scenario runs instead.
````

Before: `void start_demo(Tour &tour, demo::Scenario scenario) {`

## Line 81

````cpp
/// Throws std::runtime_error with `what` unless Demo has an agent selected (`selected`) or
````

Before: `void require_selection(Tour &tour, bool selected, std::string_view what) {`

## Line 82

````cpp
/// none: a click that missed would otherwise leave a GIF that shows something else.
````

Before: `void require_selection(Tour &tour, bool selected, std::string_view what) {`

## Line 88

````cpp
/// Moves the pointer to where it rests between actions.
````

Before: `void rest(Tour &tour) {`

## Line 93

````cpp
/// Screen position of the X button of Demo's inspector while it shows the selected agent,
````

Before: `Vec2 inspector_close_button(Tour &tour, bool frame_times) {`

## Line 94

````cpp
/// with the debug menu hidden and the frame-time graph shown or not.
````

Before: `Vec2 inspector_close_button(Tour &tour, bool frame_times) {`

## Line 105

````cpp
/// Clicks every row of `labels` in turn.
````

Before: `void click_rows(Tour &tour, std::initializer_list<std::string_view> labels) {`

## Line 112

````cpp
// namespace
````

Before: `void ui_launcher(Stage &stage) {`

## Line 118

````cpp
// Hover preselects an entry without starting it.
````

Before: `const auto menu = tour.menu_layout(launcher_cards);`

## Line 119

````cpp
// Hover shows a card's overlay without starting it.
````

Before: `const auto menu = tour.menu_layout(launcher_cards);`

## Line 127

````cpp
// Demo's page opens on Terrain's card, the last: `<` to the first page, then the pointer
````

Before: `const auto demo_cards = demo::scenario_labels().size();`

## Line 128

````cpp
// over its first scenes.
````

Before: `const auto demo_cards = demo::scenario_labels().size();`

## Line 138

````cpp
// From the window's top edge, past the overlay of the card hovered before.
````

Before: `const auto point = scenes.card(card % page_size).center();`

## Line 149

````cpp
// SCENARIOS in the settings panel returns to Demo's page, DOORWAY selected; the page's
````

Before: `tour.open_settings(demo_sim_lines, demo_debug_lines);`

## Line 150

````cpp
// LAUNCHER returns to the list.
````

Before: `tour.open_settings(demo_sim_lines, demo_debug_lines);`

## Line 242

````cpp
// Agents that wander by planned routes, so PATHS has routes to draw. The player stays
````

Before: `click_rows(tour, {"AGENTS", "WANDER", "ROUTE", "LAYERS"});`

## Line 243

````cpp
// where it is, so the camera does not move and the GIF stores little per frame.
````

Before: `click_rows(tour, {"AGENTS", "WANDER", "ROUTE", "LAYERS"});`

## Line 259

````cpp
// Zooming out shows the streamed terrain around the player; the GIF's loop zooms back.
````

Before: `rest(tour);`

## Line 265

````cpp
// namespace capture
````
