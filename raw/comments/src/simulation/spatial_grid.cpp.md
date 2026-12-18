# Comments of src/simulation/spatial_grid.cpp

Raw material, not published: the comments removed from `src/simulation/spatial_grid.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
// Upper bound of the dense storage, 32 MB of cell offsets; larger areas use the hash map.
````

Before: `constexpr std::int64_t max_dense_cells = std::int64_t(1) << 22;`

## Line 14

````cpp
// The dense storage may hold up to this many empty cells per entry, plus a flat allowance for
````

Before: `constexpr std::int64_t dense_cells_per_entry = 4;`

## Line 15

````cpp
// small grids: its offsets then cost at most a few times the entries themselves, and a grid of
````

Before: `constexpr std::int64_t dense_cells_per_entry = 4;`

## Line 16

````cpp
// a few hundred boxes over a compact area always qualifies.
````

Before: `constexpr std::int64_t dense_cells_per_entry = 4;`

## Line 19

````cpp
// Limits of one box or query: its cell coordinates and the cells it spans.
````

Before: `constexpr double max_cell_coordinate = 1000000000;`

## Line 22

````cpp
// A query over cells that could hold most boxes tests every box instead, and a grid of at
````

Before: `constexpr std::int64_t scan_boxes_per_cell = 4;`

## Line 23

````cpp
// most `scan_max_boxes` keeps no cells at all; see query().
````

Before: `constexpr std::int64_t scan_boxes_per_cell = 4;`

## Line 27

````cpp
/// std::floor() of `value`. A grid rebuilt every tick floors four coordinates of every box,
````

Before: `double floor_of(double value) {`

## Line 28

````cpp
/// and without SSE4.1 std::floor() takes a longer sequence than a conversion to an integer.
````

Before: `double floor_of(double value) {`

## Line 29

````cpp
/// Truncation toward zero and a step down for a negative fraction give the same integer; a
````

Before: `double floor_of(double value) {`

## Line 30

````cpp
/// value of 2^52 or more in magnitude, an infinity or NaN is returned as it is, as std::floor()
````

Before: `double floor_of(double value) {`

## Line 31

````cpp
/// returns it. Only the sign of a zero can differ, which no caller sees.
````

Before: `double floor_of(double value) {`

## Line 38

````cpp
// namespace
````

Before: `SpatialGrid::SpatialGrid(float size) : cell_size_(size), inverse_cell_size_(1 / double(size)) {`

## Line 48

````cpp
// A product with the reciprocal instead of four divisions. Both are monotonic in the
````

Before: `const double x0 = floor_of(double(a.min.x) * inverse_cell_size_);`

## Line 49

````cpp
// coordinate, so a stored box and a query that overlap still share a cell and every
````

Before: `const double x0 = floor_of(double(a.min.x) * inverse_cell_size_);`

## Line 50

````cpp
// query returns the same indices; only the cell of a coordinate next to a cell edge can
````

Before: `const double x0 = floor_of(double(a.min.x) * inverse_cell_size_);`

## Line 51

````cpp
// differ, by one, which no caller sees.
````

Before: `const double x0 = floor_of(double(a.min.x) * inverse_cell_size_);`

## Line 56

````cpp
// Bound index conversion and per-query work before integer conversion/allocation. The
````

Before: `if (std::min(x0, y0) - 1 < -max_cell_coordinate || std::max(x1, y1) + 1 > max_cell_coordinate ||`

## Line 57

````cpp
// limits apply to the cells of the division, as they always did: within one cell per
````

Before: `if (std::min(x0, y0) - 1 < -max_cell_coordinate || std::max(x1, y1) + 1 > max_cell_coordinate ||`

## Line 58

````cpp
// edge of a limit, those are computed for the check, so the same areas are rejected.
````

Before: `if (std::min(x0, y0) - 1 < -max_cell_coordinate || std::max(x1, y1) + 1 > max_cell_coordinate ||`

## Line 75

````cpp
// The products cells() floors. Flooring lowers a value by less than one, so with a margin
````

Before: `const double x0 = double(a.min.x) * inverse_cell_size_;`

## Line 76

````cpp
// of two cells cells() takes its fast path and accepts the box, without a floor.
````

Before: `const double x0 = double(a.min.x) * inverse_cell_size_;`

## Line 90

````cpp
// A grid of a few boxes keeps no cells: every query tests each box. It only checks that
````

Before: `if (bounds.size() <= scan_max_boxes) {`

## Line 91

````cpp
// cells() would accept every box, so it rejects the same boxes, without their cells, which
````

Before: `if (bounds.size() <= scan_max_boxes) {`

## Line 92

````cpp
// cost more than the rest of a rebuild. With no extent to clip to, a query tests the boxes
````

Before: `if (bounds.size() <= scan_max_boxes) {`

## Line 93

````cpp
// even where it lies outside their cells, and finds none there: an overlapping box shares
````

Before: `if (bounds.size() <= scan_max_boxes) {`

## Line 94

````cpp
// a cell with the query.
````

Before: `if (bounds.size() <= scan_max_boxes) {`

## Line 114

````cpp
// Validate every box before the index changes, so a throw leaves it intact. The ranges
````

Before: `auto &ranges = spare_ranges_;`

## Line 115

````cpp
// go into the spare buffer, whose storage is kept across rebuilds.
````

Before: `auto &ranges = spare_ranges_;`

## Line 130

````cpp
// Only an allocation can fail from here on. It leaves an empty index rather than one whose
````

Before: `try {`

## Line 131

````cpp
// cell storage belongs to other boxes.
````

Before: `try {`

## Line 138

````cpp
// A dense array of cells when the occupied area is small next to the entries, so its
````

Before: `if (width * height <= dense_cells_per_entry * entries + dense_extra_cells &&`

## Line 139

````cpp
// memory stays proportional to the boxes, and a hash map of cells when it is not.
````

Before: `if (width * height <= dense_cells_per_entry * entries + dense_extra_cells &&`

## Line 162

````cpp
// Count the boxes of each cell into starts_[c + 1], sum them into the first entry of each
````

Before: `starts_.assign(cell_count + 1, 0);`

## Line 163

````cpp
// cell, use those as fill positions, then shift them back by one cell.
````

Before: `starts_.assign(cell_count + 1, 0);`

## Line 172

````cpp
// Filled in index order, so every cell lists its boxes ascending.
````

Before: `for (std::size_t i = 0; i < ranges_.size(); ++i) {`

## Line 186

````cpp
// Keep the storage of the cells in use: a grid rebuilt every tick over boxes that barely
````

Before: `for (auto it = buckets_.begin(); it != buckets_.end();) {`

## Line 187

````cpp
// move would otherwise free and allocate every bucket again. A cell that stayed empty
````

Before: `for (auto it = buckets_.begin(); it != buckets_.end();) {`

## Line 188

````cpp
// for a whole rebuild is dropped, so the map tracks the cells of the last two rebuilds;
````

Before: `for (auto it = buckets_.begin(); it != buckets_.end();) {`

## Line 189

````cpp
// dense rebuilds in between leave the map alone.
````

Before: `for (auto it = buckets_.begin(); it != buckets_.end();) {`

## Line 213

````cpp
// Testing each box in index order gives the indices ascending, without repeats. The boxes,
````

Before: `auto scan = [&] {`

## Line 214

````cpp
// their count and the area are read through locals, which the stores of push_back() cannot
````

Before: `auto scan = [&] {`

## Line 215

````cpp
// alias, so they stay in registers.
````

Before: `auto scan = [&] {`

## Line 224

````cpp
// A grid without cells tests each box and needs cells() only to reject the areas it
````

Before: `if (storage_ == Storage::none) {`

## Line 225

````cpp
// rejects. An area clearly within the limits passes there, so it skips the four floors,
````

Before: `if (storage_ == Storage::none) {`

## Line 226

````cpp
// which cost more than testing a few boxes.
````

Before: `if (storage_ == Storage::none) {`

## Line 236

````cpp
// Only cells that hold boxes can contribute.
````

Before: `const int x0 = std::max(q.min_x, extent_.min_x), x1 = std::min(q.max_x, extent_.max_x);`

## Line 241

````cpp
// Over few boxes, testing each in index order is cheaper than visiting the query's
````

Before: `const std::int64_t query_cells = (std::int64_t(x1) - x0 + 1) * (std::int64_t(y1) - y0 + 1);`

## Line 242

````cpp
// cells, finding each box in the first of them and sorting, and gives the same indices.
````

Before: `const std::int64_t query_cells = (std::int64_t(x1) - x0 + 1) * (std::int64_t(y1) - y0 + 1);`

## Line 248

````cpp
// A box that spans several cells of the query is reported only from the first of them,
````

Before: `auto visit = [&](int x, int y, std::size_t id) {`

## Line 249

````cpp
// its lowest x and y in the query, so no result repeats.
````

Before: `auto visit = [&](int x, int y, std::size_t id) {`

## Line 266

````cpp
// One cell lists its boxes ascending already.
````

Before: `if (x0 != x1 || y0 != y1)`

## Line 271

````cpp
// namespace kinetra
````
