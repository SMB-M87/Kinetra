# Comments of labs/i4sim/tests/blueprint_fuzz.cpp

Raw material, not published: the comments removed from `labs/i4sim/tests/blueprint_fuzz.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// libFuzzer target for i4sim's blueprint loaders: every input is written to a file and read
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 2

````cpp
// by load_blueprint and load_scenario, and as text by parse_motion_settings. Their contract
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 3

````cpp
// is a std::runtime_error for every invalid input; anything else (a crash, a sanitizer
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 4

````cpp
// report, another exception, a hang) is a finding. Built only with KINETRA_LAB_FUZZ (the
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 5

````cpp
// `fuzz` preset); how to run it is in tests/README.md#blueprint-fuzzing.
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 24

````cpp
/// One file per process: the loaders read paths, and `-jobs` runs several processes at once.
````

Before: `const std::filesystem::path &input_file() {`

## Line 31

````cpp
/// Runs `load`, a loader on the fuzz input. Only std::runtime_error, the loaders' answer to an
````

Before: `template <typename Load> void rejected_or_loaded(const Load &load) {`

## Line 32

````cpp
/// invalid input, is caught: another exception escapes, and libFuzzer reports it.
````

Before: `template <typename Load> void rejected_or_loaded(const Load &load) {`

## Line 36

````cpp
// NOLINTNEXTLINE(bugprone-empty-catch): rejecting an invalid input is the expected outcome.
````

Before: `} catch (const std::runtime_error &) {`

## Line 40

````cpp
// namespace
````

Before: `// NOLINTNEXTLINE(readability-identifier-naming)`

## Line 42

````cpp
// The entry point libFuzzer calls, under the name it requires.
````

Before: `// NOLINTNEXTLINE(readability-identifier-naming)`
