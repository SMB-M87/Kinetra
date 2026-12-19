# Comments of labs/evo/include/evo/trials.h

Raw material, not published: the comments removed from `labs/evo/include/evo/trials.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Trials: one brain measured against another, each in a world of its own without a window.
````

Before: `#include "evo/code.h"`

## Line 3

````cpp
// A duel founds a world with two lines and counts who is left; a foraging trial counts what
````

Before: `#include "evo/code.h"`

## Line 4

````cpp
// copies of one brain eat when nothing else decides.
````

Before: `#include "evo/code.h"`

## Line 16

````cpp
/// Creatures per grazer and per hunter of a duel at its start.
````

Before: `inline constexpr int duel_grazers = 24, duel_hunters = 8;`

## Line 19

````cpp
/// What a duel starts from: its two founders and the settings of its world.
````

Before: `struct Duel {`

## Line 25

````cpp
/// A duel between `duelists`: the first founds tribe 0 and the second tribe 1, each with
````

Before: `Duel duel_between(const std::array<Decoded, 2> &duelists);`

## Line 26

````cpp
/// duel_grazers exact copies, or duel_hunters of a hunter, in a world of the default settings
````

Before: `Duel duel_between(const std::array<Decoded, 2> &duelists);`

## Line 27

````cpp
/// without rescue, so a line that dies out has lost. The caller sets the habitat and whatever
````

Before: `Duel duel_between(const std::array<Decoded, 2> &duelists);`

## Line 28

````cpp
/// else the duel is fought under. Throws std::invalid_argument for two hunters: a duel needs
````

Before: `Duel duel_between(const std::array<Decoded, 2> &duelists);`

## Line 29

````cpp
/// a grazer.
````

Before: `Duel duel_between(const std::array<Decoded, 2> &duelists);`

## Line 34

````cpp
/// The living of each side of a duel, against how many it started with.
````

Before: `struct DuelResult {`

## Line 38

````cpp
/// The side with more living for each creature it started with wins.
````

Before: `DuelOutcome outcome() const;`

## Line 42

````cpp
/// Counts `world`, the world of a duel with `founders`, as it stands.
````

Before: `DuelResult duel_result(const World &world, std::span<const Founder> founders);`

## Line 45

````cpp
/// Fights `duel` on `seed` for `seconds` simulated seconds and counts it.
````

Before: `DuelResult fight(const Duel &duel, std::uint32_t seed, double seconds);`

## Line 48

````cpp
/// Creatures, pieces of food at the start and pieces that grow every second in a foraging trial:
````

Before: `inline constexpr int forage_creatures = 30, forage_food_at_start = 60;`

## Line 49

````cpp
/// a minute offers 420 pieces at most.
````

Before: `inline constexpr int forage_creatures = 30, forage_food_at_start = 60;`

## Line 53

````cpp
/// Pieces of food that forage_creatures exact copies of `brain` eat in `seconds` simulated
````

Before: `std::uint64_t forage(const Brain &brain, Habitat habitat, std::uint32_t seed, double seconds = 60);`

## Line 54

````cpp
/// seconds in `habitat` on `seed`, where nothing but finding food counts: no birth, no death,
````

Before: `std::uint64_t forage(const Brain &brain, Habitat habitat, std::uint32_t seed, double seconds = 60);`

## Line 55

````cpp
/// no mutation, and living and moving cost nothing.
````

Before: `std::uint64_t forage(const Brain &brain, Habitat habitat, std::uint32_t seed, double seconds = 60);`

## Line 58

````cpp
// namespace evo
````
