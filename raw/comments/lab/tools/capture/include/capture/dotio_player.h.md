# Comments of tools/capture/include/capture/dotio_player.h

Raw material, not published: the comments removed from `tools/capture/include/capture/dotio_player.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// What the scripted player of the Dotio captures sees: the enemy to shoot at and where to
````

Before: `#include "dotio/application.h"`

## Line 3

````cpp
// aim, read from the world of the running session.
````

Before: `#include "dotio/application.h"`

## Line 11

````cpp
/// The enemy the player shoots at: the nearest live enemy that is on screen for `camera`
````

Before: `dotio::Enemy *dotio_target(dotio::Application &application, const kinetra::Camera2D &camera);`

## Line 12

````cpp
/// and that a bolt can reach in a straight line. No wall cell lies between it and the
````

Before: `dotio::Enemy *dotio_target(dotio::Application &application, const kinetra::Camera2D &camera);`

## Line 13

````cpp
/// player, the sight line the enemies' own AI uses, and no crate, because crates stop
````

Before: `dotio::Enemy *dotio_target(dotio::Application &application, const kinetra::Camera2D &camera);`

## Line 14

````cpp
/// bolts. Null when there is no such enemy. The pointer is valid until the session advances.
````

Before: `dotio::Enemy *dotio_target(dotio::Application &application, const kinetra::Camera2D &camera);`

## Line 17

````cpp
/// Where a bolt fired now at `bolt_speed` meets a target at `offset` from the shooter that
````

Before: `kinetra::Vec2 lead_offset(kinetra::Vec2 offset, kinetra::Vec2 velocity, float bolt_speed);`

## Line 18

````cpp
/// moves on at `velocity`, relative to the shooter. Lengths in legacy pixels, speeds in
````

Before: `kinetra::Vec2 lead_offset(kinetra::Vec2 offset, kinetra::Vec2 velocity, float bolt_speed);`

## Line 19

````cpp
/// legacy pixels per tick. Returns `offset` when the bolt cannot catch the target or would
````

Before: `kinetra::Vec2 lead_offset(kinetra::Vec2 offset, kinetra::Vec2 velocity, float bolt_speed);`

## Line 20

````cpp
/// need more than `longest_lead_ticks`, so the shot goes at the target itself.
````

Before: `kinetra::Vec2 lead_offset(kinetra::Vec2 offset, kinetra::Vec2 velocity, float bolt_speed);`

## Line 23

````cpp
/// Speed of the bolt `player` fires now, in legacy pixels per tick: it grows with the
````

Before: `float dotio_bolt_speed(const dotio::Player &player);`

## Line 24

````cpp
/// player's kills, as in dotio::Player::Shoot.
````

Before: `float dotio_bolt_speed(const dotio::Player &player);`

## Line 27

````cpp
/// Longest flight a shot is led for, in ticks of 1/60 s: beyond it the enemy has turned
````

Before: `inline constexpr float longest_lead_ticks = 90;`

## Line 28

````cpp
/// long before the bolt arrives.
````

Before: `inline constexpr float longest_lead_ticks = 90;`

## Line 31

````cpp
/// The screen point, in logical window pixels inside `camera`'s viewport, the player aims at
````

Before: `std::optional<kinetra::Vec2> dotio_aim(dotio::Application &application, const kinetra::Camera2D &camera);`

## Line 32

````cpp
/// to hit dotio_target() with a bolt fired now; empty when no enemy is in sight. Read it
````

Before: `std::optional<kinetra::Vec2> dotio_aim(dotio::Application &application, const kinetra::Camera2D &camera);`

## Line 33

````cpp
/// between two advances of the session, when the camera is on the player.
````

Before: `std::optional<kinetra::Vec2> dotio_aim(dotio::Application &application, const kinetra::Camera2D &camera);`

## Line 36

````cpp
/// Whether an enemy in its Recover state (out of ammunition and on its way to shelter, or
````

Before: `bool dotio_recovery_in_view(dotio::Application &application, const kinetra::Camera2D &camera, float margin);`

## Line 37

````cpp
/// reloading there) is on screen for `camera`, at least `margin` logical pixels away from
````

Before: `bool dotio_recovery_in_view(dotio::Application &application, const kinetra::Camera2D &camera, float margin);`

## Line 38

````cpp
/// every edge of the window. A margin keeps an enemy that is about to leave the view from
````

Before: `bool dotio_recovery_in_view(dotio::Application &application, const kinetra::Camera2D &camera, float margin);`

## Line 39

````cpp
/// counting.
````

Before: `bool dotio_recovery_in_view(dotio::Application &application, const kinetra::Camera2D &camera, float margin);`

## Line 41

````cpp
// namespace capture
````
