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

namespace kinetra {

struct Experiment {
    std::vector<std::string> variants, scenarios;
    std::vector<std::uint32_t> seeds;
};

struct ExperimentRun {
    std::size_t variant{}, scenario{};
    std::uint32_t seed{};
    bool operator==(const ExperimentRun &) const = default;
};

struct ExperimentFilter {
    std::vector<std::string> variants, scenarios;
    std::vector<std::uint32_t> seeds;
};

std::vector<ExperimentRun> experiment_runs(const Experiment &experiment, const ExperimentFilter &filter = {});

unsigned default_jobs();

void run_parallel(std::size_t count, unsigned jobs, const std::function<void(std::size_t)> &task);

template <class Run>
auto run_experiment(std::span<const ExperimentRun> runs, unsigned jobs, Run &&run)
    -> std::vector<std::invoke_result_t<Run &, const ExperimentRun &>> {
    using Result = std::invoke_result_t<Run &, const ExperimentRun &>;
    std::vector<std::optional<Result>> slots(runs.size());
    run_parallel(runs.size(), jobs, [&](std::size_t i) { slots[i].emplace(run(runs[i])); });
    std::vector<Result> results;
    results.reserve(runs.size());
    for (auto &slot : slots)
        results.push_back(std::move(*slot));
    return results;
}

}
