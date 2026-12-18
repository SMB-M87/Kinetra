# Comments of labs/i4sim/include/i4sim/simulation/detail/simulation_constants.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/simulation_constants.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Tuning values shared by the i4sim simulation components. Positions are in millimeters,
````

Before: `#include <kinetra/simulation/math.h>`

## Line 3

````cpp
// speeds in millimeters per second and durations in seconds; `per_tick_settings()` converts them
````

Before: `#include <kinetra/simulation/math.h>`

## Line 4

````cpp
// to the current step, at 200 steps per second to the tick counts of the factory before the
````

Before: `#include <kinetra/simulation/math.h>`

## Line 5

````cpp
// physical time step.
````

Before: `#include <kinetra/simulation/math.h>`

## Line 6

````cpp
//
````

Before: `#include <kinetra/simulation/math.h>`

## Line 7

````cpp
// Each value replaces a literal that was repeated in the code. The golden and pressure
````

Before: `#include <kinetra/simulation/math.h>`

## Line 8

````cpp
// suites pin the exact results, so a changed value is a behavior change. Every length and
````

Before: `#include <kinetra/simulation/math.h>`

## Line 9

````cpp
// speed here is in millimeters of a blueprint at `Blueprint::length_scale` 1; the components
````

Before: `#include <kinetra/simulation/math.h>`

## Line 10

````cpp
// multiply them by the scale (`PerTickSettings::scaled`, `FloorPlan::length_scale`), so that a
````

Before: `#include <kinetra/simulation/math.h>`

## Line 11

````cpp
// floor scaled by a power of two runs bit for bit alike.
````

Before: `#include <kinetra/simulation/math.h>`

## Line 17

````cpp
/// Clearance in millimeters added per axis around a footprint when checking routes, zones
````

Before: `inline constexpr float clearance_mm = 2;`

## Line 18

````cpp
/// and parking places; also the steering clearance between movers.
````

Before: `inline constexpr float clearance_mm = 2;`

## Line 21

````cpp
/// The gap in millimeters that SAFETY STOP, and guaranteed avoidance in its place (#245), keep
````

Before: `inline constexpr float border_gap_mm = 0.001f;`

## Line 22

````cpp
/// between a mover and a border, which a mover may touch, as at a parking place against a
````

Before: `inline constexpr float border_gap_mm = 0.001f;`

## Line 23

````cpp
/// wall, but not cross: twice the rounding of a position on the largest floor. Sized as a
````

Before: `inline constexpr float border_gap_mm = 0.001f;`

## Line 24

````cpp
/// rounding guard, it acts as a model threshold, so it stays in millimeters though every other
````

Before: `inline constexpr float border_gap_mm = 0.001f;`

## Line 25

````cpp
/// guard is relative (#244, D7): derived from the coordinates, as half a float epsilon of them,
````

Before: `inline constexpr float border_gap_mm = 0.001f;`

## Line 26

````cpp
/// it changes results beyond rounding, Improved's products per hour on 4320x2400 by -4 %
````

Before: `inline constexpr float border_gap_mm = 0.001f;`

## Line 27

````cpp
/// [-7, -1] over ten seeds.
````

Before: `inline constexpr float border_gap_mm = 0.001f;`

## Line 30

````cpp
/// Speed in millimeters per second below which a mover counts as standing still.
````

Before: `inline constexpr double stop_speed_mm_s = 10;`

## Line 32

````cpp
/// Distance in millimeters below which two goal positions count as the same place, and a mover
````

Before: `inline constexpr float same_point_mm = 0.05f;`

## Line 33

````cpp
/// that stands this close to its parking place counts as standing on it.
````

Before: `inline constexpr float same_point_mm = 0.05f;`

## Line 35

````cpp
/// The same for two places compared by `PerTickSettings::same_point()`: this many float epsilons
````

Before: `inline constexpr float same_point_epsilons = 32;`

## Line 36

````cpp
/// of their largest coordinate (`kinetra::rounding_guard`). The largest power of two whose guard
````

