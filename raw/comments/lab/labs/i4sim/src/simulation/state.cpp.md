# Comments of labs/i4sim/src/simulation/state.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/state.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// What each part of the simulation changes while it runs, as state text, for the snapshot
````

Before: `#include "state.h"`

## Line 2

````cpp
// (Simulation::store(), SMB-M87/Kinetra#426). Each part stores only what its construction from
````

Before: `#include "state.h"`

## Line 3

````cpp
// the blueprint and the motion settings does not give back; what only shows or diagnoses (the
````

Before: `#include "state.h"`

## Line 4

````cpp
// event log, the kept steering inputs, the aids) and what each tick refills before it reads it
````

Before: `#include "state.h"`

## Line 5

````cpp
// (scratch lists, caches over the movers' bounds) is not stored.
````

Before: `#include "state.h"`

## Line 37

````cpp
/// Throws unless `count`, read from a state, is `expected`: a state of another blueprint.
````

Before: `void check_count(std::size_t count, std::size_t expected, const char *what) {`

## Line 43

````cpp
/// The largest queue a blueprint allows (load_blueprint's limit).
````

Before: `constexpr std::size_t most_queue = 100000;`

## Line 46

````cpp
/// `index`, checked to name one of `count` things.
````

Before: `std::size_t checked(std::size_t index, std::size_t count, const char *what) {`

## Line 82

````cpp
// Of the steering forces only the acceleration carries into a later tick (MoveMovers reads
````

Before: `out.line("forces") << m.forces.acceleration;`

## Line 83

````cpp
// it); the rest is a diagnosis each steering solve refills for the forces view and the aids.
````

Before: `out.line("forces") << m.forces.acceleration;`

## Line 93

````cpp
// The shape, the motion and the extents come from the blueprint, as built.
````

Before: `const auto built = m.body;`

## Line 121

````cpp
// namespace
````

Before: `void store_fleet(StateWriter &out, const Fleet &fleet) {`

## Line 227

````cpp
// The engine as the standard library writes it: its numbers, in order. How many differs
````

Before: `std::ostringstream text;`

## Line 228

````cpp
// between libraries (libstdc++ adds the position to the 624 words, libc++ does not), so
````

Before: `std::ostringstream text;`

## Line 229

````cpp
// the list keeps its count; a snapshot restores with the library that wrote it.
````

Before: `std::ostringstream text;`

## Line 264

````cpp
// std::mt19937's state as the standard library wrote it.
````

Before: `for (const auto word : in.list<std::uint64_t>("random", 1000))`

## Line 276

````cpp
// At most the blueprint files' largest queue.
````

Before: `p.queue.resize(checked(in.value<std::size_t>(), most_queue + 1, "producer queue length"));`

## Line 389

````cpp
// namespace
````

Before: `void MoveMovers::store_state(StateWriter &out) const {`

## Line 415

````cpp
// namespace i4sim::detail
````
