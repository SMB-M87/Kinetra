# Comments of labs/dotio/tests/record_file_tests.cpp

Raw material, not published: the comments removed from `labs/dotio/tests/record_file_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// The file of Dotio's record (dotio/presentation/record_file.h): it round-trips through a store
````

Before: `#include "dotio/presentation/record_file.h"`

## Line 2

````cpp
// in memory, a file that is no record book is set aside, and a newer build's file is kept. The
````

Before: `#include "dotio/presentation/record_file.h"`

## Line 3

````cpp
// rule that a round beats the record is tested headless, in record_tests.cpp.
````

Before: `#include "dotio/presentation/record_file.h"`

## Line 32

````cpp
/// A store that, while `full` is set, has no room for a copy set aside (`<name>.unreadable`)
````

Before: `class FillableStore final : public kinetra_lab::Store {`

## Line 33

````cpp
/// but still for a write over an entry: a browser storage with little room left.
````

Before: `class FillableStore final : public kinetra_lab::Store {`

## Line 62

````cpp
// namespace
````

Before: `TEST_CASE("the record file round-trips through a store") {`

## Line 89

````cpp
// LEGENDARY's record under its own name (#941).
````

Before: `CHECK(document.at("data").at("legendary").at("kills") == 1);`

## Line 128

````cpp
// With room for the copy, the next save sets the book aside first, then writes.
````

Before: `store.full = false;`
