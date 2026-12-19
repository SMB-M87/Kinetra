# Comments of labs/i4sim/include/i4sim/simulation/detail/event_log.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/event_log.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 7

````cpp
/// The simulation's event log: Kinetra's log over i4sim's events. Recording only observes:
````

Before: `using EventLog = kinetra::EventLog<SimulationEvent>;`

## Line 8

````cpp
/// no decision reads the log, and a caller that builds an event checks `recording()` first or
````

Before: `using EventLog = kinetra::EventLog<SimulationEvent>;`

## Line 9

````cpp
/// adds it with `add_from()`. A log by itself records from the start; `Simulation` stops its
````

Before: `using EventLog = kinetra::EventLog<SimulationEvent>;`

## Line 10

````cpp
/// own at construction, so recording is opt-in there (`Simulation::record_events`).
````

Before: `using EventLog = kinetra::EventLog<SimulationEvent>;`

## Line 11

````cpp
///
````

Before: `using EventLog = kinetra::EventLog<SimulationEvent>;`

## Line 12

````cpp
/// `events()` holds the passing, contact, stall, make-way, right-of-way and safety-stop events
````

Before: `using EventLog = kinetra::EventLog<SimulationEvent>;`

## Line 13

````cpp
/// recorded so far, oldest first. The log grows without bound while it records. The span is
````

Before: `using EventLog = kinetra::EventLog<SimulationEvent>;`

## Line 14

````cpp
/// valid until the next call that can record (a tick, a goal, a motion change); copy what must
````

Before: `using EventLog = kinetra::EventLog<SimulationEvent>;`

## Line 15

````cpp
/// outlive it.
````

Before: `using EventLog = kinetra::EventLog<SimulationEvent>;`

## Line 17

````cpp
// namespace i4sim::detail
````
