# Comments of labs/dotio/include/dotio/presentation/presentation.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/presentation/presentation.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 25

````cpp
/// The player's color: it moves among the enemies, so it stays kinetra::distinct_distance
````

Before: `inline constexpr kinetra::Color player_color{0.4f, 0, 1};`

## Line 26

````cpp
/// from every state color (state_color) under every color vision (palette_tests).
````

Before: `inline constexpr kinetra::Color player_color{0.4f, 0, 1};`

## Line 28

````cpp
/// The HUD's bar colors, in the order of HudLayout::bars: health, mana, bullet speed. Each bar
````

Before: `inline constexpr std::array hud_bar_colors{kinetra::Color{0.8f, 0, 0}, kinetra::Color{0, 0.3f, 1},`

## Line 29

````cpp
/// carries its label, so the colors only have to stay apart (palette_tests).
````

Before: `inline constexpr std::array hud_bar_colors{kinetra::Color{0.8f, 0, 0}, kinetra::Color{0, 0.3f, 1},`

## Line 33

````cpp
/// Simulation length of a debug arrow at its limit, three times the radius of an enemy or the
````

Before: `inline constexpr float arrow_reference = 2.4f;`

## Line 34

````cpp
/// player (20 legacy pixels, 0.8 world units): a velocity at the body's top speed and a
````

Before: `inline constexpr float arrow_reference = 2.4f;`

## Line 35

````cpp
/// force at the enemy's steering limit are this long, and half of either is half as long
````

Before: `inline constexpr float arrow_reference = 2.4f;`

## Line 36

````cpp
/// (kinetra::arrow_vector).
````

Before: `inline constexpr float arrow_reference = 2.4f;`

## Line 39

````cpp
/// Smooth, bounded wall gradient in absolute cell coordinates; stable across rebasing.
````

Before: `kinetra::Color wall_color(int absolute_row, int absolute_column);`

## Line 42

````cpp
/// Dotio's own actions, beyond the Lab's move.
````

Before: `enum class Action {`

## Line 44

````cpp
/// Shoot a bolt where the player aims: the left mouse button, or the FIRE stick while it
````

Before: `fire,`

## Line 45

````cpp
/// points.
````

Before: `fire,`

## Line 47

````cpp
/// Open or close the large map (#489): M.
````

Before: `map,`

## Line 52

````cpp
/// Dotio's bindings: the Lab's move (WASD or the arrow keys, kinetra_lab::bindings()) and fire
````

Before: `const kinetra::Bindings<Action> &bindings();`

## Line 53

````cpp
/// on the left mouse button, written out so they do not follow Kinetra's defaults.
````

Before: `const kinetra::Bindings<Action> &bindings();`

## Line 55

````cpp
/// Dotio's on-screen controls for touch: the move stick bottom left, the FIRE stick bottom
````

Before: `kinetra::ui::TouchControls<Action> touch_controls();`

## Line 56

````cpp
/// right, which fires along its direction while it points.
````

Before: `kinetra::ui::TouchControls<Action> touch_controls();`

## Line 58

````cpp
/// The commands of a frame whose actions are `actions` (read through bindings(), with the
````

Before: `Commands read_commands(const Actions &actions, const kinetra::Input &input, const kinetra::Camera2D &camera,`

## Line 59

````cpp
/// touch controls or without), over `input` for the mouse and the wheel and `camera` for the
````

Before: `Commands read_commands(const Actions &actions, const kinetra::Input &input, const kinetra::Camera2D &camera,`

## Line 60

````cpp
/// mouse's world point. The player aims at the mouse, or along the FIRE stick from `player`,
````

Before: `Commands read_commands(const Actions &actions, const kinetra::Input &input, const kinetra::Camera2D &camera,`

## Line 61

````cpp
/// the player's world position, while the stick points: at a point far along it, so the
````

Before: `Commands read_commands(const Actions &actions, const kinetra::Input &input, const kinetra::Camera2D &camera,`

## Line 62

````cpp
/// player's own movement in the frame's ticks does not turn the shot. Teleport and the
````

Before: `Commands read_commands(const Actions &actions, const kinetra::Input &input, const kinetra::Camera2D &camera,`

