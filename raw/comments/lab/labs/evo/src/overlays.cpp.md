# Comments of labs/evo/src/overlays.cpp

Raw material, not published: the comments removed from `labs/evo/src/overlays.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// The key of a cell of the overlay_cell raster from the world's origin.
````

Before: `std::uint64_t cell_key(kinetra::GridCell cell) {`

## Line 16

````cpp
/// The cell of `key`.
````

Before: `kinetra::GridCell key_cell(std::uint64_t key) {`

## Line 22

````cpp
/// A grid over `area` with 1 in each cell whose center `inside` holds.
````

Before: `template <typename Inside>`

## Line 32

````cpp
/// The cells of `cell` from the corner of `low`'s cell to the far corner of `high`'s, on the
````

Before: `kinetra::Aabb whole_cells(kinetra::Vec2 low, kinetra::Vec2 high, float cell) {`

## Line 33

````cpp
/// raster from the world's origin.
````

Before: `kinetra::Aabb whole_cells(kinetra::Vec2 low, kinetra::Vec2 high, float cell) {`

## Line 39

````cpp
// namespace
````

Before: `Grid grid_over(kinetra::Aabb area, kinetra::Aabb bounds, float cell) {`

## Line 106

````cpp
// Forgetting walks every mark, so it runs once a simulated second.
````

Before: `if (now - pruned_at_ >= 1 || now < pruned_at_) {`

## Line 128

````cpp
// The freshest mark wins; at a tie the lower tribe, so the grid does not hang on the
````

Before: `if (fresh > value || (fresh == value && mark.tribe < tribe)) {`

## Line 129

````cpp
// order of the map.
````

Before: `if (fresh > value || (fresh == value && mark.tribe < tribe)) {`

## Line 150

````cpp
// namespace evo
````
