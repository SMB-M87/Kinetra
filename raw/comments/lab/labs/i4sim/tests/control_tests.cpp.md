# Comments of labs/i4sim/tests/control_tests.cpp

Raw material, not published: the comments removed from `labs/i4sim/tests/control_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// A scripted session of the agent channel on i4sim (i4sim/control.h, SMB-M87/Kinetra#425): it
````

Before: `#include "i4sim/control.h"`

## Line 2

````cpp
// pauses, steps, sets a row, runs to a tick, inspects a mover, sends input, and checks every
````

Before: `#include "i4sim/control.h"`

## Line 3

````cpp
// answer.
````

Before: `#include "i4sim/control.h"`

## Line 20

````cpp
/// The answers to `lines`, run as the channel runs them: queued, with frames between until
````

Before: `std::vector<std::string> session(i4sim::ControlledRun &run, kinetra::ControlInterpreter &control,`

## Line 21

````cpp
/// every answer came (at most `frames`).
````

Before: `std::vector<std::string> session(i4sim::ControlledRun &run, kinetra::ControlInterpreter &control,`

## Line 37

````cpp
// namespace
````

Before: `TEST_CASE("a scripted i4sim session pauses, steps, sets, runs to a tick, inspects a mover and sends input") {`

## Line 56

````cpp
// The same mover by its index: the same details, only the object's words differ.
````

Before: `CHECK(answers[3].substr(answers[3].find(R"("title")")) ==`

## Line 89

````cpp
// A step after the run-to still runs exactly its ticks.
````

Before: `CHECK(session(run, control, {"step 2"}).front() ==`
