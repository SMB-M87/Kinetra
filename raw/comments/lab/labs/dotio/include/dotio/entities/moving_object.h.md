# Comments of labs/dotio/include/dotio/entities/moving_object.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/entities/moving_object.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 6

````cpp
/// An object that moves every update along `body.velocity`, in legacy pixels per update, and
````

Before: `class MovingObject : public StaticObject {`

## Line 7

````cpp
/// turns by `body.angular_velocity`, in radians per update. Time is counted in updates: one
````

Before: `class MovingObject : public StaticObject {`

## Line 8

````cpp
/// update is 1/60 s.
````

Before: `class MovingObject : public StaticObject {`

## Line 13

````cpp
/// An inactive object at the origin.
````

Before: `MovingObject();`

## Line 16

````cpp
/// Moves by its velocity over `delta` updates (1 at the 60 Hz step), without friction.
````

Before: `void update(float delta);`

## Line 19

````cpp
// namespace dotio
````
