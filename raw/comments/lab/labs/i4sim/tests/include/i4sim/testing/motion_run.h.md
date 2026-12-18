# Comments of labs/i4sim/tests/include/i4sim/testing/motion_run.h

Raw material, not published: the comments removed from `labs/i4sim/tests/include/i4sim/testing/motion_run.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// One headless run under one motion configuration and what it counts, shared by the motion
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 3

````cpp
// benchmark and the sweep, so both report a run by the same definitions.
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 22

````cpp
/// What a run does besides its ticks.
````

Before: `struct MotionRunOptions {`

## Line 24

````cpp
/// Ticks to run at most.
````

Before: `std::uint64_t ticks{};`

## Line 26

````cpp
/// Ticks left out of throughput and waiting, so that they measure a filled factory (D5):
````

Before: `std::uint64_t warmup_ticks{};`

## Line 27

````cpp
/// the measured time starts after this many ticks.
````

Before: `std::uint64_t warmup_ticks{};`

## Line 29

````cpp
/// Keep the event log in the result.
````

Before: `bool keep_events{};`

## Line 31

````cpp
/// Check i4sim's invariants after every tick (InvariantChecker); off for timing alone.
````

Before: `bool check_invariants{};`

## Line 33

````cpp
/// The run's log, or null: after every tick its time, and the tick's events as
````

Before: `kinetra::Log *log{};`

## Line 34

````cpp
/// `i4sim.events` (i4sim::log_entry()).
````

Before: `kinetra::Log *log{};`

## Line 38

````cpp
/// The outcome of one run: the benchmark's columns but the floor and the seed.
````

Before: `struct MotionRun {`

## Line 41

````cpp
/// Summed changes in commanded acceleration, millimeters per step squared.
````

Before: `double acceleration_change{};`

## Line 46

````cpp
/// Ticks run: fewer than asked when the blueprint's time cap ends the run first.
````

Before: `std::uint64_t ticks{};`

## Line 48

````cpp
/// SAFETY STOP's every cut, in mover-ticks, and those of a negligible length
````

Before: `std::uint64_t safety_cuts{}, negligible_cuts{};`

## Line 49

````cpp
/// (`MotionStep::safety_cuts()`).
````

Before: `std::uint64_t safety_cuts{}, negligible_cuts{};`

## Line 51

````cpp
/// The causes of #245's baseline, in mover- and pair-ticks: of `safety_stop_ticks`, those a
````

Before: `std::uint64_t border_stop_ticks{}, infeasible_stop_ticks{}, border_contact_ticks{}, infeasible_solves{};`

## Line 52

````cpp
/// border cut and those after an infeasible solve of the mover's reciprocal avoidance
````

Before: `std::uint64_t border_stop_ticks{}, infeasible_stop_ticks{}, border_contact_ticks{}, infeasible_solves{};`

## Line 53

````cpp
/// (`MotionStep::border_safety_stop_ticks()`); of `contact_ticks`, those of a mover with a
````

Before: `std::uint64_t border_stop_ticks{}, infeasible_stop_ticks{}, border_contact_ticks{}, infeasible_solves{};`

## Line 54

````cpp
/// border; and the mover-ticks whose reciprocal avoidance was infeasible
````

Before: `std::uint64_t border_stop_ticks{}, infeasible_stop_ticks{}, border_contact_ticks{}, infeasible_solves{};`

## Line 55

````cpp
/// (`MotionStep::infeasible_solves()`).
````

Before: `std::uint64_t border_stop_ticks{}, infeasible_stop_ticks{}, border_contact_ticks{}, infeasible_solves{};`

## Line 57

````cpp
/// Mover-ticks in which guaranteed avoidance had a pair outside the guarantee
````

Before: `std::uint64_t unguarded_solves{};`

## Line 58

````cpp
/// (`MotionStep::unguarded_solves()`); zero without it.
````

Before: `std::uint64_t unguarded_solves{};`

## Line 60

````cpp
/// Ticks run after the warm-up, and over them: products completed per simulated hour,
````

Before: `std::uint64_t measured_ticks{};`

## Line 61

````cpp
/// zero without such ticks; mover-seconds waiting by displacement
````

Before: `std::uint64_t measured_ticks{};`

## Line 62

````cpp
/// (`FlowMetrics::waiting_by_displacement()`); and mover-seconds with an active goal.
````

Before: `std::uint64_t measured_ticks{};`

## Line 65

````cpp
/// Violations of each invariant, in the order of `invariants` (InvariantChecker), and the
````

Before: `std::array<std::uint64_t, 3> violations{};`

## Line 66

````cpp
/// first one's tick and description; zero and empty when they were not checked.
````

Before: `std::array<std::uint64_t, 3> violations{};`

## Line 70

````cpp
/// Wall-clock time of the ticks, the flow metrics, the acceleration sum and the invariant
````

Before: `double seconds{};`

## Line 71

````cpp
/// checks, in seconds.
````

Before: `double seconds{};`

## Line 73

````cpp
/// The event log, only when the run was asked to keep it.
````

Before: `std::vector<SimulationEvent> events;`

## Line 77

````cpp
/// Runs `blueprint` with `seed` under `settings` as `options` ask, with the event log recorded,
````

Before: `MotionRun run_motion(Blueprint blueprint, std::uint32_t seed, const MotionSettings &settings,`

## Line 78

````cpp
/// which the passing and contact counts read. Throws what `Simulation` and
````

Before: `MotionRun run_motion(Blueprint blueprint, std::uint32_t seed, const MotionSettings &settings,`

## Line 79

````cpp
/// `configure_motion()` throw for invalid input. Thread-safe for distinct calls: a run shares
````

Before: `MotionRun run_motion(Blueprint blueprint, std::uint32_t seed, const MotionSettings &settings,`

## Line 80

````cpp
/// no state with another.
````

Before: `MotionRun run_motion(Blueprint blueprint, std::uint32_t seed, const MotionSettings &settings,`

## Line 84

````cpp
/// Ticks per second of a run, rounded; 0 for a run that took no measurable time.
````

Before: `long long ticks_per_second(const MotionRun &run);`

## Line 87

````cpp
/// Writes `field` as one CSV field, quoted when it holds a comma, a quote or a line break.
````

Before: `void write_csv_field(std::ostream &out, std::string_view field);`

## Line 90

````cpp
/// Writes every recorded event of one run as CSV, so a contact or a passing plan can be
````

Before: `void write_events(const std::filesystem::path &file, std::span<const SimulationEvent> events);`

## Line 91

````cpp
/// replayed from its blueprint, seed and tick. Throws std::runtime_error when the file cannot
````

Before: `void write_events(const std::filesystem::path &file, std::span<const SimulationEvent> events);`

## Line 92

````cpp
/// be written.
````

Before: `void write_events(const std::filesystem::path &file, std::span<const SimulationEvent> events);`

## Line 94

````cpp
// namespace i4sim::test
````
