# Comments of labs/i4sim/tests/include/i4sim/testing/event_counts.h

Raw material, not published: the comments removed from `labs/i4sim/tests/include/i4sim/testing/event_counts.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Counts over a simulation's event log, shared by the pressure suite and the motion
````

Before: `#include "i4sim/simulation/events.h"`

## Line 3

````cpp
// benchmark, so both report passing outcomes by the same definitions.
````

Before: `#include "i4sim/simulation/events.h"`

## Line 15

````cpp
/// Counts the events of `kind`, and for `passing_ended` only those that ended with `end`.
````

Before: `inline std::size_t count(std::span<const SimulationEvent> events, EventKind kind,`

## Line 23

````cpp
/// Passing plans that ended for any reason other than completing.
````

Before: `inline std::size_t cancelled_plans(std::span<const SimulationEvent> events) {`

## Line 29

````cpp
/// Contacts that started while a participant was in a passing plan.
````

Before: `inline std::size_t passing_contacts(std::span<const SimulationEvent> events) {`

## Line 35

````cpp
/// Ticks between two contact starts of the same pair below which both belong to one
````

Before: `inline constexpr std::uint64_t contact_episode_gap_ticks = 500;`

## Line 36

````cpp
/// contact episode.
````

Before: `inline constexpr std::uint64_t contact_episode_gap_ticks = 500;`

## Line 39

````cpp
/// Contact episodes: contact starts of the same mover pair (or mover and border), grouped
````

Before: `inline std::size_t contact_episodes(std::span<const SimulationEvent> events,`

## Line 40

````cpp
/// while less than `gap` ticks lie between one start and the next. A pair that jostles,
````

Before: `inline std::size_t contact_episodes(std::span<const SimulationEvent> events,`

## Line 41

````cpp
/// touching again and again, counts once per episode, however many contacts it starts.
````

Before: `inline std::size_t contact_episodes(std::span<const SimulationEvent> events,`

## Line 57

````cpp
// namespace i4sim::test
````
