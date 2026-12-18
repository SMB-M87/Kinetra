# Comments of include/kinetra/simulation/cell_grid.h

Raw material, not published: the comments removed from `include/kinetra/simulation/cell_grid.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 19

````cpp
/// A range of cells of a CellGrid in row-major order: the cells with indices `first` up to
````

Before: `struct CellSlice {`

## Line 20

````cpp
/// `first + count`, excluded.
````

Before: `struct CellSlice {`

## Line 27

````cpp
/// The neighbors of a cell that lie inside its grid: up to four, in ascending row-major order
````

Before: `struct CellNeighbors {`

## Line 28

````cpp
/// (the row above, the column before, the column after, the row below); fewer at an edge or a
````

Before: `struct CellNeighbors {`

## Line 29

````cpp
/// corner, none in a grid of one cell.
````

Before: `struct CellNeighbors {`

## Line 37

````cpp
/// A dense field of values, one `T` per square cell of `cell_size` over a box, stored row by
````

Before: `template <class T> class CellGrid {`

## Line 38

````cpp
/// row: cell (row, column) has the index `row * columns() + column`. It owns its values and is
````

Before: `template <class T> class CellGrid {`

## Line 39

````cpp
/// an ordinary value type (copy, move, compare by member access).
````

Before: `template <class T> class CellGrid {`

## Line 40

````cpp
///
````

Before: `template <class T> class CellGrid {`

## Line 41

````cpp
/// Cell (0, 0) has its corner at `bounds().min`; rows count along +Y and columns along +X, as
````

Before: `template <class T> class CellGrid {`

## Line 42

````cpp
/// in grid_cell(). The cells cover the box with whole cells: `columns()` is
````

Before: `template <class T> class CellGrid {`

## Line 43

````cpp
/// `ceil(width / cell_size)` and `rows()` `ceil(height / cell_size)`, in float, at least one
````

Before: `template <class T> class CellGrid {`

## Line 44

````cpp
/// each, so the last row and column may reach past `bounds().max`. Positions are in the
````

Before: `template <class T> class CellGrid {`

## Line 45

````cpp
/// caller's world units.
````

Before: `template <class T> class CellGrid {`

## Line 48

````cpp
/// The largest number of cells a grid holds: 2^24, so a bad box or cell size fails at once
````

Before: `static constexpr std::size_t max_cells = std::size_t{1} << 24;`

## Line 49

````cpp
/// instead of allocating gigabytes.
````

Before: `static constexpr std::size_t max_cells = std::size_t{1} << 24;`

## Line 52

````cpp
/// Cells of `cell_size` over `bounds`, each holding `fill`. Throws std::invalid_argument
````

Before: `CellGrid(Aabb bounds, float cell_size, T fill = T{}) : bounds_(bounds), cell_size_(cell_size) {`

## Line 53

````cpp
/// for a nonfinite or inverted box (a box of zero width or height is one column or row), a
````

Before: `CellGrid(Aabb bounds, float cell_size, T fill = T{}) : bounds_(bounds), cell_size_(cell_size) {`

## Line 54

````cpp
/// cell size that is not finite and positive, or more than `max_cells` cells.
````

Before: `CellGrid(Aabb bounds, float cell_size, T fill = T{}) : bounds_(bounds), cell_size_(cell_size) {`

## Line 72

````cpp
/// Number of rows, at least one.
````

Before: `int rows() const { return rows_; }`

## Line 74

````cpp
/// Number of columns, at least one.
````

Before: `int columns() const { return columns_; }`

## Line 76

````cpp
/// Number of cells, `rows() * columns()`.
````

Before: `std::size_t size() const { return values_.size(); }`

## Line 78

````cpp
/// Edge length of one square cell, with the bits passed to the constructor.
````

Before: `float cell_size() const { return cell_size_; }`

## Line 80

````cpp
/// The box passed to the constructor.
````

Before: `Aabb bounds() const { return bounds_; }`

## Line 83

````cpp
/// Whether `cell` is one of the grid's cells.
````

Before: `bool contains(GridCell cell) const {`

## Line 87

````cpp
/// The row-major index of `cell`; throws std::out_of_range outside the grid.
````

Before: `std::size_t index(GridCell cell) const {`

## Line 93

````cpp
/// The cell with row-major index `index`; throws std::out_of_range from `size()` on.
````

Before: `GridCell cell(std::size_t index) const {`

## Line 100

````cpp
/// The cell that holds `point`, or std::nullopt for a point outside the box. The box is
````

Before: `std::optional<GridCell> cell_of(Vec2 point) const {`

## Line 101

````cpp
/// closed: a point inside it or on its edge has a cell. Inside, grid_cell()'s rule holds, so
````

Before: `std::optional<GridCell> cell_of(Vec2 point) const {`

## Line 102

````cpp
/// a point on the border between two cells belongs to the cell after it (the larger row or
````

Before: `std::optional<GridCell> cell_of(Vec2 point) const {`

## Line 103

````cpp
/// column); a point on the box's maximum edge belongs to the last row or column. Throws
````

Before: `std::optional<GridCell> cell_of(Vec2 point) const {`

## Line 104

````cpp
/// std::invalid_argument for a nonfinite point.
````

Before: `std::optional<GridCell> cell_of(Vec2 point) const {`

## Line 111

````cpp
// Float subtraction and division are monotonic, so a point in the box lands at most one
````

Before: `GridCell cell = grid_cell(point, cell_size_, bounds_.min);`

## Line 112

````cpp
// past the last cell: on the maximum edge when the box is a whole number of cells.
````

Before: `GridCell cell = grid_cell(point, cell_size_, bounds_.min);`

## Line 120

````cpp
/// The center of `cell`, as grid_cell_center(); throws std::out_of_range outside the grid.
````

Before: `Vec2 center(GridCell cell) const {`

## Line 126

````cpp
/// The neighbors of `cell` across its four edges that lie in the grid, in ascending
````

Before: `CellNeighbors neighbors(GridCell cell) const {`

## Line 127

````cpp
/// row-major order. Throws std::out_of_range for a cell outside the grid.
````

Before: `CellNeighbors neighbors(GridCell cell) const {`

## Line 143

````cpp
/// The value of `cell`; throws std::out_of_range outside the grid.
````

Before: `T &at(GridCell cell) { return values_[index(cell)]; }`

## Line 145

````cpp
/// The value of `cell`; throws std::out_of_range outside the grid.
````

Before: `const T &at(GridCell cell) const { return values_[index(cell)]; }`

## Line 147

````cpp
/// Every value, row by row; valid while the grid lives and is not moved from.
````

Before: `std::span<T> values() { return values_; }`

## Line 149

````cpp
/// Every value, row by row; valid while the grid lives and is not moved from.
````

Before: `std::span<const T> values() const { return values_; }`

## Line 151

````cpp
/// Writes `value` into every cell.
````

Before: `void fill(const T &value) { values_.assign(values_.size(), value); }`

## Line 154

````cpp
/// All cells as one slice.
````

Before: `CellSlice all() const { return {0, values_.size()}; }`

## Line 156

````cpp
/// Slice `part` of `parts` slices of nearly equal size that together cover every cell once
````

Before: `CellSlice slice(std::size_t parts, std::size_t part) const {`

## Line 157

````cpp
/// in row-major order: indices `part * size() / parts` up to `(part + 1) * size() / parts`.
````

Before: `CellSlice slice(std::size_t parts, std::size_t part) const {`

## Line 158

````cpp
/// Slices 0 to parts - 1 in turn visit each cell once; with more parts than cells some
````

Before: `CellSlice slice(std::size_t parts, std::size_t part) const {`

## Line 159

````cpp
/// slices are empty. Throws std::invalid_argument for zero parts, more than 2^32 parts or
````

Before: `CellSlice slice(std::size_t parts, std::size_t part) const {`

## Line 160

````cpp
/// `part >= parts`.
````

Before: `CellSlice slice(std::size_t parts, std::size_t part) const {`

## Line 164

````cpp
// At most 2^32 parts times at most 2^24 cells stays below 2^64.
````

Before: `const auto cells = std::uint64_t(values_.size());`

## Line 178

````cpp
/// The share of a cell's amount that spread() moves out of it, `numerator / denominator`, as
````

Before: `struct SpreadShare {`

## Line 179

````cpp
/// a ratio of integers so that the amount moved is exact on every compiler. Valid for
````

Before: `struct SpreadShare {`

## Line 180

````cpp
/// `0 <= numerator <= denominator` and `denominator > 0`.
````

Before: `struct SpreadShare {`

## Line 187

````cpp
/// `floor(amount * share / 4)` for a nonnegative amount, without overflow: with D = 4 *
````

Before: `template <std::integral T> T spread_quarter(T amount, SpreadShare share) {`

## Line 188

````cpp
/// denominator, `(amount / D) * numerator + (amount % D) * numerator / D`. The first term is at
````

Before: `template <std::integral T> T spread_quarter(T amount, SpreadShare share) {`

## Line 189

````cpp
/// most amount / 4; the product in the second is below 2^33 * 2^31 = 2^64, in std::uint64_t.
````

Before: `template <std::integral T> T spread_quarter(T amount, SpreadShare share) {`

## Line 196

````cpp
// namespace detail
````

Before: `template <std::integral T>`

## Line 198

````cpp
/// Moves part of each amount in `slice` to the cell's neighbors: every cell of the slice moves
````

Before: `template <std::integral T>`

## Line 199

````cpp
/// `floor(amount * share / 4)` to each of its neighbors in the grid, where `amount` is its value
````

Before: `template <std::integral T>`

## Line 200

````cpp
/// before the call; the quarter of a missing neighbor (at an edge or a corner) stays. The sum of
````

Before: `template <std::integral T>`

## Line 201

````cpp
/// all values is kept exactly, since every move subtracts from one cell what it adds to
````

Before: `template <std::integral T>`

## Line 202

````cpp
/// another.
````

Before: `template <std::integral T>`

## Line 203

````cpp
///
````

Before: `template <std::integral T>`

## Line 204

````cpp
/// Within one call the moves are simultaneous: every amount is read before anything moves, so
````

Before: `template <std::integral T>`

## Line 205

````cpp
/// the result does not depend on the order of the cells, and nothing drifts toward a scan
````

Before: `template <std::integral T>`

## Line 206

````cpp
/// direction. Only the slice's cells give, but their neighbors, which receive, may lie outside
````

Before: `template <std::integral T>`

## Line 207

````cpp
/// the slice. Spreading the slices of CellGrid::slice() one after another (one a tick, say)
````

Before: `template <std::integral T>`

## Line 208

````cpp
/// therefore moves each cell once per round, in sequence: a later slice reads what earlier ones
````

Before: `template <std::integral T>`

## Line 209

````cpp
/// moved in, unlike one spread of all().
````

Before: `template <std::integral T>`

## Line 210

````cpp
///
````

Before: `template <std::integral T>`

## Line 211

````cpp
/// `scratch`, when given, holds the slice's moves and is reused across calls so that a
````

Before: `template <std::integral T>`

## Line 212

````cpp
/// spread allocates nothing once it has grown; without it a vector is allocated per call.
````

Before: `template <std::integral T>`

## Line 213

````cpp
///
````

Before: `template <std::integral T>`

## Line 214

````cpp
/// Throws std::invalid_argument, before anything changes, for an invalid share, a slice
````

Before: `template <std::integral T>`

## Line 215

````cpp
/// outside the grid, or a negative amount in the slice. Precondition: the values fit in `T`
````

Before: `template <std::integral T>`

## Line 216

````cpp
/// after the spread, which holds whenever the grid's total does.
````

Before: `template <std::integral T>`

## Line 248

````cpp
/// spread() over every cell at once.
````

Before: `template <std::integral T>`

## Line 255

````cpp
// namespace kinetra
````
