# Comments of labs/demo/include/demo/world/inspector.h

Raw material, not published: the comments removed from `labs/demo/include/demo/world/inspector.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// Details for the currently selected agent, if it still belongs to the simulation.
````

Before: `std::optional<kinetra::InspectorSnapshot> inspect_agent(const Simulation &simulation);`

## Line 12

````cpp
/// Details for the agent whose home matches these world coordinates, if it is resident.
````

Before: `std::optional<kinetra::InspectorSnapshot> inspect_agent(const Simulation &simulation, kinetra::Vec2 home);`

## Line 14

````cpp
// namespace demo
````
