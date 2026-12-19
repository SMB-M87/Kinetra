# Comments of labs/evo/include/evo/overlays.h

Raw material, not published: the comments removed from `labs/evo/include/evo/overlays.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 3

````cpp
/// What the overlays of the debug menu show (#629), as plain data the logic computes: grids of
````

Before: `#include "evo/world.h"`

## Line 4

````cpp
/// square cells over a world area (food, the light of fires, the smoke of kilns, the tribes'
````

Before: `#include "evo/world.h"`

## Line 5

````cpp
/// territory over the last minute), who hears whom, and each creature's energy. Headless, so it
````

Before: `#include "evo/world.h"`

## Line 6

````cpp
/// is tested without a window; the presentation only colors it.
````

Before: `#include "evo/world.h"`

## Line 20

````cpp
/// The side, in world units, of an overlay's smallest cell; a grid's cells are a whole
````

Before: `inline constexpr float overlay_cell = 4;`

## Line 21

````cpp
/// multiple of it (overlay_cell_for()).
````

Before: `inline constexpr float overlay_cell = 4;`

## Line 23

````cpp
/// The most cells a grid of overlay_cell_for() holds, so a far zoom on the open world stays cheap.
````

Before: `inline constexpr std::size_t overlay_cell_limit = 4096;`

## Line 26

````cpp
/// Which overlays the debug menu's OVERLAYS rows switch on.
````

Before: `struct OverlayChoice {`

## Line 32

````cpp
/// Square cells over a world area, a value each (kinetra::CellGrid): its bounds lie on whole
````

Before: `using Grid = kinetra::CellGrid<float>;`

## Line 33

````cpp
/// cells of the world's raster from the origin, so a cell is the same square at any view.
````

Before: `using Grid = kinetra::CellGrid<float>;`

## Line 36

````cpp
/// A grid of zeros with cells of side `cell` covering the part of `area` within `bounds`, on
````

Before: `Grid grid_over(kinetra::Aabb area, kinetra::Aabb bounds, float cell);`

## Line 37

````cpp
/// whole cells of the raster from the world's origin; a single cell over `bounds.min` when they
````

Before: `Grid grid_over(kinetra::Aabb area, kinetra::Aabb bounds, float cell);`

## Line 38

````cpp
/// do not overlap. Throws std::invalid_argument for a `cell` that is not finite and positive.
````

Before: `Grid grid_over(kinetra::Aabb area, kinetra::Aabb bounds, float cell);`

## Line 41

````cpp
/// The largest value of `grid`, zero when none is above it.
````

Before: `float largest(const Grid &grid);`

## Line 44

````cpp
/// The side of the cells for a grid over `area`: overlay_cell doubled until the grid holds at
````

Before: `float overlay_cell_for(kinetra::Aabb area);`

## Line 45

````cpp
/// most overlay_cell_limit cells.
````

Before: `float overlay_cell_for(kinetra::Aabb area);`

## Line 48

````cpp
/// The pieces of food lying in each cell of a grid over `area` within the world, cells of `cell`.
````

Before: `Grid food_grid(const World &world, kinetra::Aabb area, float cell);`

## Line 50

````cpp
/// 1 in each cell whose center lies in the light of a burning fire (World::lit()), 0 elsewhere.
````

Before: `Grid light_grid(const World &world, kinetra::Aabb area, float cell);`

## Line 52

````cpp
/// 1 in each cell whose center lies in the smoke of a working kiln (World::smoky()), 0 elsewhere.
````

Before: `Grid smoke_grid(const World &world, kinetra::Aabb area, float cell);`

## Line 55

````cpp
/// A call one creature heard at its last decision: where the listener and the caller stand.
````

Before: `struct HeardCall {`

## Line 58

````cpp
/// The caller's tribe.
````

Before: `std::uint8_t tribe{};`

## Line 60

````cpp
/// The ids of the listener and the caller, to find where the window draws them.
````

Before: `std::uint32_t listener_id{}, caller_id{};`

## Line 63

````cpp
/// Every living creature whose last decision heard a living caller (Creature::heard_from), in
````

Before: `std::vector<HeardCall> heard_calls(const World &world);`

## Line 64

````cpp
/// the order of World::creatures().
````

Before: `std::vector<HeardCall> heard_calls(const World &world);`

## Line 67

````cpp
/// `creature`'s energy as a share of what it can store (WorldSettings::energy_limit), in [0, 1].
````

Before: `float energy_share(const Creature &creature, const WorldSettings &settings);`

## Line 70

````cpp
/// The cells of a tribe's territory: per cell, its tribe and how fresh its last visit is.
````

Before: `struct TerritoryGrid {`

## Line 72

````cpp
/// 1 where a grazer stood this tick, falling to 0 a minute (Territory::memory_seconds) later;
````

Before: `Grid freshness;`

## Line 73

````cpp
/// 0 where none stood in the last minute.
````

Before: `Grid freshness;`

## Line 75

````cpp
/// The tribe of the grazer that stood last in each cell, beside `freshness`.
````

Before: `kinetra::CellGrid<std::uint8_t> tribes;`

## Line 77

````cpp
/// The tribes with at least one fresh cell, each once, in rising order.
````

Before: `std::vector<std::uint8_t> shown;`

## Line 81

````cpp
/// Who was where in the last minute: every grazer marks the overlay_cell cell it stands in with
````

Before: `class Territory {`

## Line 82

````cpp
/// its tribe and the time. Call observe() after every tick; a later grazer's mark replaces an
````

Before: `class Territory {`

## Line 83

````cpp
/// earlier one in its cell. Marks older than a minute are forgotten.
````

Before: `class Territory {`

## Line 86

````cpp
/// How long a mark is remembered, in simulated seconds.
````

Before: `static constexpr double memory_seconds = 60;`

## Line 89

````cpp
/// Marks the cell of every living grazer of `world` as it stands.
````

Before: `void observe(const World &world);`

## Line 91

````cpp
/// The territory over `area` within the world's bounds, in cells of `cell` (a whole multiple
````

Before: `TerritoryGrid grid(const World &world, kinetra::Aabb area, float cell) const;`

## Line 92

````cpp
/// of overlay_cell): per cell the freshest mark inside it.
````

Before: `TerritoryGrid grid(const World &world, kinetra::Aabb area, float cell) const;`

## Line 94

````cpp
/// Forgets every mark, as for a world started again.
````

Before: `void clear();`

## Line 96

````cpp
/// The cells marked within the last minute.
````

Before: `std::size_t marks() const { return marks_.size(); }`

## Line 105

````cpp
/// The world's seconds when marks older than a minute were last forgotten.
````

Before: `double pruned_at_{};`

## Line 109

````cpp
// namespace evo
````