Before: `inline constexpr float same_point_epsilons = 32;`

## Line 37

````cpp
/// on the largest floor, 8640 mm, stays within `same_point_mm`: 0.033 mm.
````

Before: `inline constexpr float same_point_epsilons = 32;`

## Line 39

````cpp
/// Distance in millimeters below which a mover counts as arrived at a target.
````

Before: `inline constexpr float arrival_distance_mm = 0.1f;`

## Line 41

````cpp
/// Distance in millimeters at which a route waypoint counts as reached, so the mover can
````

Before: `inline constexpr float waypoint_reach_mm = 3;`

## Line 42

````cpp
/// head for the next one when the straight line there is clear.
````

Before: `inline constexpr float waypoint_reach_mm = 3;`

## Line 44

````cpp
/// Margin in millimeters beyond a mover's reach within which its borders are searched: beyond
````

Before: `inline constexpr float border_search_margin_mm = 10;`

## Line 45

````cpp
/// the steering reach for the borders it steers around, beyond its own corner for the borders
````

Before: `inline constexpr float border_search_margin_mm = 10;`

## Line 46

````cpp
/// it may touch.
````

Before: `inline constexpr float border_search_margin_mm = 10;`

## Line 48

````cpp
/// How much wider, in millimeters on each side, a mover's border query is than the area it
````

Before: `inline constexpr float border_slack_mm = 32;`

## Line 49

````cpp
/// needs (the slack of its `kinetra::WideQuery`): the borders it finds serve until the
````

Before: `inline constexpr float border_slack_mm = 32;`

## Line 50

````cpp
/// mover's area leaves the wider square, which at the default 2 mm per step is at least 16
````

Before: `inline constexpr float border_slack_mm = 32;`

## Line 51

````cpp
/// steps later. It changes only how often the border index is asked, never which borders a
````

Before: `inline constexpr float border_slack_mm = 32;`

## Line 52

````cpp
/// mover finds.
````

Before: `inline constexpr float border_slack_mm = 32;`

## Line 55

````cpp
/// Seconds without route progress after which a mover counts as an obstacle for others'
````

Before: `inline constexpr double obstruction_seconds = 0.5;`

## Line 56

````cpp
/// route refinement, and after which its own route may be replanned.
````

Before: `inline constexpr double obstruction_seconds = 0.5;`

## Line 58

````cpp
/// Seconds between two replanning attempts of a mover that makes no progress.
````

Before: `inline constexpr double replan_seconds = 0.5;`

## Line 60

````cpp
/// Seconds without route progress used by corridor recovery, route recovery and the
````

Before: `inline constexpr double stall_seconds = 0.6;`

## Line 61

````cpp
/// stall detector.
````

Before: `inline constexpr double stall_seconds = 0.6;`

## Line 63

````cpp
/// Extra seconds route recovery waits per earlier attempt, so a mover that keeps failing
````

Before: `inline constexpr double route_recovery_backoff_seconds = 0.15;`

## Line 64

````cpp
/// does not plan a Navigation route every step.
````

Before: `inline constexpr double route_recovery_backoff_seconds = 0.15;`

## Line 66

````cpp
/// Number of earlier attempts after which the route recovery wait stops growing.
````

Before: `inline constexpr unsigned route_recovery_backoff_limit = 10;`

## Line 68

````cpp
/// Seconds DEPARTURE CHECK keeps a queued mover waiting for a checked route. Longer than any
````

Before: `inline constexpr double departure_wait_seconds = 10 * stall_seconds;`

## Line 69

````cpp
/// wait measured on the bundled floors (3.36 s), and as long as a make-way trip may last,
````

Before: `inline constexpr double departure_wait_seconds = 10 * stall_seconds;`

## Line 70

````cpp
/// so a mover sealed in for good still departs and its stall can be observed.
````

Before: `inline constexpr double departure_wait_seconds = 10 * stall_seconds;`

## Line 72

