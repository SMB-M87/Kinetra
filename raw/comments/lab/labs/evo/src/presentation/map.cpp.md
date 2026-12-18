# Comments of labs/evo/src/presentation/map.cpp

Raw material, not published: the comments removed from `labs/evo/src/presentation/map.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// The open world's map and the jump to the next group (#631): where the panel sits, what the
````

Before: `#include "evo/presentation/presentation.h"`

## Line 2

````cpp
// map shows and what a press on it does. The map itself is the UI kit's minimap
````

Before: `#include "evo/presentation/presentation.h"`

## Line 3

````cpp
// (kinetra/runtime/ui/minimap.h); the groups are Application::clusters().
````

Before: `#include "evo/presentation/presentation.h"`

## Line 24

````cpp
/// The glyph of the map's fold button: `-` folds the open map, `+` opens the folded one.
````

Before: `std::string_view fold_glyph(const Application &application) {`

## Line 29

````cpp
/// The radius of a group's dot, in panel pixels: smallest_dot for one creature among many, and
````

Before: `constexpr float smallest_dot = 2, dot_growth = 5;`

## Line 30

````cpp
/// dot_growth more for the largest group, in proportion to the count between.
````

Before: `constexpr float smallest_dot = 2, dot_growth = 5;`

## Line 32

````cpp
/// The lowest the map gets in a low window, in panel pixels.
````

Before: `constexpr float smallest_map_height = 60;`

## Line 34

````cpp
/// Room between the map's panel and the panels below it, in screen pixels.
````

Before: `constexpr float below_map = 6;`

## Line 37

````cpp
/// The explored squares of `terrain` as boxes, the squares of one column that touch merged into
````

Before: `std::vector<kinetra::Aabb> explored_runs(const OpenTerrain &terrain) {`

## Line 38

````cpp
/// one box: a map of a long trail draws a few boxes instead of every square.
````

Before: `std::vector<kinetra::Aabb> explored_runs(const OpenTerrain &terrain) {`

## Line 41

````cpp
// revealed() orders the squares by column, then by row, so a run is a stretch of the list.
````

Before: `for (const auto cell : terrain.revealed()) {`

## Line 55

````cpp
// namespace
````

Before: `std::optional<MapLayout> map_layout(const Application &application, const kinetra::ui::Theme &theme,`

## Line 67

````cpp
// A title row, the map and the button, inside the panel's padding; the map gives up height
````

Before: `const float chrome = row + 2 * padding + gap + row;`

## Line 68

````cpp
// to keep the panel in the window's upper half, above the touch controls of a low window.
````

Before: `const float chrome = row + 2 * padding + gap + row;`

## Line 103

````cpp
// Largest first in clusters(): drawn backwards, so the largest dot lies on top.
````

Before: `for (const auto &cluster : std::views::reverse(clusters)) {`

## Line 106

````cpp
// The census panel's colors: a tribe's category, the danger color for hunters.
````

Before: `const auto &categories = theme.colors.categories;`

## Line 158

````cpp
// namespace evo
````
