# Comments of labs/shared/tests/control_tests.cpp

Raw material, not published: the comments removed from `labs/shared/tests/control_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// The agent channel's command line and headless run (kinetra_lab/control.h): `--control-port`,
````

Before: `#include "kinetra_lab/control.h"`

## Line 2

````cpp
// and run_controlled() driven by a client over 127.0.0.1, as an agent drives a lab.
````

Before: `#include "kinetra_lab/control.h"`

## Line 60

````cpp
/// A blocking client of 127.0.0.1:`port`, as an agent's script is.
````

Before: `class Client {`

## Line 78

````cpp
/// The next line the run sent; blocks until it comes.
````

Before: `std::string line() {`

## Line 100

````cpp
// namespace
````

Before: `TEST_CASE("--control-port takes a port up to 65535 and nothing else") {`

## Line 122

````cpp
// One frame: the ticks the time lets it, at most four, as a lab's frame runs them.
````

Before: `const auto frame = [&] {`

## Line 164

````cpp
// Each running frame runs four ticks, so a run that did not start paused shows them.
````

Before: `const auto frame = [&] {`
