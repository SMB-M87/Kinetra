# Comments of labs/dotio/include/dotio/entities/projectiles.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/entities/projectiles.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 18

````cpp
/// The enemies' arrows and the player's bolts in their pools, and what they hit: a wall, a
````

Before: `class Projectiles {`

## Line 19

````cpp
/// crate, the player or an enemy, and the rewards of a kill. Positions in legacy pixels of
````

Before: `class Projectiles {`

## Line 20

````cpp
/// the resident window. Not copyable: the pools' trackers point into this object.
````

Before: `class Projectiles {`

## Line 27

````cpp
/// The arrows' pool.
````

Before: `Tracker<Arrow> &arrows() { return arrows_.get_tracker(); }`

## Line 29

````cpp
/// The bolts' pool.
````

Before: `Tracker<Bolt> &bolts() { return bolts_.get_tracker(); }`

## Line 31

````cpp
/// Fills the next arrow slot (see Tracker::add_instance).
````

Before: `void add_arrow(kinetra::Vec2 position, kinetra::Vec2 velocity);`

## Line 33

````cpp
/// Fills the next bolt slot.
````

Before: `void add_bolt(kinetra::Vec2 position, kinetra::Vec2 velocity);`

## Line 36

````cpp
/// Records where every enemy of the pool stands before the enemies move, so the next
````

Before: `void record_enemies(Tracker<Enemy> &enemies);`

## Line 37

````cpp
/// update_bolts() sweeps their motion too.
````

Before: `void record_enemies(Tracker<Enemy> &enemies);`

## Line 39

````cpp
/// Moves every projectile by `-shift`, as the window moves by `shift`, and forgets the
````

Before: `void shift(kinetra::Vec2 shift);`

## Line 40

````cpp
/// recorded enemy positions.
````

Before: `void shift(kinetra::Vec2 shift);`

## Line 42

````cpp
/// Deactivates every projectile and forgets the recorded enemy positions.
````

Before: `void clear();`

## Line 45

````cpp
/// Moves the arrows over `delta` updates and stops each at the first wall, crate or player
````

Before: `std::optional<kinetra::Vec2> update_arrows(float delta, bool invulnerable, bool inert, Player &player,`

## Line 46

````cpp
/// hit; a player hit costs 10 health (none when `invulnerable` or `inert`), a crate hit
````

Before: `std::optional<kinetra::Vec2> update_arrows(float delta, bool invulnerable, bool inert, Player &player,`

## Line 47

````cpp
/// pushes it. Returns the velocity of the arrow, at once, when its hit left the player without
````

Before: `std::optional<kinetra::Vec2> update_arrows(float delta, bool invulnerable, bool inert, Player &player,`

## Line 48

````cpp
/// health and the player is not `inert` (the dying ticks of Simulation::round_over()): the
````

Before: `std::optional<kinetra::Vec2> update_arrows(float delta, bool invulnerable, bool inert, Player &player,`

## Line 49

````cpp
/// caller ends the round.
````

Before: `std::optional<kinetra::Vec2> update_arrows(float delta, bool invulnerable, bool inert, Player &player,`

## Line 52

````cpp
/// Moves the bolts over `delta` updates and stops each at the first wall, crate or enemy
````

Before: `int update_bolts(float delta, bool inert, Tracker<Enemy> &enemies, Player &player, const Grid &grid,`

## Line 53

````cpp
/// hit, sweeping the enemies' own movement since record_enemies(); a lethal hit rewards the
````

Before: `int update_bolts(float delta, bool inert, Tracker<Enemy> &enemies, Player &player, const Grid &grid,`

## Line 54

````cpp
/// player with health, mana for a recovering or kamikaze enemy, and a kill, none of them
````

Before: `int update_bolts(float delta, bool inert, Tracker<Enemy> &enemies, Player &player, const Grid &grid,`

## Line 55

````cpp
/// while the player is `inert`. Returns the number of enemies the bolts killed.
````

Before: `int update_bolts(float delta, bool inert, Tracker<Enemy> &enemies, Player &player, const Grid &grid,`

## Line 65

````cpp
// namespace dotio
````
