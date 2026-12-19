# Comments of labs/evo/include/evo/clusters.h

Raw material, not published: the comments removed from `labs/evo/include/evo/clusters.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The groups of creatures in a world (#631): who lives near whom, so that a camera or the map
````

Before: `#include "evo/world.h"`

## Line 3

````cpp
// finds them again in an open world that has no edge.
````

Before: `#include "evo/world.h"`

## Line 15

````cpp
/// How far apart two creatures of one group may be, in sense reaches: two, so that two
````

Before: `inline constexpr float cluster_reach_senses = 2;`

## Line 16

````cpp
/// creatures that could each sense a third between them stay one group.
````

Before: `inline constexpr float cluster_reach_senses = 2;`

## Line 19

````cpp
/// The reach that joins two creatures into one group, in world units:
````

Before: `float cluster_reach(const WorldSettings &settings);`

## Line 20

````cpp
/// cluster_reach_senses times a creature's sense reach, (1 + sense radii) body radii.
````

Before: `float cluster_reach(const WorldSettings &settings);`

## Line 23

````cpp
/// One group of living creatures: every creature joined to another of it by a chain of
````

Before: `struct CreatureCluster {`

## Line 24

````cpp
/// creatures, each within cluster_reach() of the next (kinetra::proximity_clusters()).
````

Before: `struct CreatureCluster {`

## Line 26

````cpp
/// Where its creatures are on average, and the box around them, in world units.
````

Before: `kinetra::Vec2 center{};`

## Line 29

````cpp
/// Its creatures, hunters included; at least one.
````

Before: `std::size_t count{};`

## Line 31

````cpp
/// Its grazers per tribe, indexed by tribe, as long as its largest tribe needs; and its
````

Before: `std::vector<std::size_t> tribes;`

## Line 32

````cpp
/// hunters, all tribes together, as the census counts them.
````

Before: `std::vector<std::size_t> tribes;`

## Line 35

````cpp
/// The tribe with the most grazers in it, the lowest of a tie; meaningless while
````

Before: `std::uint8_t tribe{};`

## Line 36

````cpp
/// `tribes` is empty (only hunters).
````

Before: `std::uint8_t tribe{};`

## Line 40

````cpp
/// The groups of `world`'s living creatures, largest first; among groups of the same size,
````

Before: `std::vector<CreatureCluster> creature_clusters(const World &world);`

## Line 41

````cpp
/// the one with the creature that comes first in World::creatures() first. Empty for an empty
````

Before: `std::vector<CreatureCluster> creature_clusters(const World &world);`

## Line 42

````cpp
/// world. Reads the world and changes nothing in it.
````

Before: `std::vector<CreatureCluster> creature_clusters(const World &world);`

## Line 45

````cpp
// namespace evo
````
