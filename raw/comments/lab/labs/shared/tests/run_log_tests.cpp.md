# Comments of labs/shared/tests/run_log_tests.cpp

Raw material, not published: the comments removed from `labs/shared/tests/run_log_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests for the run log (kinetra_lab/run_log.h): `--log` and `--log-level` as every
````

Before: `#include "kinetra_lab/run_log.h"`

## Line 2

````cpp
// executable reads them, the name of a run's file, and the file and readable lines a RunLog writes.
````

Before: `#include "kinetra_lab/run_log.h"`

## Line 24

````cpp
/// A fresh folder under the system's temporary one, removed with the object.
````

Before: `struct TemporaryFolder {`

## Line 47

````cpp
// namespace
````

Before: `TEST_CASE("log_argument reads --log and --log-level and leaves other options") {`

## Line 95

````cpp
// `started` is info
````

Before: `run.log().warn("demo.world", "crowded", {{"agents", 300}});`

## Line 117

````cpp
// A second run in the same second gets a file of its own.
````

Before: `RunLog again(options, "i4sim", 42, errors);`

## Line 150

````cpp
// Tests from the tester session of SMB-M87/Kinetra-Lab#1010: what the contract promises past the
````

Before: `TEST_CASE("A later --log-level replaces an earlier one for the same category") {`

## Line 151

````cpp
// cases above.
````

Before: `TEST_CASE("A later --log-level replaces an earlier one for the same category") {`

## Line 182

````cpp
// `started` is info in i4sim.run, below the default warn: only the trace event remains.
````

Before: `REQUIRE(lines.size() == 1);`

## Line 211

````cpp
// The file has every record: `started` and the five.
````

Before: `CHECK(lines_of(file).size() == 6);`

## Line 220

````cpp
// The three runs must start in one second; a run that crosses a second boundary tries again.
````

Before: `bool checked = false;`

## Line 242

````cpp
// Declared after the folder, so a failure copies the run's file before the folder goes.
````

Before: `kinetra::testing::FailureArtifacts evidence;`

## Line 269

````cpp
// Read while the run still holds its file: a crash right after the error keeps it.
````

Before: `const auto lines = lines_of(*run.file());`

## Line 301

````cpp
// Cases from the tester session (SMB-M87/Kinetra-Lab#1029). The failing case uses
````

Before: `namespace {`

## Line 302

````cpp
// expected_failures(1): its one deliberate failed check makes the evidence be written, and every
````

Before: `namespace {`

## Line 303

````cpp
// check after it still counts.
````

Before: `namespace {`

## Line 314

````cpp
// namespace
````

Before: `TEST_CASE("A failed case keeps its RunLog files under their own names, a same-second -2 one too" *`

## Line 350

````cpp
/// A state for the fault tests: a number whose snapshot is one line.
````

Before: `struct Counter {`

## Line 355

````cpp
// namespace
````

Before: `TEST_CASE("A RunLog writes a fault's ring and snapshot next to the run's file") {`

## Line 382

````cpp
// The run's own log says where the fault went, on the errors stream too.
````

Before: `CHECK(run.ring().records().back().message == "fault");`

## Line 408

````cpp
// Without a run log the exception passes as it is and nothing is written.
````

Before: `CHECK_THROWS_AS(kinetra_lab::guarded_tick(`

## Line 429

````cpp
// `started` and these 1100: the ring keeps the last fault_records, 100 to 1099.
````

Before: `for (int i = 0; i < 1100; ++i)`
