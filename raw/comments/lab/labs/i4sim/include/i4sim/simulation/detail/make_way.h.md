# Comments of labs/i4sim/include/i4sim/simulation/detail/make_way.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/make_way.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// Advances temporary parking trips based on episodes from StallDetector.
````

Before: `class MakeWay {`

## Line 18

````cpp
/// Advances existing trips, then considers new requests if enabled.
````

Before: `void update(Goals &goals, std::span<const Product> products, const Shuttle &shuttle,`

## Line 22

````cpp
/// True if the route avoids currently enabled zones and their reserved exits,
````

Before: `static bool traffic_clear(const Goals &goals, const Mover &mover, std::span<const Vec2> route);`

## Line 23

````cpp
/// or withdraws outward from an area the mover already overlaps.
````

Before: `static bool traffic_clear(const Goals &goals, const Mover &mover, std::span<const Vec2> route);`

## Line 25

````cpp
/// True if dropping a waypoint keeps the new first leg clear of live footprints
````

Before: `static bool shortcut_clear(const Goals &goals, const Mover &mover, std::span<const Vec2> remaining);`

## Line 26

````cpp
/// and the remaining route clear of traffic reservations. The caller checks static
````

Before: `static bool shortcut_clear(const Goals &goals, const Mover &mover, std::span<const Vec2> remaining);`

## Line 27

````cpp
/// floor clearance of the new leg. `remaining` must contain at least one point.
````

Before: `static bool shortcut_clear(const Goals &goals, const Mover &mover, std::span<const Vec2> remaining);`

## Line 30

````cpp
/// What changes while it runs, as lines of state text (kinetra/simulation/state_text.h), and
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 31

````cpp
/// back into one built from the same blueprint and settings (Simulation::store()).
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 37

````cpp
/// Per mover whose trip ended while it still yields, the tick since which it stands still on
````

Before: `std::vector<std::optional<std::uint64_t>> ended_;`

## Line 38

````cpp
/// its own: neither driving nor held.
````

Before: `std::vector<std::optional<std::uint64_t>> ended_;`

## Line 40

````cpp
/// Gives a yielding mover back to the factory when it is stranded after its trip ended: it
````

Before: `void release_stranded(Goals &goals);`

## Line 41

````cpp
/// has stood still on its own for `PerTickSettings::stranded` steps, or driven as many without
````

Before: `void release_stranded(Goals &goals);`

## Line 42

````cpp
/// route progress (`RouteProgress::no_progress`). Its way stays blocked, often by the mover it
````

Before: `void release_stranded(Goals &goals);`

## Line 43

````cpp
/// made way for, which in turn waits for it, or by one bound for the place behind it, which
````

Before: `void release_stranded(Goals &goals);`

## Line 44

````cpp
/// it meets nose to nose. Without a product it heads for its parking place; with one,
````

Before: `void release_stranded(Goals &goals);`

## Line 45

````cpp
/// production resumes it. A mover the operator holds is not stranded.
````

Before: `void release_stranded(Goals &goals);`

## Line 48

````cpp
// namespace i4sim::detail
````
