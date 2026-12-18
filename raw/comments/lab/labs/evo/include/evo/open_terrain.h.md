# Comments of labs/evo/include/evo/open_terrain.h

Raw material, not published: the comments removed from `labs/evo/include/evo/open_terrain.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// A square of open terrain. A zero-radius rock means clear ground.
````

Before: `struct OpenTile {`

## Line 23

````cpp
/// Seeded terrain indexed by square. Visiting new land leaves existing squares in place.
````

Before: `class OpenTerrain {`

## Line 27

````cpp
/// Bounds queries to where floats can still resolve the smallest terrain details.
````

Before: `static constexpr float coordinate_limit = 1'000'000;`

## Line 31

````cpp
/// Generates the squares touching a bounded finite world rectangle.
````

Before: `void reveal(kinetra::Aabb area);`

## Line 33

````cpp
/// Gets the previously revealed square under `point` if there is one.
````

Before: `const OpenTile *at(kinetra::Vec2 point) const;`

## Line 35

````cpp
/// Reveals the square under `point`, as reveal() does for the area of that point alone,
````

Before: `const OpenTile &reveal_at(kinetra::Vec2 point);`

## Line 36

````cpp
/// and returns it: one lookup where reveal() and at() take two (#649).
````

Before: `const OpenTile &reveal_at(kinetra::Vec2 point);`

## Line 39

````cpp
/// The seed its squares are generated from.
````

Before: `std::uint32_t seed() const { return seed_; }`

## Line 41

````cpp
/// The revealed squares by their cells, in a fixed order: what a stored world keeps of
````

Before: `std::vector<kinetra::GridCell> revealed() const;`

## Line 42

````cpp
/// the terrain, since a cell and the seed give its square again.
````

Before: `std::vector<kinetra::GridCell> revealed() const;`

## Line 44

````cpp
/// Reveals the square of `cell`, as reveal() does for an area over it.
````

Before: `void reveal(kinetra::GridCell cell);`

## Line 47

````cpp
/// Calls `visit` for revealed squares touching `area`, in coordinate order.
````

Before: `template <class Visit> void each(kinetra::Aabb area, Visit visit) const {`

## Line 61

````cpp
/// Squares reveal_at() found last, by a slot of their place, to spare it the search of
````

Before: `struct Recent {`

## Line 62

````cpp
/// tiles_ while a creature stays on one (#649). It points into tiles_, whose entries stay
````

Before: `struct Recent {`

## Line 63

````cpp
/// where they are, so a copy starts empty instead of pointing into the original.
````

Before: `struct Recent {`

## Line 79

````cpp
// namespace evo
````
