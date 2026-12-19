# Comments of labs/dotio/include/dotio/entities/player.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/entities/player.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 9

````cpp
/// The player: moves along `heading`, regenerates health and mana, and shoots bolts. The
````

Before: `class Player final : public PhysicsObject {`

## Line 10

````cpp
/// Simulation owns it; the Application sets `heading` and calls shoot() from the commands.
````

Before: `class Player final : public PhysicsObject {`

## Line 13

````cpp
/// The world bolts are added to; borrowed, it owns this player.
````

Before: `Simulation *simulation_{};`

## Line 17

````cpp
/// Speed gained per update along a full `heading`, in legacy pixels per update.
````

Before: `float speed{1.0f};`

## Line 19

````cpp
/// Health points: an arrow takes 10, a kamikaze contact 30; at zero the round ends
````

Before: `float health{100.0f};`

## Line 20

````cpp
/// (Simulation::end_round). Regenerates 0.01 per update and is clamped to `max_health`.
````

Before: `float health{100.0f};`

## Line 23

````cpp
/// Mana points: a shot costs 10. Regenerates 0.1 per update, clamped to `max_mana`.
````

Before: `float mana{100.0f};`

## Line 26

````cpp
/// Updates until the next shot is allowed; `max_cooldown` after each shot.
````

Before: `float cooldown{20.0f};`

## Line 29

````cpp
/// Bolt speed added at `max_bullet_kills` kills, in legacy pixels per update; a bolt starts
````

Before: `float bolt_speed{10.0f};`

## Line 30

````cpp
/// at 6 plus this times kills / max_bullet_kills.
````

Before: `float bolt_speed{10.0f};`

## Line 32

````cpp
/// Kills plus one: starts at 1 and stops at max_bullet_kills + 1; reset on death.
````

Before: `int kills{1};`

## Line 35

````cpp
/// Movement input in legacy coordinates (+Y down), each component in [-1, 1].
````

Before: `kinetra::Vec2 heading;`

## Line 42

````cpp
/// Regenerates, counts the cooldown down and accelerates along `heading` over `delta`
````

Before: `void update(float delta);`

## Line 43

````cpp
/// updates. Diagonal input is scaled so it is no faster than straight input.
````

Before: `void update(float delta);`

## Line 46

````cpp
/// Fires a bolt from the player toward `mouse` (legacy pixels) when the cooldown is over
````

Before: `void shoot(const kinetra::Vec2 mouse, const bool invulnerable);`

## Line 47

````cpp
/// and at least 10 mana is left. When `invulnerable` (the invulnerable debug mode) it costs
````

Before: `void shoot(const kinetra::Vec2 mouse, const bool invulnerable);`

## Line 48

````cpp
/// no mana.
````

Before: `void shoot(const kinetra::Vec2 mouse, const bool invulnerable);`

## Line 51

````cpp
// namespace dotio
````