## Line 63

````cpp
/// wheel's zoom stay the mouse's: Debug Mode is mouse and keyboard.
````

Before: `Commands read_commands(const Actions &actions, const kinetra::Input &input, const kinetra::Camera2D &camera,`

## Line 66

````cpp
/// The commands of `input` alone: read_commands() over its actions through bindings().
````

Before: `Commands read_commands(const kinetra::Input &input, const kinetra::Camera2D &camera);`

## Line 68

````cpp
/// Moves the player, enemies, arrows and bolts to their interpolated positions for one
````

Before: `class PresentedPositions {`

## Line 69

````cpp
/// frame's drawing, and puts the simulated positions back when destroyed. The ported logic
````

Before: `class PresentedPositions {`

## Line 70

````cpp
/// draws itself from `Position`, so the positions are swapped in rather than passed down.
````

Before: `class PresentedPositions {`

## Line 71

````cpp
/// An object whose current position differs from its snapshot after the last tick (a
````

Before: `class PresentedPositions {`

## Line 72

````cpp
/// teleport, a respawn into the slot) keeps its exact position. `application` is borrowed
````

Before: `class PresentedPositions {`

## Line 73

````cpp
/// and must outlive the object.
````

Before: `class PresentedPositions {`

## Line 84

````cpp
/// How far the camera is moved for drawing, in world units: by how far the body it follows,
````

Before: `kinetra::Vec2 drawn_camera_shift(Application &application);`

## Line 85

````cpp
/// the player or the enemy it is locked on, is drawn from where it is simulated, so that body
````

Before: `kinetra::Vec2 drawn_camera_shift(Application &application);`

## Line 86

````cpp
/// does not jitter on screen; zero for the ghost camera, which moves per frame.
````

Before: `kinetra::Vec2 drawn_camera_shift(Application &application);`

## Line 88

````cpp
/// Draws the world, the HUD, `menu` with the application's debug rows while it is visible,
````

Before: `void render(kinetra::Runtime &runtime, Application &application, const kinetra::SettingsOverlay &settings,`

## Line 89

````cpp
/// the settings overlay and, last, `on_top` with the camera the world was drawn with, when
````

Before: `void render(kinetra::Runtime &runtime, Application &application, const kinetra::SettingsOverlay &settings,`

## Line 90

````cpp
/// given. `controls`, when given, are drawn over the world and the HUD, under the menu and
````

Before: `void render(kinetra::Runtime &runtime, Application &application, const kinetra::SettingsOverlay &settings,`

## Line 91

````cpp
/// the overlays, while touch shows them. Moving objects are drawn between their last two ticks
````

Before: `void render(kinetra::Runtime &runtime, Application &application, const kinetra::SettingsOverlay &settings,`

## Line 92

````cpp
/// (PresentedPositions).
````

Before: `void render(kinetra::Runtime &runtime, Application &application, const kinetra::SettingsOverlay &settings,`

## Line 98

````cpp
/// Where the minimap shows (#489): a small map of the cells around the camera in the top right
````

Before: `enum class MapPlacement { corner, large, corner_and_large };`

## Line 99

````cpp
/// corner, always; a large map of everything explored in this life, opened with M or a press on
````

Before: `enum class MapPlacement { corner, large, corner_and_large };`

## Line 100

````cpp
/// the small map; or both.
````

Before: `enum class MapPlacement { corner, large, corner_and_large };`

## Line 102

````cpp
/// Which enemies the minimap shows: none, those the camera shows, or every simulated one.
````

Before: `enum class MapEnemies { none, on_screen, simulated };`

## Line 104

````cpp
/// How the minimap shows what was seen: walls and floor in two shades over the dark unseen
````

Before: `enum class MapFog { dark, fading, maze_colors };`

## Line 105

````cpp
/// cells; the same, with the cells out of the player's view dimmed; or the walls in the maze's own
````

Before: `enum class MapFog { dark, fading, maze_colors };`

## Line 106

````cpp
/// colors (wall_color) over black floor.
````

Before: `enum class MapFog { dark, fading, maze_colors };`

## Line 108

