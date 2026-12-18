# Comments of src/experiment/runner.cpp

Raw material, not published: the comments removed from `src/experiment/runner.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 29

````cpp
/// Whether an empty `list`, which selects everything, or `list` itself holds `value`.
````

Before: `template <class Value> bool chosen(const std::vector<Value> &list, const Value &value) {`

## Line 33

````cpp
// namespace
````

Before: `std::vector<ExperimentRun> experiment_runs(const Experiment &experiment, const ExperimentFilter &filter) {`

## Line 73

````cpp
// The flag is read before an index is taken, never after: an index once taken always
````

Before: `const auto work = [&] {`

## Line 74

````cpp
// runs, so every index below a failing one has run when the error is chosen.
````

Before: `const auto work = [&] {`

## Line 89

````cpp
// WebAssembly without threads (the `web` preset) cannot start one: every index runs on
````

Before: `const unsigned threads = 1;`

## Line 90

````cpp
// this thread, which gives the same results, since they never depend on the thread count.
````

Before: `const unsigned threads = 1;`

## Line 100

````cpp
// A joinable thread that is destroyed ends the program: stop the running ones at their
````

Before: `failed = true;`

## Line 101

````cpp
// next index and join them before the error leaves.
````

Before: `failed = true;`

## Line 115

````cpp
// namespace kinetra
````
