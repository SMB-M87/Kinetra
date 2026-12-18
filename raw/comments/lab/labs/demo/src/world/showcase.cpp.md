# Comments of labs/demo/src/world/showcase.cpp

Raw material, not published: the comments removed from `labs/demo/src/world/showcase.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
// Holding at the first stop for the whole pause already: the first update turns.
````

Before: `return {ShuttleScript(std::move(stops), turn, pause), pause};`

## Line 22

````cpp
// Holding for the whole pause already: the first update sends every agent.
````

Before: `return {RoamScript(agents, area, pause, seed), pause};`

## Line 108

````cpp
// namespace demo
````
