# Comments of labs/i4sim/include/i4sim/simulation/detail/goals.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/goals.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// Goal changes and goal choices for movers: the one place that gives a mover a new goal,
````

Before: `struct Goals {`

## Line 15

````cpp
/// so everything that depended on the old goal ends with it.
````

Before: `struct Goals {`

## Line 16

````cpp
///
````

Before: `struct Goals {`

## Line 17

````cpp
/// A short-lived view of references that `Simulation` builds for each call; it stores
````

Before: `struct Goals {`

## Line 18

````cpp
/// no state and must not outlive the call. Every `Mover &` argument must be an element of
````

Before: `struct Goals {`

## Line 19

````cpp
/// `fleet.movers`.
````

Before: `struct Goals {`

## Line 27

````cpp
/// The current tick, for retry delays and event ticks.
````

Before: `std::uint64_t tick;`

## Line 30

````cpp
/// Sends `mover` to `destination`: ends its corridor recovery and passing plans, plans
````

Before: `void set(Mover &mover, Vec2 destination);`

## Line 31

````cpp
/// a new route, resets its progress measurement and clears a parking staging goal. A
````

Before: `void set(Mover &mover, Vec2 destination);`

## Line 32

````cpp
/// manual goal stays manual. Without a route the mover becomes unreachable.
````

Before: `void set(Mover &mover, Vec2 destination);`

## Line 34

````cpp
/// The same with `route`, a route to `destination` the caller planned from the mover's
````

Before: `void set(Mover &mover, Vec2 destination, std::vector<Vec2> route);`

## Line 35

````cpp
/// position, such as a departure, which the mover follows instead of a planned one. An
````

Before: `void set(Mover &mover, Vec2 destination, std::vector<Vec2> route);`

## Line 36

````cpp
/// empty `route` plans one.
````

Before: `void set(Mover &mover, Vec2 destination, std::vector<Vec2> route);`

## Line 39

````cpp
/// A place where `mover` can wait near `destination`: its own parking place when that
````

Before: `Vec2 holding_position(const Mover &mover, Vec2 destination) const;`

## Line 40

````cpp
/// is reachable, far enough away, (with parking traffic) not on another mover's route
````

Before: `Vec2 holding_position(const Mover &mover, Vec2 destination) const;`

## Line 41

````cpp
/// and, for a mover with a product, not enclosed (`Fleet::enclosed`); otherwise the
````

Before: `Vec2 holding_position(const Mover &mover, Vec2 destination) const;`

## Line 42

````cpp
/// reachable free cell center with the lowest distance-plus-heatmap score that keeps
````

Before: `Vec2 holding_position(const Mover &mover, Vec2 destination) const;`

## Line 43

````cpp
/// clear of other movers, their goals and processing cells, and for a mover with a
````

Before: `Vec2 holding_position(const Mover &mover, Vec2 destination) const;`

## Line 44

````cpp
/// product of `destination` by two mover lengths beyond touching. Falls back to the
````

Before: `Vec2 holding_position(const Mover &mover, Vec2 destination) const;`

## Line 45

````cpp
/// parking place when no cell qualifies.
````

Before: `Vec2 holding_position(const Mover &mover, Vec2 destination) const;`

## Line 48

````cpp
/// True when `mover`, standing at `position`, would block the route of another active
````

Before: `bool parking_conflict(const Mover &mover, Vec2 position) const;`

## Line 49

````cpp
/// mover that is not itself returning to park or staging.
````

Before: `bool parking_conflict(const Mover &mover, Vec2 position) const;`

## Line 52

````cpp
/// With parking traffic on: sends each mover whose return to its parking place would
````

Before: `void coordinate_parking();`

## Line 53

````cpp
/// block another route to a staging place instead, and sends staged movers home once
````

Before: `void coordinate_parking();`

## Line 54

````cpp
/// their parking place is free.
````

Before: `void coordinate_parking();`

## Line 57

````cpp
// namespace i4sim::detail
````
