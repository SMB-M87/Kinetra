# Comments of labs/evo/include/evo/code.h

Raw material, not published: the comments removed from `labs/evo/include/evo/code.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// A creature written as a code to share: text that a friend pastes or saves in a file to
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 11

````cpp
/// load the same brain and role, for instance to let it duel with theirs.
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 12

````cpp
///
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 13

````cpp
/// The code is `EVO1-` and then URL-safe Base64 (A–Z, a–z, 0–9, `-`, `_`, no padding) of:
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 14

````cpp
/// the brain's layout (senses, hidden units and outputs, a byte each), the role, the scale of
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 15

````cpp
/// the genes as the four bytes of a float, each gene as one signed byte (the gene divided by
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 16

````cpp
/// the scale, rounded), and a 32-bit FNV-1a checksum of all that. A brain of 435 genes is
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 17

````cpp
/// about 600 characters.
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 18

````cpp
///
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 19

````cpp
/// A creature whose body or temperament differs from today's (evo/genes.h) is written as
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 20

````cpp
/// `EVO2-`, which after the genes of the brain holds the number of its genes beside the brain,
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 21

````cpp
/// a byte, and each of them as the four bytes of a float, exactly, before the checksum, in the
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 22

````cpp
/// order of evo::genes_of(): the body's four, and the temperament's three only when they are
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 23

````cpp
/// not the defaults. A creature of today's genes is still written as `EVO1-`, so a code shared
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 24

````cpp
/// before bodies had genes shares as it was, and one of step 2's bodies as it was.
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 25

````cpp
///
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 26

````cpp
/// A mind (#651) is written as `EVO3-`: its kind (a byte, 1), its layout (senses, hidden
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 27

````cpp
/// units, outputs and attention slots, a byte each), the role, a scale per group of genes as
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 28

````cpp
/// four bytes each (the sense, temperament and output weights; the recurrent weights; the time
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 29

````cpp
/// constants), each gene as one signed byte of its group's scale, the number of its genes
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 30

````cpp
/// beside the brain, a byte that may be 0, and those genes as in `EVO2-`, then the checksum.
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 31

````cpp
/// A mind of 639 genes is about 880 characters. A reflex brain is written as before.
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 32

````cpp
///
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 33

````cpp
/// A code keeps a brain to within half a scale step per gene, so a decoded brain decides
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 34

````cpp
/// almost, not exactly, as the original did; encoding a decoded brain gives the same code.
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 35

````cpp
/// A tribe is not kept: who the creature duels with gives it one.
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body = {}, const Temperament &temperament = {},`

## Line 39

````cpp
/// What a code holds.
````

Before: `struct Decoded {`

## Line 43

````cpp
/// Today's body and temperament for an `EVO1-` code; today's temperament for an `EVO2-`
````

Before: `Body body{};`

## Line 44

````cpp
/// code of four genes. Its diligence is 0: a code does not carry it.
````

Before: `Body body{};`

## Line 47

````cpp
/// Factors of 1 unless the code holds them.
````

Before: `Mutation mutation{};`

## Line 51

````cpp
/// Reads a code that encode() wrote; spaces and line breaks around it and within it are
````

Before: `Decoded decode(std::string_view code);`

## Line 52

````cpp
/// ignored, so a code that a mail program wrapped still reads. Throws std::invalid_argument
````

Before: `Decoded decode(std::string_view code);`

## Line 53

````cpp
/// that says what is wrong for anything else: none of `EVO1-`, `EVO2-` and `EVO3-`, a character
````

Before: `Decoded decode(std::string_view code);`

## Line 54

````cpp
/// outside the alphabet, a length that is not this layout's, a brain of another kind or layout, a
````

Before: `Decoded decode(std::string_view code);`

## Line 55

````cpp
/// checksum that does not match (a character changed), an unknown role, more genes beside the
````

Before: `Decoded decode(std::string_view code);`

## Line 56

````cpp
/// brain than this program knows, or a gene out of its range (evo::genes_from). Genes that a
````

Before: `Decoded decode(std::string_view code);`

## Line 57

````cpp
/// code lacks keep their defaults.
````

Before: `Decoded decode(std::string_view code);`

## Line 60

````cpp
// namespace evo
````
