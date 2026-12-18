# Comments of labs/i4sim/include/i4sim/simulation/motion_aids.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/motion_aids.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// The predicted first contact that a mover's steering answers, in millimeters and steps.
````

Before: `struct MoverEncounter {`

## Line 14

````cpp
/// Index of the neighbor in Simulation::fleet().movers.
````

Before: `std::size_t neighbor{};`

## Line 16

````cpp
/// Steps until the contact; zero for a pair that touches already.
````

Before: `float steps{};`

## Line 18

````cpp
/// Where the mover and the neighbor are predicted to be at the contact, as the solver
````

Before: `kinetra::Vec2 mover{}, other{};`

## Line 19

````cpp
/// predicts them: under Original the mover at its step and the neighbor at its own, which
````

Before: `kinetra::Vec2 mover{}, other{};`

## Line 20

````cpp
/// may be another one (kinetra::SteeringForces::encounter).
````

Before: `kinetra::Vec2 mover{}, other{};`

## Line 24

````cpp
/// What one mover's steering took into account in the last tick: the debug layer AIDS.
````

Before: `struct MoverAids {`

## Line 25

````cpp
/// Recording it changes no decision.
````

Before: `struct MoverAids {`

## Line 27

````cpp
/// Where the mover was when it steered, in millimeters.
````

Before: `kinetra::Vec2 position{};`

## Line 29

````cpp
/// The velocity its steering aims for without neighbors, the arrival toward its target, in
````

Before: `kinetra::Vec2 wanted{};`

## Line 30

````cpp
/// millimeters per step: kinetra::SteeringForces::desired or kinetra::SteerForces::desired
````

Before: `kinetra::Vec2 wanted{};`

## Line 31

````cpp
/// of the solver its profile steers with.
````

Before: `kinetra::Vec2 wanted{};`

## Line 33

````cpp
/// The neighbor its steering answers: under Original the one priority steering predicts
````

Before: `std::optional<MoverEncounter> encounter;`

## Line 34

````cpp
/// to overlap soonest, under Improved the obstacle of steering's nearest hit, under
````

Before: `std::optional<MoverEncounter> encounter;`

## Line 35

````cpp
/// Reciprocal the one that touches first at the current velocities
````

Before: `std::optional<MoverEncounter> encounter;`

## Line 36

````cpp
/// (kinetra::first_contact()). Empty for none, and always under Experimental RVO, whose
````

Before: `std::optional<MoverEncounter> encounter;`

## Line 37

````cpp
/// tangent steering names none.
````

Before: `std::optional<MoverEncounter> encounter;`

## Line 39

````cpp
/// Half the side of the square around `position` in which steering takes movers, and the
````

Before: `float range{}, border_range{};`

## Line 40

````cpp
/// distance within which it takes borders, in millimeters.
````

Before: `float range{}, border_range{};`

## Line 42

````cpp
/// The movers it took, by index in Simulation::fleet().movers, and the borders, by index in
````

Before: `std::vector<std::size_t> movers, borders;`

## Line 43

````cpp
/// Simulation::floor_plan().borders(), in the order it took them.
````

Before: `std::vector<std::size_t> movers, borders;`

## Line 47

````cpp
// namespace i4sim
````
