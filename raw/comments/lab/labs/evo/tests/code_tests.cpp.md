# Comments of labs/evo/tests/code_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/code_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 21

````cpp
/// `code` with the character at `at` replaced by another of the alphabet.
````

Before: `std::string changed_at(std::string code, std::size_t at) {`

## Line 23

````cpp
// replace(), not code[at]: GCC 16 at -O3 warns of an overflow it cannot rule out there.
````

Before: `return code.replace(at, 1, 1, code.at(at) == 'A' ? 'B' : 'A');`

## Line 26

````cpp
// namespace
````

Before: `TEST_CASE("a creature code keeps the brain within half a step and the role exactly") {`

## Line 42

````cpp
// A decoded brain gives its own code again.
````

Before: `CHECK(evo::encode(decoded.brain, role) == code);`

## Line 45

````cpp
// A brain of zeros is a code of zeros.
````

Before: `CHECK(evo::decode(evo::encode(evo::Brain{}, evo::Role::grazer)).brain.genome() == evo::Brain{}.genome());`

## Line 77

````cpp
// A code of today's body read as one of version 2 lacks its genes, or its checksum fails.
````

Before: `check_refused("EVO2-" + code.substr(5), "Invalid creature code");`

## Line 83

````cpp
// The first four characters after the prefix hold the layout; IAAD is 32, 0 and 3.
````

Before: `check_refused("EVO1-IAAD" + code.substr(9), "its brain has 32 senses, 0 hidden units");`

## Line 96

````cpp
// The brain is kept as an EVO1 code keeps it.
````

Before: `CHECK(decoded.brain.genome() == evo::decode(evo::encode(brain, role)).brain.genome());`

## Line 100

````cpp
// Today's body keeps the code it had before bodies had genes, and reads as today's body.
````

Before: `const auto plain = evo::encode(brain, evo::Role::grazer, evo::Body{});`

## Line 113

````cpp
// A hue outside [0, 1) is out of its range, with a checksum that matches.
````

Before: `check_refused(evo::encode(grown_brain(12), evo::Role::grazer, {.hue = 1.5f}), "out of its range");`

## Line 129

````cpp
// A code of step 2, four genes of a body, reads with today's temperament; diligence is not
````

Before: `const auto bodily = evo::encode(brain, evo::Role::grazer, body);`

## Line 130

````cpp
// carried, so a temperament that differs only in it shares as today's.
````

Before: `const auto bodily = evo::encode(brain, evo::Role::grazer, body);`

## Line 136

````cpp
// Seven genes are three more bytes' worth of floats than four: 12 bytes, 16 characters.
````

Before: `CHECK(evo::encode(brain, evo::Role::grazer, body, temperament).size() == bodily.size() + 16);`

## Line 154

````cpp
// A code of fewer genes reads with factors of 1, and factors of 1 add none.
````

Before: `CHECK(evo::decode(evo::encode(brain, evo::Role::grazer, {}, shy)).mutation == evo::Mutation{});`

## Line 157

````cpp
// Nine genes are two floats more than seven: 8 bytes, 10 or 11 characters.
````

Before: `CHECK(evo::encode(brain, evo::Role::grazer, {}, {}, fast).size() >`
