# Comments of labs/evo/include/evo/crowd.h

Raw material, not published: the comments removed from `labs/evo/include/evo/crowd.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 9

````cpp
/// The populations the speed table (`kinetra_evo --speed-table`) measures, in creatures.
````

Before: `inline constexpr std::array<int, 4> crowd_populations{100, 300, 1000, 3000};`

## Line 12

````cpp
/// The population the default settings of a meadow feed, about: `crowd_settings()` scales a
````

Before: `inline constexpr int crowd_reference_population = 100;`

## Line 13

````cpp
/// world by the share of it that a population asks for.
````

Before: `inline constexpr int crowd_reference_population = 100;`

## Line 16

````cpp
/// The settings of a world grown to hold `population` creatures at the density of the lab's
````

Before: `WorldSettings crowd_settings(WorldSettings base, int population);`

## Line 17

````cpp
/// own game: `base` with its area, rocks and food (rate, limit, start and the open world's
````

Before: `WorldSettings crowd_settings(WorldSettings base, int population);`

## Line 18

````cpp
/// budget of fruit under flow) and, when it settles, its material scaled by `population /
````

Before: `WorldSettings crowd_settings(WorldSettings base, int population);`

## Line 19

````cpp
/// crowd_reference_population`, the founders and the population limit set to `population`, and rescue left as
````

Before: `WorldSettings crowd_settings(WorldSettings base, int population);`

## Line 20

````cpp
/// it is. Every rule other than the size stays the lab's, so the time a tick takes in it measures what a tick
````

Before: `WorldSettings crowd_settings(WorldSettings base, int population);`

## Line 21

````cpp
/// of the lab's own game costs at that population. Throws std::invalid_argument unless `population` is at
````

Before: `WorldSettings crowd_settings(WorldSettings base, int population);`

## Line 22

````cpp
/// least one and the scaled settings are valid (World::World).
````

Before: `WorldSettings crowd_settings(WorldSettings base, int population);`

## Line 25

````cpp
// namespace evo
````
