# Comments of labs/i4sim/src/simulation/inspector.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/inspector.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 36

````cpp
// namespace
````

Before: `kinetra::InspectorSnapshot inspect_mover(const Simulation &simulation, std::size_t index) {`

## Line 43

````cpp
// A mover's velocity and accelerations are per step; the inspector shows them per second.
````

Before: `const double rate = settings.steps_per_second;`

## Line 66

````cpp
// Times show in seconds, never in ticks: the step is a numerical choice, not part of the factory.
````

Before: `const auto seconds = [&](std::uint64_t ticks) {`

## Line 111

````cpp
// namespace i4sim
````
