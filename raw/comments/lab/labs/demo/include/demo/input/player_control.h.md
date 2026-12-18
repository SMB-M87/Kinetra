# Comments of labs/demo/include/demo/input/player_control.h

Raw material, not published: the comments removed from `labs/demo/include/demo/input/player_control.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 7

````cpp
/// Player intent, independent of keyboard bindings and windowing.
````

Before: `struct PlayerControl {`

## Line 9

````cpp
/// Wanted direction of travel in world axes (Y up); it is normalized before use, so
````

Before: `kinetra::Vec2 direction{};`

## Line 10

````cpp
/// only its direction counts. Zero stands still.
````

Before: `kinetra::Vec2 direction{};`

## Line 12

````cpp
/// Rotate counterclockwise or clockwise; both cancel.
````

Before: `bool turn_left{}, turn_right{};`

## Line 16

````cpp
// namespace demo
````
