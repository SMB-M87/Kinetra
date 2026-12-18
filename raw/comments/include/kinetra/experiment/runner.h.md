# Comments of include/kinetra/experiment/runner.h

Raw material, not published: the comments removed from `include/kinetra/experiment/runner.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// The runner of an experiment: every variant × scenario × seed, each run on its own on a pool
````

Before: `namespace kinetra {`

## Line 14

````cpp
/// of threads, the results in the order of the matrix whatever thread finishes first.
````

Before: `namespace kinetra {`

## Line 15

````cpp
///
````

Before: `namespace kinetra {`

## Line 16

````cpp
/// It knows no lab. What a variant, a scenario and a run are is the caller's: a run is a
````

Before: `namespace kinetra {`

## Line 17

````cpp
/// function of its variant, scenario and seed that shares no mutable state with another run,
````

Before: `namespace kinetra {`

## Line 18

````cpp
/// so its result does not depend on the threads. Reading an experiment file, writing results
````

Before: `namespace kinetra {`

## Line 19

````cpp
/// and replay commands stay with the caller.
````

Before: `namespace kinetra {`

## Line 22

````cpp
/// The matrix of an experiment. A variant is what is compared (a motion profile, a tuning), a
````

Before: `struct Experiment {`

## Line 23

````cpp
/// scenario what a run is played on (a floor, a difficulty), and every variant runs every
````

Before: `struct Experiment {`

## Line 24

````cpp
/// scenario with every seed, which pairs the variants by scenario and seed.
````

Before: `struct Experiment {`

## Line 26

````cpp
/// Names, each nonempty and unique within its list.
````

Before: `std::vector<std::string> variants, scenarios;`

## Line 28

````cpp
/// Unique.
````

Before: `std::vector<std::uint32_t> seeds;`

## Line 32

````cpp
/// One run of an experiment: indices into its variants and scenarios, and its seed.
````

Before: `struct ExperimentRun {`

## Line 39

````cpp
/// Which runs of an experiment to run: every one when a list is empty, otherwise those whose
````

Before: `struct ExperimentFilter {`

## Line 40

````cpp
/// variant, scenario and seed are all in the lists.
````

Before: `struct ExperimentFilter {`

## Line 46

````cpp
/// The runs of `experiment` that `filter` selects, in matrix order: by variant, then
````

Before: `std::vector<ExperimentRun> experiment_runs(const Experiment &experiment, const ExperimentFilter &filter = {});`

## Line 47

````cpp
/// scenario, then seed, each in the order the experiment lists them. Throws
````

Before: `std::vector<ExperimentRun> experiment_runs(const Experiment &experiment, const ExperimentFilter &filter = {});`

## Line 48

````cpp
/// std::invalid_argument for an experiment with an empty list, an empty name or a duplicate
````

Before: `std::vector<ExperimentRun> experiment_runs(const Experiment &experiment, const ExperimentFilter &filter = {});`

## Line 49

````cpp
/// name or seed, and for a filter value the experiment does not have.
````

Before: `std::vector<ExperimentRun> experiment_runs(const Experiment &experiment, const ExperimentFilter &filter = {});`

## Line 52

````cpp
/// The number of threads to run on by default: the hardware's threads, at least 1.
````

Before: `unsigned default_jobs();`

## Line 55

````cpp
/// Calls `task(i)` for every `i` in [0, `count`) on up to `jobs` threads, the calling thread
````

Before: `void run_parallel(std::size_t count, unsigned jobs, const std::function<void(std::size_t)> &task);`

## Line 56

````cpp
/// one of them; each thread takes the next index not yet taken, so the indices start in
````

Before: `void run_parallel(std::size_t count, unsigned jobs, const std::function<void(std::size_t)> &task);`

## Line 57

````cpp
/// order. `task` runs concurrently with itself for different indices and must synchronize
````

Before: `void run_parallel(std::size_t count, unsigned jobs, const std::function<void(std::size_t)> &task);`

## Line 58

````cpp
/// any state they share.
````

Before: `void run_parallel(std::size_t count, unsigned jobs, const std::function<void(std::size_t)> &task);`

## Line 59

````cpp
///
````

Before: `void run_parallel(std::size_t count, unsigned jobs, const std::function<void(std::size_t)> &task);`

## Line 60

````cpp
/// Once a call throws, no thread takes a new index, and run_parallel() returns only after
````

Before: `void run_parallel(std::size_t count, unsigned jobs, const std::function<void(std::size_t)> &task);`

## Line 61

````cpp
/// every thread has stopped. It then rethrows the exception of the lowest index that threw:
````

Before: `void run_parallel(std::size_t count, unsigned jobs, const std::function<void(std::size_t)> &task);`

## Line 62

````cpp
/// every index below one that was taken was taken too, and every index taken runs to its
````

Before: `void run_parallel(std::size_t count, unsigned jobs, const std::function<void(std::size_t)> &task);`

## Line 63

````cpp
/// end, so the exception does not depend on the threads when the tasks throw
````

Before: `void run_parallel(std::size_t count, unsigned jobs, const std::function<void(std::size_t)> &task);`

## Line 64

````cpp
/// deterministically. When a thread cannot start, the threads already running stop at their
````

Before: `void run_parallel(std::size_t count, unsigned jobs, const std::function<void(std::size_t)> &task);`

## Line 65

````cpp
/// next index, and the error of the thread's start is rethrown after they have joined. Throws
````

Before: `void run_parallel(std::size_t count, unsigned jobs, const std::function<void(std::size_t)> &task);`

## Line 66

````cpp
/// std::invalid_argument, before any call, for zero `jobs`. A WebAssembly build without
````

Before: `void run_parallel(std::size_t count, unsigned jobs, const std::function<void(std::size_t)> &task);`

## Line 67

````cpp
/// threads (the `web` preset) runs every call on the calling thread, whatever `jobs` says.
````

Before: `void run_parallel(std::size_t count, unsigned jobs, const std::function<void(std::size_t)> &task);`

## Line 70

````cpp
/// Runs every run of `runs` with `run(runs[i])` through run_parallel() and returns the
````

Before: `template <class Run>`

## Line 71

````cpp
/// results in the order of `runs`, whatever thread finished first. Throws as run_parallel()
````

Before: `template <class Run>`

## Line 72

````cpp
/// does; the results of the other runs are then lost. The result type needs only to be
````

Before: `template <class Run>`

## Line 73

````cpp
/// movable.
````

Before: `template <class Run>`

## Line 78

````cpp
// Each run fills its own slot, so no two threads write the same element.
````

Before: `std::vector<std::optional<Result>> slots(runs.size());`

## Line 88

````cpp
// namespace kinetra
````
