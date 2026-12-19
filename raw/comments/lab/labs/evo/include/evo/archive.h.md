# Comments of labs/evo/include/evo/archive.h

Raw material, not published: the comments removed from `labs/evo/include/evo/archive.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// A generation kept to look at again: every creature of a meadow at one moment, with its
````

Before: `struct Snapshot {`

## Line 13

````cpp
/// brain and its place in the line of descent, and when and where it was taken.
````

Before: `struct Snapshot {`

## Line 15

````cpp
/// Seed of the meadow, and its ticks when the snapshot was taken.
````

Before: `std::uint32_t seed{};`

## Line 18

````cpp
/// The creatures, oldest first. Position, velocity, facing and action are not kept: a
````

Before: `std::vector<Creature> creatures;`

## Line 19

````cpp
/// stored generation starts in a fresh meadow.
````

Before: `std::vector<Creature> creatures;`

## Line 23

````cpp
/// The creatures of `world` as they stand, for the meadow of `seed`.
````

Before: `Snapshot snapshot(const World &world, std::uint32_t seed);`

## Line 26

````cpp
/// Writes `snapshot` as text: a header, then a line per creature with its numbers, its
````

Before: `void write(std::ostream &out, const Snapshot &snapshot);`

## Line 27

````cpp
/// genome and, when any body or temperament differs from today's (evo/genes.h) or the brains
````

Before: `void write(std::ostream &out, const Snapshot &snapshot);`

## Line 28

````cpp
/// are minds, its genes beside the brain (evo::genes_of). A generation of minds is version 5
````

Before: `void write(std::ostream &out, const Snapshot &snapshot);`

## Line 29

````cpp
/// and names the kind of its brains in its header. Throws std::invalid_argument for brains of
````

Before: `void write(std::ostream &out, const Snapshot &snapshot);`

## Line 30

````cpp
/// two kinds. Every
````

Before: `void write(std::ostream &out, const Snapshot &snapshot);`

## Line 31

````cpp
/// float is written as the eight hexadecimal digits of its bits, so read() returns the same
````

Before: `void write(std::ostream &out, const Snapshot &snapshot);`

## Line 32

````cpp
/// values bit for bit, on every platform.
````

Before: `void write(std::ostream &out, const Snapshot &snapshot);`

## Line 35

````cpp
/// Reads what write() wrote. Throws std::runtime_error that says what is wrong for anything
````

Before: `Snapshot read(std::istream &in);`

## Line 36

````cpp
/// else: another format or version, a brain of another layout, a missing or malformed line,
````

Before: `Snapshot read(std::istream &in);`

## Line 37

````cpp
/// a number out of range, a value that is not finite.
````

Before: `Snapshot read(std::istream &in);`

## Line 40

````cpp
/// The creatures of `snapshot` as founders, each with its own brain, tribe, role, body and temperament, in
````

Before: `std::vector<Founder> founders(const Snapshot &snapshot);`

## Line 41

````cpp
/// order.
````

Before: `std::vector<Founder> founders(const Snapshot &snapshot);`

## Line 44

````cpp
// namespace evo
````
