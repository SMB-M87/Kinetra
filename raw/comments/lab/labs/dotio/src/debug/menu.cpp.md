# Comments of labs/dotio/src/debug/menu.cpp

Raw material, not published: the comments removed from `labs/dotio/src/debug/menu.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
// The card of every row (labs/dotio/docs/cards.md, "The debug menu"), per section: a label is unique
````

Before: `constexpr RowCard simulation_cards[]{{"RUNNING", "dotio.menu.running"},`

## Line 18

````cpp
// only within its section.
````

Before: `constexpr RowCard simulation_cards[]{{"RUNNING", "dotio.menu.running"},`

## Line 87

````cpp
/// The rows of LAYERS, in display order. As in i4sim and Demo, a layer lists its parts only
````

Before: `constexpr std::array<kinetra::LayerRow<Layer>, layer_count> layer_rows{{`

## Line 88

````cpp
/// while it is on. FORCES and AIDS are drawn in the colors of their parts and PATHS in the
````

Before: `constexpr std::array<kinetra::LayerRow<Layer>, layer_count> layer_rows{{`

## Line 89

````cpp
/// color of each enemy's AI state, so they show no swatch of their own; ALL BODIES is a part
````

Before: `constexpr std::array<kinetra::LayerRow<Layer>, layer_count> layer_rows{{`

## Line 90

````cpp
/// of AIDS like the others, and draws nothing itself.
````

Before: `constexpr std::array<kinetra::LayerRow<Layer>, layer_count> layer_rows{{`

## Line 145

````cpp
// How well the enemies think (#248): the levels that run, 0 the original game's pursuit.
````

Before: `entries.push_back(kinetra::debug_count("STRENGTH", tuning.strength, 0, max_strength));`

## Line 170

````cpp
// namespace
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application) {`

## Line 209

````cpp
// namespace dotio
````
