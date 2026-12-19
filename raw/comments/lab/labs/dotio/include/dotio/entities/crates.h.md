# Comments of labs/dotio/include/dotio/entities/crates.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/entities/crates.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 18

````cpp
/// The crates of the resident window: dynamic bodies without AI, one per loaded room, that
````

Before: `class Crates {`

## Line 19

````cpp
/// the player, the enemies, the walls and the projectiles push around. Positions in legacy
````

Before: `class Crates {`

## Line 20

````cpp
/// pixels of the window.
````

Before: `class Crates {`

## Line 23

````cpp
/// One crate and the absolute cell of its room, which streaming does not change, so a
````

Before: `struct Crate {`

## Line 24

````cpp
/// room that is loaded again gets no second crate.
````

Before: `struct Crate {`

## Line 30

````cpp
/// The crates, in the order they were placed.
````

Before: `const std::vector<Crate> &all() const { return crates_; }`

## Line 32

````cpp
/// Places a crate in each room of the window whose absolute cell has none yet: rooms lie
````

Before: `void populate(const Grid &grid, int offset_row, int offset_column);`

## Line 33

````cpp
/// 32 cells apart, the crate at cell 18 of each, at least six cells inside the window and
````

Before: `void populate(const Grid &grid, int offset_row, int offset_column);`

## Line 34

````cpp
/// on the floor. `offset_row` and `offset_column` give the window's absolute corner.
````

Before: `void populate(const Grid &grid, int offset_row, int offset_column);`

## Line 36

````cpp
/// Moves every crate by `-shift`, as the window moves by `shift`, and drops those within
````

Before: `void shift(kinetra::Vec2 shift);`

## Line 37

````cpp
/// three cells of its edge.
````

Before: `void shift(kinetra::Vec2 shift);`

## Line 39

````cpp
/// Drops the crates `outside` accepts.
````

Before: `void erase_if(const std::function<bool(const Crate &)> &outside);`

## Line 41

````cpp
/// Moves the crates over `delta` updates and resolves, in six passes, their contacts with
````

Before: `void update(float delta, Player &player, Tracker<Enemy> &enemies, const Grid &grid);`

## Line 42

````cpp
/// the player, the active enemies that are not frozen and within 60 pixels, each other and
````

Before: `void update(float delta, Player &player, Tracker<Enemy> &enemies, const Grid &grid);`

## Line 43

````cpp
/// the walls; the player is pushed out of the walls after each pass.
````

Before: `void update(float delta, Player &player, Tracker<Enemy> &enemies, const Grid &grid);`

## Line 45

````cpp
/// The crate `segment` meets first when it is `radius` thicker, as its index and the
````

Before: `std::optional<std::pair<std::size_t, float>> first_hit(kinetra::Segment segment, float radius) const;`

## Line 46

````cpp
/// fraction along the segment, or nothing.
````

Before: `std::optional<std::pair<std::size_t, float>> first_hit(kinetra::Segment segment, float radius) const;`

## Line 48

````cpp
/// Pushes crate `index` by `impulse` at `point`.
````

Before: `void push(std::size_t index, kinetra::Vec2 impulse, kinetra::Vec2 point);`

## Line 54

````cpp
// namespace dotio
````
