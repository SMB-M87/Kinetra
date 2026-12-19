# Comments of labs/evo/include/evo/open_world.h

Raw material, not published: the comments removed from `labs/evo/include/evo/open_world.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The open world of the release: one world, kept in the repository as a file, that every
````

Before: `#include "evo/world.h"`

## Line 3

````cpp
// release lets live on for a while and stores again (issue 575).
````

Before: `#include "evo/world.h"`

## Line 11

````cpp
/// The stored open world of this release, as World::store() wrote it. It is compiled in from
````

Before: `std::string_view stored_open_world_text();`

## Line 12

````cpp
/// `labs/evo/worlds/open.world`, so a program has it without a file beside it.
````

Before: `std::string_view stored_open_world_text();`

## Line 15

````cpp
/// The open world of this release, restored to live on under `rules`: the world the stored
````

Before: `World stored_open_world(const WorldSettings &rules = {});`

## Line 16

````cpp
/// schools' graduates founded on `open_world_seed`, as it stood when the release stored it.
````

Before: `World stored_open_world(const WorldSettings &rules = {});`

## Line 17

````cpp
/// Its habitat, its extents, settling and tools are its own, as World::restored() says.
````

Before: `World stored_open_world(const WorldSettings &rules = {});`

## Line 18

````cpp
/// Throws as World::restored() does when `rules` are invalid.
````

Before: `World stored_open_world(const WorldSettings &rules = {});`

## Line 21

````cpp
/// The creature code of the hunter founder stored with the open world of this release
````

Before: `std::string_view stored_open_world_hunter_text();`

## Line 22

````cpp
/// (evo/code.h), compiled in from `labs/evo/worlds/open.hunter` (#910).
````

Before: `std::string_view stored_open_world_hunter_text();`

## Line 25

````cpp
/// The hunter founder stored with the open world of this release: the hand's HUNTERS releases
````

Before: `Founder stored_open_world_hunter();`

## Line 26

````cpp
/// copies of it there (Application::give_hunter_founder()), so that world needs no school at
````

Before: `Founder stored_open_world_hunter();`

## Line 27

````cpp
/// its start. It is the hunters' pupil of Demo for `open_world_seed`, of reflex brains, as
````

Before: `Founder stored_open_world_hunter();`

## Line 28

````cpp
/// `kinetra_evo --seed 4 --hold-hunter FILE` stores it, and keeps Demo's tribe; a code keeps
````

Before: `Founder stored_open_world_hunter();`

## Line 29

````cpp
/// its brain to within half a scale step per gene (evo::decode). It is no founder of the
````

Before: `Founder stored_open_world_hunter();`

## Line 30

````cpp
/// stored world, so no hunter rescue starts from it. Throws std::runtime_error when the
````

Before: `Founder stored_open_world_hunter();`

## Line 31

````cpp
/// stored code is damaged or holds no hunter.
````

Before: `Founder stored_open_world_hunter();`

## Line 34

````cpp
/// Tops up each school to eight living grazers before a release stores its advanced world.
````

Before: `std::size_t admit_release_graduates(World &world);`

## Line 35

````cpp
/// Takes graduates in stored class order, cycling if needed. Returns the number that walked
````

Before: `std::size_t admit_release_graduates(World &world);`

## Line 36

````cpp
/// in. Throws std::runtime_error if a school in need has no graduates or the world cannot
````

Before: `std::size_t admit_release_graduates(World &world);`

## Line 37

````cpp
/// fit all the arrivals. Use after advancing the world; ordinary play and saves omit it.
````

Before: `std::size_t admit_release_graduates(World &world);`

## Line 40

````cpp
// namespace evo
````
