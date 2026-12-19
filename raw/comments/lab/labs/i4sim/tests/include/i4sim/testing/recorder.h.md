# Comments of labs/i4sim/tests/include/i4sim/testing/recorder.h

Raw material, not published: the comments removed from `labs/i4sim/tests/include/i4sim/testing/recorder.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Records a seeded i4sim run as one comparable line, for the golden and pressure suites.
````

Before: `#include "i4sim/simulation/events.h"`

## Line 3

````cpp
//
````

Before: `#include "i4sim/simulation/events.h"`

## Line 4

````cpp
// The fingerprint depends on exact floating-point results. Builds without fast-math and
````

Before: `#include "i4sim/simulation/events.h"`

## Line 5

````cpp
// without FMA contraction (the x86-64 default) reproduce it. A mismatch in the
````

Before: `#include "i4sim/simulation/events.h"`

## Line 6

````cpp
// fingerprint alone, with equal totals, usually means a changed operation order.
````

Before: `#include "i4sim/simulation/events.h"`

## Line 23

````cpp
/// Advances a simulation and fingerprints every mover's motion after each tick, so a
````

Before: `class Recorder {`

## Line 24

````cpp
/// changed route shows even when the movers end at the same parking places.
````

Before: `class Recorder {`

## Line 27

````cpp
/// Runs one tick and adds the position and velocity of every mover.
````

Before: `void step(Simulation &simulation) {`

## Line 36

````cpp
/// Runs `ticks` steps.
````

Before: `void run(Simulation &simulation, std::uint64_t ticks) {`

## Line 42

````cpp
/// The fingerprint of the trajectory recorded so far.
````

Before: `kinetra::Fingerprint trajectory() const { return trajectory_; }`

## Line 45

````cpp
/// Reduces the totals, the recorded trajectory and the open work to one line.
````

Before: `std::string summary(const Simulation &simulation) const {`

## Line 75

````cpp
/// A fingerprint of a whole event log: every field of every event, in the log's order, so a
````

Before: `inline kinetra::Fingerprint event_log_fingerprint(std::span<const SimulationEvent> events) {`

## Line 76

````cpp
/// changed, added, dropped or reordered event shows. An absent value counts as all ones.
````

Before: `inline kinetra::Fingerprint event_log_fingerprint(std::span<const SimulationEvent> events) {`

## Line 100

````cpp
/// True when KINETRA_PRINT_GOLDEN=1 asks for the current lines.
````

Before: `inline bool print_lines() {`

## Line 106

````cpp
/// Compares the line of a finished scenario with `expected`; a mismatch shows both
````

Before: `inline void check_line(std::string_view name, const std::string &actual, const std::string &expected) {`

## Line 107

````cpp
/// lines. With KINETRA_PRINT_GOLDEN=1 it also prints the line, still comparing.
````

Before: `inline void check_line(std::string_view name, const std::string &actual, const std::string &expected) {`

## Line 113

````cpp
// namespace i4sim::test
````
