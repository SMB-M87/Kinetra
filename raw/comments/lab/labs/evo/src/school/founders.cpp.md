# Comments of labs/evo/src/school/founders.cpp

Raw material, not published: the comments removed from `labs/evo/src/school/founders.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// A random brain of `kind` from `random`, taught `curriculum`; tells `graduated` what the
````

Before: `Brain pupil(std::mt19937 &random, const Curriculum &curriculum, std::string_view school, bool hunter,`

## Line 13

````cpp
/// school did.
````

Before: `Brain pupil(std::mt19937 &random, const Curriculum &curriculum, std::string_view school, bool hunter,`

## Line 25

````cpp
// namespace
````

Before: `std::vector<Founder> grazer_founders(std::uint32_t seed, Schools schools, const Graduated &graduated,`

## Line 50

````cpp
// A stream of its own, so adding hunters changes no grazer founder.
````

Before: `std::mt19937 random(seed + 1);`

## Line 76

````cpp
// namespace evo::school
````
