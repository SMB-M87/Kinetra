# Comments of src/simulation/point_index.cpp

Raw material, not published: the comments removed from `src/simulation/point_index.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// Cells per point at most, and at least this many cells for few points.
````

Before: `constexpr double cell_limit_share = 16;`

## Line 19

````cpp
// namespace
````

Before: `PointIndex::PointIndex(float cell) : cell_(cell) {`

## Line 31

````cpp
// The cell of a coordinate rises with it, so a point inside a box lies in a cell between
````

Before: `const float cell = std::floor((x - origin_.x) * inverse_);`

## Line 32

````cpp
// those of the box's corners, clamped or not.
````

Before: `const float cell = std::floor((x - origin_.x) * inverse_);`

## Line 63

````cpp
// Larger cells, a quarter larger at a time, keep their count within the limit.
````

Before: `while ((width / size + 1) * (height / size + 1) > limit)`

## Line 80

````cpp
// Filled in index order, so each cell holds its points ascending; starts_ moves along
````

Before: `for (std::size_t index = 0; index < points.size(); ++index)`

## Line 81

````cpp
// and is put back afterwards.
````

Before: `for (std::size_t index = 0; index < points.size(); ++index)`

## Line 115

````cpp
// Ascending: through a bit per index between the lowest and the highest found, when those
````

Before: `const std::size_t first_word = lowest / 64, words = highest / 64 - first_word + 1;`

## Line 116

````cpp
// words are few next to the matches, and by sorting otherwise.
````

Before: `const std::size_t first_word = lowest / 64, words = highest / 64 - first_word + 1;`

## Line 133

````cpp
// A margin below the cell keeps two points within `reach` in cells next to each other
````

Before: `if (!(reach >= 0 && reach < cell_ * 0.99f))`

## Line 134

````cpp
// after the rounding of their cells' products.
````

Before: `if (!(reach >= 0 && reach < cell_ * 0.99f))`

## Line 143

````cpp
// Each pair once: within a cell, and from a cell to the one after it in its row and to
````

Before: `const std::size_t columns = static_cast<std::size_t>(columns_), rows = static_cast<std::size_t>(rows_);`

## Line 144

````cpp
// the three next to it in the row after. Only the cells that hold points are visited,
````

Before: `const std::size_t columns = static_cast<std::size_t>(columns_), rows = static_cast<std::size_t>(rows_);`

## Line 145

````cpp
// found in turn from the points themselves.
````

Before: `const std::size_t columns = static_cast<std::size_t>(columns_), rows = static_cast<std::size_t>(rows_);`

## Line 173

````cpp
// Sorted by the higher index, then, keeping that order, by the lower one: by both.
````

Before: `sorted_.resize(pairs_.size());`

## Line 186

````cpp
// Taken in that order, a point receives its lower neighbors first, ascending, and then
````

Before: `starts.assign(count + 1, 0);`

## Line 187

````cpp
// its higher ones, ascending.
````

Before: `starts.assign(count + 1, 0);`

## Line 204

````cpp
// namespace kinetra
````
