# Comments of include/kinetra/simulation/detail/avoidance_guarantee.h

Raw material, not published: the comments removed from `include/kinetra/simulation/detail/avoidance_guarantee.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 8

````cpp
/// The hard constraints of AvoidanceGuarantee::hard, for avoid_collisions(): internal to the
````

Before: `namespace kinetra::detail {`

## Line 9

````cpp
/// simulation module (https://github.com/SMB-M87/Kinetra/wiki/Engine-simulation, "Guaranteed avoidance").
````

Before: `namespace kinetra::detail {`

## Line 12

````cpp
/// How the guarantee models one update and the braking after it: the update `dt`, the braking
````

Before: `struct StepModel {`

## Line 13

````cpp
/// deceleration `braking`, and the share of the velocity change the update's displacement
````

Before: `struct StepModel {`

## Line 14

````cpp
/// takes: an agent going from `v` to `v'` moves by `(v + share (v' − v)) dt`, 1 for
````

Before: `struct StepModel {`

## Line 15

````cpp
/// StepDisplacement::end_velocity, World::step()'s (n + 1) / (2 n) for its n substeps with
````

Before: `struct StepModel {`

## Line 16

````cpp
/// StepDisplacement::world_step. Braking is the same update repeated: each takes `braking × dt`
````

Before: `struct StepModel {`

## Line 17

````cpp
/// off the speed, or the rest of it.
````

Before: `struct StepModel {`

## Line 20

````cpp
/// The widest dip of a pair's gap within the update below its gap at both ends, from
````

Before: `double dip{};`

## Line 21

````cpp
/// accelerations of at most `max_acceleration` over the substeps: zero when an agent moves
````

Before: `double dip{};`

## Line 22

````cpp
/// straight at its new velocity, `max_acceleration dt² / 4` otherwise. The split keeps it.
````

Before: `double dip{};`

## Line 24

````cpp
/// The update as the caller's float update takes it, and how that update moves an agent.
````

Before: `float step{};`

## Line 29

````cpp
/// The step model of `settings` for `dt`, with the braking deceleration resolved; throws as
````

Before: `StepModel step_model(const AvoidanceSettings &settings, float dt);`

## Line 30

````cpp
/// braking_deceleration() does, and std::invalid_argument for an unknown StepDisplacement.
````

Before: `StepModel step_model(const AvoidanceSettings &settings, float dt);`

## Line 33

````cpp
/// One hard constraint on an agent's next velocity `v'`, given its current velocity `v`.
````

Before: `struct HardConstraint {`

## Line 34

````cpp
///
````

Before: `struct HardConstraint {`

## Line 35

````cpp
/// Against a cooperative neighbor (`trajectory`): the agent's trajectory, its update and then
````

Before: `struct HardConstraint {`

## Line 36

````cpp
/// braking to a stop, may lead its braking trajectory from `v` along `normal` by at most
````

Before: `struct HardConstraint {`

## Line 37

````cpp
/// `margin` at the end of every update. Against a noncooperative one: its motion over the update
````

Before: `struct HardConstraint {`

## Line 38

````cpp
/// and the braking region after it, its envelope swept along its stopping displacement, stay
````

Before: `struct HardConstraint {`

## Line 39

````cpp
/// within `margin` along `normal`. Either way its side of the pair's split, whose two sides lie
````

Before: `struct HardConstraint {`

## Line 40

````cpp
/// the clearance, the update's dip and a rounding guard apart.
````

Before: `struct HardConstraint {`

## Line 42

````cpp
/// Unit normal in double, from the agent toward the neighbor's side.
````

Before: `double normal_x{}, normal_y{};`

## Line 44

````cpp
/// How far the agent may move along `normal`, in world units; zero or more.
````

Before: `double margin{};`

## Line 46

````cpp
/// The neighbor's id.
````

Before: `std::uint64_t id{};`

## Line 48

````cpp
/// Whether the pair started within the guarantee: its braking trajectories, or its braking
````

Before: `bool guaranteed{true};`

## Line 49

````cpp
/// regions against a noncooperative neighbor, at least the clearance and the dip apart.
````

Before: `bool guaranteed{true};`

## Line 51

````cpp
/// Whether the constraint bounds the agent's lead on its braking trajectory (a cooperative
````

Before: `bool trajectory{false};`

## Line 52

````cpp
/// neighbor) rather than its braking region (a noncooperative one).
````

Before: `bool trajectory{false};`

## Line 56

````cpp
/// The braking deceleration of `settings`: AvoidanceSettings::braking_deceleration, or
````

Before: `double braking_deceleration(const AvoidanceSettings &settings);`

## Line 57

````cpp
/// `max_acceleration` for zero. Throws std::invalid_argument unless it is finite, positive and
````

Before: `double braking_deceleration(const AvoidanceSettings &settings);`

## Line 58

````cpp
/// at most `max_acceleration`.
````

Before: `double braking_deceleration(const AvoidanceSettings &settings);`

## Line 61

````cpp
/// The hard constraints of `agent` against each neighbor whose guarantee_bounds() for `dt`
````

Before: `std::vector<HardConstraint> hard_constraints(const AvoidanceAgent &agent,`

## Line 62

````cpp
/// meet its own, by ascending id. Against a cooperative neighbor the pair is split halfway along
````

Before: `std::vector<HardConstraint> hard_constraints(const AvoidanceAgent &agent,`

## Line 63

````cpp
/// the separating direction of their braking trajectories, the same split whichever of the two
````

Before: `std::vector<HardConstraint> hard_constraints(const AvoidanceAgent &agent,`

## Line 64

````cpp
/// asks, as both compute it from the one with the lower id; against a noncooperative one the
````

Before: `std::vector<HardConstraint> hard_constraints(const AvoidanceAgent &agent,`

## Line 65

````cpp
/// agent takes all of the gap between their braking regions. All validated already.
````

Before: `std::vector<HardConstraint> hard_constraints(const AvoidanceAgent &agent,`

## Line 70

````cpp
/// How far the result `velocity`, reached under `acceleration`, keeps `agent` within
````

Before: `double hard_slack(const HardConstraint &constraint, const AvoidanceAgent &agent, Vec2 velocity,`

## Line 71

````cpp
/// `constraint`: its margin less the agent's farthest reach along the normal, in world units;
````

Before: `double hard_slack(const HardConstraint &constraint, const AvoidanceAgent &agent, Vec2 velocity,`

## Line 72

````cpp
/// negative where it violates it. The update itself is measured as the caller's float update
````

Before: `double hard_slack(const HardConstraint &constraint, const AvoidanceAgent &agent, Vec2 velocity,`

## Line 73

````cpp
/// moves the agent (StepDisplacement), the braking after it by the model.
````

Before: `double hard_slack(const HardConstraint &constraint, const AvoidanceAgent &agent, Vec2 velocity,`

## Line 77

````cpp
/// The plane coefficient and bound that stand in for `constraint` in the velocity solver:
````

Before: `double hard_plane_bound(const HardConstraint &constraint, Vec2 current, Vec2 stop, double fastest,`

## Line 78

````cpp
/// `normal · v' ≤ bound`, which holds wherever the constraint does at speeds up to `fastest`
````

Before: `double hard_plane_bound(const HardConstraint &constraint, Vec2 current, Vec2 stop, double fastest,`

## Line 79

````cpp
/// and where its last update dominates, lowered only as far as keeps `stop` on its allowed side.
````

Before: `double hard_plane_bound(const HardConstraint &constraint, Vec2 current, Vec2 stop, double fastest,`

## Line 83

````cpp
/// guarantee_bounds() of an agent validated already, with the step model resolved.
````

Before: `Aabb bounds(const AvoidanceAgent &agent, float dt, const AvoidanceSettings &settings, const StepModel &model);`

## Line 86

````cpp
/// Throws std::invalid_argument unless `agent` is valid as avoid_collisions() takes it: finite
````

Before: `void validate_agent(const AvoidanceAgent &agent);`

## Line 87

````cpp
/// state, a positive radius, and a rectangle or a polygon as AvoidanceAgent says.
````

Before: `void validate_agent(const AvoidanceAgent &agent);`

## Line 90

````cpp
// namespace kinetra::detail
````
