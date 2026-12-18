# Comments of tests/state_tests.cpp

Raw material, not published: the comments removed from `tests/state_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for the stored state of the simulation's mechanisms (state_text.h): the text
````

Before: `#include <kinetra/simulation/clock.h>`

## Line 2

````cpp
// reads back exactly, bad text is refused, and each mechanism restored into a fresh one with
````

Before: `#include <kinetra/simulation/clock.h>`

## Line 3

````cpp
// the same rules continues exactly as the original does.
````

Before: `#include <kinetra/simulation/clock.h>`

## Line 44

````cpp
// Restores `text` into `mechanism` and checks that all of it was read.
````

Before: `template <class T> void restore(T &mechanism, const std::string &text) {`

## Line 68

````cpp
// namespace
````

Before: `TEST_CASE("a state reads back every kind of value bit for bit") {`

## Line 162

````cpp
// Movers that drive to their plan target or destination, as passing_coordinator_tests' host.
````

Before: `struct PassingHost {`

## Line 208

````cpp
// namespace
````

Before: `TEST_CASE("a passing coordinator restored mid-plan crosses and ends as the original") {`

## Line 246

````cpp
// A beneficiary 0 blocked by mover 1, which has a refuge, as in make_way_tests.
````

Before: `struct MakeWayHost : MakeWayWorld {`

## Line 282

````cpp
// Each mover arrives a step after it was sent; the beneficiary no longer needs the space
````

Before: `for (auto &m : movers)`

## Line 283

````cpp
// from step 4.
````

Before: `for (auto &m : movers)`

## Line 293

````cpp
// namespace
````

Before: `TEST_CASE("make way restored during a trip ends it and returns home as the original") {`

## Line 351

````cpp
// Mover 0 backs away from its target while mover 1 drives at it, as right_of_way_tests' pair.
````

Before: `std::vector<StallMover> pushed_pair() {`

## Line 356

````cpp
// namespace
````

Before: `TEST_CASE("a stall detector and a right of way restored keep their episodes and grants") {`

## Line 541

````cpp
// Tester's contract tests (#426): a restore replaces what a used mechanism held, a stored state
````

Before: `namespace {`

## Line 542

````cpp
// cut short anywhere is refused, every field of a Body and of SteeringForces comes back, and the
````

Before: `namespace {`

## Line 543

````cpp
// reader refuses words just outside each kind of value.
````

Before: `namespace {`

## Line 547

````cpp
// Whether restoring `text` into a fresh mechanism from `make` throws std::runtime_error or
````

Before: `bool refuses(const std::string &text, auto make) {`

## Line 548

````cpp
// leaves a line unread, which the next mechanism's reader in a snapshot would refuse.
````

Before: `bool refuses(const std::string &text, auto make) {`

## Line 578

````cpp
// A stored state with its end cut off, any one line left out, or the last word of any one
````

Before: `void check_every_cut(const std::string &text, auto make) {`

## Line 579

````cpp
// line left out is not the state that was stored: each restore must throw.
````

Before: `void check_every_cut(const std::string &text, auto make) {`

## Line 601

````cpp
// namespace
````

Before: `TEST_CASE("a mechanism restored into one that already ran holds the stored state alone") {`

## Line 649

````cpp
// Used with three movers, one of which stalls at once.
````

Before: `auto three = pushed_pair();`

## Line 834

````cpp
// Every field differs from every other and from its default, so a swapped or skipped field
````

Before: `Body body;`

## Line 835

````cpp
// shows.
````

Before: `Body body;`

## Line 867

````cpp
// Read into values that hold something else, which the restore must replace.
````

Before: `Body read = regular_polygon(6, 2.0f);`

## Line 905

````cpp
// An enumeration on a narrow unsigned type writes and reads back as its number.
````

Before: `std::ostringstream out;`

## Line 924

````cpp
// A float is 16 hex digits whose top half is zero; a double is exactly 16 digits.
````

Before: `CHECK_FALSE(refused("a 000000003f800000\n", [](StateReader &r) { r.line("a").value<float>(); }));`

## Line 931

````cpp
// An optional that says it holds a value must hold one.
````

Before: `CHECK(refused("a 1\n", [](StateReader &r) {`

## Line 936

````cpp
// A count of exactly `most` is read; one more is refused, and so is a list one short.
````

Before: `CHECK_FALSE(refused("n 2\n", [](StateReader &r) { r.count("n", 2); }));`

## Line 942

````cpp
// A tag is the whole first word, not a prefix of it.
````

Before: `CHECK(refused("stall.tracks 0\n", [](StateReader &r) { r.count("stall"); }));`
