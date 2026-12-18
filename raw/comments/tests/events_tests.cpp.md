# Comments of tests/events_tests.cpp

Raw material, not published: the comments removed from `tests/events_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for kinetra::EventLog (include/kinetra/simulation/events.h) and
````

Before: `#include <kinetra/simulation/contacts.h>`

## Line 2

````cpp
// kinetra::ContactTracker (include/kinetra/simulation/contacts.h).
````

Before: `#include <kinetra/simulation/contacts.h>`

## Line 24

````cpp
/// An application's event: what happened in which tick.
````

Before: `struct Event {`

## Line 37

````cpp
/// The contacts of a tick as i4sim finds them before this tracker: a pair started when a
````

Before: `struct SortedSearch {`

## Line 38

````cpp
/// sorted search of the previous tick's pairs does not find it. The reference the tracker's
````

Before: `struct SortedSearch {`

## Line 39

````cpp
/// started() is compared with.
````

Before: `struct SortedSearch {`

## Line 50

````cpp
// namespace
````

Before: `TEST_CASE("an event log records from the start, in the order of add") {`

## Line 206

````cpp
// Movers 0..9 against each other and against borders numbered from 10, as i4sim numbers
````

Before: `constexpr std::size_t movers = 10;`

## Line 207

````cpp
// them; each tick a random subset of pairs touches.
````

Before: `constexpr std::size_t movers = 10;`

## Line 244

````cpp
// The run has contacts that start, go on and end.
````

Before: `CHECK(started_total > 200);`
