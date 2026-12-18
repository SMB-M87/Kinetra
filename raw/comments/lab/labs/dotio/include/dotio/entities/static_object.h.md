# Comments of labs/dotio/include/dotio/entities/static_object.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/entities/static_object.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 6

````cpp
/// Base of everything the world places: the player, enemies and projectiles. Each holds its
````

Before: `class StaticObject {`

## Line 7

````cpp
/// `kinetra::Body`, which Kinetra's physics moves and tests in place. Positions are legacy
````

Before: `class StaticObject {`

## Line 8

````cpp
/// pixels of the resident window (100 per grid cell, +Y down the screen), velocities legacy
````

Before: `class StaticObject {`

## Line 9

````cpp
/// pixels per update, and angles radians.
````

Before: `class StaticObject {`

## Line 12

````cpp
/// Whether this object is alive. Pool slots that are not in use are inactive.
````

Before: `bool is_active;`

## Line 14

````cpp
/// The object's physical state: its center in `position` and its orientation in `angle`,
````

Before: `kinetra::Body body;`

## Line 15

````cpp
/// which no rule reads. A projectile keeps the Body defaults for its shape and mass, which
````

Before: `kinetra::Body body;`

## Line 16

````cpp
/// nothing reads either.
````

Before: `kinetra::Body body;`

## Line 21

````cpp
// namespace dotio
````
