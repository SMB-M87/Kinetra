# Comments of labs/evo/include/evo/saves.h

Raw material, not published: the comments removed from `labs/evo/include/evo/saves.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// Evo's large entries in the run's store (kinetra_lab::Store): saved generations (`--save`
````

Before: `namespace evo::saves {`

## Line 11

````cpp
/// without a directory) and saved worlds (`--save-world` without a file), under `evo/` and
````

Before: `namespace evo::saves {`

## Line 12

````cpp
/// within kinetra_lab::budgets::evo(), the oldest removed first. Bytes as Evo writes them to a
````

Before: `namespace evo::saves {`

## Line 13

````cpp
/// file (evo/archive.h, World::store), not a kinetra_lab::Document. Links kinetra_lab_storage:
````

Before: `namespace evo::saves {`

## Line 14

````cpp
/// for composition roots and tests, never for the logic.
````

Before: `namespace evo::saves {`

## Line 17

````cpp
/// The entry of a generation of seed `seed` at `seconds` of a run started at `stamp`
````

Before: `[[nodiscard]] std::string generation_name(const std::string &stamp, std::uint32_t seed,`

## Line 18

````cpp
/// (kinetra_lab::time_stamp): `evo/generations/<stamp>-seed<seed>-<seconds>s.evo`, the seconds
````

Before: `[[nodiscard]] std::string generation_name(const std::string &stamp, std::uint32_t seed,`

## Line 19

````cpp
/// padded so that a run's generations sort by age.
````

Before: `[[nodiscard]] std::string generation_name(const std::string &stamp, std::uint32_t seed,`

## Line 22

````cpp
/// The entry of a world stored at tick `ticks` of a run started at `stamp`:
````

Before: `[[nodiscard]] std::string world_name(const std::string &stamp, std::uint64_t ticks);`

## Line 23

````cpp
/// `evo/worlds/<stamp>-tick<ticks>.world`, the ticks padded to 12 digits. Generations and worlds
````

Before: `[[nodiscard]] std::string world_name(const std::string &stamp, std::uint64_t ticks);`

## Line 24

````cpp
/// share one budget, whose age order is by file name, so both begin it with the stamp.
````

Before: `[[nodiscard]] std::string world_name(const std::string &stamp, std::uint64_t ticks);`

## Line 27

````cpp
/// Two runs started in the same UTC second with the same seed, saving into one store, name their
````

Before: `std::string save_generation(kinetra_lab::Store &store, const World &world, const std::string &stamp,`

## Line 28

````cpp
/// entries alike, and the later write replaces the earlier.
````

Before: `std::string save_generation(kinetra_lab::Store &store, const World &world, const std::string &stamp,`

## Line 30

````cpp
/// Stores the creatures of `world` (evo::snapshot) as generation_name(); the name, or empty
````

Before: `std::string save_generation(kinetra_lab::Store &store, const World &world, const std::string &stamp,`

## Line 31

````cpp
/// when the generation is larger than the budget or the store has no room for it.
````

Before: `std::string save_generation(kinetra_lab::Store &store, const World &world, const std::string &stamp,`

## Line 34

````cpp
/// Stores `world` whole (World::store) as world_name(); the name, or empty as above.
````

Before: `std::string save_world(kinetra_lab::Store &store, const World &world, const std::string &stamp);`

## Line 37

````cpp
// namespace evo::saves
````
