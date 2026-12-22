# Writing a test that earns its place

A test earns its place when it fails at the right moment: when something a player or a developer relies on has broken, and only then. This page shows how to write one, and then the rules that keep tests honest. Each rule is there because a test once passed that should have failed, or the other way around.

## Table of contents

- [A first test](#a-first-test)
- [Practical details](#practical-details)
- [What to test](#what-to-test)
- [Prove that it can fail](#prove-that-it-can-fail)
- [Tests that stay useful](#tests-that-stay-useful)
- [Input and clicks](#input-and-clicks)

[Testing and verification](Tools-testing) · [Documentation index](Home)

## A first test

Tests use [doctest](https://github.com/SMB-M87/Kinetra/blob/main/third_party/doctest/README.md), a small library. A test case has a name that says what should happen, builds a situation, does something and checks the result. [traffic_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/traffic_tests.cpp) is the example to copy from.

```cpp
#include <kinetra/simulation/traffic.h>

#include <doctest/doctest.h>

TEST_CASE("a new arrival does not preempt an existing grant") {
    kinetra::TrafficGate gate;
    // arrange, act ...
    CHECK(state.agent == 3u);              // continues on failure
    REQUIRE(state.waiting == 3u);          // stops this case on failure
    CHECK_THROWS_AS(gate.update(bad, {}), std::invalid_argument);
}
```

One call in `CMakeLists.txt` makes it a program and registers each case ([the helper](Tools-cmake#a-test-suite)):

```cmake
kinetra_add_doctest(kinetra_traffic_tests PREFIX kinetra_traffic
    SOURCES tests/traffic_tests.cpp LIBRARIES Kinetra::Simulation)
```

To run one case:

```sh
ctest --preset dev -R 'kinetra_traffic:clear'   # or:
./build-dev/kinetra_traffic_tests --test-case='clear*'
```

Where else a new suite has to be named is in [adding a suite](Tools-tests#adding-a-suite).

## Practical details

- **Shared setup:** a small helper function, or doctest's `SUBCASE`. No global variables that a test changes.
- **No `;` in a name.** CMake cuts the name in two there, and neither half matches a case. The program fails when no case matches, so you will notice; use a comma. A case marked `doctest::skip` fails for the same reason.
- **Labels:** every case is `unit`. Add `graphics` when it needs a window, and `slow` for a suite of long runs, which CI runs and the preset `dev-fast` leaves out. Give long cases a `TIMEOUT`.
- **Do not add `-LE` to a preset that already leaves something out,** as `dev` does with `graphics`. CMake replaces the preset's filter by yours, and the graphics tests run after all.
- **Math functions:** read the input through a `volatile`. Otherwise the compiler works out the answer while building, and you test the compiler and not the library.
- **A check that must fail,** to show that failures are seen, uses `expected_failures(1)`, not `should_fail`. It passes with exactly one failure, so the checks after it still count.

## What to test

- **Every scenario your change touches,** as listed in the [test plan](Work-workflow#the-cycle). First look for a test that already covers it. Then add cases for what is new, and for what exists and could break. If a new interaction could be wired wrongly, go in where the player does.
- **A bug fix starts with a test that fails** because of the bug.
- **Before you restructure code without tests,** write tests that record what it does now.
- **What it does, not how.** A test that says `replan == 80` breaks when someone makes the code better.
- **One behavior per case.** A failure should tell you what broke without a debugger.

## Prove that it can fail

A test that has never failed has proven nothing. Run a new, important case on the old behavior, or break the condition it guards for a moment. It must fail, and on the check you meant. Put the code back, run it again, and write down in the pull request which case failed and how.

The same holds for every branch that a contract names: a priority, an order, a moment to start again, a margin for rounding. Each needs a situation built for it, in which no other rule happens to give the same answer. Change that one branch and see that case fail.

*Why so strict:* random scenes almost never reach such a branch. Several rules here once had tests that kept passing with the rule reversed.

## Tests that stay useful

- **The same every time:** a fixed seed, fixed steps of time, no clock and no waiting.
- **Fast:** the default tests take seconds. A long run or a measurement is registered apart, or gets a label so it can be left out.
- **Never delete or weaken a test to get a change through.** When behavior changes on purpose, change the test in the same commit and say why in the pull request.
- **Test code is code:** the same [conventions](Work-conventions) and the same warnings.

## Input and clicks

**A test never makes or fills a `kinetra::Input` itself.** Every frame's input comes from a [`SyntheticInput`](Engine-runtime-scripted-input), also a frame in which nothing is pressed, and frames that belong together come from the same one. An `Input` that is filled by hand and used twice reports its key press twice, and one with a key held but never pressed is something no keyboard sends. [A check](Tools-checks#input-in-tests) fails CI on it.

**A test that clicks in the debug menu or the settings panel asks the panel where to click:** `row_point(viewport, row)` for a row, `row_point(viewport, row, x)` for a part of it, `screen_point(viewport, point)` for anything else. A test that works out the place itself holds a copy of the layout. When the layout changes, it clicks the wrong row, or none, and no longer proves that what you see is what you hit.
