# Comments of labs/dotio/src/navigation/grid.cpp

Raw material, not published: the comments removed from `labs/dotio/src/navigation/grid.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 21

````cpp
/// The array index of a cell or maze node, which terrain_cell() counts in `int`.
````

Before: `std::size_t slot(int index) {`

## Line 26

````cpp
/// Shuffles four values uniformly from raw generator bits through kinetra::uniform_index, so
````

Before: `void shuffle_four(std::array<int, 4> &values, std::mt19937 &random) {`

## Line 27

````cpp
/// one seed carves the same districts with every standard library (std::shuffle's use of the
````

Before: `void shuffle_four(std::array<int, 4> &values, std::mt19937 &random) {`

## Line 28

````cpp
/// generator differs between them). A forward Fisher-Yates shuffle: the value at index i is
````

Before: `void shuffle_four(std::array<int, 4> &values, std::mt19937 &random) {`

## Line 29

````cpp
/// swapped with one at an index drawn from [0, i], for i from 1 to 3, so it always takes
````

Before: `void shuffle_four(std::array<int, 4> &values, std::mt19937 &random) {`

## Line 30

````cpp
/// exactly three draws.
````

Before: `void shuffle_four(std::array<int, 4> &values, std::mt19937 &random) {`

## Line 35

````cpp
// namespace
````

Before: `int Grid::terrain_cell(std::uint32_t seed, int row, int column) const {`

## Line 37

````cpp
// Seeded depth-first mazes reproduce the narrow, irregular passages of the original
````

Before: `int Grid::terrain_cell(std::uint32_t seed, int row, int column) const {`

## Line 38

````cpp
// hand-authored map. Shared edge ports join independently generated 32-cell districts.
````

Before: `int Grid::terrain_cell(std::uint32_t seed, int row, int column) const {`

## Line 61

````cpp
// Jittered junctions and independently chosen bends avoid a visible node lattice.
````

Before: `const auto connect = [&](Node from, Node to) {`

## Line 108

````cpp
// Braid the spanning tree so most junctions offer alternative routes.
````

Before: `for (int i = 0; i < 64; ++i) {`

## Line 123

````cpp
// Both sides seed an edge identically; multiple varied ports join adjacent districts.
````

Before: `for (int edge = 0; edge < 4; ++edge) {`

## Line 137

````cpp
// Connect the launch clearing to the generated network.
````

Before: `if (dy == 2 && dx == 2) {`

## Line 189

````cpp
// Enumerate once: unlike rejection sampling, sealed neighborhoods cannot hang.
````

Before: `for (int row = std::max(0, center_row - 5); row <= std::min(rows - 1, center_row + 5); ++row)`

## Line 200

````cpp
// Rows and columns from 3 to 152, both included, as the original game chose them.
````

Before: `constexpr int margin = 3;`

## Line 210

````cpp
// namespace dotio
````
