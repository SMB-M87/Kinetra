# Comments of labs/i4sim/tests/snapshot_tests.cpp

Raw material, not published: the comments removed from `labs/i4sim/tests/snapshot_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Tests for i4sim's snapshot (i4sim/simulation/snapshot.h): a simulation stored as its whole
````

Before: `#include "i4sim/blueprint/scenario.h"`

## Line 2

````cpp
// state, restored, goes on as the one that ran on (SMB-M87/Kinetra#426).
````

Before: `#include "i4sim/blueprint/scenario.h"`

## Line 21

````cpp
/// A showcase scene with its scenario applied, as the program starts it.
````

Before: `Simulation showcase(std::string_view name) {`

## Line 30

````cpp
/// "factory": the bundled 1680x960+ floor, the one scene here with producers, with every
````

Before: `Simulation scene_named(const std::string &name) {`

## Line 31

````cpp
/// traffic policy on (right of way, route recovery, the departure check); else a showcase scene.
````

Before: `Simulation scene_named(const std::string &name) {`

## Line 44

````cpp
/// Runs `simulation` with every kind of command between its ticks.
````

Before: `void drive(Simulation &simulation) {`

## Line 46

````cpp
// Products drawn at random before the snapshot, so its random engine is no longer as seeded.
````

Before: `simulation.set_workload(true);`

## Line 58

````cpp
// The workload already holds as many products as there are movers.
````

Before: `CHECK(std::string(error.what()).find("capacity") != std::string::npos);`

## Line 98

````cpp
// namespace
````

Before: `TEST_CASE("an i4sim snapshot restores the simulation, which goes on with the same fingerprints") {`

## Line 116

````cpp
// Stored again, it is the same snapshot: every stored part came back.
````

Before: `CHECK(snapshot_of(again) == text);`

## Line 118

````cpp
// With the workload on, products are drawn at random: the restored engine draws the same.
````

Before: `simulation.set_workload(true);`

## Line 127

````cpp
// What the fingerprint leaves out shows in the whole state.
````

Before: `if (i % 100 == 99)`

## Line 137

````cpp
// A snapshot every 40 ticks catches each part in its passing states: a corridor recovery,
````

Before: `for (const std::string scene : {"factory", "corridor-recovery", "corridor-passing", "junction-crossing",`

## Line 138

````cpp
// a passing plan, a make-way trip, a right-of-way grant, a stall episode, and in the
````

Before: `for (const std::string scene : {"factory", "corridor-recovery", "corridor-passing", "junction-crossing",`

## Line 139

````cpp
// factory products queued, carried and processed.
````

Before: `for (const std::string scene : {"factory", "corridor-recovery", "corridor-passing", "junction-crossing",`

## Line 168

````cpp
// A journal would hold its ticks; the state holds where the run stands.
````

Before: `CHECK(text.find("\nticks ") == std::string::npos);`

## Line 216

````cpp
// Another tick count: a state that is not the stored one, which its fingerprint shows.
````

Before: `{`

## Line 218

````cpp
// The run line: `run <state> <workload> <ups> <ticks> ...`.
````

Before: `const auto at = text.find("\nrun ");`

## Line 229

````cpp
// A state of more movers than the blueprint has.
````

Before: `{`

## Line 241

````cpp
// A blueprint the loader would refuse: its first mover of a producer's model.
````

Before: `{`

## Line 249

````cpp
// Motion settings configure_motion() refuses: a steering profile that does not exist.
````

Before: `{`

## Line 267

````cpp
// The shuttle line: `shuttle <arrived> <members> <mover> ...`.
````

Before: `const auto at = text.find("\nshuttle ");`

## Line 298

````cpp
// Before its first tick, and after single steps while paused.
````

Before: `for (int round = 0; round < 2; ++round) {`
