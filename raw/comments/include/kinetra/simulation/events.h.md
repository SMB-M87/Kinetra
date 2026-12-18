# Comments of include/kinetra/simulation/events.h

Raw material, not published: the comments removed from `include/kinetra/simulation/events.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// A log of the events of a simulation, of the application's own event type, in the order
````

Before: `template <std::movable Event> class EventLog {`

## Line 14

````cpp
/// they were added.
````

Before: `template <std::movable Event> class EventLog {`

## Line 15

````cpp
///
````

Before: `template <std::movable Event> class EventLog {`

## Line 16

````cpp
/// The systems of a tick add events; counters, an event dump and inspectors read them. The
````

Before: `template <std::movable Event> class EventLog {`

## Line 17

````cpp
/// log only observes: no decision of the simulation reads it, so a run with recording off
````

Before: `template <std::movable Event> class EventLog {`

## Line 18

````cpp
/// gives the same result as one with it on. A log records from the start; stop() pauses it
````

Before: `template <std::movable Event> class EventLog {`

## Line 19

````cpp
/// and start() resumes it, and the events recorded so far stay either way. Building an event
````

Before: `template <std::movable Event> class EventLog {`

## Line 20

````cpp
/// can cost more than the tick needs; add_from() builds one only while the log records.
````

Before: `template <std::movable Event> class EventLog {`

## Line 21

````cpp
///
````

Before: `template <std::movable Event> class EventLog {`

## Line 22

````cpp
/// The log holds its events by value. Its memory grows with every event until clear(); an
````

Before: `template <std::movable Event> class EventLog {`

## Line 23

````cpp
/// application that records a long run clears the log after it read the events, or records
````

Before: `template <std::movable Event> class EventLog {`

## Line 24

````cpp
/// only when asked to.
````

Before: `template <std::movable Event> class EventLog {`

## Line 27

````cpp
/// An empty log that records.
````

Before: `EventLog() = default;`

## Line 30

````cpp
/// Whether add() and add_from() append events.
````

Before: `bool recording() const { return recording_; }`

## Line 32

````cpp
/// Appends the events of later add() and add_from() calls again.
````

Before: `void start() { recording_ = true; }`

## Line 34

````cpp
/// Ignores later add() and add_from() calls until start(); the events so far stay.
````

Before: `void stop() { recording_ = false; }`

## Line 37

````cpp
/// Appends `event` while recording; does nothing otherwise.
````

Before: `void add(Event event) {`

## Line 42

````cpp
/// Appends the event that `make()` returns while recording; does not call `make`
````

Before: `template <class Make>`

## Line 43

````cpp
/// otherwise. An exception from `make` propagates and appends nothing.
````

Before: `template <class Make>`

## Line 51

````cpp
/// The events, oldest first. Valid until the next add(), add_from() or clear().
````

Before: `std::span<const Event> events() const { return events_; }`

## Line 53

````cpp
/// The number of events.
````

Before: `std::size_t size() const { return events_.size(); }`

## Line 55

````cpp
/// Whether the log holds no events.
````

Before: `bool empty() const { return events_.empty(); }`

## Line 57

````cpp
/// Removes every event; recording stays as it is.
````

Before: `void clear() { events_.clear(); }`

## Line 65

````cpp
// namespace kinetra
````
