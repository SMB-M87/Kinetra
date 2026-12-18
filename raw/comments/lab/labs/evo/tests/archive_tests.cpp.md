# Comments of labs/evo/tests/archive_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/archive_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// A grazer founder of tribe 4 and a hunter founder of tribe 5.
````

Before: `std::vector<evo::Founder> wanderers() {`

## Line 21

````cpp
/// A meadow of 48 grazers and 6 hunters after `ticks`.
````

Before: `evo::World grown(int ticks) {`

## Line 32

````cpp
/// `text` with its first `from` replaced by `to`.
````

Before: `std::string changed(std::string text, const std::string &from, const std::string &to) {`

## Line 43

````cpp
// namespace
````

Before: `TEST_CASE("a stored generation reads back bit for bit") {`

## Line 70

````cpp
// Writing what was read gives the same text.
````

Before: `std::ostringstream again;`

## Line 80

````cpp
// The meadow makes its grazers first and its hunters after, each in the stored order.
````

Before: `std::vector<evo::Creature> expected;`

## Line 127

````cpp
// A founder's energy of two is 40000000; infinity is 7f800000.
````

Before: `check_refused(changed(good, " 40000000 ", " 7f800000 "), "creature 1's energy is not finite");`

## Line 137

````cpp
// Today's bodies are written as before bodies had genes.
````

Before: `std::ostringstream plain;`
