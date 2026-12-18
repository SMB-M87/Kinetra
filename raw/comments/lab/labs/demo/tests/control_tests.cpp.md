# Comments of labs/demo/tests/control_tests.cpp

Raw material, not published: the comments removed from `labs/demo/tests/control_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// A scripted session of the agent channel on Demo (demo/control.h, SMB-M87/Kinetra#425): it
````

Before: `#include "demo/control.h"`

## Line 2

````cpp
// pauses, steps, sets a row, inspects an agent and runs to a tick, and checks every answer.
````

Before: `#include "demo/control.h"`

## Line 18

````cpp
/// The answers to `lines`, run as the channel runs them: queued, with frames between until
````

Before: `std::vector<std::string> session(demo::ControlledRun &run, kinetra::ControlInterpreter &control,`

## Line 19

````cpp
/// every answer came (at most `frames`).
````

Before: `std::vector<std::string> session(demo::ControlledRun &run, kinetra::ControlInterpreter &control,`

## Line 41

````cpp
// namespace
````

Before: `TEST_CASE("a scripted Demo session pauses, steps, sets, inspects and runs to a tick") {`

## Line 73

````cpp
// Every command is in the log, and the two changes are swap records at their tick.
````

Before: `int commands = 0, swaps = 0;`

## Line 101

````cpp
// namespace
````

Before: `TEST_CASE("a Demo run-to stops on its tick at any rate and stays there") {`

## Line 114

````cpp
// Paused at the target: later frames run nothing.
````

Before: `for (int frame = 0; frame < 30; ++frame)`

## Line 137

````cpp
// Paused as kinetra_lab::run_controlled starts it.
````

Before: `run.application().time().set_paused(true);`

## Line 158

````cpp
// At 480 UPS a running frame runs four ticks; a step runs one.
````

Before: `REQUIRE(session(stepped, step_control, {"pause", "set demo.simulation.ups 480", "step 25"}).size() == 3);`

## Line 185

````cpp
// D strafes right; the player without input stays where it was.
````

Before: `CHECK(player_position(still) == start);`
