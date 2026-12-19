# Comments of labs/evo/src/archive.cpp

Raw material, not published: the comments removed from `labs/evo/src/archive.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// Version 2 added the role after the tribe, version 3 the number of outputs to the layout,
````

Before: `constexpr int plain_version = 3, genes_version = 4, version = 5;`

## Line 17

````cpp
/// version 4 the genes of each body after its brain (evo/genes.h), and of its temperament when
````

Before: `constexpr int plain_version = 3, genes_version = 4, version = 5;`

## Line 18

````cpp
/// they are not the defaults, version 5 a generation of minds (#651): a line `brain` with the
````

Before: `constexpr int plain_version = 3, genes_version = 4, version = 5;`

## Line 19

````cpp
/// kind and layout of its brains in place of `senses`. A snapshot is written in the lowest
````

Before: `constexpr int plain_version = 3, genes_version = 4, version = 5;`

## Line 20

````cpp
/// version that holds it, and versions 3 to 5 are read. A generation keeps no mind's state:
````

Before: `constexpr int plain_version = 3, genes_version = 4, version = 5;`

## Line 21

````cpp
/// a founder starts at rest. A generation of minds written before attention (#651 step 2)
````

Before: `constexpr int plain_version = 3, genes_version = 4, version = 5;`

## Line 22

````cpp
/// has no attention slots in its layout and fewer genes; it reads with its attention zero.
````

Before: `constexpr int plain_version = 3, genes_version = 4, version = 5;`

## Line 24

````cpp
/// More creatures than any meadow holds; a file that claims more is refused before memory is.
````

Before: `constexpr std::uint64_t most_creatures = 1'000'000;`

## Line 27

````cpp
/// Whether a brain of `kind` with `slots` attention slots is one this program reads, and if so
````

Before: `bool held_by(BrainKind kind, std::uint64_t slots, std::size_t &genes) {`

## Line 28

````cpp
/// the genes each holds into `genes`.
````

Before: `bool held_by(BrainKind kind, std::uint64_t slots, std::size_t &genes) {`

## Line 54

````cpp
// namespace
````

Before: `Snapshot snapshot(const World &world, std::uint32_t seed) {`

## Line 186

````cpp
// namespace evo
````
