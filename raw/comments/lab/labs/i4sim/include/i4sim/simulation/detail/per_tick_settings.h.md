# Comments of labs/i4sim/include/i4sim/simulation/detail/per_tick_settings.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/per_tick_settings.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The motion settings in the units of one step, which the simulation components and Kinetra
````

Before: `#include "i4sim/simulation/detail/simulation_constants.h"`

## Line 3

````cpp
// read. Private to the i4sim library.
````

Before: `#include "i4sim/simulation/detail/simulation_constants.h"`

## Line 12

````cpp
/// `MotionSettings` converted to the current step, once per `configure_motion`: speeds in
````

Before: `struct PerTickSettings {`

## Line 13

````cpp
/// millimeters per step, accelerations in millimeters per step squared, and every rule of
````

Before: `struct PerTickSettings {`

## Line 14

````cpp
/// `simulation_constants.h` as a count of steps (`steps_in`). At the default 200 steps per
````

Before: `struct PerTickSettings {`

## Line 15

````cpp
/// second each value is the one the factory used before the physical time step, exactly.
````

Before: `struct PerTickSettings {`

## Line 17

````cpp
/// The public settings, physical, for the profile and the policy switches. Components
````

Before: `MotionSettings settings;`

## Line 18

````cpp
/// read speed, acceleration limit and horizon from the fields below, never from here.
````

Before: `MotionSettings settings;`

## Line 20

````cpp
/// Top speed in millimeters per step, acceleration limit in millimeters per step squared,
````

Before: `float speed{}, acceleration_limit{}, horizon{};`

## Line 21

````cpp
/// and prediction horizon in steps.
````

Before: `float speed{}, acceleration_limit{}, horizon{};`

## Line 23

````cpp
/// Speed in millimeters per step below which a mover counts as standing still.
````

Before: `float stop_speed{};`

## Line 25

````cpp
/// The steering's response time and priority steering's border lookahead, in steps.
````

Before: `float response_time{}, border_lookahead{};`

## Line 27

````cpp
/// Steps a mover coasts before it brakes, and within which an overlapping pair comes apart.
````

Before: `float reaction{};`

## Line 29

````cpp
/// Speed in millimeters per step above which the steering looks along a mover's velocity,
````

Before: `float travel_speed{}, border_strength{};`

## Line 30

````cpp
/// and at which priority steering drives a mover out of a border.
````

Before: `float travel_speed{}, border_strength{};`

## Line 32

````cpp
/// One full push of priority steering, in millimeters per step squared.
````

Before: `float push_acceleration{};`

## Line 34

````cpp
/// A cut by SAFETY STOP of at most this many millimeters in a step is not counted.
````

Before: `float negligible_cut{};`

## Line 36

````cpp
/// Approach in millimeters that counts as progress of a passing plan.
````

Before: `float passing_progress{};`

## Line 38

````cpp
/// Share of the preferred speed that Reciprocal's avoidance adds to the right in one step.
````

Before: `float passing_bias{};`

## Line 40

````cpp
/// The blueprint's `length_scale`: world units per millimeter of every length and speed
````

Before: `float length_scale{1};`

## Line 41

````cpp
/// of `simulation_constants.h` and of the components' own constants.
````

Before: `float length_scale{1};`

## Line 43

````cpp
/// `millimeters` of a constant in world units.
````

Before: `float scaled(float millimeters) const { return millimeters * length_scale; }`

## Line 45

````cpp
/// `clearance_mm` in world units, on both axes.
````

Before: `Vec2 clearance() const { return {scaled(clearance_mm), scaled(clearance_mm)}; }`

## Line 47

````cpp
/// How Kinetra sizes the rounding guards of the settings i4sim passes it: relative to the
````

Before: `static constexpr kinetra::ToleranceMode tolerances() { return kinetra::ToleranceMode::relative; }`

## Line 48

````cpp
/// magnitudes they compare, never scaled by `length_scale` (#244, D7).
````

Before: `static constexpr kinetra::ToleranceMode tolerances() { return kinetra::ToleranceMode::relative; }`

## Line 50

````cpp
/// How Kinetra relaxes the time constants of Improved's steering and Reciprocal's overlap
````

Before: `static constexpr kinetra::Relaxation relaxation() { return kinetra::Relaxation::exact; }`

## Line 51

````cpp
/// escape: exactly over one step (#244, D4).
````

Before: `static constexpr kinetra::Relaxation relaxation() { return kinetra::Relaxation::exact; }`

## Line 53

````cpp
/// Kinetra's contact tolerances (`kinetra::ContactSettings`, in millimeters by default)
````

Before: `kinetra::ContactSettings contact() const {`

## Line 54

````cpp
/// in world units, for collide() and resolve_contact(): the model thresholds scaled, the
````

Before: `kinetra::ContactSettings contact() const {`

## Line 55

````cpp
/// rounding guards relative and unscaled.
````

Before: `kinetra::ContactSettings contact() const {`

## Line 63

````cpp
/// Distance in world units below which places `a` and `b`, such as two goals or a goal and
````

Before: `float same_point(Vec2 a, Vec2 b) const;`

## Line 64

````cpp
/// a parking place, count as the same: a rounding guard of their coordinates
````

Before: `float same_point(Vec2 a, Vec2 b) const;`

## Line 65

````cpp
/// (`same_point_epsilons`). Places that are not the same lie far apart; only rounding parts
````

Before: `float same_point(Vec2 a, Vec2 b) const;`

## Line 66

````cpp
/// the same place computed twice.
````

Before: `float same_point(Vec2 a, Vec2 b) const;`

## Line 68

````cpp
/// The rules of `simulation_constants.h`, in steps, under the names of their durations.
````

Before: `std::uint64_t obstruction{}, replan{}, stall{}, route_recovery_backoff{}, departure_wait{},`

## Line 74

````cpp
/// `settings` converted to its step, with the lengths of `simulation_constants.h` in world
````

Before: `PerTickSettings per_tick_settings(const MotionSettings &settings, float length_scale = 1);`

## Line 75

````cpp
/// units of `length_scale` per millimeter. Expects settings that `configure_motion` accepts.
````

Before: `PerTickSettings per_tick_settings(const MotionSettings &settings, float length_scale = 1);`

## Line 77

````cpp
// namespace i4sim::detail
````
