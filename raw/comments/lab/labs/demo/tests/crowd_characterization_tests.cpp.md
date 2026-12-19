# Comments of labs/demo/tests/crowd_characterization_tests.cpp

Raw material, not published: the comments removed from `labs/demo/tests/crowd_characterization_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Characterization of Demo crowds before the Demo code is restructured.
````

Before: `#include "demo/testing/scenes.h"`

## Line 2

````cpp
//
````

Before: `#include "demo/testing/scenes.h"`

## Line 3

````cpp
// Each scenario drives a seeded Application frame by frame and checks crowd
````

Before: `#include "demo/testing/scenes.h"`

## Line 4

````cpp
// invariants after every frame: finite motion, no exhausted sweep budget, a consistent
````

Before: `#include "demo/testing/scenes.h"`

## Line 5

````cpp
// agent-to-body mapping and no deep overlap between moving bodies. It also records a
````

Before: `#include "demo/testing/scenes.h"`

## Line 6

````cpp
// 64-bit fingerprint of every moving body's motion, so the run as a whole is pinned. A
````

Before: `#include "demo/testing/scenes.h"`

## Line 7

````cpp
// behavior-preserving refactor leaves every expected line unchanged; a deliberate
````

Before: `#include "demo/testing/scenes.h"`

## Line 8

````cpp
// change updates the line and says why in the commit message.
````

Before: `#include "demo/testing/scenes.h"`

## Line 9

````cpp
//
````

Before: `#include "demo/testing/scenes.h"`

## Line 10

````cpp
// Every scenario runs in both wander modes: agents that steer without a route, which is
````

Before: `#include "demo/testing/scenes.h"`

## Line 11

````cpp
// the default, and agents that plan wander routes. The invariants hold for both.
````

Before: `#include "demo/testing/scenes.h"`

## Line 12

````cpp
//
````

Before: `#include "demo/testing/scenes.h"`

## Line 13

````cpp
// Set KINETRA_PRINT_GOLDEN=1 to print the current line of every scenario, for a
````

Before: `#include "demo/testing/scenes.h"`

## Line 14

````cpp
// deliberate update. The run still compares, so a changed line also fails its case
````

Before: `#include "demo/testing/scenes.h"`

## Line 15

````cpp
// and shows expected and actual.
````

Before: `#include "demo/testing/scenes.h"`

## Line 33

````cpp
/// One seeded crowd run and the summary line it must reproduce.
````

Before: `struct Scenario {`

## Line 38

````cpp
/// Intent for one frame; the default is an idle player with a following camera.
````

Before: `std::function<demo::FrameCommands(int frame)> commands;`

## Line 40

````cpp
/// How the agents wander for the whole run.
````

Before: `demo::WanderMode wander;`

## Line 44

````cpp
/// Runs `scenario` with the invariant checks after every frame and returns its summary:
````

Before: `std::string run(const Scenario &scenario) {`

## Line 45

````cpp
/// final population and body counts, the summed avoidance limits and the fingerprint.
````

Before: `std::string run(const Scenario &scenario) {`

## Line 74

````cpp
/// The player walks east, then north, so new chunks stream in and get populated. Early on,
````

Before: `demo::FrameCommands walk_through_chunks(int frame) {`

## Line 75

````cpp
/// the agents near a screen point get a commanded goal.
````

Before: `demo::FrameCommands walk_through_chunks(int frame) {`

## Line 84

````cpp
/// Compares the summary of `scenario` with `expected`; a mismatch shows both lines.
````

Before: `void check_scenario(std::string_view name, const Scenario &scenario, const std::string &expected) {`

## Line 88

````cpp
// namespace
````

Before: `TEST_CASE("a dense idle crowd that wanders by steering reproduces its recorded summary") {`
