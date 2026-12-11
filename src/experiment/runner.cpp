#include <kinetra/experiment/runner.h>

#include <algorithm>
#include <atomic>
#include <exception>
#include <set>
#include <stdexcept>
#include <thread>

namespace kinetra {
namespace {
void require_names(const std::vector<std::string> &names, const char *what) {
    if (names.empty())
        throw std::invalid_argument(std::string("An experiment needs at least one ") + what);
    std::set<std::string> seen;
    for (const auto &name : names) {
        if (name.empty())
            throw std::invalid_argument(std::string("An experiment's ") + what + " needs a name");
        if (!seen.insert(name).second)
            throw std::invalid_argument(std::string("The experiment lists the ") + what + " " + name +
                                        " twice");
    }
}

template <class Value> bool contains(const std::vector<Value> &list, const Value &value) {
    return std::find(list.begin(), list.end(), value) != list.end();
}

/// Whether an empty `list`, which selects everything, or `list` itself holds `value`.
template <class Value> bool chosen(const std::vector<Value> &list, const Value &value) {
    return list.empty() || contains(list, value);
}
} // namespace

std::vector<ExperimentRun> experiment_runs(const Experiment &experiment, const ExperimentFilter &filter) {
    require_names(experiment.variants, "variant");
    require_names(experiment.scenarios, "scenario");
    if (experiment.seeds.empty())
        throw std::invalid_argument("An experiment needs at least one seed");
    if (std::set<std::uint32_t>(experiment.seeds.begin(), experiment.seeds.end()).size() !=
        experiment.seeds.size())
        throw std::invalid_argument("The experiment lists a seed twice");
    for (const auto &variant : filter.variants)
        if (!contains(experiment.variants, variant))
            throw std::invalid_argument("The experiment has no variant " + variant);
    for (const auto &scenario : filter.scenarios)
        if (!contains(experiment.scenarios, scenario))
            throw std::invalid_argument("The experiment has no scenario " + scenario);
    for (const auto seed : filter.seeds)
        if (!contains(experiment.seeds, seed))
            throw std::invalid_argument("The experiment has no seed " + std::to_string(seed));

    std::vector<ExperimentRun> runs;
    for (std::size_t v = 0; v < experiment.variants.size(); ++v)
        for (std::size_t s = 0; s < experiment.scenarios.size(); ++s)
            for (const auto seed : experiment.seeds)
                if (chosen(filter.variants, experiment.variants[v]) &&
                    chosen(filter.scenarios, experiment.scenarios[s]) && chosen(filter.seeds, seed))
                    runs.push_back({v, s, seed});
    return runs;
}

unsigned default_jobs() {
    return std::max(1u, std::thread::hardware_concurrency());
}

void run_parallel(std::size_t count, unsigned jobs, const std::function<void(std::size_t)> &task) {
    if (jobs == 0)
        throw std::invalid_argument("An experiment runs on at least one thread");
    std::vector<std::exception_ptr> errors(count);
    std::atomic<std::size_t> next{0};
    std::atomic<bool> failed{false};
    // The flag is read before an index is taken, never after: an index once taken always
    // runs, so every index below a failing one has run when the error is chosen.
    const auto work = [&] {
        while (!failed) {
            const std::size_t i = next++;
            if (i >= count)
                return;
            try {
                task(i);
            } catch (...) {
                errors[i] = std::current_exception();
                failed = true;
            }
        }
    };
#if defined(__EMSCRIPTEN__) && !defined(__EMSCRIPTEN_PTHREADS__)
    // WebAssembly without threads (the `web` preset) cannot start one: every index runs on
    // this thread, which gives the same results, since they never depend on the thread count.
    const unsigned threads = 1;
#else
    const auto threads = static_cast<unsigned>(std::min<std::size_t>(jobs, std::max<std::size_t>(count, 1)));
#endif
    std::vector<std::thread> pool;
    try {
        for (unsigned t = 1; t < threads; ++t)
            pool.emplace_back(work);
    } catch (...) {
        // A joinable thread that is destroyed ends the program: stop the running ones at their
        // next index and join them before the error leaves.
        failed = true;
        for (auto &thread : pool)
            thread.join();
        throw;
    }
    work();
    for (auto &thread : pool)
        thread.join();
    for (const auto &error : errors)
        if (error)
            std::rethrow_exception(error);
}

} // namespace kinetra
