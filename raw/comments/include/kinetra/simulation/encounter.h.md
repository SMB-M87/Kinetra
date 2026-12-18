# Comments of include/kinetra/simulation/encounter.h

Raw material, not published: the comments removed from `include/kinetra/simulation/encounter.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 9

````cpp
/// A first contact between an agent and one of its neighbors that a solver predicts: the
````

Before: `struct Encounter {`

## Line 10

````cpp
/// neighbor its avoidance answers, for diagnostics and debug drawing. Positions in world
````

Before: `struct Encounter {`

## Line 11

````cpp
/// units; `time` in the caller's time unit, the one its velocities use.
````

Before: `struct Encounter {`

## Line 13

````cpp
/// Index of the neighbor in the span the caller passed to the solver.
````

Before: `std::size_t neighbor{};`

## Line 15

````cpp
/// Time until the predicted contact, from now; zero for a pair that touches already.
````

Before: `float time{};`

## Line 17

````cpp
/// Where the agent and the neighbor are predicted to be at that contact, as the solver
````

Before: `Vec2 agent{}, other{};`

## Line 18

````cpp
/// that names it predicts them (see each solver's contract).
````

Before: `Vec2 agent{}, other{};`

## Line 22

````cpp
// namespace kinetra
````
