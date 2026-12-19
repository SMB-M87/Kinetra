# Comments of labs/evo/tests/crowd_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/crowd_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 26

````cpp
// Four times the creatures: twice the width and height, four times the food and rocks.
````

Before: `CHECK(large.half_extents.x == doctest::Approx(2 * base.half_extents.x));`

## Line 33

````cpp
// A meadow that does not settle keeps its material untouched.
````

Before: `CHECK(large.material_limit == base.material_limit);`

## Line 35

````cpp
// Every rule other than the size stays the lab's.
````

Before: `CHECK(large.lifespan == base.lifespan);`

## Line 59

````cpp
/// Founders of a crowd: the graduates of the stored schools, and a hunter that chases.
````

Before: `std::vector<evo::Founder> crowd_founders() {`

## Line 66

````cpp
/// A meadow of `population` at the lab's density, with hunters and imitation.
````

Before: `evo::WorldSettings hunted_crowd(int population) {`

## Line 74

````cpp
/// An open, settling world of `population` at the lab's density.
````

Before: `evo::WorldSettings settling_crowd(int population) {`

## Line 82

````cpp
/// Everything a tick of a crowd changes: the creatures with what they sensed, heard,
````

Before: `std::uint64_t crowd_fingerprint(const evo::World &world) {`

## Line 83

````cpp
/// learned and carry, the food in its order, and the tally.
````

Before: `std::uint64_t crowd_fingerprint(const evo::World &world) {`

## Line 108

````cpp
// namespace
````

Before: `TEST_CASE("a crowd senses through the index of places what it senses among every creature") {`

## Line 111

````cpp
// A decision looks its neighbors, food and rocks up by place (#649); senses_of() passes
````

Before: `auto founders = crowd_founders();`

## Line 112

````cpp
// over all of them. Taken just before a tick that decides, the two must agree bit for bit.
````

Before: `auto founders = crowd_founders();`

## Line 113

````cpp
// A decision hears the calls of this decision from the creatures before it and of the last
````

Before: `auto founders = crowd_founders();`

## Line 114

````cpp
// from those after it, so the crowd is mute here; the fingerprints below cover the calls.
````

Before: `auto founders = crowd_founders();`

## Line 121

````cpp
// What each creature senses now, by its ID: the tick's births and deaths reorder them.
````

Before: `std::map<std::uint32_t, evo::Senses> expected;`

## Line 147

````cpp
// The comparison saw creatures that smelled their attractor, saw a neighbor or a rock.
````

Before: `CHECK(compared > 4000);`

## Line 155

````cpp
// Recorded with the passes over every creature and piece of food that the index replaced
````

Before: `const auto founders = crowd_founders();`

## Line 156

````cpp
// (#649): looking things up by place changes no result. Recorded before creatures had
````

Before: `const auto founders = crowd_founders();`

## Line 157

````cpp
// bodies (#626), so without them. Recorded again with the schools #713 held, whose
````

Before: `const auto founders = crowd_founders();`

## Line 158

````cpp
// graduates found these crowds.
````

Before: `const auto founders = crowd_founders();`
