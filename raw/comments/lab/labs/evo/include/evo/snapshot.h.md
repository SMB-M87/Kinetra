# Comments of labs/evo/include/evo/snapshot.h

Raw material, not published: the comments removed from `labs/evo/include/evo/snapshot.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// Evo's snapshot (SMB-M87/Kinetra#426): a world in Kinetra's snapshot contract
````

Before: `namespace evo {`

## Line 11

````cpp
/// (`kinetra/simulation/snapshot.h`), so a fault leaves the whole world behind and a run can be
````

Before: `namespace evo {`

## Line 12

````cpp
/// restored at a tick and compared by its fingerprints.
````

Before: `namespace evo {`

## Line 15

````cpp
/// The kind and version in the header line of Evo's snapshot (kinetra::SnapshotHeader). Version
````

Before: `inline constexpr std::string_view snapshot_kind = "evo";`

## Line 16

````cpp
/// 1 is the header line followed by World::store()'s text, which has its own version.
````

Before: `inline constexpr std::string_view snapshot_kind = "evo";`

## Line 20

````cpp
/// Writes `world` as Evo's snapshot: the header line with its tick and fingerprint, then
````

Before: `void store_snapshot(std::ostream &out, const World &world);`

## Line 21

````cpp
/// World::store().
````

Before: `void store_snapshot(std::ostream &out, const World &world);`

## Line 23

````cpp
/// The world store_snapshot() wrote, under `rules` as World::restored() takes them. Throws
````

Before: `World restored_snapshot(std::istream &in, const WorldSettings &rules);`

## Line 24

````cpp
/// std::runtime_error for another kind or version, for what World::restored() refuses, and
````

Before: `World restored_snapshot(std::istream &in, const WorldSettings &rules);`

## Line 25

````cpp
/// when the restored world's fingerprint is not the stored one.
````

Before: `World restored_snapshot(std::istream &in, const WorldSettings &rules);`

## Line 28

````cpp
// namespace evo
````
