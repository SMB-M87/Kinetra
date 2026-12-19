# Comments of labs/evo/tests/saves_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/saves_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Evo's saved generations and worlds in a run's store (evo/saves.h): their names sort by age,
````

Before: `#include "evo/archive.h"`

## Line 2

````cpp
// and what is saved reads back as it was.
````

Before: `#include "evo/archive.h"`

## Line 16

````cpp
/// A small meadow of grazers of two tribes and a hunter, each a random brain, run 2 seconds.
````

Before: `evo::World small_world(std::uint32_t seed) {`

## Line 26

````cpp
// namespace
````

Before: `TEST_CASE("saved generations and worlds are named under evo/ so that a run's entries sort by age") {`

## Line 67

````cpp
// A world of an old run, then generations of two later runs, in a budget of two entries' room:
````

Before: `kinetra_lab::MemoryStore store;`

## Line 68

````cpp
// the old run's world is the oldest, and it is what goes.
````

Before: `kinetra_lab::MemoryStore store;`

## Line 92

````cpp
/// A store whose backend has no room for any write, as a full browser storage.
````

Before: `class FullStore final : public kinetra_lab::Store {`

## Line 100

````cpp
// namespace
````

Before: `TEST_CASE("a save into a store with no room for it says so with an empty name") {`