````cpp
/// What the minimap shows and where: the user's picks from the mockups of #489.
````

Before: `struct MapStyle {`

## Line 114

````cpp
/// The minimap Dotio plays with. One line per pick, each the switch for it; the values are the
````

Before: `inline constexpr MapStyle map_style{`

## Line 115

````cpp
/// advised ones from the mockups, kept until the user picks (#489).
````

Before: `inline constexpr MapStyle map_style{`

## Line 121

````cpp
/// Where the minimap's panels go in a window of `viewport` logical pixels.
````

Before: `struct MapLayout {`

## Line 123

````cpp
/// The small map's panel and the map in it; none where the style has no small map, while the
````

Before: `std::optional<kinetra::ui::Rect> corner{};`

## Line 124

````cpp
/// large map is open, and while the inspector shows, which takes a corner of its own. At its
````

Before: `std::optional<kinetra::ui::Rect> corner{};`

## Line 125

````cpp
/// HudPlaces::map placement, else top right, below the frame-time graph while FRAME TIMES
````

Before: `std::optional<kinetra::ui::Rect> corner{};`

## Line 126

````cpp
/// shows it. Minimized, the panel is its title row and the map has no size.
````

Before: `std::optional<kinetra::ui::Rect> corner{};`

## Line 129

````cpp
/// Whether the small map is minimized (HudPlaces::map_minimized), and its button at the
````

Before: `bool minimized{};`

## Line 130

````cpp
/// right of its title row (title-row slot 0): - minimizes, + restores. Minimized, the title
````

Before: `bool minimized{};`

## Line 131

````cpp
/// row slides against the window's side edge nearest the map's center, and its name stands
````

Before: `bool minimized{};`

## Line 132

````cpp
/// on that side (`name_right`), so the bar stays in the corner the map was in.
````

Before: `bool minimized{};`

## Line 136

````cpp
/// The opacity button beside the minimize button (title-row slot 1): 100, 70, 40 percent
````

Before: `kinetra::ui::Rect opacity{};`

## Line 137

````cpp
/// (next_hud_opacity()).
````

Before: `kinetra::ui::Rect opacity{};`

## Line 139

````cpp
/// The large map's panel and the map in it, in the middle of the window, while it is open.
````

Before: `std::optional<kinetra::ui::Rect> large{};`

## Line 143

````cpp
/// The layout of the minimap for `application` in `viewport`, with its large map open or not
````

Before: `MapLayout map_layout(const Application &application, const kinetra::ui::Theme &theme, kinetra::Vec2 viewport,`

## Line 144

````cpp
/// (Application::large_map) and the inspector showing or not, at `theme`'s sizes and
````

Before: `MapLayout map_layout(const Application &application, const kinetra::ui::Theme &theme, kinetra::Vec2 viewport,`

## Line 145

````cpp
/// DebugMenu::scale(). A small map at a placement (`places`) is tied to the window
````

Before: `MapLayout map_layout(const Application &application, const kinetra::ui::Theme &theme, kinetra::Vec2 viewport,`

## Line 146

````cpp
/// (kinetra::ui::placed()) and kept inside it below the settings toolbar.
````

Before: `MapLayout map_layout(const Application &application, const kinetra::ui::Theme &theme, kinetra::Vec2 viewport,`

## Line 149

````cpp
/// What a map shows, in world units, as the UI kit's minimap takes it: the explored cells of
````

Before: `struct MapContent {`

## Line 150

````cpp
/// this life (Application::explored()) as runs of wall and floor, the enemies the style shows in
````

Before: `struct MapContent {`

## Line 151

````cpp
/// the color of their state, the player last, and the camera's view.
````

Before: `struct MapContent {`

## Line 157

````cpp
/// The kit's view over these vectors; valid while this content lives and is not changed.
````

Before: `kinetra::ui::MinimapView view() const { return {world, areas, marks, camera}; }`

## Line 160

````cpp
/// The content of the small map (`large` false): corner_columns x corner_rows cells around
````

Before: `MapContent map_content(Application &application, const kinetra::ui::Theme &theme,`

## Line 161

````cpp
/// `camera`'s center; or of the large map: every explored cell and the camera's view. `camera`
````

