# Comments of labs/i4sim/include/i4sim/simulation/detail/traffic.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/traffic.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 20

````cpp
/// Junction and corridor traffic: admission through each zone's gate, exit reservations
````

Before: `class Traffic {`

## Line 21

````cpp
/// behind admitted movers, and corridor recovery when two movers block each other inside a
````

Before: `class Traffic {`

## Line 22

````cpp
/// corridor. See docs/factory-simulation-architecture.md for the policy.
````

Before: `class Traffic {`

## Line 23

````cpp
///
````

Before: `class Traffic {`

## Line 24

````cpp
/// Holds one state per zone of the floor plan it was built for, in the same order. Its
````

Before: `class Traffic {`

## Line 25

````cpp
/// output for a tick is written into the fleet: stop lines, traffic controls and each
````

Before: `class Traffic {`

## Line 26

````cpp
/// mover's `Coordination`. It never moves a body.
````

Before: `class Traffic {`

## Line 31

````cpp
/// Clears the gates, exit reservations and recoveries of every zone whose feature
````

Before: `void configure(const FloorPlan &floor, const PerTickSettings &motion);`

## Line 32

````cpp
/// `motion` turns off, and takes the step counts and the standing speed of its step.
````

Before: `void configure(const FloorPlan &floor, const PerTickSettings &motion);`

## Line 33

````cpp
/// Call it once before the first tick.
````

Before: `void configure(const FloorPlan &floor, const PerTickSettings &motion);`

## Line 36

````cpp
/// Starts a tick's coordination: no stop lines, no controls and no coordination flags.
````

Before: `static void begin_tick(Fleet &fleet);`

## Line 39

````cpp
/// Advances corridor recoveries: ends those whose movers stopped or got through,
````

Before: `void recover_corridors(const FloorPlan &floor, Fleet &fleet, std::uint64_t tick,`

## Line 40

````cpp
/// starts one where two stalled movers face each other inside a corridor, and steers
````

Before: `void recover_corridors(const FloorPlan &floor, Fleet &fleet, std::uint64_t tick,`

## Line 41

````cpp
/// the yielding mover to its refuge while the other waits. `index` holds the movers'
````

Before: `void recover_corridors(const FloorPlan &floor, Fleet &fleet, std::uint64_t tick,`

## Line 42

````cpp
/// bounds. Call only with corridor traffic on.
````

Before: `void recover_corridors(const FloorPlan &floor, Fleet &fleet, std::uint64_t tick,`

## Line 46

````cpp
/// Admits at most one mover per zone and adds stop lines for the others, and keeps
````

Before: `void admit(const FloorPlan &floor, Fleet &fleet, const PerTickSettings &motion,`

## Line 47

````cpp
/// approaching movers out of admitted exit pockets. `index` and `bodies` hold the movers'
````

Before: `void admit(const FloorPlan &floor, Fleet &fleet, const PerTickSettings &motion,`

## Line 48

````cpp
/// bounds. Does nothing when neither junction nor corridor traffic is on.
````

Before: `void admit(const FloorPlan &floor, Fleet &fleet, const PerTickSettings &motion,`

## Line 52

````cpp
/// Ends every corridor recovery that `mover` takes part in, releasing both movers, and
````

Before: `void cancel_corridor_recovery(Fleet &fleet, std::size_t mover, std::uint64_t tick);`

## Line 53

````cpp
/// delays the next attempt in that corridor.
````

Before: `void cancel_corridor_recovery(Fleet &fleet, std::size_t mover, std::uint64_t tick);`

## Line 56

````cpp
/// The exit space reserved behind the mover admitted to `zone`, if any.
````

Before: `std::optional<kinetra::Aabb> exit_reservation(std::size_t zone) const;`

## Line 58

````cpp
/// Exit space reserved behind the mover admitted to junction `index`, if any. Throws
````

Before: `std::optional<kinetra::Aabb> junction_exit_reservation(std::size_t index) const;`

## Line 59

````cpp
/// std::out_of_range for an unknown junction.
````

Before: `std::optional<kinetra::Aabb> junction_exit_reservation(std::size_t index) const;`

## Line 61

````cpp
/// Exit space reserved behind the mover admitted to corridor `index`, if any. Throws
````

Before: `std::optional<kinetra::Aabb> corridor_exit_reservation(std::size_t index) const;`

## Line 62

````cpp
/// std::out_of_range for an unknown corridor.
````

Before: `std::optional<kinetra::Aabb> corridor_exit_reservation(std::size_t index) const;`

## Line 64

````cpp
/// Number of corridors with an active recovery.
````

Before: `std::size_t corridor_recoveries() const;`

## Line 66

````cpp
/// Where `mover` retreats in an active corridor recovery, if it is the yielding mover;
````

Before: `std::optional<Vec2> retreat_target(std::size_t mover) const;`

## Line 67

````cpp
/// nothing for any other index.
````

Before: `std::optional<Vec2> retreat_target(std::size_t mover) const;`

## Line 70

````cpp
/// What changes while it runs, as lines of state text (kinetra/simulation/state_text.h), and
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 71

````cpp
/// back into one built from the same blueprint and settings (Simulation::store()).
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 73

````cpp
/// `movers` is the fleet's size: a mover index the state names must be below it.
````

Before: `void restore_state(kinetra::StateReader &in, std::size_t movers);`

## Line 77

````cpp
/// Exit space reserved for the admitted mover `agent`.
````

Before: `struct ExitReservation {`

## Line 82

````cpp
/// One corridor standstill being resolved: `yielding` backs out to `refuge` along
````

Before: `struct CorridorRecovery {`

## Line 83

````cpp
/// `route`, whose waypoints it passes by i4sim's rule (`PassWithinReach`), while `passing`
````

Before: `struct CorridorRecovery {`

## Line 84

````cpp
/// waits at `hold`; once `yielded`, `passing` drives through.
````

Before: `struct CorridorRecovery {`

## Line 91

````cpp
/// Runtime state of one zone.
````

Before: `struct ZoneState {`

## Line 96

````cpp
/// First tick at which a new recovery may start in this corridor.
````

Before: `std::uint64_t retry_at{};`

## Line 99

````cpp
/// Mover requests and occupants per zone, built at the start of admission.
````

Before: `struct Requests {`

## Line 102

````cpp
/// Per mover: whether it occupies any zone.
````

Before: `std::vector<bool> occupied;`

## Line 106

````cpp
/// The floor plan's junction count: zones before it are junctions, from it corridors.
````

Before: `std::size_t junction_count_{};`

## Line 108

````cpp
/// The stall threshold, the corridor retry and the standing speed of the current step.
````

Before: `std::uint64_t stall_steps_{}, retry_steps_{};`

## Line 111

````cpp
/// The blueprint's length scale, from the last configure(): world units per millimeter of
````

Before: `float length_scale_{1};`

## Line 112

````cpp
/// the margins and tolerances below.
````

Before: `float length_scale_{1};`

## Line 138

````cpp
// namespace i4sim::detail
````
