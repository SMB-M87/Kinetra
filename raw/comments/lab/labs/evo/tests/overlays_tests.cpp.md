# Comments of labs/evo/tests/overlays_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/overlays_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 18

````cpp
/// A bare meadow that settles and finds fire at the first try (settling_tests.cpp's settlers()).
````

Before: `evo::WorldSettings fire_finders() {`

## Line 42

````cpp
// namespace
````

Before: `TEST_CASE("a grid lies on whole cells over the part of its area within the bounds") {`

## Line 46

````cpp
// The area within the bounds runs from (-5, -10) to (12, 3): from the corner of the cell of
````

Before: `const auto grid = evo::grid_over({{-5, -30}, {30, 3}}, bounds, 4);`

## Line 47

````cpp
// the one to the far corner of the cell of the other.
````

Before: `const auto grid = evo::grid_over({{-5, -30}, {30, 3}}, bounds, 4);`

## Line 84

````cpp
// A grid over the left half of the meadow ends with the column of cells at x = 0, which
````

Before: `const kinetra::Aabb left{world.bounds().min, {0, world.bounds().max.y}};`

## Line 85

````cpp
// reaches to x = overlay_cell: it counts only the pieces left of that.
````

Before: `const kinetra::Aabb left{world.bounds().min, {0, world.bounds().max.y}};`

## Line 105

````cpp
// No kiln works in a world of fire alone.
````

Before: `CHECK(evo::largest(evo::smoke_grid(world, world.bounds(), 2)) == 0);`

## Line 110

````cpp
// Grazers of two tribes that wander and call at half loudness, heard across most of the
````

Before: `evo::Genome genome{};`

## Line 111

````cpp
// meadow (with_patches()).
````

Before: `evo::Genome genome{};`

## Line 114

````cpp
// The biases of forward, left and call (steady() in test_worlds.h).
````

Before: `genome[outputs + evo::hidden_count] = 1;`

## Line 154

````cpp
// Grazers that stand still and live on without food.
````

Before: `auto settings = bare(4, 0);`

## Line 170

````cpp
// Unobserved for longer than a minute, every mark has gone stale; the next observation
````

Before: `run(world, static_cast<int>(61 / world.settings().tick_seconds));`

## Line 171

````cpp
// forgets them and marks only where the grazers stand now.
````

Before: `run(world, static_cast<int>(61 / world.settings().tick_seconds));`

## Line 219

````cpp
// The OVERLAYS section of the debug menu holds a row per overlay, each with its card.
````

Before: `for (auto &entry : application.debug_entries())`
