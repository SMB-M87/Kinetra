# Comments of labs/demo/include/demo/world/tuning.h

Raw material, not published: the comments removed from `labs/demo/include/demo/world/tuning.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 6

````cpp
/// Values of the Demo simulation that can change while it runs: how movers accelerate and avoid
````

Before: `namespace demo {`

## Line 7

````cpp
/// each other, and how agents wander. The defaults are the simulation's former literals, so an
````

Before: `namespace demo {`

## Line 8

````cpp
/// untouched Tuning reproduces the simulation as it was before the values became adjustable.
````

Before: `namespace demo {`

## Line 11

````cpp
/// How an agent without a commanded goal roams around its home.
````

Before: `enum class WanderMode {`

## Line 13

````cpp
/// Steer toward a point on a circle ahead of the agent; no route is planned.
````

Before: `steering,`

## Line 15

````cpp
/// Plan one short navigation route after another.
````

Before: `route,`

## Line 19

````cpp
/// Distance from its target, in world units, at which a mover starts to slow down.
````

Before: `inline constexpr float slow_radius = 1;`

## Line 21

````cpp
/// Distance from its target, in world units, at which a mover stands still. Together with
````

Before: `inline constexpr float stop_radius = 0.08f;`

## Line 22

````cpp
/// slow_radius it shapes arrival, which is not tuned: a stop radius at or above the slow
````

Before: `inline constexpr float stop_radius = 0.08f;`

## Line 23

````cpp
/// radius is invalid for the steering code.
````

Before: `inline constexpr float stop_radius = 0.08f;`

## Line 26

````cpp
/// The tick, in seconds, at which Demo's rules that once counted in ticks were tuned: one tick
````

Before: `inline constexpr float reference_tick_seconds = float(1.0 / 120);`

## Line 27

````cpp
/// at 120 ticks per second, as a float, which is what the simulation receives as its step.
````

Before: `inline constexpr float reference_tick_seconds = float(1.0 / 120);`

## Line 28

````cpp
/// Each such rule keeps its value at this tick at every tick rate (#244, S5): the passing lane
````

Before: `inline constexpr float reference_tick_seconds = float(1.0 / 120);`

## Line 29

````cpp
/// guard's sample interval and progress, the time within which reciprocal avoidance escapes an
````

Before: `inline constexpr float reference_tick_seconds = float(1.0 / 120);`

## Line 30

````cpp
/// overlap, the wander angle's drift and a follow script's command interval.
````

Before: `inline constexpr float reference_tick_seconds = float(1.0 / 120);`

## Line 33

````cpp
/// The switches of geometry and avoidance with a guarantee (#245): one flag per step of its
````

Before: `struct GeometrySettings {`

## Line 34

````cpp
/// plan, each off by default so that a run keeps today's results bit for bit, until the plan's
````

Before: `struct GeometrySettings {`

## Line 35

````cpp
/// last step turns every one on, removes it and records once. Set only by a bench variant's
````

Before: `struct GeometrySettings {`

## Line 36

````cpp
/// `geometry` object; no debug row shows it.
````

Before: `struct GeometrySettings {`

## Line 38

````cpp
/// Step 3 (D4): reciprocal avoidance decides its signs exactly (kinetra::Predicates::exact):
````

Before: `bool exact_predicates{};`

## Line 39

````cpp
/// which side of a half-plane a candidate velocity lies on and which tangent a pair of
````

Before: `bool exact_predicates{};`

## Line 40

````cpp
/// circles takes. Off: as the solver rounds (Predicates::filtered).
````

Before: `bool exact_predicates{};`

## Line 42

````cpp
/// Step 4 (D3): the world sweeps turning boxes and polygons by conservative advancement
````

Before: `bool rotational_sweep{};`

## Line 43

````cpp
/// (kinetra::RotationalSweep::on), so a turning agent or prop no longer tunnels between the
````

Before: `bool rotational_sweep{};`

## Line 44

````cpp
/// correction passes. Off: translation sweeps only.
````

Before: `bool rotational_sweep{};`

## Line 46

````cpp
/// Step 7 (D1, D2): the agents' reciprocal avoidance keeps them apart by construction
````

Before: `bool guaranteed_avoidance{};`

## Line 47

````cpp
/// (kinetra::AvoidanceGuarantee::hard). Awake agents cooperate; the player, the props and
````

Before: `bool guaranteed_avoidance{};`

## Line 48

````cpp
/// sleeping agents are noncooperative, the sleeping ones fixed; each agent is given every
````

Before: `bool guaranteed_avoidance{};`

## Line 49

````cpp
/// mover its guarantee needs (kinetra::guarantee_bounds()). Only with reciprocal avoidance.
````

Before: `bool guaranteed_avoidance{};`

## Line 50

````cpp
/// Off: ORCA planes with the minimax relaxation.
````

Before: `bool guaranteed_avoidance{};`

## Line 52

````cpp
/// Step 9: a deliberate fault in the guarantee (kinetra::GuaranteeMutation), for the mutation
````

Before: `kinetra::GuaranteeMutation guarantee_mutation{kinetra::GuaranteeMutation::none};`

## Line 53

````cpp
/// check that shows the guarantee gate fails when the guarantee breaks. Only with
````

Before: `kinetra::GuaranteeMutation guarantee_mutation{kinetra::GuaranteeMutation::none};`

## Line 54

````cpp
/// `guaranteed_avoidance`. Never for a run that measures the agents:
````

Before: `kinetra::GuaranteeMutation guarantee_mutation{kinetra::GuaranteeMutation::none};`

## Line 55

````cpp
/// kinetra::GuaranteeMutation::none, the default, is the guarantee.
````

Before: `kinetra::GuaranteeMutation guarantee_mutation{kinetra::GuaranteeMutation::none};`

## Line 59

````cpp
/// Motion limits and local avoidance of the agents and of a player that follows a route, in
````

Before: `struct MotionTuning {`

## Line 60

````cpp
/// world units and seconds.
````

Before: `struct MotionTuning {`

## Line 62

````cpp
/// Top speed in units per second.
````

Before: `float max_speed{4};`

## Line 64

````cpp
/// Largest acceleration in units per second squared.
````

Before: `float max_acceleration{12};`

## Line 66

````cpp
/// Seconds a mover takes to reach the velocity it wants.
````

Before: `float response_time{0.25f};`

## Line 68

````cpp
/// Legacy steering only: seconds of travel that are checked for obstacles.
````

Before: `float lookahead{0.8f};`

## Line 70

````cpp
/// Extra gap kept from other bodies, in world units.
````

Before: `float clearance{0.05f};`

## Line 72

````cpp
/// Legacy steering of agents only: personal space in world units; zero switches
````

Before: `float separation_radius{1.6f};`

## Line 73

````cpp
/// separation off.
````

Before: `float separation_radius{1.6f};`

## Line 75

````cpp
/// Legacy steering of agents only: how hard a neighbor at zero distance pushes an agent
````

Before: `float separation_weight{0.65f};`

## Line 76

````cpp
/// away, as a fraction of max_acceleration; the push fades out toward separation_radius.
````

Before: `float separation_weight{0.65f};`

## Line 78

````cpp
/// Reciprocal avoidance only: seconds ahead in which conflicts are predicted.
````

Before: `float horizon{1.5f};`

## Line 80

````cpp
/// Reciprocal avoidance only: fraction of the wanted speed added toward the right-hand
````

Before: `float passing_bias{0.05f};`

## Line 81

````cpp
/// passing side near neighbors ahead; zero switches the preference off.
````

Before: `float passing_bias{0.05f};`

## Line 83

````cpp
/// Geometry and avoidance with a guarantee (#245), every switch off by default.
````

Before: `GeometrySettings geometry;`

## Line 87

````cpp
/// The switches of paths and path smoothing (#247): how the routes of trips (every agent's
````

Before: `struct PathSettings {`

## Line 88

````cpp
/// commanded travel and route wander, and the player's walk) are smoothed and followed. Off by
````

Before: `struct PathSettings {`

## Line 89

````cpp
/// default, so that a run keeps today's results bit for bit, until the plan's last step turns
````

Before: `struct PathSettings {`

## Line 90

````cpp
/// smoothing on, removes the switch and records once. Set only by a bench variant's `paths`
````

Before: `struct PathSettings {`

## Line 91

````cpp
/// object; no debug row shows it.
````

Before: `struct PathSettings {`

## Line 92

````cpp
///
````

Before: `struct PathSettings {`

## Line 93

````cpp
/// Demo's choice, which the last step turns on (settled with the user on 2026-12-04): the taut
````

Before: `struct PathSettings {`

## Line 94

````cpp
/// path in the corridor rounded by a centripetal Catmull-Rom spline, `funnel_catmull_rom`,
````

Before: `struct PathSettings {`

## Line 95

````cpp
/// followed by pure pursuit.
````

Before: `struct PathSettings {`

## Line 97

````cpp
/// Step 5: how a planned route is smoothed (kinetra::smooth_path()). Off:
````

Before: `kinetra::PathSmoothing smoothing{kinetra::PathSmoothing::none};`

## Line 98

````cpp
/// kinetra::PathSmoothing::none, the planner's waypoints.
````

Before: `kinetra::PathSmoothing smoothing{kinetra::PathSmoothing::none};`

## Line 100

````cpp
/// Step 5: a trip steers by pure pursuit along its route (kinetra::pursuit_target()), with
````

Before: `bool pursuit{};`

## Line 101

````cpp
/// the look-ahead of visible_route_target(), instead of that policy. Off by default.
````

Before: `bool pursuit{};`

## Line 103

````cpp
/// Step 11: commanded travellers of one destination group steer along a shared flow field
````

Before: `bool flow_fields{};`

## Line 104

````cpp
/// (FlowFields) instead of a route each, and plan a route of their own within
````

Before: `bool flow_fields{};`

## Line 105

````cpp
/// `flow_field_radius` of their goal. Off by default.
````

Before: `bool flow_fields{};`

## Line 107

````cpp
/// Step 11: travellers a destination group needs for a field; at least 2.
````

Before: `int flow_field_agents{2};`

## Line 109

````cpp
/// Step 11: how close, in units times the simulation's `length_scale`, a goal lies to its
````

Before: `float flow_field_radius{4};`

## Line 110

````cpp
/// group's anchor to share its field, and how close to its own goal an agent leaves the
````

Before: `float flow_field_radius{4};`

## Line 111

````cpp
/// field for a route of its own; zero or more. Zero shares a field only among equal goals,
````

Before: `float flow_field_radius{4};`

## Line 112

````cpp
/// the design's D7.
````

Before: `float flow_field_radius{4};`

## Line 114

````cpp
/// Step 12: Fleet's and Swarm's agents take their formation's slots by least total squared
````

Before: `bool slot_assignment{};`

## Line 115

````cpp
/// distance (kinetra::min_cost_assignment()) at every command, and with reciprocal avoidance
````

Before: `bool slot_assignment{};`

## Line 116

````cpp
/// hold them by the slot's velocity (kinetra::track_slot()) instead of a leg to a point half a
````

Before: `bool slot_assignment{};`

## Line 117

````cpp
/// second ahead (FollowScript). Off by default: agent i keeps slot i.
````

Before: `bool slot_assignment{};`

## Line 121

````cpp
/// How agents wander, in world units, seconds and radians.
````

Before: `struct WanderTuning {`

## Line 123

````cpp
/// Steering (default) or planned routes; commanded travel always plans a route.
````

Before: `WanderMode mode{WanderMode::steering};`

## Line 125

````cpp
/// Home range: the distance from its home beyond which an agent turns back.
````

Before: `float range{12};`

## Line 127

````cpp
/// Steering wander only: distance of the wander circle ahead of the agent. The circle's
````

Before: `float reach{3};`

## Line 128

````cpp
/// radius is half of it, so the agent always aims at a point ahead of itself.
````

Before: `float reach{3};`

## Line 130

````cpp
/// Steering wander only: largest drift of the wander angle in radians per second. Zero
````

Before: `float jitter{4};`

## Line 131

````cpp
/// keeps an agent on a fixed arc; larger values make its course more erratic.
````

Before: `float jitter{4};`

## Line 135

````cpp
/// Everything a debug menu can change in a running simulation.
````

Before: `struct Tuning {`

## Line 139

````cpp
/// Paths and their smoothing (#247), every switch off by default.
````

Before: `PathSettings paths;`

## Line 143

````cpp
/// Throws std::invalid_argument unless every value is finite, `max_speed`,
````

Before: `void validate(const Tuning &tuning);`

## Line 144

````cpp
/// `max_acceleration`, `response_time`, `horizon`, `range` and `reach` are positive, the
````

Before: `void validate(const Tuning &tuning);`

## Line 145

````cpp
/// other values are not negative, `mode` is one of the WanderMode enumerators and the path
````

Before: `void validate(const Tuning &tuning);`

## Line 146

````cpp
/// smoothing one of kinetra::PathSmoothing's.
````

Before: `void validate(const Tuning &tuning);`

## Line 149

````cpp
// namespace demo
````
