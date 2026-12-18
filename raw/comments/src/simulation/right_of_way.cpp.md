# Comments of src/simulation/right_of_way.cpp

Raw material, not published: the comments removed from `src/simulation/right_of_way.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 19

````cpp
// Validates the movers and the tuning once, before anything changes.
````

Before: `const auto pushers = pushing_neighbors(movers, observation);`

## Line 22

````cpp
// Movers that get no right of way in this step: see below.
````

Before: `std::vector<bool> named(movers.size());`

## Line 24

````cpp
// A right of way ends with its window, with the trip it was granted for (a new goal), or
````

Before: `for (std::size_t i = 0; i < std::min(movers.size(), grants_.size()); ++i) {`

## Line 25

````cpp
// when its mover is no longer observed; the indices a shorter span leaves out come last,
````

Before: `for (std::size_t i = 0; i < std::min(movers.size(), grants_.size()); ++i) {`

## Line 26

````cpp
// so the ends stay in mover order.
````

Before: `for (std::size_t i = 0; i < std::min(movers.size(), grants_.size()); ++i) {`

## Line 31

````cpp
// A head-on pair takes turns: when a window passes, the neighbor that could not
````

Before: `if (now >= grant->until && grant->granted.reason == StallReason::opposing_mover)`

## Line 32

````cpp
// clear the holder's leg may get the next one, and the holder makes room instead.
````

Before: `if (now >= grant->until && grant->granted.reason == StallReason::opposing_mover)`

## Line 43

````cpp
// A window that would run past the clock's range lasts to its end instead of wrapping.
````

Before: `const auto end = now > std::numeric_limits<std::uint64_t>::max() - settings.window_steps`

## Line 47

````cpp
// The neighbor a right of way names never holds one itself, or each would be a fixed body
````

Before: `for (const auto &grant : grants_)`

## Line 48

````cpp
// to the other and neither would make room. So a mover gets none while that neighbor holds
````

Before: `for (const auto &grant : grants_)`

## Line 49

````cpp
// one, or while a right of way names it.
````

Before: `for (const auto &grant : grants_)`

## Line 60

````cpp
// A head-on pair is rare and its test sweeps both legs, so only a stalled mover that no
````

Before: `if (!neighbor) {`

## Line 61

````cpp
// neighbor pushes takes it. It validates the input pushing_neighbors() accepted above,
````

Before: `if (!neighbor) {`

## Line 62

````cpp
// so it cannot throw after the ends.
````

Before: `if (!neighbor) {`

## Line 75

````cpp
// namespace kinetra
````
