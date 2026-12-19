# Comments of labs/evo/src/code.cpp

Raw material, not published: the comments removed from `labs/evo/src/code.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// A code of a creature whose body is today's keeps version 1, as before bodies had genes;
````

Before: `constexpr std::string_view prefix = "EVO1-", genes_prefix = "EVO2-", mind_prefix = "EVO3-";`

## Line 15

````cpp
/// version 2 adds the genes of its body.
````

Before: `constexpr std::string_view prefix = "EVO1-", genes_prefix = "EVO2-", mind_prefix = "EVO3-";`

## Line 18

````cpp
/// Largest size of a gene as a byte: a gene of the scale is this many steps.
````

Before: `constexpr int steps = 127;`

## Line 20

````cpp
/// Bytes before the genes: the layout, the role and the scale.
````

Before: `constexpr std::size_t head = 3 + 1 + 4;`

## Line 23

````cpp
/// A mind's code (#651): its kind, its layout (senses, hidden units, outputs, attention slots)
````

Before: `constexpr std::size_t mind_head = 6;`

## Line 24

````cpp
/// and the role, then a scale per group of genes, so that a time constant does not cost the
````

Before: `constexpr std::size_t mind_head = 6;`

## Line 25

````cpp
/// weights their precision: the sense, temperament and output weights; the recurrent weights;
````

Before: `constexpr std::size_t mind_head = 6;`

## Line 26

````cpp
/// the time constants; the attention's weights (#651 step 2). A code of a mind written before
````

Before: `constexpr std::size_t mind_head = 6;`

## Line 27

````cpp
/// attention has no attention slots and its first three groups; it decodes with its attention
````

Before: `constexpr std::size_t mind_head = 6;`

## Line 28

````cpp
/// zero.
````

Before: `constexpr std::size_t mind_head = 6;`

## Line 32

````cpp
/// The bounds of the groups of a mind's genes with `slots` attention slots.
````

Before: `std::span<const std::size_t> mind_groups(std::size_t slots) {`

## Line 66

````cpp
/// The size of the largest gene.
````

Before: `float largest(std::span<const float> genome) {`

## Line 76

````cpp
/// `value`, within [-steps, steps], rounded half away from zero.
````

Before: `int nearest_step(float value) {`

## Line 81

````cpp
// namespace
````

Before: `std::string encode(const Brain &brain, Role role, const Body &body, const Temperament &temperament,`

## Line 96

````cpp
// A reflex brain is one group of genes; a mind's groups each take a scale of their own.
````

Before: `const std::array<std::size_t, 2> reflex_group{0, gene_count};`

## Line 111

````cpp
// A mind's code always says how many genes beside its brain follow.
````

Before: `if (mind && !with_genes)`

## Line 122

````cpp
// Three bytes are four characters; a last group of one or two bytes is two or three.
````

Before: `for (std::size_t at = 0; at < bytes.size(); at += 3) {`

## Line 160

````cpp
// A mind's code starts with its kind; its layout then follows as a reflex brain's does.
````

Before: `const std::size_t at = mind ? 1 : 0;`

## Line 174

````cpp
// A code of version 2 or 3 says after the brain how many genes beside it follow, four bytes each.
````

Before: `const std::size_t brain_bytes = mind ? mind_payload(slots) : brain_payload;`

## Line 211

````cpp
// namespace evo
````
