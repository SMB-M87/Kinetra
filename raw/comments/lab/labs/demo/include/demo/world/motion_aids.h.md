# Comments of labs/demo/include/demo/world/motion_aids.h

Raw material, not published: the comments removed from `labs/demo/include/demo/world/motion_aids.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// A neighbor that a body's steering took into account: a circle around it, in world units.
````

Before: `struct SensedBody {`

## Line 18

````cpp
/// The predicted first contact that a body's steering answers, in world units and seconds.
````

Before: `struct EncounterAid {`

## Line 20

````cpp
/// Seconds until the contact; zero for a pair that touches already.
````

Before: `float time{};`

## Line 22

````cpp
/// Where the body is predicted to be at the contact.
````

Before: `kinetra::Vec2 agent{};`

## Line 24

````cpp
/// Where the neighbor stood when the body steered.
````

Before: `kinetra::Vec2 neighbor{};`

## Line 26

````cpp
/// The neighbor placed where it is predicted to be at the contact, for its outline:
````

Before: `kinetra::Body other{};`

## Line 27

````cpp
/// under legacy steering the obstacle's own body, under reciprocal avoidance the shape
````

Before: `kinetra::Body other{};`

## Line 28

````cpp
/// that avoidance gives it: a mover's bounding circle, a terrain box as itself, other
````

Before: `kinetra::Body other{};`

## Line 29

````cpp
/// terrain as its bounding circle.
````

Before: `kinetra::Body other{};`

## Line 33

````cpp
/// What one body's steering took into account in the last tick: the debug layer AIDS.
````

Before: `struct MotionAids {`

## Line 34

````cpp
/// Recording it changes no motion.
````

Before: `struct MotionAids {`

## Line 36

````cpp
/// Where the body was when it steered.
````

Before: `kinetra::Vec2 position{};`

## Line 38

````cpp
/// The velocity its steering aims for without neighbors: kinetra::SteerForces::desired,
````

Before: `kinetra::Vec2 wanted{};`

## Line 39

````cpp
/// the arrival toward its target, in units per second.
````

Before: `kinetra::Vec2 wanted{};`

## Line 41

````cpp
/// The neighbor its avoidance answers: under legacy steering the obstacle of
````

Before: `std::optional<EncounterAid> encounter;`

## Line 42

````cpp
/// kinetra::steer_forces()' nearest hit, under reciprocal avoidance the neighbor that
````

Before: `std::optional<EncounterAid> encounter;`

## Line 43

````cpp
/// touches first at the current velocities (kinetra::first_contact()). Empty for none.
````

Before: `std::optional<EncounterAid> encounter;`

## Line 45

````cpp
/// Half the side of the square around `position` in which steering takes moving
````

Before: `float range{}, terrain_range{};`

## Line 46

````cpp
/// neighbors, and of the one in which it takes terrain; zero when it takes no terrain.
````

Before: `float range{}, terrain_range{};`

## Line 48

````cpp
/// The neighbors it took, moving bodies and terrain, in the order it took them.
````

Before: `std::vector<SensedBody> sensed;`

## Line 52

````cpp
/// What the steering of the last tick recorded per body, for the views that draw it: the
````

Before: `using SteeringRecord = kinetra::DiagnosticRecord<MotionAids, kinetra::SteerForces>;`

## Line 53

````cpp
/// steering forces of every steered body while forces are recorded, and the motion aids of the
````

Before: `using SteeringRecord = kinetra::DiagnosticRecord<MotionAids, kinetra::SteerForces>;`

## Line 54

````cpp
/// aided bodies, by handle (Kinetra's [diagnostic record](kinetra/simulation/diagnostic_record.h)).
````

Before: `using SteeringRecord = kinetra::DiagnosticRecord<MotionAids, kinetra::SteerForces>;`

## Line 55

````cpp
///
````

Before: `using SteeringRecord = kinetra::DiagnosticRecord<MotionAids, kinetra::SteerForces>;`

## Line 56

````cpp
/// Under kinetra::AidedBodies::selected the aided body is the selected agent's; under
````

Before: `using SteeringRecord = kinetra::DiagnosticRecord<MotionAids, kinetra::SteerForces>;`

## Line 57

````cpp
/// kinetra::AidedBodies::all every steered body: the awake agents and the player while it walks
````

Before: `using SteeringRecord = kinetra::DiagnosticRecord<MotionAids, kinetra::SteerForces>;`

## Line 58

````cpp
/// to a goal. The forces of a body are the parts of the steering that set its acceleration.
````

Before: `using SteeringRecord = kinetra::DiagnosticRecord<MotionAids, kinetra::SteerForces>;`

## Line 59

````cpp
/// Legacy steering: kinetra::steer_forces(). Reciprocal avoidance: `seek` is the acceleration
````

Before: `using SteeringRecord = kinetra::DiagnosticRecord<MotionAids, kinetra::SteerForces>;`

## Line 60

````cpp
/// avoid_collisions() chooses with no neighbor, `avoidance` the result less `seek`,
````

Before: `using SteeringRecord = kinetra::DiagnosticRecord<MotionAids, kinetra::SteerForces>;`

## Line 61

````cpp
/// `separation` zero. A body that was not steered (asleep, a prop, the player under manual
````

Before: `using SteeringRecord = kinetra::DiagnosticRecord<MotionAids, kinetra::SteerForces>;`

## Line 62

````cpp
/// control, terrain) has neither. Simulation::update() begins it for the tick's movers and
````

Before: `using SteeringRecord = kinetra::DiagnosticRecord<MotionAids, kinetra::SteerForces>;`

## Line 63

````cpp
/// keeps their inputs; streaming forgets it when it changes the movers. Recording changes no
````

Before: `using SteeringRecord = kinetra::DiagnosticRecord<MotionAids, kinetra::SteerForces>;`

## Line 64

````cpp
/// motion.
````

Before: `using SteeringRecord = kinetra::DiagnosticRecord<MotionAids, kinetra::SteerForces>;`

## Line 67

````cpp
// namespace demo
````