````cpp
/// Seconds a corridor waits after a recovery ended before it tries a new one.
````

Before: `inline constexpr double corridor_retry_seconds = 0.6;`

## Line 74

````cpp
/// Seconds a mover waits after its passing plan failed (obstructed, without progress, or a
````

Before: `inline constexpr double passing_retry_seconds = 0.6;`

## Line 75

````cpp
/// participant stopped, was held or came under traffic control) before it may join a new
````

Before: `inline constexpr double passing_retry_seconds = 0.6;`

## Line 76

````cpp
/// one. A completed plan, a new goal and switching passing off impose no wait; switching it
````

Before: `inline constexpr double passing_retry_seconds = 0.6;`

## Line 77

````cpp
/// off also ends the waits that are running.
````

Before: `inline constexpr double passing_retry_seconds = 0.6;`

## Line 79

````cpp
/// Seconds a passing plan may go without its participants getting closer to their targets.
````

Before: `inline constexpr double passing_timeout_seconds = 1.2;`

## Line 81

````cpp
/// Seconds the lane ahead of a waiting passing participant must stay clear before it drives
````

Before: `inline constexpr double passing_resume_seconds = 0.1;`

## Line 82

````cpp
/// on, so a mover passing close by does not make it start and stop in turn.
````

Before: `inline constexpr double passing_resume_seconds = 0.1;`

## Line 84

````cpp
/// Seconds between two predicted positions of another mover in the passing lane check; at
````

Before: `inline constexpr double passing_sample_seconds = 0.02;`

## Line 85

````cpp
/// the default speed a mover moves 8 mm in it, far less than any footprint.
````

Before: `inline constexpr double passing_sample_seconds = 0.02;`

## Line 87

````cpp
/// Seconds one producer interaction takes, as in the original factory.
````

Before: `inline constexpr double processing_seconds = 5;`

## Line 89

````cpp
/// Heatmap weights are refreshed on the first step of every period of this many seconds.
````

Before: `inline constexpr double heatmap_period_seconds = 0.05;`

## Line 91

````cpp
/// Seconds a pushed-back mover keeps the right of way: four stall windows, the best of the
````

Before: `inline constexpr double right_of_way_seconds = 4 * stall_seconds;`

## Line 92

````cpp
/// windows measured under the prototype's return rule (design: stall remedies in the engine).
````

Before: `inline constexpr double right_of_way_seconds = 4 * stall_seconds;`

## Line 94

````cpp
/// Seconds a yielding mover may stand still on its own, or drive without route progress,
````

Before: `inline constexpr double stranded_seconds = 2 * stall_seconds;`

## Line 95

````cpp
/// after its make-way trip ended before it is given back to the factory.
````

Before: `inline constexpr double stranded_seconds = 2 * stall_seconds;`

## Line 97

````cpp
/// Longest make-way trip, and the wait before a blocker may be asked again, in seconds.
````

Before: `inline constexpr double make_way_timeout_seconds = 10 * stall_seconds, make_way_retry_seconds = 0.15;`

## Line 99

````cpp
/// Time constant in seconds of the steering's approach to its desired velocity: of
````

Before: `inline constexpr double response_seconds = 0.005;`

## Line 100

````cpp
/// kinetra::steer() (Improved, and the seek of Reciprocal), and of the seek of Original and
````

Before: `inline constexpr double response_seconds = 0.005;`

## Line 101

````cpp
/// RVO, which closed the gap in one step of the factory before the physical time step.
````

Before: `inline constexpr double response_seconds = 0.005;`

## Line 103

````cpp
/// Seconds a mover is taken to coast before it brakes, in the stopping distances of junction
````

Before: `inline constexpr double reaction_seconds = 0.005;`

## Line 104

````cpp
/// and corridor traffic, and the seconds within which Reciprocal's avoidance takes an
````

Before: `inline constexpr double reaction_seconds = 0.005;`

## Line 105

````cpp
/// overlapping pair apart: one step of the factory before the physical time step.
````

