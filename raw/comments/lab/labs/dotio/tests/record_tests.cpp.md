# Comments of labs/dotio/tests/record_tests.cpp

Raw material, not published: the comments removed from `labs/dotio/tests/record_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Dotio's record (dotio/record.h): which round beats the record of its difficulty. Headless:
````

Before: `#include "dotio/record.h"`

## Line 2

````cpp
// the file it is kept in has its own suite (record_file_tests.cpp), built with the runtime.
````

Before: `#include "dotio/record.h"`

## Line 25

````cpp
// namespace
````

Before: `TEST_CASE("a longer round replaces the record of its difficulty only") {`

## Line 83

````cpp
// A shorter LEGENDARY round than HARD's record still sets LEGENDARY's, and leaves HARD's.
````

Before: `CHECK(book.best(Difficulty::hard)->seconds_survived == 40);`
