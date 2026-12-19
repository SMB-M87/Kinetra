# Comments of labs/evo/include/evo/crafting.h

Raw material, not published: the comments removed from `labs/evo/include/evo/crafting.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 9

````cpp
/// A grazer works, with tools or at settling, while it holds at least this share of the
````

Before: `inline constexpr float work_energy_share = .65f;`

## Line 10

````cpp
/// energy it was born with; below it, it goes back to looking for food.
````

Before: `inline constexpr float work_energy_share = .65f;`

## Line 13

````cpp
/// What a grazer carries: two stones make one wedge, which takes both carry slots.
````

Before: `enum class Materials { empty, one_stone, two_stones, wedge };`

## Line 16

````cpp
/// The two work sites in the rift, indexed in the order World::work_sites() exposes them.
````

Before: `enum class WedgeSite : std::uint8_t { gate, wall };`

## Line 19

````cpp
/// An individual's memory of whether a wedge made progress at each site.
````

Before: `class WedgeMemory {`

## Line 22

````cpp
/// Picks a site from equally valued choices uniformly. A preference still leaves
````

Before: `WedgeSite choose(std::mt19937 &random) const;`

## Line 23

````cpp
/// room for exploration. All draws come from `random`.
````

Before: `WedgeSite choose(std::mt19937 &random) const;`

## Line 25

````cpp
/// Updates the chosen site's estimate after a placement, with `rate` in [0, 1].
````

Before: `void observe(WedgeSite site, bool advanced, float rate);`

## Line 28

````cpp
/// A memory that holds `values`, as values() of another gave them.
````

Before: `static WedgeMemory of(std::array<float, 2> values) {`

## Line 34

````cpp
/// The estimate per site, indexed by WedgeSite: what a stored world keeps of a memory.
````

Before: `const std::array<float, 2> &values() const { return value_; }`

## Line 41

````cpp
/// A creature's carried materials, destination while carrying a wedge, and learned site preferences.
````

Before: `struct Crafting {`

## Line 46

````cpp
/// Simulated time in seconds when a retrieved wedge can be placed again.
````

Before: `double ready_at{};`

## Line 50

````cpp
// namespace evo
````
