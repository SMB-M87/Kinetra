# Comments of tests/debug_steer_tests.cpp

Raw material, not published: the comments removed from `tests/debug_steer_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for debug-row ids (include/kinetra/view/debug_menu.h) and for the system rows
````

Before: `#include <kinetra/simulation/log.h>`

## Line 2

````cpp
// and swap records of include/kinetra/view/debug_steer.h.
````

Before: `#include <kinetra/simulation/log.h>`

## Line 25

````cpp
/// The second system has no row: a setting is its switch. The third has a name of its own.
````

Before: `constexpr std::array<kinetra::SystemSwitch, 3> three_systems{`

## Line 43

````cpp
// namespace
````

Before: `TEST_CASE("debug ids are three or more lowercase parts joined by dots") {`

## Line 93

````cpp
// Const rows give a const row, and a span finds the same row as its vector.
````

Before: `const auto &read_only = rows;`

## Line 120

````cpp
// A system without a row is still named when something switched it off, in tick order.
````

Before: `pipeline.disable(1);`

## Line 143

````cpp
// A system with a name of its own is not found by its label's part.
````

Before: `CHECK_FALSE(kinetra::system_index(three_systems, "third"));`

## Line 215

````cpp
// The new value is what the row shows after the call: the rate clamped to its maximum.
````

Before: `CHECK(field(records[2], "new")->value == kinetra::LogValue{std::string("1000")});`

## Line 270

````cpp
// Tester's cases (#464): edges of the id rules, and log_swaps the way a lab uses it.
````

Before: `TEST_CASE("debug_id_valid refuses the characters just outside each allowed range") {`

## Line 353

````cpp
// A lab gathers the rows of every page into one list: the wrapped row is copied, and the
````

Before: `std::vector<kinetra::DebugEntry> gathered(rows.begin(), rows.end());`

## Line 354

````cpp
// place it was wrapped in then holds another row.
````

Before: `std::vector<kinetra::DebugEntry> gathered(rows.begin(), rows.end());`

## Line 382

````cpp
// opens the list: no state of the run changes
````

Before: `CHECK(ring.records().empty());`

## Line 392

````cpp
// The setting's value before and after the pick, from the list heading: 0 -> 2.
````

Before: `CHECK(field(record, "old")->value == kinetra::LogValue{std::string("0")});`

## Line 440

````cpp
// Without a prefix the record has an empty id; with the category off, nothing is written.
````

Before: `CHECK(kinetra::switch_system(pipeline, three_systems, "last", true, log));`
