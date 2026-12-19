# Comments of labs/i4sim/tests/include/i4sim/testing/invariants.h

Raw material, not published: the comments removed from `labs/i4sim/tests/include/i4sim/testing/invariants.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// i4sim's invariants, checked after every tick of every run kinetra_bench makes (#243): rules
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 3

````cpp
// that hold for any correct implementation, so that a violation is a failure whatever the
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 4

````cpp
// objective says, and names its run and its tick.
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 17

````cpp
/// The invariants InvariantChecker counts.
````

Before: `enum class Invariant {`

## Line 19

````cpp
/// No two movers touch and no mover touches a border, while SAFETY STOP is on: a contact
````

Before: `overlap,`

## Line 20

````cpp
/// the simulation's contact search found (`MotionStep::contact_ticks()`), one per pair and
````

Before: `overlap,`

## Line 21

````cpp
/// tick. With SAFETY STOP off, contacts are a metric, not a violation.
````

Before: `overlap,`

## Line 23

````cpp
/// Every mover's position, velocity and acceleration are finite and its center lies on the
````

Before: `motion,`

## Line 24

````cpp
/// floor; a mover that touched nothing in the tick moves at most at the top speed and
````

Before: `motion,`

## Line 25

````cpp
/// accelerates at most at the limit. A contact's resolution sets velocities by an impulse,
````

Before: `motion,`

## Line 26

````cpp
/// not by steering, so a mover in contact may exceed them for that tick: contacts are the
````

Before: `motion,`

## Line 27

````cpp
/// overlap invariant's, and with SAFETY STOP off a metric.
````

Before: `motion,`

## Line 29

````cpp
/// Every product opened is open or completed, once: open products have distinct ids,
````

Before: `conservation,`

## Line 30

````cpp
/// the open and completed ones together are as many as the highest id opened so far,
````

Before: `conservation,`

## Line 31

````cpp
/// a mover and the product it carries name each other, and a producer's queue and the
````

Before: `conservation,`

## Line 32

````cpp
/// product it processes name open products assigned to that producer, each in one queue.
````

Before: `conservation,`

## Line 35

````cpp
/// Every Invariant, in its order.
````

Before: `inline constexpr std::array<Invariant, 3> invariants{Invariant::overlap, Invariant::motion,`

## Line 38

````cpp
/// The invariant's name in runs.csv and in a report: `overlap`, `motion`, `conservation`.
````

Before: `std::string_view invariant_name(Invariant invariant);`

## Line 41

````cpp
/// Relative tolerance on the top speed and the acceleration limit: a float vector scaled to a
````

Before: `inline constexpr double limit_tolerance = 1e-5;`

## Line 42

````cpp
/// limit can come out a few units in the last place above it, about 1e-7 of it.
````

Before: `inline constexpr double limit_tolerance = 1e-5;`

## Line 45

````cpp
/// Checks i4sim's invariants on one simulation after every tick, against the motion settings
````

Before: `class InvariantChecker {`

## Line 46

````cpp
/// the run was asked for, not those the simulation reports, so that a simulation that leaves
````

Before: `class InvariantChecker {`

## Line 47

````cpp
/// SAFETY STOP out while its settings say it is on is caught. Counts the violations per
````

Before: `class InvariantChecker {`

## Line 48

````cpp
/// invariant and keeps the first: its tick and what it was. Only reads the simulation.
````

Before: `class InvariantChecker {`

## Line 49

````cpp
/// Thread-safe for distinct instances.
````

Before: `class InvariantChecker {`

## Line 52

````cpp
/// `expected` are the run's motion settings: SAFETY STOP's switch as `safety_stop_on()` reads
````

Before: `InvariantChecker(const MotionSettings &expected, kinetra::Vec2 floor);`

## Line 53

````cpp
/// it, off under guaranteed avoidance, the top speed and the
````

Before: `InvariantChecker(const MotionSettings &expected, kinetra::Vec2 floor);`

## Line 54

````cpp
/// acceleration limit. `floor` is the floor's size in millimeters, positive. The top speed
````

Before: `InvariantChecker(const MotionSettings &expected, kinetra::Vec2 floor);`

## Line 55

````cpp
/// allows for SAFETY STOP's cut move, which takes along the leftover of earlier moves
````

Before: `InvariantChecker(const MotionSettings &expected, kinetra::Vec2 floor);`

## Line 56

````cpp
/// (`RouteProgress::carry`): under half the spacing of floats at the position on each
````

Before: `InvariantChecker(const MotionSettings &expected, kinetra::Vec2 floor);`

## Line 57

````cpp
/// axis, so shorter than that spacing at the floor's far corner (0.98 micrometers on a
````

Before: `InvariantChecker(const MotionSettings &expected, kinetra::Vec2 floor);`

## Line 58

````cpp
/// floor of 8640 mm). Throws std::invalid_argument for a floor that is not positive.
````

Before: `InvariantChecker(const MotionSettings &expected, kinetra::Vec2 floor);`

## Line 61

````cpp
/// Checks the simulation after a tick; always the same simulation, which has as many
````

Before: `void observe(const Simulation &simulation);`

## Line 62

````cpp
/// movers at every observation.
````

Before: `void observe(const Simulation &simulation);`

## Line 65

````cpp
/// Violations of `invariant` so far: contact pair-ticks for `overlap`, mover-ticks for
````

Before: `std::uint64_t violations(Invariant invariant) const { return counts_[std::size_t(invariant)]; }`

## Line 66

````cpp
/// `motion`, ticks for `conservation`.
````

Before: `std::uint64_t violations(Invariant invariant) const { return counts_[std::size_t(invariant)]; }`

## Line 68

````cpp
/// Violations of every invariant together.
````

Before: `std::uint64_t violations() const;`

## Line 70

````cpp
/// The tick of the first violation; none while there was none.
````

Before: `std::optional<std::uint64_t> first_tick() const { return first_tick_; }`

## Line 72

````cpp
/// The first violation for a reader, as `overlap at tick 812: 1 pair touching with SAFETY
````

Before: `const std::string &first_violation() const { return first_; }`

## Line 73

````cpp
/// STOP on`; empty while there was none.
````

Before: `const std::string &first_violation() const { return first_; }`

## Line 84

````cpp
/// The top speed and acceleration with their tolerances, in millimeters per step and per
````

Before: `double top_speed_, top_acceleration_;`

## Line 85

````cpp
/// step squared.
````

Before: `double top_speed_, top_acceleration_;`

## Line 91

````cpp
/// Contact pair-ticks the simulation had counted at the last observation.
````

Before: `std::uint64_t contact_ticks_{};`

## Line 93

````cpp
/// The highest product id opened so far.
````

Before: `std::uint64_t opened_{};`

## Line 95

````cpp
/// Per tick: the open products' ids with their index, sorted, and per open product
````

Before: `std::vector<std::pair<std::uint64_t, std::size_t>> open_;`

## Line 96

````cpp
/// whether a queue named it. Kept for their storage.
````

Before: `std::vector<std::pair<std::uint64_t, std::size_t>> open_;`

## Line 100

````cpp
// namespace i4sim::test
````