Before: `inline constexpr double reaction_seconds = 0.005;`

## Line 107

````cpp
/// Share of its preferred speed that Reciprocal's avoidance adds toward a mover's right-hand
````

Before: `inline constexpr double passing_bias_share = 0.05;`

## Line 108

````cpp
/// side per `reaction_seconds` when a neighbor lies ahead (`AvoidanceSettings::passing_bias`).
````

Before: `inline constexpr double passing_bias_share = 0.05;`

## Line 109

````cpp
/// The avoidance adds it to the velocity the mover wants one step on, so per step it shrinks
````

Before: `inline constexpr double passing_bias_share = 0.05;`

## Line 110

````cpp
/// with the step, as that step's acceleration does: 4000 mm/s² at the default speed.
````

Before: `inline constexpr double passing_bias_share = 0.05;`

## Line 112

````cpp
/// Seconds between two products the workload opens: one a step before the physical time step.
````

Before: `inline constexpr double generation_seconds = 0.005;`

## Line 114

````cpp
/// Speed in millimeters per second above which the steering looks ahead along a mover's
````

Before: `inline constexpr double travel_speed_mm_s = 40;`

## Line 115

````cpp
/// velocity; at or below it, along the velocity the mover wants (`Steering::travel_speed`).
````

Before: `inline constexpr double travel_speed_mm_s = 40;`

## Line 117

````cpp
/// Acceleration in millimeters per second squared of one full push of priority steering: its
````

Before: `inline constexpr double push_acceleration_mm_s2 = 40000;`

## Line 118

````cpp
/// predictive force, and its push out of an overlap (`PrioritySteering::push_acceleration`).
````

Before: `inline constexpr double push_acceleration_mm_s2 = 40000;`

## Line 120

````cpp
/// Speed in millimeters per second at which priority steering drives a mover out of a border
````

Before: `inline constexpr double border_strength_mm_s = 2000;`

## Line 121

````cpp
/// it penetrates by `border_distance_mm` or more.
````

Before: `inline constexpr double border_strength_mm_s = 2000;`

## Line 123

````cpp
/// Depth in millimeters at which the push out of a border reaches its full strength.
````

Before: `inline constexpr float border_distance_mm = 2;`

## Line 125

````cpp
/// A cut by SAFETY STOP of at most this many millimeters per second is the end of an
````

Before: `inline constexpr double negligible_cut_mm_s = 2;`

## Line 126

````cpp
/// approach that steering already slows, not a stop: it is applied but not counted.
````

Before: `inline constexpr double negligible_cut_mm_s = 2;`

## Line 128

````cpp
/// Seconds of travel at the top speed by which the summed distance of a passing plan's
````

Before: `inline constexpr double passing_progress_seconds = 0.00025;`

## Line 129

````cpp
/// participants to their targets must shrink to count as progress: 0.1 mm at 400 mm/s.
````

Before: `inline constexpr double passing_progress_seconds = 0.00025;`

## Line 131

````cpp
/// How far ahead in seconds priority steering damps the approach speed toward a wall.
````

Before: `inline constexpr double border_lookahead_seconds = 0.01;`

## Line 133

````cpp
/// Share of the remaining route length that counts as progress, so the slowing final
````

Before: `inline constexpr float progress_step_fraction = 0.05f;`

## Line 134

````cpp
/// approach still counts as converging.
````

Before: `inline constexpr float progress_step_fraction = 0.05f;`

## Line 137

````cpp
/// Distance in millimeters a mover at `speed` needs to stop when it brakes with `force`, both
````

Before: `constexpr float braking_distance(float speed, float force) {`

## Line 138

````cpp
/// per step or both per second: the `speed * speed / force` bound the coordination code
````

Before: `constexpr float braking_distance(float speed, float force) {`

## Line 139

````cpp
/// reserves.
````

Before: `constexpr float braking_distance(float speed, float force) {`

## Line 143

````cpp
// namespace i4sim::detail
````
