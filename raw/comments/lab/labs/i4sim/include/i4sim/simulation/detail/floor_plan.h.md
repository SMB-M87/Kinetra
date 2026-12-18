# Comments of labs/i4sim/include/i4sim/simulation/detail/floor_plan.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/floor_plan.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
/// Where one traffic zone lies: a junction cell or a straight single-cell corridor.
````

Before: `struct ZoneGeometry {`

## Line 19

````cpp
/// Center and half size of the zone, in millimeters.
````

Before: `Vec2 center, half_extents;`

## Line 21

````cpp
/// True for a corridor, false for a junction.
````

Before: `bool corridor{};`

## Line 23

````cpp
/// For a corridor: true when it runs along the y axis.
````

Before: `bool vertical{};`

## Line 27

````cpp
/// The static topology of a factory floor, built once from a blueprint: the weighted route
````

Before: `class FloorPlan {`

## Line 28

````cpp
/// grid with its blocked cells, the borders of the free space, and the traffic zones.
````

Before: `class FloorPlan {`

## Line 29

````cpp
///
````

Before: `class FloorPlan {`

## Line 30

````cpp
/// Only the heatmap weights change after construction. Junctions come first in `zones()`,
````

Before: `class FloorPlan {`

## Line 31

````cpp
/// then corridors, so zone `j` is a junction exactly when `j < junction_count()`.
````

Before: `class FloorPlan {`

## Line 34

````cpp
/// Blocks the blueprint's forbidden zones and producer footprints, then finds the
````

Before: `explicit FloorPlan(const Blueprint &blueprint);`

## Line 35

````cpp
/// junctions and corridors (see docs/factory-simulation-architecture.md).
````

Before: `explicit FloorPlan(const Blueprint &blueprint);`

## Line 38

````cpp
/// The route grid: blocked cells and heatmap weights.
````

Before: `const kinetra::WeightedGrid &grid() const { return grid_; }`

## Line 40

````cpp
/// Segments between free and blocked cells and along the outer edge.
````

Before: `std::span<const kinetra::Segment> borders() const { return borders_; }`

## Line 42

````cpp
/// The bounding box of every border, by its index in borders(): a query returns the
````

Before: `const kinetra::SpatialGrid &border_index() const { return border_index_; }`

## Line 43

````cpp
/// borders that can lie within an area, ascending, as a loop over borders() meets them.
````

Before: `const kinetra::SpatialGrid &border_index() const { return border_index_; }`

## Line 45

````cpp
/// The boxes border_index() holds, by border index.
````

Before: `std::span<const kinetra::Aabb> border_boxes() const { return border_boxes_; }`

## Line 47

````cpp
/// Every border as the fixed box that contact resolution pushes a mover out of, by border
````

Before: `std::span<const kinetra::Body> border_walls() const { return border_walls_; }`

## Line 48

````cpp
/// index: centered on the segment, at least 0.001 mm (times the length scale) thick on each
````

Before: `std::span<const kinetra::Body> border_walls() const { return border_walls_; }`

## Line 49

````cpp
/// axis.
````

Before: `std::span<const kinetra::Body> border_walls() const { return border_walls_; }`

## Line 51

````cpp
/// All traffic zones: junctions first, then corridors.
````

Before: `std::span<const ZoneGeometry> zones() const { return zones_; }`

## Line 53

````cpp
/// Number of isolated single-cell junctions, which are the first zones.
````

Before: `std::size_t junction_count() const { return junction_count_; }`

## Line 55

````cpp
/// Number of straight single-cell corridors between rooms, which follow the junctions.
````

Before: `std::size_t corridor_count() const { return zones_.size() - junction_count_; }`

## Line 57

````cpp
/// Center of junction `index`. Throws std::out_of_range for an unknown junction.
````

Before: `Vec2 junction_center(std::size_t index) const;`

## Line 59

````cpp
/// Bounds of corridor `index`. Throws std::out_of_range for an unknown corridor.
````

Before: `kinetra::Aabb corridor_bounds(std::size_t index) const;`

## Line 61

````cpp
/// Spatial index over the zones, each grown by the clearance; ids are zone indices.
````

Before: `const kinetra::SpatialGrid &zone_index() const { return zone_index_; }`

## Line 64

````cpp
/// Size of one grid cell, in millimeters.
````

Before: `Vec2 cell_size() const { return cell_size_; }`

## Line 66

````cpp
/// Size of the whole floor, in millimeters.
````

Before: `Vec2 dimension() const { return dimension_; }`

## Line 68

````cpp
/// The blueprint's largest mover extent, in millimeters.
````

Before: `float mover_max_extent() const { return mover_max_extent_; }`

## Line 70

````cpp
/// The blueprint's `length_scale`: world units per millimeter of the simulation's own lengths.
````

Before: `float length_scale() const { return length_scale_; }`

## Line 72

````cpp
/// `clearance_mm` in world units, on both axes.
````

Before: `Vec2 clearance() const { return {clearance_mm * length_scale_, clearance_mm * length_scale_}; }`

## Line 74

````cpp
/// Where a mover stands to be processed at a producer whose processing corner is
````

Before: `Vec2 processing_goal(Vec2 processing_position) const {`

## Line 75

````cpp
/// `processing_position`.
````

Before: `Vec2 processing_goal(Vec2 processing_position) const {`

## Line 79

````cpp
/// True when grid cell `id` holds a producer's processing goal; holding places avoid
````

Before: `bool processing_cell(int id) const { return processing_cells_[std::size_t(id)]; }`

## Line 80

````cpp
/// those cells.
````

Before: `bool processing_cell(int id) const { return processing_cells_[std::size_t(id)]; }`

## Line 82

````cpp
/// True when grid cell `id` is free and a passage one cell wide: blocked, or off the floor,
````

Before: `bool passage_cell(int id) const;`

## Line 83

````cpp
/// on both sides along one axis. A mover standing there closes the way through.
````

Before: `bool passage_cell(int id) const;`

## Line 86

````cpp
/// True when a footprint in millimeters, including any desired clearance, stays
````

Before: `bool processing_clear(kinetra::Aabb footprint) const;`

## Line 87

````cpp
/// outside all producer processing places. Touching a reservation counts as overlap.
````

Before: `bool processing_clear(kinetra::Aabb footprint) const;`

## Line 90

````cpp
/// Sets each cell's route cost from the movers whose footprint corners lie in it, or to
````

Before: `void update_heatmap(std::span<const Mover> movers, bool enabled);`

## Line 91

````cpp
/// zero when `enabled` is false.
````

Before: `void update_heatmap(std::span<const Mover> movers, bool enabled);`

## Line 94

````cpp
/// What changes while it runs, as lines of state text (kinetra/simulation/state_text.h), and
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 95

````cpp
/// back into one built from the same blueprint and settings (Simulation::store()).
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 114

````cpp
// namespace i4sim::detail
````
