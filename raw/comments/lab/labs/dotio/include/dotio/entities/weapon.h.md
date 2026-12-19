# Comments of labs/dotio/include/dotio/entities/weapon.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/entities/weapon.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 4

````cpp
/// An enemy's bow: the arrows it fired since its last reload and the cooldown until it may
````

Before: `class Weapon {`

## Line 5

````cpp
/// shoot or reload again. A plain value; the enemy's AI states decide when to fire, reload
````

Before: `class Weapon {`

## Line 6

````cpp
/// and start a cooldown.
````

Before: `class Weapon {`

## Line 9

````cpp
/// Arrows one reload holds.
````

Before: `static constexpr int capacity = 10;`

## Line 12

````cpp
/// Arrows fired since the last reload, counted from 1 as the original game did; capacity
````

Before: `int arrows_fired() const { return arrows_fired_; }`

## Line 13

````cpp
/// means empty.
````

Before: `int arrows_fired() const { return arrows_fired_; }`

## Line 15

````cpp
/// Seconds until the next shot or reload step.
````

Before: `float cooldown() const { return cooldown_; }`

## Line 17

````cpp
/// Ten arrows fired since the last reload.
````

Before: `bool empty() const { return arrows_fired_ >= capacity; }`

## Line 19

````cpp
/// At most one arrow left to reload.
````

Before: `bool reloaded() const { return arrows_fired_ <= 1; }`

## Line 21

````cpp
/// Arrows fired since the last reload as a fraction of the capacity.
````

Before: `float used_ratio() const { return static_cast<float>(arrows_fired_) / static_cast<float>(capacity); }`

## Line 24

````cpp
/// Counts one arrow fired.
````

Before: `void fire() { ++arrows_fired_; }`

## Line 26

````cpp
/// Reloads two arrows.
````

Before: `void reload_two() { arrows_fired_ -= 2; }`

## Line 28

````cpp
/// Full again, with one arrow counted as fired.
````

Before: `void refill() { arrows_fired_ = 1; }`

## Line 30

````cpp
/// Starts a cooldown of `seconds`.
````

Before: `void start_cooldown(float seconds) { cooldown_ = seconds; }`

## Line 32

````cpp
/// Counts the cooldown down by `seconds`, not below zero.
````

Before: `void count_down(float seconds) {`

## Line 44

````cpp
// namespace dotio
````