Before: `MapContent map_content(Application &application, const kinetra::ui::Theme &theme,`

## Line 162

````cpp
/// is the one render() draws with.
````

Before: `MapContent map_content(Application &application, const kinetra::ui::Theme &theme,`

## Line 165

````cpp
/// Cells the small map shows across and down: about two windows of 1920 x 1080.
````

Before: `inline constexpr int corner_columns = 40, corner_rows = 28;`

## Line 167

````cpp
/// What the pointer did to the minimap this frame.
````

Before: `struct MapPress {`

## Line 169

````cpp
/// A press on the small map, or anywhere while the large map is open: open or close it.
````

Before: `bool toggle{};`

## Line 171

````cpp
/// Whether the press lay on a map's panel or the large map was open, so the world does not
````

Before: `bool taken{};`

## Line 172

````cpp
/// take it as a shot.
````

Before: `bool taken{};`

## Line 174

````cpp
/// A press on the small map's - or + button, or on a minimized map's title: minimize or
````

Before: `bool minimize{};`

## Line 175

````cpp
/// restore it (HudPlaces::map_minimized). Never with `toggle`.
````

Before: `bool minimize{};`

## Line 177

````cpp
/// A press on the small map's opacity button: step HudPlaces::map's opacity
````

Before: `bool fade{};`

## Line 178

````cpp
/// (next_hud_opacity()). Never with `toggle`.
````

Before: `bool fade{};`

## Line 181

````cpp
/// The minimap's answer to `input` (the session's, before the world's) with `camera` as render()
````

Before: `MapPress press_map(Application &application, const kinetra::ui::Theme &theme, const kinetra::Input &input,`

## Line 182

````cpp
/// draws and `theme` as the runtime has it; `state` is the session's, so a press held across
````

Before: `MapPress press_map(Application &application, const kinetra::ui::Theme &theme, const kinetra::Input &input,`

## Line 183

````cpp
/// frames stays one press.
````

Before: `MapPress press_map(Application &application, const kinetra::ui::Theme &theme, const kinetra::Input &input,`

## Line 187

````cpp
/// Draws the minimap where map_layout() puts it, the large one over a dimmed world; the small
````

Before: `void draw_map(kinetra::Runtime &runtime, Application &application, bool inspecting,`

## Line 188

````cpp
/// one at its HudPlaces::map opacity (kinetra::ScopedOpacity), its title-row buttons at full
````

Before: `void draw_map(kinetra::Runtime &runtime, Application &application, bool inspecting,`

## Line 189

````cpp
/// opacity so a faded map can always be brought back.
````

Before: `void draw_map(kinetra::Runtime &runtime, Application &application, bool inspecting,`

## Line 192

````cpp
/// Where render() draws the HUD in a window of `viewport` logical pixels, with text as wide as
````

Before: `struct HudLayout {`

## Line 193

````cpp
/// `width` measures it at scale 1: the HEALTH, MANA and BULLET SPEED bars, and the statistics'
````

Before: `struct HudLayout {`

## Line 194

````cpp
/// rows while STATISTICS is on (the population row in Debug Mode only).
````

Before: `struct HudLayout {`

## Line 196

````cpp
/// The bars' scale; the statistics have their own (statistics_scale).
````

Before: `float scale{};`

## Line 199

````cpp
/// The rectangle around the three bars, which HudPlaces::bars places.
````

Before: `kinetra::ui::Rect bars_group{};`

## Line 201

````cpp
/// The rows' text, empty for a row not shown, and where each is drawn.
````

Before: `std::string rates{}, population{};`

## Line 205

````cpp
/// The rectangles around the rows' text, for explain mode.
````

Before: `kinetra::ui::Rect rates_rect{}, population_rect{};`

## Line 208

````cpp
/// The window of `viewport` logical pixels, which a moved HUD element is tied to, and the part
````

Before: `kinetra::ui::Rect hud_area(kinetra::Vec2 viewport);`

## Line 209

````cpp
/// of it the element is kept inside: all of it below the settings toolbar.
````

Before: `kinetra::ui::Rect hud_area(kinetra::Vec2 viewport);`

## Line 212

