# Comments of labs/evo/tests/random_state_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/random_state_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// Whether `one` and `other` draw the same next `draws` numbers; both are copies.
````

Before: `bool same_draws(std::mt19937 one, std::mt19937 other, int draws) {`

## Line 17

````cpp
// namespace
````

Before: `TEST_CASE("a stream's standard text gives the same stream back, wherever it stands in its batch") {`

## Line 20

````cpp
// Each position in a batch of 624 words, and around the batch's ends and its twist's shift.
````

Before: `for (const int drawn :`

## Line 35

````cpp
// A seeded stream that drew nothing has the words of its seed; the standard text is them.
````

Before: `std::mt19937 fresh(4);`

## Line 39

````cpp
// One draw later the oldest word has gone, the rest moved up, and one new word came last.
````

Before: `std::mt19937 later(4);`
