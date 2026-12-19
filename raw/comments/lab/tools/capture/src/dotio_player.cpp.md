# Comments of tools/capture/src/dotio_player.cpp

Raw material, not published: the comments removed from `tools/capture/src/dotio_player.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// Whether `enemy` is alive, simulated and with its center on screen for `camera`, at least
````

Before: `bool on_screen(const dotio::Enemy &enemy, const kinetra::Camera2D &camera, float margin = 0) {`

## Line 11

````cpp
/// `margin` logical pixels away from every edge of the window.
````

Before: `bool on_screen(const dotio::Enemy &enemy, const kinetra::Camera2D &camera, float margin = 0) {`

## Line 20

````cpp
/// Whether a bolt flies from `from` to `to` without meeting a wall cell or a crate, which
````

Before: `bool clear_shot(const dotio::Simulation &world, kinetra::Vec2 from, kinetra::Vec2 to) {`

## Line 21

````cpp
/// stops a bolt that comes within the bolt's radius of it (World::UpdateBolts).
````

Before: `bool clear_shot(const dotio::Simulation &world, kinetra::Vec2 from, kinetra::Vec2 to) {`

## Line 31

````cpp
// namespace
````

Before: `float dotio_bolt_speed(const dotio::Player &player) {`

## Line 55

````cpp
// Speeds within 1e-4 px²/tick² of each other count as equal: Dotio's bolts fly at 6 px per
````

Before: `constexpr float equal_speed_tolerance = 1e-4f;`

## Line 56

````cpp
// tick and more, so the margin only keeps the quadratic formula off a vanishing divisor.
````

Before: `constexpr float equal_speed_tolerance = 1e-4f;`

## Line 72

````cpp
// A pointer stays inside its window, also when the lead runs off screen.
````

Before: `return kinetra::Vec2{std::clamp(screen.x, 0.f, camera.viewport.x),`

## Line 83

````cpp
// namespace capture
````
