# Comments of tests/log_tests.cpp

Raw material, not published: the comments removed from `tests/log_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for kinetra::Log and its sinks (include/kinetra/simulation/log.h).
````

Before: `#include <kinetra/simulation/events.h>`

## Line 30

````cpp
/// A sink that counts the records it was given.
````

Before: `class CountingSink final : public LogSink {`

## Line 37

````cpp
// namespace
````

Before: `TEST_CASE("level names read back as the same level, and nothing else reads as one") {`

## Line 88

````cpp
// A prefix covers only whole parts: "simulation" does not cover "simulations".
````

Before: `CHECK(log.level("simulations") == LogLevel::warn);`

## Line 92

````cpp
// Setting a category again replaces its level; the default moves only the others.
````

Before: `log.set_level("simulation", LogLevel::trace);`

## Line 249

````cpp
// Only the part not yet written.
````

Before: `events.add({3, "contact"});`

## Line 256

````cpp
// Tests written by a tester session from the contract in log.h, not from the implementation.
````

Before: `namespace {`

## Line 259

````cpp
/// A stream buffer that keeps what is written and counts how often the stream flushed it.
````

Before: `class FlushCountingBuffer final : public std::stringbuf {`

## Line 271

````cpp
/// A sink whose write() always throws.
````

Before: `class ThrowingSink final : public LogSink {`

## Line 277

````cpp
// namespace
````

Before: `TEST_CASE("a readable line stays one line when the message, category or a key holds a line break") {`