````cpp
/// The side of a HUD grip in a window of `viewport` (kinetra::ui::grip_rect()): Dotio's row
````

Before: `float hud_grip_size(kinetra::Vec2 viewport);`

## Line 213

````cpp
/// height at DebugMenu::scale().
````

Before: `float hud_grip_size(kinetra::Vec2 viewport);`

## Line 215

````cpp
/// Width of `text` in the HUD's font at scale 1, in screen pixels, without a window: Dotio's
````

Before: `float hud_text_width(std::string_view text);`

## Line 216

````cpp
/// theme (dotio::theme(), the pixel font). The `width` hud_layout() measures with where no
````

Before: `float hud_text_width(std::string_view text);`

## Line 217

````cpp
/// Runtime is at hand; render() measures as it draws.
````

Before: `float hud_text_width(std::string_view text);`

## Line 219

````cpp
/// While `controls` show (kinetra::ui::TouchControls::shown()), the bars sit in the bottom
````

Before: `HudLayout hud_layout(Application &application, kinetra::Vec2 viewport,`

## Line 220

````cpp
/// middle between the sticks, scaled down where the window leaves too little room, the
````

Before: `HudLayout hud_layout(Application &application, kinetra::Vec2 viewport,`

## Line 221

````cpp
/// statistics stand above the FIRE stick at the window's scale; centered together with their grip
````

Before: `HudLayout hud_layout(Application &application, kinetra::Vec2 viewport,`

## Line 222

````cpp
/// (hud_grip_size()), which stands left of them and never reaches a stick. Keyboard and mouse players see the
````

Before: `HudLayout hud_layout(Application &application, kinetra::Vec2 viewport,`

## Line 223

````cpp
/// bars bottom left, one grip right of the margin, so the grip stands beside them. Bars at a placement
````

Before: `HudLayout hud_layout(Application &application, kinetra::Vec2 viewport,`

## Line 224

````cpp
/// (HudPlaces::bars) sit there in both input modes, tied to the window with offsets in DebugMenu::scale()'s
````

Before: `HudLayout hud_layout(Application &application, kinetra::Vec2 viewport,`

## Line 225

````cpp
/// panel pixels and kept inside it below the settings toolbar.
````

Before: `HudLayout hud_layout(Application &application, kinetra::Vec2 viewport,`

## Line 231

````cpp
/// The card of `enemy`'s AI state (labs/dotio/docs/cards.md, "AI states").
````

Before: `std::string_view state_card(const Enemy &enemy);`

## Line 233

````cpp
/// Registers with `frame`, for explain mode, what render() draws for the same arguments with
````

Before: `void explain_screen(kinetra::ui::Frame &frame, Application &application,`

## Line 234

````cpp
/// `camera` (the camera moved by drawn_camera_shift()), in its drawing order: the walls in
````

Before: `void explain_screen(kinetra::ui::Frame &frame, Application &application,`

## Line 235

````cpp
/// view, the crates, the enemies by their state, the arrows, the bolts and the player, the
````

Before: `void explain_screen(kinetra::ui::Frame &frame, Application &application,`

## Line 236

````cpp
/// HUD, the debug menu, the inspector, the frame-time graph and the settings panel or its
````

Before: `void explain_screen(kinetra::ui::Frame &frame, Application &application,`

## Line 237

````cpp
/// toolbar, each with its card from labs/dotio/docs/cards.md. Draws nothing. The HUD
````

Before: `void explain_screen(kinetra::ui::Frame &frame, Application &application,`

## Line 238

````cpp
/// is where render() draws it beside `controls`.
````

Before: `void explain_screen(kinetra::ui::Frame &frame, Application &application,`

## Line 244

````cpp
/// State summary for DotioSession::status(): difficulty, pause, health, mana, kills, the
````

Before: `std::string status_text(Application &application);`

## Line 245

````cpp
/// debug and ghost modes and, while a system of the game tick is off, the `systems off` line
````

Before: `std::string status_text(Application &application);`

## Line 246

````cpp
/// (kinetra::systems_off_line).
````

Before: `std::string status_text(Application &application);`

## Line 248

````cpp
// namespace dotio
````
