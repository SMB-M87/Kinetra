# Comments of labs/dotio/include/dotio/entities/physics_object.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/entities/physics_object.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 6

````cpp
/// A circular body with mass and friction: the player and the enemies. Its held `body` is a
````

Before: `class PhysicsObject : public MovingObject {`

## Line 7

````cpp
/// controlled Kinetra circle without contact friction or restitution, so contacts push it
````

Before: `class PhysicsObject : public MovingObject {`

## Line 8

````cpp
/// apart and Kinetra's physics moves and tests it in place.
````

Before: `class PhysicsObject : public MovingObject {`

## Line 11

````cpp
/// Fraction of its speed the body loses per update: 0.2 settles a constant push at five
````

Before: `float friction_;`

## Line 12

````cpp
/// times the speed it adds per update.
````

Before: `float friction_;`

## Line 14

````cpp
/// Kept from the original game; nothing reads it.
````

Before: `float angular_friction_;`

## Line 18

````cpp
/// An inactive body at the origin, with Kinetra's default mass and radius and no friction.
````

Before: `PhysicsObject();`

## Line 21

````cpp
/// `mass` is for the contact response between bodies, with no unit beyond its ratio to
````

Before: `explicit PhysicsObject(float mass, float radius, float friction, float rotational_friction,`

## Line 22

````cpp
/// other masses; `radius` is in legacy pixels.
````

Before: `explicit PhysicsObject(float mass, float radius, float friction, float rotational_friction,`

## Line 26

````cpp
/// Adds `force` to the velocity: despite the name it is a change of speed, in legacy
````

Before: `void apply_force(const kinetra::Vec2 &force, float mass);`

## Line 27

````cpp
/// pixels per update. The second argument is ignored; the original game passed half the
````

Before: `void apply_force(const kinetra::Vec2 &force, float mass);`

## Line 28

````cpp
/// mass.
````

Before: `void apply_force(const kinetra::Vec2 &force, float mass);`

## Line 31

````cpp
/// Moves over `delta` updates and then loses `friction_` of its speed per update.
````

Before: `void update(float delta);`

## Line 34

````cpp
/// Twice the radius, in legacy pixels.
````

Before: `float get_diameter() const;`

## Line 39

````cpp
/// The speed at which a gain of `gain` per update settles under this body's friction, in
````

Before: `[[nodiscard]] float settling_speed(float gain) const;`

## Line 40

````cpp
/// the unit of `gain`: every update adds the gain and then takes `friction_` of the speed,
````

Before: `[[nodiscard]] float settling_speed(float gain) const;`

## Line 41

````cpp
/// so it stops growing at `gain * (1 - friction_) / friction_`. Zero for a body without
````

Before: `[[nodiscard]] float settling_speed(float gain) const;`

## Line 42

````cpp
/// friction, whose speed has no such limit.
````

Before: `[[nodiscard]] float settling_speed(float gain) const;`

## Line 47

````cpp
// namespace dotio
````
