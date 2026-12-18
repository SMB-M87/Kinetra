# Comments of labs/i4sim/include/i4sim/simulation/inspector.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/inspector.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 8

````cpp
/// Snapshot of the mover at `index`, using simulation units. Throws std::out_of_range
````

Before: `kinetra::InspectorSnapshot inspect_mover(const Simulation &simulation, std::size_t index);`

## Line 9

````cpp
/// if the index is outside the simulation's mover list.
````

Before: `kinetra::InspectorSnapshot inspect_mover(const Simulation &simulation, std::size_t index);`

## Line 12

````cpp
// namespace i4sim
````
