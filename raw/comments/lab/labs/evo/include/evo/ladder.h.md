# Comments of labs/evo/include/evo/ladder.h

Raw material, not published: the comments removed from `labs/evo/include/evo/ladder.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The ladder of one line (direction D, SMB-M87/Kinetra-Lab#945, #1032): the steps a line
````

Before: `#include "evo/world.h"`

## Line 3

````cpp
// reaches, each at its first sign, as tools/evo_observe/pace.py reads them from a run's logs.
````

Before: `#include "evo/world.h"`

## Line 15

````cpp
/// A step of the ladder, in the order a line climbs it.
````

Before: `enum class Rung : std::uint8_t { child, camp, fire, hut, field };`

## Line 18

````cpp
/// Every rung, in order.
````

Before: `inline constexpr std::array<Rung, rung_count> all_rungs{Rung::child, Rung::camp, Rung::fire, Rung::hut,`

## Line 22

````cpp
/// The rung's name as the window shows it: CHILD, CAMP, FIRE, HUT, FIELD.
````

Before: `std::string_view rung_name(Rung rung);`

## Line 25

````cpp
/// The rung whose first sign `event` is, if any: a camp founded is CAMP, a fire lit FIRE, a hut
````

Before: `std::optional<Rung> rung_of(const Event &event);`

## Line 26

````cpp
/// raised (EventKind::built of Craft::building) HUT and a field laid out (of Craft::farming)
````

Before: `std::optional<Rung> rung_of(const Event &event);`

## Line 27

````cpp
/// FIELD. Every other event, a cart or a kiln too, is no rung.
````

Before: `std::optional<Rung> rung_of(const Event &event);`

## Line 30

````cpp
/// When a line reached a rung: the world's tick then, and the highest generation born by then.
````

Before: `struct Reached {`

## Line 37

````cpp
/// The rungs a world's line has reached, read after each tick (observe()). CHILD is the first
````

Before: `class Ladder {`

## Line 38

````cpp
/// birth in the world, the rest the first chronicle event of their rung (rung_of()); a rung,
````

Before: `class Ladder {`

## Line 39

````cpp
/// once reached, keeps its tick and generation. Meant for a world of one line, where every
````

Before: `class Ladder {`

## Line 40

````cpp
/// creature is of that line: a world of many tribes gives the first of any tribe.
````

Before: `class Ladder {`

## Line 43

````cpp
/// Reads the world after a tick: the births and the chronicle since the last call. Call it
````

Before: `void observe(const World &world);`

## Line 44

````cpp
/// after every tick, so a rung's tick is the tick it happened in. A world that went back in
````

Before: `void observe(const World &world);`

## Line 45

````cpp
/// ticks (a restart) starts the ladder over.
````

Before: `void observe(const World &world);`

## Line 47

````cpp
/// When the line reached `rung`, or none yet.
````

Before: `const std::optional<Reached> &reached(Rung rung) const {`

## Line 51

````cpp
/// The first rung not reached yet, or none when all are.
````

Before: `std::optional<Rung> next() const;`

## Line 53

````cpp
/// Forgets every rung, for a world that starts again.
````

Before: `void clear() { *this = {}; }`

## Line 63

````cpp
// namespace evo
````
