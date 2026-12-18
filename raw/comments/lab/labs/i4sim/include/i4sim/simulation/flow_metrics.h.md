# Comments of labs/i4sim/include/i4sim/simulation/flow_metrics.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/flow_metrics.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// Thresholds that decide when a mover counts as waiting or stuck.
````

Before: `struct FlowLimits {`

## Line 13

````cpp
/// Distance to the destination within which slow motion is the final approach and
````

Before: `float arrival_distance{10};`

## Line 14

````cpp
/// not waiting, in mm.
````

Before: `float arrival_distance{10};`

## Line 16

````cpp
/// Distance by which a mover must get closer to its destination to count as
````

Before: `float progress_distance{10};`

## Line 17

````cpp
/// progress, in mm.
````

Before: `float progress_distance{10};`

## Line 19

````cpp
/// Seconds without progress after which a mover with an active goal counts as stuck,
````

Before: `double stuck_seconds{10};`

## Line 20

````cpp
/// counted in observations, one per step at the step of the observed simulation.
````

Before: `double stuck_seconds{10};`

## Line 22

````cpp
/// The waiting measure by displacement (#243's D7): a window of `waiting_window` seconds
````

Before: `double waiting_window{0.1};`

## Line 23

````cpp
/// of simulated time counts as waiting for a mover that had an active goal, was outside
````

Before: `double waiting_window{0.1};`

## Line 24

````cpp
/// its final approach (`arrival_distance`) at every tick of it and ended it within
````

Before: `double waiting_window{0.1};`

## Line 25

````cpp
/// `waiting_distance` millimeters of where it started it; see kinetra::ProgressWindows.
````

Before: `double waiting_window{0.1};`

## Line 26

````cpp
/// 0.1 s and 1 mm keep the waiting speed of 10 mm/s.
````

Before: `double waiting_window{0.1};`

## Line 31

````cpp
/// Measures traffic flow of one running simulation from its public state.
````

Before: `class FlowMetrics {`

## Line 32

````cpp
///
````

Before: `class FlowMetrics {`

## Line 33

````cpp
/// Call `observe` once after every `Simulation::tick`, always with the same simulation.
````

Before: `class FlowMetrics {`

## Line 34

````cpp
/// A mover has an *active goal* while it is `moving` and not held by the operator. The metrics
````

Before: `class FlowMetrics {`

## Line 35

````cpp
/// only read the simulation, so observing never changes a run.
````

Before: `class FlowMetrics {`

## Line 38

````cpp
/// Throws `std::invalid_argument` when a distance, `stuck_seconds` or
````

Before: `explicit FlowMetrics(FlowLimits limits = {});`

## Line 39

````cpp
/// `waiting_window` is not finite and positive.
````

Before: `explicit FlowMetrics(FlowLimits limits = {});`

## Line 41

````cpp
/// Adds the state after the latest tick. Throws `std::invalid_argument` when the
````

Before: `void observe(const Simulation &simulation);`

## Line 42

````cpp
/// simulation has a different number of movers than the first one observed.
````

Before: `void observe(const Simulation &simulation);`

## Line 44

````cpp
/// Mover-seconds waiting by displacement: the windows of `FlowLimits::waiting_window` in
````

Before: `double waiting_by_displacement() const { return windows_.waiting_seconds(); }`

## Line 45

````cpp
/// which a mover with an active goal, outside its final approach throughout, moved no
````

Before: `double waiting_by_displacement() const { return windows_.waiting_seconds(); }`

## Line 46

````cpp
/// more than `waiting_distance`. It reads positions at fixed simulated times, so it holds
````

Before: `double waiting_by_displacement() const { return windows_.waiting_seconds(); }`

## Line 47

````cpp
/// at every step, where a measure by one step's speed, the one before #244, moved with it.
````

Before: `double waiting_by_displacement() const { return windows_.waiting_seconds(); }`

## Line 49

````cpp
/// Mover-ticks with an active goal, the time against which waiting is a share.
````

Before: `std::uint64_t active_goal_ticks() const { return active_goal_ticks_; }`

## Line 51

````cpp
/// Distinct movers that were stuck at least once: with an active goal, their
````

Before: `std::size_t stuck_movers() const;`

## Line 52

````cpp
/// straight-line distance to the destination did not drop `progress_distance` below
````

Before: `std::size_t stuck_movers() const;`

## Line 53

````cpp
/// its best value for `stuck_seconds` of observations. This covers standing still as well
````

Before: `std::size_t stuck_movers() const;`

## Line 54

````cpp
/// as moving back and forth without getting closer. A detour that leads away from the
````

Before: `std::size_t stuck_movers() const;`

## Line 55

````cpp
/// destination for that long also counts. A mover within `arrival_distance` of its
````

Before: `std::size_t stuck_movers() const;`

## Line 56

````cpp
/// destination is in its final approach and never counts, even if it stays there.
````

Before: `std::size_t stuck_movers() const;`

## Line 58

````cpp
/// Movers that were stuck at the latest observation.
````

Before: `std::size_t stuck_now() const;`

## Line 73

````cpp
/// What windows_ observes of each mover; refilled every observation.
````

Before: `std::vector<kinetra::ProgressSample> samples_;`

## Line 76

````cpp
// namespace i4sim
````
