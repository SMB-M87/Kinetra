# Comments of labs/demo/src/world/showcase_runner.cpp

Raw material, not published: the comments removed from `labs/demo/src/world/showcase_runner.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
// Start the first legs now, so the goals show before the first tick.
````

Before: `advance(0, agents, passing);`

## Line 30

````cpp
// Slot assignment (#247, step 12): the script reads where the agents stand, and with
````

Before: `SlotKeeping keeping;`

## Line 31

````cpp
// reciprocal avoidance, whose preferred velocity a slot's velocity can be, they track their
````

Before: `SlotKeeping keeping;`

## Line 32

````cpp
// slots by velocity; legacy steering seeks a point, so its agents keep their legs.
````

Before: `SlotKeeping keeping;`

## Line 48

````cpp
// The agent holds at its slot, so its goal, its target and a switch turned off follow it.
````

Before: `if (tick.slot_velocities[i])`

## Line 56

````cpp
// A new goal ends the passing plan agreed for the old one, as a user's command does.
````

Before: `for (const auto index : showcase_->update(dt, agents, keeping))`

## Line 60

````cpp
// namespace demo
````
