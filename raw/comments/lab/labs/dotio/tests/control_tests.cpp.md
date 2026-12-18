# Comments of labs/dotio/tests/control_tests.cpp

Raw material, not published: the comments removed from `labs/dotio/tests/control_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// A scripted session of the agent channel on Dotio (dotio/control.h, SMB-M87/Kinetra#425): it
````

Before: `#include "dotio/control.h"`

## Line 2

````cpp
// pauses, steps, sets a row, runs to a tick, inspects an enemy, and checks every answer.
````

Before: `#include "dotio/control.h"`

## Line 15

````cpp
/// The answers to `lines`, run as the channel runs them: queued, with frames between until
````

Before: `std::vector<std::string> session(dotio::ControlledRun &run, kinetra::ControlInterpreter &control,`

## Line 16

````cpp
/// every answer came (at most `frames`).
````

Before: `std::vector<std::string> session(dotio::ControlledRun &run, kinetra::ControlInterpreter &control,`

## Line 32

````cpp
// namespace
````

Before: `TEST_CASE("a scripted Dotio session pauses, steps, sets, runs to a tick and inspects an enemy") {`

## Line 40

````cpp
// Enemy 0-1 comes at tick 123 on seed 42 (the `--inspect` trace's test, labs/dotio/CMakeLists.txt).
````

Before: `const auto answers =`

## Line 98

````cpp
// Refused as text that names no enemy, not looked up as some other enemy.
````

Before: `CHECK(answer.starts_with(`
