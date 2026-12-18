# Comments of include/kinetra/simulation/collision_grid.h

Raw material, not published: the comments removed from `include/kinetra/simulation/collision_grid.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 8

````cpp
/// Row-major occupancy; nonzero cells are solid. Segment queries also block outside the view.
````

Before: `struct CollisionGrid {`

## Line 9

````cpp
///
````

Before: `struct CollisionGrid {`

## Line 10

````cpp
/// A borrowed view: `cells` must stay alive while a query runs, and nothing is copied.
````

Before: `struct CollisionGrid {`

## Line 11

````cpp
/// Cell (row, column) covers `origin + (column, row) * cell_size` to one cell further, in
````

Before: `struct CollisionGrid {`

## Line 12

````cpp
/// world units; row 0 is at `origin.y`. Every query throws std::invalid_argument unless
````

Before: `struct CollisionGrid {`

## Line 13

````cpp
/// rows and columns are positive, `cells` holds exactly rows * columns values, and
````

Before: `struct CollisionGrid {`

## Line 14

````cpp
/// `cell_size` and `origin` are finite with a positive cell size.
````

Before: `struct CollisionGrid {`

## Line 16

````cpp
/// Occupancy, row by row; nonzero means solid.
````

Before: `std::span<const int> cells;`

## Line 18

````cpp
/// Grid dimensions in cells.
````

Before: `int rows{}, columns{};`

## Line 20

````cpp
/// Edge length of one square cell, in world units.
````

Before: `float cell_size{1};`

## Line 22

````cpp
/// World position of the corner of cell (0, 0).
````

Before: `Vec2 origin{};`

## Line 25

````cpp
/// A cell of a raster, by row and column from the cell at the raster's origin. Rows count
````

Before: `struct GridCell {`

## Line 26

````cpp
/// along +Y from `origin.y`, columns along +X; a cell outside any grid has a negative or too
````

Before: `struct GridCell {`

## Line 27

````cpp
/// large row or column.
````

Before: `struct GridCell {`

## Line 33

````cpp
/// The cell of a raster of square cells of `cell_size`, with the corner of cell (0, 0) at
````

Before: `inline GridCell grid_cell(Vec2 position, float cell_size, Vec2 origin = {});`

## Line 34

````cpp
/// `origin`, that contains `position`: `floor((position - origin) / cell_size)` per axis,
````

Before: `inline GridCell grid_cell(Vec2 position, float cell_size, Vec2 origin = {});`

## Line 35

````cpp
/// in float, also for a position outside any grid. A position on an edge belongs to the cell
````

Before: `inline GridCell grid_cell(Vec2 position, float cell_size, Vec2 origin = {});`

## Line 36

````cpp
/// after it. Throws std::invalid_argument for a nonfinite position or origin, a cell size that
````

Before: `inline GridCell grid_cell(Vec2 position, float cell_size, Vec2 origin = {});`

## Line 37

````cpp
/// is not finite and positive, or a cell beyond the range of int.
````

Before: `inline GridCell grid_cell(Vec2 position, float cell_size, Vec2 origin = {});`

## Line 39

````cpp
/// The center of `cell` in a raster of square cells of `cell_size` with the corner of cell
````

Before: `inline Vec2 grid_cell_center(GridCell cell, float cell_size, Vec2 origin = {});`

## Line 40

````cpp
/// (0, 0) at `origin`: `origin + (index + 0.5) * cell_size` per axis, in float; the inverse of
````

Before: `inline Vec2 grid_cell_center(GridCell cell, float cell_size, Vec2 origin = {});`

## Line 41

````cpp
/// grid_cell() for the cell's interior. Throws std::invalid_argument for a nonfinite origin or
````

Before: `inline Vec2 grid_cell_center(GridCell cell, float cell_size, Vec2 origin = {});`

## Line 42

````cpp
/// a cell size that is not finite and positive.
````

Before: `inline Vec2 grid_cell_center(GridCell cell, float cell_size, Vec2 origin = {});`

## Line 44

````cpp
/// Whether `cell` is one of the `grid.rows` by `grid.columns` cells of `grid`. Reads only the
````

Before: `constexpr bool contains(const CollisionGrid &grid, GridCell cell) {`

## Line 45

````cpp
/// dimensions.
````

Before: `constexpr bool contains(const CollisionGrid &grid, GridCell cell) {`

## Line 50

````cpp
/// Throws std::invalid_argument unless the origin is finite and the cell size finite and
````

Before: `inline void validate_raster(float cell_size, Vec2 origin) {`

## Line 51

````cpp
/// positive.
````

Before: `inline void validate_raster(float cell_size, Vec2 origin) {`

## Line 56

````cpp
/// `value / cell_size` rounded down in float, as an int; throws past the range of int.
````

Before: `inline int floor_index(float value, float cell_size) {`

## Line 59

````cpp
// Both bounds are powers of two, so the float comparison is exact.
````

Before: `if (!(index >= -2147483648.0f && index < 2147483648.0f))`

## Line 64

````cpp
// namespace detail
````

Before: `inline GridCell grid_cell(Vec2 position, float cell_size, Vec2 origin) {`

## Line 65

````cpp
// Inline, since a caller maps positions to cells in its hottest loops.
````

Before: `inline GridCell grid_cell(Vec2 position, float cell_size, Vec2 origin) {`

## Line 78

````cpp
/// Pushes `body` out of every overlapping solid cell, using engine circle/box contact
````

Before: `void collide_grid(Body &body, const CollisionGrid &grid, const ContactSettings &settings = {});`

## Line 79

````cpp
/// response against frictionless fixed boxes, in eight passes, with resolve_contact() and
````

Before: `void collide_grid(Body &body, const CollisionGrid &grid, const ContactSettings &settings = {});`

## Line 80

````cpp
/// `settings`. Cells outside the grid are not solid here. Throws std::invalid_argument for an
````

Before: `void collide_grid(Body &body, const CollisionGrid &grid, const ContactSettings &settings = {});`

## Line 81

````cpp
/// invalid body, grid or settings.
````

Before: `void collide_grid(Body &body, const CollisionGrid &grid, const ContactSettings &settings = {});`

## Line 83

````cpp
/// Return the first blocked fraction; handles stationary and corner-crossing segments.
````

Before: `std::optional<float> segment_grid(Vec2 start, Vec2 end, const CollisionGrid &grid);`

## Line 84

````cpp
///
````

Before: `std::optional<float> segment_grid(Vec2 start, Vec2 end, const CollisionGrid &grid);`

## Line 85

````cpp
/// The fraction lies in [0, 1] along the segment from `start` to `end`; zero when `start` is
````

Before: `std::optional<float> segment_grid(Vec2 start, Vec2 end, const CollisionGrid &grid);`

## Line 86

````cpp
/// in a solid cell or outside the grid, std::nullopt when the whole segment is free.
````

Before: `std::optional<float> segment_grid(Vec2 start, Vec2 end, const CollisionGrid &grid);`

## Line 87

````cpp
/// Throws std::invalid_argument for nonfinite endpoints or an invalid grid.
````

Before: `std::optional<float> segment_grid(Vec2 start, Vec2 end, const CollisionGrid &grid);`

## Line 89

````cpp
// namespace kinetra
````
