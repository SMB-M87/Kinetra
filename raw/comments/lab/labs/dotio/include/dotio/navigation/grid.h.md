# Comments of labs/dotio/include/dotio/navigation/grid.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/navigation/grid.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// Occupancy raster of a world's resident window: wall cells for collision, sight lines,
````

Before: `class Grid {`

## Line 17

````cpp
/// projectile sweeps and routes. One instance per Simulation; nonzero cells are walls.
````

Before: `class Grid {`

## Line 18

````cpp
///
````

Before: `class Grid {`

## Line 19

````cpp
/// Cell (row, column) covers `origin + (column, row) * cell_size` to one cell further, in
````

Before: `class Grid {`

## Line 20

````cpp
/// legacy pixels; +Y points down the screen.
````

Before: `class Grid {`

## Line 21

````cpp
///
````

Before: `class Grid {`

## Line 22

````cpp
/// The walls and the route planner are a kinetra::OccupancyRaster: a kinetra::WeightedGrid
````

Before: `class Grid {`

## Line 23

````cpp
/// with one planning cell per raster cell in the same legacy coordinates, which every write
````

Before: `class Grid {`

## Line 24

````cpp
/// through set_cell() blocks or frees too, so routes and collision always see the same walls.
````

Before: `class Grid {`

## Line 29

````cpp
/// Edge length of one square cell, in legacy pixels.
````

Before: `static constexpr float cell_size = 100.0f;`

## Line 32

````cpp
/// Legacy position of the corner of cell (0, 0).
````

Before: `static inline const kinetra::Vec2 origin{0.0f, 0.0f};`

## Line 34

````cpp
/// A floor-only grid: every cell 0.
````

Before: `Grid();`

## Line 37

````cpp
/// The cell that contains `point`, in legacy pixels, or {-1, -1} outside the grid.
````

Before: `static dotio::math::GridEntry cell_of(kinetra::Vec2 point) {`

## Line 44

````cpp
/// The center of `cell` in legacy pixels.
````

Before: `static kinetra::Vec2 center_of(dotio::math::GridEntry cell) {`

## Line 49

````cpp
/// Value of cell (row, column): nonzero for a wall. Throws std::out_of_range outside the
````

Before: `int cell(int row, int column) const { return raster_.cell(row, column); }`

## Line 50

````cpp
/// grid.
````

Before: `int cell(int row, int column) const { return raster_.cell(row, column); }`

## Line 52

````cpp
/// Writes cell (row, column), nonzero for a wall, and blocks or frees its planning cell.
````

Before: `void set_cell(int row, int column, int value) { raster_.set_cell(row, column, value); }`

## Line 53

````cpp
/// Throws std::out_of_range outside the grid.
````

Before: `void set_cell(int row, int column, int value) { raster_.set_cell(row, column, value); }`

## Line 55

````cpp
/// Writes every cell, as set_cell() does.
````

Before: `void fill(int value) { raster_.fill(value); }`

## Line 57

````cpp
/// Counts the writes through set_cell(): equal values mean the same walls, so a result
````

Before: `std::uint64_t revision() const { return raster_.revision(); }`

## Line 58

````cpp
/// computed from the walls can be kept until it changes.
````

Before: `std::uint64_t revision() const { return raster_.revision(); }`

## Line 60

````cpp
/// The route planner: cell id `row * columns + column`, positions in legacy pixels.
````

Before: `const kinetra::WeightedGrid &navigation() const { return raster_.navigation(); }`

## Line 63

````cpp
/// A borrowed view of the raster for Kinetra's grid queries; valid while this grid lives.
````

Before: `kinetra::CollisionGrid collision_view() const { return raster_.view(); }`

## Line 65

````cpp
/// Fills the raster with the seeded terrain whose cell (offset_row, offset_column) is cell
````

Before: `void generate(std::uint32_t seed, int offset_row = 0, int offset_column = 0);`

## Line 66

````cpp
/// (0, 0) of the window.
````

Before: `void generate(std::uint32_t seed, int offset_row = 0, int offset_column = 0);`

## Line 68

````cpp
/// Terrain of the absolute cell (row, column) for `seed`: 1 for a wall, 0 for floor.
````

Before: `int terrain_cell(std::uint32_t seed, int row, int column) const;`

## Line 69

````cpp
/// Independent of the raster; remembers recently generated districts. Draws only raw
````

Before: `int terrain_cell(std::uint32_t seed, int row, int column) const;`

## Line 70

````cpp
/// std::mt19937 bits and kinetra::uniform_index, so a seed gives the same terrain with every
````

Before: `int terrain_cell(std::uint32_t seed, int row, int column) const;`

## Line 71

````cpp
/// standard library.
````

Before: `int terrain_cell(std::uint32_t seed, int row, int column) const;`

## Line 74

````cpp
/// Pushes `object` out of every wall cell it overlaps.
````

Before: `void handle_grid_collision(dotio::PhysicsObject &object) const;`

## Line 77

````cpp
/// Whether `segment` meets the circle around `c` of radius `r`, in legacy pixels.
````

Before: `static bool segment_intersects_circle(const kinetra::Segment &segment, const kinetra::Vec2 c,`

## Line 81

````cpp
/// Where `segment` first meets the circle around `c` of radius `r`: bit 1 set when it
````

Before: `static uint8_t segment_circle_intersection(const kinetra::Segment &segment, const kinetra::Vec2 c,`

## Line 82

````cpp
/// does (with the point in `out_intersection`), bit 2 when the start lies inside the
````

Before: `static uint8_t segment_circle_intersection(const kinetra::Segment &segment, const kinetra::Vec2 c,`

## Line 83

````cpp
/// circle, bit 4 when the end does.
````

Before: `static uint8_t segment_circle_intersection(const kinetra::Segment &segment, const kinetra::Vec2 c,`

## Line 87

````cpp
/// Whether `segment` meets a wall cell or leaves the window; `intersection` receives the
````

Before: `bool is_intersecting_any_cell(kinetra::Segment segment, kinetra::Vec2 &intersection) const;`

## Line 88

````cpp
/// first point it does.
````

Before: `bool is_intersecting_any_cell(kinetra::Segment segment, kinetra::Vec2 &intersection) const;`

## Line 91

````cpp
/// A free cell at most five cells from `around` in each direction, drawn from `random`.
````

Before: `dotio::math::GridEntry generate_grid_entry(dotio::math::GridEntry around, std::mt19937 &random) const;`

## Line 92

````cpp
/// Throws std::runtime_error when there is none.
````

Before: `dotio::math::GridEntry generate_grid_entry(dotio::math::GridEntry around, std::mt19937 &random) const;`

## Line 95

````cpp
/// Center of a free cell at least three cells inside the window, drawn from `random`.
````

Before: `kinetra::Vec2 generate_position(std::mt19937 &random) const;`

## Line 96

````cpp
/// Draws until it finds one; the window must have a free cell there.
````

Before: `kinetra::Vec2 generate_position(std::mt19937 &random) const;`

## Line 101

````cpp
/// Generated 32-cell districts by (seed, district row, district column).
````

Before: `mutable std::map<std::tuple<std::uint32_t, int, int>, std::array<int, std::size_t{32} * 32>>`

## Line 105

````cpp
// namespace dotio
````
