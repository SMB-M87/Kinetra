# Comments of src/simulation/state.cpp

Raw material, not published: the comments removed from `src/simulation/state.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// The store_state() and restore_state() of the simulation's mechanisms (state_text.h). Each
````

Before: `#include <kinetra/simulation/state_text.h>`

## Line 2

````cpp
// writes what changes while running and reads it back, checking every value it can.
````

Before: `#include <kinetra/simulation/state_text.h>`

## Line 4

````cpp
// The header this file implements; the mechanisms below declare what it defines for them.
````

Before: `#include <kinetra/simulation/state_text.h>`

## Line 38

````cpp
// Pairs as ContactTracker::update() leaves them: each with first < second, sorted, unique.
````

Before: `std::vector<ContactPair> read_pairs(StateReader &in, std::string_view tag) {`

## Line 83

````cpp
// namespace
````

Before: `void ContactTracker::store_state(StateWriter &out) const {`

## Line 85

````cpp
// Contacts: what the last update() touched, started and ended. The previous tick's pairs are
````

Before: `void ContactTracker::store_state(StateWriter &out) const {`

## Line 86

````cpp
// swapped in by the next update(), so they are not part of the state.
````

Before: `void ContactTracker::store_state(StateWriter &out) const {`

## Line 159

````cpp
// Stalls: a track per mover. progress_ is the scratch the overload with movers fills anew.
````

Before: `void StallDetector::store_state(StateWriter &out) const {`

## Line 277

````cpp
// The grid: its blocked cells and weights on one line each, as both can change after
````

Before: `void WeightedGrid::store_state(StateWriter &out) const {`

## Line 278

````cpp
// construction. Its size is the rule it was built with, so it must match.
````

Before: `void WeightedGrid::store_state(StateWriter &out) const {`

## Line 376

````cpp
// namespace kinetra
````
