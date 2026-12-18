# Comments of tests/runner_tests.cpp

Raw material, not published: the comments removed from `tests/runner_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for the experiment runner (include/kinetra/experiment/runner.h): the runs of
````

Before: `#include <kinetra/experiment/runner.h>`

## Line 2

````cpp
// a matrix and their order, results independent of the threads, and errors reported after
````

Before: `#include <kinetra/experiment/runner.h>`

## Line 3

````cpp
// every thread has stopped.
````

Before: `#include <kinetra/experiment/runner.h>`

## Line 23

````cpp
/// The result of a run: which run it was, and a value that only that run gives.
````

Before: `struct Outcome {`

## Line 30

````cpp
/// A run whose work grows toward the front of the matrix, so later runs tend to finish first
````

Before: `Outcome simulate(const ExperimentRun &run, std::size_t total, std::size_t position) {`

## Line 31

````cpp
/// on several threads; its value depends on the whole run and nothing else.
````

Before: `Outcome simulate(const ExperimentRun &run, std::size_t total, std::size_t position) {`

## Line 40

````cpp
/// An experiment of 3 variants × 4 scenarios × 5 seeds.
````

Before: `Experiment wide() {`

## Line 51

````cpp
// namespace
````

Before: `TEST_CASE("runs follow variant, scenario and seed in the experiment's order") {`

## Line 72

````cpp
// The filter's order does not change the matrix order.
````

Before: `CHECK(two[0] == ExperimentRun{0, 0, 5});`

## Line 99

````cpp
// The values tell the runs apart, so a result in the wrong slot shows.
````

Before: `CHECK(alone[0].value != alone[1].value);`

## Line 115

````cpp
// No run calls nothing.
````

Before: `kinetra::run_parallel(0, 4, [](std::size_t) { FAIL("no index to run"); });`

## Line 140

````cpp
// Every run that started had ended when the error left: none is still running.
````

Before: `CHECK(finished.load() == started.load() - 1);`

## Line 144

````cpp
// Runs stop being taken once one fails: on one thread, none after it. On more, how many
````

Before: `if (jobs == 1)`

## Line 145

````cpp
// others started meanwhile depends on the scheduler.
````

Before: `if (jobs == 1)`

## Line 158

````cpp
// The later failure comes sooner.
````

Before: `std::mt19937 work(1);`
