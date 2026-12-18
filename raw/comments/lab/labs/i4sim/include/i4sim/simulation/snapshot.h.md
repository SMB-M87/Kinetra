# Comments of labs/i4sim/include/i4sim/simulation/snapshot.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/snapshot.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// i4sim's snapshot (SMB-M87/Kinetra#426): a simulation in Kinetra's snapshot contract
````

Before: `namespace i4sim {`

## Line 11

````cpp
/// (`kinetra/simulation/snapshot.h`), stored as its whole state (Simulation::store()) and
````

Before: `namespace i4sim {`

## Line 12

````cpp
/// restored from it without running again.
````

Before: `namespace i4sim {`

## Line 15

````cpp
/// The kind and version in the header line of i4sim's snapshot (kinetra::SnapshotHeader).
````

Before: `inline constexpr std::string_view snapshot_kind = "i4sim";`

## Line 16

````cpp
/// Version 1 is the header line followed by Simulation::store()'s state, which has its own
````

Before: `inline constexpr std::string_view snapshot_kind = "i4sim";`

## Line 17

````cpp
/// version.
````

Before: `inline constexpr std::string_view snapshot_kind = "i4sim";`

## Line 21

````cpp
/// Writes `simulation` as i4sim's snapshot: the header line with its tick and fingerprint, then
````

Before: `void store_snapshot(std::ostream &out, const Simulation &simulation);`

## Line 22

````cpp
/// Simulation::store().
````

Before: `void store_snapshot(std::ostream &out, const Simulation &simulation);`

## Line 24

````cpp
/// The simulation store_snapshot() wrote. Throws std::runtime_error for another kind or version,
````

Before: `Simulation restored_snapshot(std::istream &in);`

## Line 25

````cpp
/// for what Simulation::restored() refuses, and when the restored simulation's fingerprint is
````

Before: `Simulation restored_snapshot(std::istream &in);`

## Line 26

````cpp
/// not the stored one.
````

Before: `Simulation restored_snapshot(std::istream &in);`

## Line 29

````cpp
// namespace i4sim
````
