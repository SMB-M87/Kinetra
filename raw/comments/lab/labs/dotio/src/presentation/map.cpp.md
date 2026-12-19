# Comments of labs/dotio/src/presentation/map.cpp

Raw material, not published: the comments removed from `labs/dotio/src/presentation/map.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Dotio's minimap (#489): where its panels sit, what they show and what a press on them does.
````

Before: `#include "dotio/presentation/presentation.h"`

## Line 2

````cpp
// The map itself is the UI kit's minimap (kinetra/runtime/ui/minimap.h), which Evo's open world
````

Before: `#include "dotio/presentation/presentation.h"`

## Line 3

````cpp
// also uses (#631); the cells come from Application::explored().
````

Before: `#include "dotio/presentation/presentation.h"`

## Line 32

````cpp
/// The small map's title: with the key that opens the large map, where the style has one.
````

Before: `std::string_view corner_title(const MapStyle &style) {`

## Line 36

````cpp
/// The label of the small map's button: - minimizes, + restores.
````

Before: `std::string_view minimize_label(const MapLayout &layout) {`

## Line 40

````cpp
/// The glyph of an opacity button (next_hud_opacity()).
````

Before: `constexpr std::string_view opacity_glyph = "%";`

## Line 42

````cpp
/// The small map's size in panel pixels, at DebugMenu::scale(): the aspect of corner_columns to
````

Before: `constexpr float corner_width = 200, corner_height = 140;`

## Line 43

````cpp
/// corner_rows.
````

Before: `constexpr float corner_width = 200, corner_height = 140;`

## Line 45

````cpp
/// The most of the window the small map's map takes on each axis, in a small window.
````

Before: `constexpr Vec2 corner_window_share{0.4f, 0.35f};`

## Line 47

````cpp
/// The large map's share of the window on each axis.
````

Before: `constexpr float large_share = 0.8f;`

## Line 49

````cpp
/// The world's darkening behind the large map.
````

Before: `constexpr kinetra::Color large_backdrop{0, 0, 0, 0.6f};`

## Line 51

````cpp
/// The radius of an enemy's and of the player's dot, in panel pixels.
````

Before: `constexpr float enemy_dot = 2.5f, player_dot = 3.5f;`

## Line 53

````cpp
/// World units per cell: Grid::cell_size legacy pixels (to_world).
````

Before: `constexpr float cell_units = Grid::cell_size / 25;`

## Line 56

````cpp
/// The world box of absolute cells `first_column` to `first_column + columns - 1` of `row`.
````

Before: `Aabb cell_box(const Simulation &world, int row, int first_column, int columns) {`

## Line 66

````cpp
/// The absolute cell that holds world point `point`.
````

Before: `math::GridEntry absolute_cell(const Simulation &world, Vec2 point) {`

## Line 74

````cpp
/// The absolute cells that world box `box` touches.
````

Before: `ExploredMap::CellRange cells_of(const Simulation &world, Aabb box) {`

## Line 76

````cpp
// Y is up in the world and down in the cells: the box's top is the range's first row.
````

Before: `const auto first = absolute_cell(world, {box.min.x, box.max.y}),`

## Line 82

````cpp
/// What the camera shows, in world units.
````

Before: `Aabb camera_view(const kinetra::Camera2D &camera) {`

## Line 92

````cpp
/// The shades of the fog: walls and floor seen, and seen but out of the player's view.
````

Before: `struct Shades {`

## Line 100

````cpp
/// Adds the explored runs of `range` to `content` in `style`'s fog.
````

Before: `void add_cells(MapContent &content, Application &application, const ui::Theme &theme, Vec2 viewport,`

## Line 105

````cpp
// The player's normal view, in absolute cells, for the fading fog.
````

Before: `const auto player = absolute_cell(world, to_world(application.simulation().get_player().body.position));`

## Line 126

````cpp
// A run that crosses the view's edge is drawn in up to three parts.
````

Before: `const int in_first = std::clamp(view.first_column, run.first_column, end),`

## Line 135

````cpp
// namespace
````

Before: `MapLayout map_layout(const Application &application, const ui::Theme &theme, Vec2 viewport, bool inspecting,`

## Line 151

````cpp
// At most corner_window_share of a small window on each axis, its aspect kept.
````

Before: `const float fit = std::min({1.f, viewport.x * corner_window_share.x / (corner_width * scale),`

## Line 156

````cpp
// Minimized, the panel keeps its width and only its title row.
````

Before: `const Vec2 size = layout.minimized ? Vec2{map.x + 2 * padding, title}`

## Line 159

````cpp
// The full panel decides the side a minimized map slides to, so it folds into its corner.
````

Before: `const Vec2 full = map + Vec2{2 * padding, title + 2 * padding};`

## Line 165

````cpp
// Below the toolbar, which reaches far right in a narrow window, and below the
````

Before: `const float top = application.frame_times`

## Line 166

````cpp
// frame-time graph, which takes the top right corner while it shows (draw_inspector()).
````

Before: `const float top = application.frame_times`

## Line 175

````cpp
// Against the nearest side edge, at the map's top, or at its bottom for a map in the
````

Before: `const float x =`

## Line 176

````cpp
// window's lower half, so the bar stays in the corner the map was in.
````

Before: `const float x =`

## Line 232

````cpp
// Any press closes the large map, wherever it lies.
````

Before: `press.toggle = actions.point.started;`

## Line 244

````cpp
// The buttons take their press first: they never open the large map.
````

Before: `const bool on_button = ui::button(frame, layout.minimize, minimize_label(layout), minimize_card);`

## Line 254

````cpp
// A press anywhere on a minimized map's title restores it.
````

Before: `press.minimize = on_button || on_panel;`

## Line 261

````cpp
// The large map opens on the press; a drag that the press started stays the map's.
````

Before: `press.toggle = style.placement == MapPlacement::corner_and_large && on_panel;`

## Line 277

````cpp
// The panel, its name and the map fade as one.
````

Before: `const kinetra::ScopedOpacity faded(runtime.renderer(), places.map.opacity);`

## Line 281

````cpp
// The name stands right, just left of the title row's buttons; the title row
````

Before: `ui::panel(frame, *layout.corner, " ", map_card);`

## Line 282

````cpp
// still draws, with a blank title.
````

Before: `ui::panel(frame, *layout.corner, " ", map_card);`

## Line 299

````cpp
// At full opacity, so a faded map can always be found and brought back.
````

Before: `ui::button(frame, layout.opacity, opacity_glyph, opacity_card);`

## Line 312

````cpp
// namespace dotio
````
