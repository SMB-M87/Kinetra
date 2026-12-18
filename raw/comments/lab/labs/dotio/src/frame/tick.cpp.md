# Comments of labs/dotio/src/frame/tick.cpp

Raw material, not published: the comments removed from `labs/dotio/src/frame/tick.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 9

````cpp
// The dying ticks: the player of a round that is over neither moves nor regenerates.
````

Before: `if (tick.simulation.round_over())`

## Line 63

````cpp
// Clamp rewards from contact kills as well as projectile kills.
````

Before: `player.health = std::clamp(player.health, 0.f, player.max_health);`

## Line 68

````cpp
// namespace dotio
````
