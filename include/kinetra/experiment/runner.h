#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

/// The runner of an experiment: every variant × scenario × seed, each run on its own on a pool
/// of threads, the results in the order of the matrix whatever thread finishes first.
///
/// It knows no lab. What a variant, a scenario and a run are is the caller's: a run is a
/// function of its variant, scenario and seed that shares no mutable state with another run,
/// so its result does not depend on the threads. Reading an experiment file, writing results
/// and replay commands stay with the caller.
namespace kinetra {

/// The matrix of an experiment. A variant is what is compared (a motion profile, a tuning), a
/// scenario what a run is played on (a floor, a difficulty), and every variant runs every
/// scenario with every seed, which pairs the variants by scenario and seed.
struct Experiment {
    /// Names, each nonempty and unique within its list.
    std::vector<std::string> variants, scenarios;
    /// Unique.
    std::vector<std::uint32_t> seeds;
};

/// One run of an experiment: indices into its variants and scenarios, and its seed.
struct ExperimentRun {
    std::size_t variant{}, scenario{};
    std::uint32_t seed{};
    bool operator==(const ExperimentRun &) const = default;
};

/// Which runs of an experiment to run: every one when a list is empty, otherwise those whose
/// variant, scenario and seed are all in the lists.
struct ExperimentFilter {
    std::vector<std::string> variants, scenarios;
    std::vector<std::uint32_t> seeds;
};

/// The runs of `experiment` that `filter` selects, in matrix order: by variant, then
/// scenario, then seed, each in the order the experiment lists them. Throws
/// std::invalid_argument for an experiment with an empty list, an empty name or a duplicate
/// name or seed, and for a filter value the experiment does not have.
std::vector<ExperimentRun> experiment_runs(const Experiment &experiment, const ExperimentFilter &filter = {});

/// The number of threads to run on by default: the hardware's threads, at least 1.
unsigned default_jobs();

/// Calls `task(i)` for every `i` in [0, `count`) on up to `jobs` threads, the calling thread
/// one of them; each thread takes the next index not yet taken, so the indices start in
/// order. `task` runs concurrently with itself for different indices and must synchronize
/// any state they share.
///
/// Once a call throws, no thread takes a new index, and run_parallel() returns only after
/// every thread has stopped. It then rethrows the exception of the lowest index that threw:
/// every index below one that was taken was taken too, and every index taken runs to its
/// end, so the exception does not depend on the threads when the tasks throw
/// deterministically. When a thread cannot start, the threads already running stop at their
/// next index, and the error of the thread's start is rethrown after they have joined. Throws
/// std::invalid_argument, before any call, for zero `jobs`. A WebAssembly build without
/// threads (the `web` preset) runs every call on the calling thread, whatever `jobs` says.
void run_parallel(std::size_t count, unsigned jobs, const std::function<void(std::size_t)> &task);

/// Runs every run of `runs` with `run(runs[i])` through run_parallel() and returns the
/// results in the order of `runs`, whatever thread finished first. Throws as run_parallel()
/// does; the results of the other runs are then lost. The result type needs only to be
/// movable.
template <class Run>
auto run_experiment(std::span<const ExperimentRun> runs, unsigned jobs, Run &&run)
    -> std::vector<std::invoke_result_t<Run &, const ExperimentRun &>> {
    using Result = std::invoke_result_t<Run &, const ExperimentRun &>;
    // Each run fills its own slot, so no two threads write the same element.
    std::vector<std::optional<Result>> slots(runs.size());
    run_parallel(runs.size(), jobs, [&](std::size_t i) { slots[i].emplace(run(runs[i])); });
    std::vector<Result> results;
    results.reserve(runs.size());
    for (auto &slot : slots)
        results.push_back(std::move(*slot));
    return results;
}

} // namespace kinetra
