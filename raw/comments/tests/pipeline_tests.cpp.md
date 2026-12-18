# Comments of tests/pipeline_tests.cpp

Raw material, not published: the comments removed from `tests/pipeline_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for kinetra::Pipeline, kinetra::Every and kinetra::SystemTimes
````

Before: `#include <kinetra/simulation/pipeline.h>`

## Line 2

````cpp
// (include/kinetra/simulation/pipeline.h).
````

Before: `#include <kinetra/simulation/pipeline.h>`

## Line 17

````cpp
/// The context of the test ticks: a log of what ran, in order, and what one system tells
````

Before: `struct Tick {`

## Line 18

````cpp
/// the caller.
````

Before: `struct Tick {`

## Line 24

````cpp
/// Writes its letter to the log, so a case can read the order.
````

Before: `template <char Letter> struct Mark {`

## Line 29

````cpp
/// Counts its own runs and writes the count: state that a system keeps between ticks.
````

Before: `struct Counter {`

## Line 35

````cpp
/// Writes to the context that it ran, as a lab's decision system does.
````

Before: `struct Decide {`

## Line 40

````cpp
/// Throws on every run.
````

Before: `struct Fails {`

## Line 45

````cpp
/// A context that no test system accepts.
````

Before: `struct OtherContext {};`

## Line 48

````cpp
/// A hook that writes its calls to the same log the systems write to, so their order
````

Before: `struct LogHook {`

## Line 49

````cpp
/// against the systems is visible.
````

Before: `struct LogHook {`

## Line 56

````cpp
/// A LogHook that also has start(), which writes "start" to the same log.
````

Before: `struct StartingHook {`

## Line 64

````cpp
/// A clock that a case steps by hand: now() returns the time it was set to.
````

Before: `struct HandClock {`

## Line 72

````cpp
/// A system that moves a HandClock on by its own cost while it runs, as real work takes
````

Before: `template <int Microseconds> struct Costs {`

## Line 73

````cpp
/// time on a real clock.
````

Before: `template <int Microseconds> struct Costs {`

## Line 82

````cpp
/// Ticks `count` times and returns, per tick, whether the wrapped system ran.
````

Before: `template <class Wrapped> std::vector<bool> runs_of(Wrapped &every, int count) {`

## Line 92

````cpp
// namespace
````

Before: `static_assert(kinetra::TickSystem<Mark<'a'>, Tick>);`
