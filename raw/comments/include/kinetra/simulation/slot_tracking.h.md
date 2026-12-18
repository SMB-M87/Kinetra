# Comments of include/kinetra/simulation/slot_tracking.h

Raw material, not published: the comments removed from `include/kinetra/simulation/slot_tracking.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 5

````cpp
/// Gains and limits of track_slot().
````

Before: `struct SlotTracking {`

## Line 7

````cpp
/// Rate, per second, at which the offset from the slot closes while the speed stays below
````

Before: `float gain{2};`

## Line 8

````cpp
/// the cap: the offset decays as exp(-gain t) for a slot of steady velocity.
````

Before: `float gain{2};`

## Line 10

````cpp
/// Top speed of the agent; the commanded velocity is capped at it.
````

Before: `float max_speed{1};`

## Line 14

````cpp
/// Velocity for an agent at `position` that holds a slot of a moving formation: the slot's own
````

Before: `Vec2 track_slot(Vec2 position, Vec2 slot, Vec2 slot_velocity, const SlotTracking &settings = {});`

## Line 15

````cpp
/// velocity, plus `settings.gain` times the offset from `position` to `slot`, capped at
````

Before: `Vec2 track_slot(Vec2 position, Vec2 slot, Vec2 slot_velocity, const SlotTracking &settings = {});`

## Line 16

````cpp
/// `settings.max_speed`. It replaces a leg to a point ahead of the slot, which lags behind a
````

Before: `Vec2 track_slot(Vec2 position, Vec2 slot, Vec2 slot_velocity, const SlotTracking &settings = {});`

## Line 17

````cpp
/// turning formation: where the slot moves slower than the cap, the offset closes at the gain's
````

Before: `Vec2 track_slot(Vec2 position, Vec2 slot, Vec2 slot_velocity, const SlotTracking &settings = {});`

## Line 18

````cpp
/// rate and the agent then moves with the slot. Which agent holds which slot is the caller's,
````

Before: `Vec2 track_slot(Vec2 position, Vec2 slot, Vec2 slot_velocity, const SlotTracking &settings = {});`

## Line 19

````cpp
/// for example by min_cost_assignment() on squared distances. Throws std::invalid_argument for
````

Before: `Vec2 track_slot(Vec2 position, Vec2 slot, Vec2 slot_velocity, const SlotTracking &settings = {});`

## Line 20

````cpp
/// nonfinite input, a negative gain or a negative top speed.
````

Before: `Vec2 track_slot(Vec2 position, Vec2 slot, Vec2 slot_velocity, const SlotTracking &settings = {});`

## Line 22

````cpp
// namespace kinetra
````
