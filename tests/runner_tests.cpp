// Contract tests for the experiment runner (include/kinetra/experiment/runner.h): the runs of
// a matrix and their order, results independent of the threads, and errors reported after
// every thread has stopped.
#include <kinetra/experiment/runner.h>

#include <doctest/doctest.h>

#include <atomic>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

using kinetra::Experiment;
using kinetra::ExperimentFilter;
using kinetra::ExperimentRun;

namespace {
const Experiment experiment{{"b", "a"}, {"floor", "hall"}, {5, 3}};

/// The result of a run: which run it was, and a value that only that run gives.
struct Outcome {
    ExperimentRun run;
    std::uint32_t value{};
    bool operator==(const Outcome &) const = default;
};

/// A run whose work grows toward the front of the matrix, so later runs tend to finish first
/// on several threads; its value depends on the whole run and nothing else.
Outcome simulate(const ExperimentRun &run, std::size_t total, std::size_t position) {
    std::mt19937 random(run.seed * 7919u + static_cast<std::uint32_t>(run.variant * 31 + run.scenario));
    std::uint32_t value = 0;
    for (std::size_t draw = 0; draw < (total - position) * 20000; ++draw)
        value ^= static_cast<std::uint32_t>(random());
    return {run, value};
}

/// An experiment of 3 variants × 4 scenarios × 5 seeds.
Experiment wide() {
    return {{"v0", "v1", "v2"}, {"s0", "s1", "s2", "s3"}, {11, 12, 13, 14, 15}};
}

std::vector<Outcome> run_on(std::span<const ExperimentRun> runs, unsigned jobs) {
    return kinetra::run_experiment(runs, jobs, [&](const ExperimentRun &run) {
        const auto position = static_cast<std::size_t>(&run - runs.data());
        return simulate(run, runs.size(), position);
    });
}
} // namespace

TEST_CASE("runs follow variant, scenario and seed in the experiment's order") {
    const auto runs = kinetra::experiment_runs(experiment);
    const std::vector<std::tuple<std::size_t, std::size_t, std::uint32_t>> order{
        {0, 0, 5}, {0, 0, 3}, {0, 1, 5}, {0, 1, 3}, {1, 0, 5}, {1, 0, 3}, {1, 1, 5}, {1, 1, 3}};
    REQUIRE(runs.size() == order.size());
    for (std::size_t i = 0; i < runs.size(); ++i) {
        CAPTURE(i);
        CHECK(std::tuple(runs[i].variant, runs[i].scenario, runs[i].seed) == order[i]);
    }
}

TEST_CASE("a filter chooses runs by every list it fills") {
    const auto one = kinetra::experiment_runs(experiment, {{"a"}, {"hall"}, {3}});
    REQUIRE(one.size() == 1);
    CHECK(one[0] == ExperimentRun{1, 1, 3});
    CHECK(kinetra::experiment_runs(experiment, {{}, {}, {5}}).size() == 4);
    CHECK(kinetra::experiment_runs(experiment, {{"b"}, {}, {}}).size() == 4);
    const auto two = kinetra::experiment_runs(experiment, {{"a", "b"}, {"floor"}, {}});
    REQUIRE(two.size() == 4);
    // The filter's order does not change the matrix order.
    CHECK(two[0] == ExperimentRun{0, 0, 5});
    CHECK(two[3] == ExperimentRun{1, 0, 3});
}

TEST_CASE("an invalid experiment or filter is rejected") {
    CHECK_THROWS_AS(kinetra::experiment_runs(experiment, {{"c"}, {}, {}}), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::experiment_runs(experiment, {{}, {"yard"}, {}}), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::experiment_runs(experiment, {{}, {}, {4}}), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::experiment_runs({{}, {"s"}, {1}}), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::experiment_runs({{"v"}, {}, {1}}), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::experiment_runs({{"v"}, {"s"}, {}}), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::experiment_runs({{"v", "v"}, {"s"}, {1}}), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::experiment_runs({{"v"}, {"s", "s"}, {1}}), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::experiment_runs({{"v"}, {""}, {1}}), std::invalid_argument);
    CHECK_THROWS_AS(kinetra::experiment_runs({{"v"}, {"s"}, {1, 1}}), std::invalid_argument);
}

TEST_CASE("results do not depend on the number of threads and keep the matrix order") {
    const auto runs = kinetra::experiment_runs(wide());
    REQUIRE(runs.size() == 60);
    const auto alone = run_on(runs, 1);
    REQUIRE(alone.size() == runs.size());
    for (std::size_t i = 0; i < runs.size(); ++i) {
        CAPTURE(i);
        CHECK(alone[i] == simulate(runs[i], runs.size(), i));
    }
    // The values tell the runs apart, so a result in the wrong slot shows.
    CHECK(alone[0].value != alone[1].value);
    for (const unsigned jobs : {2u, 3u, 8u, 64u, 200u}) {
        CAPTURE(jobs);
        CHECK(run_on(runs, jobs) == alone);
    }
}

TEST_CASE("every run runs once, on every thread count") {
    for (const unsigned jobs : {1u, 4u, 100u}) {
        CAPTURE(jobs);
        std::vector<std::atomic<int>> calls(37);
        kinetra::run_parallel(calls.size(), jobs, [&](std::size_t i) { ++calls[i]; });
        for (std::size_t i = 0; i < calls.size(); ++i)
            CHECK(calls[i].load() == 1);
    }
    // No run calls nothing.
    kinetra::run_parallel(0, 4, [](std::size_t) { FAIL("no index to run"); });
    CHECK(kinetra::run_experiment(std::span<const ExperimentRun>{}, 4, [](const ExperimentRun &) {
              return 1;
          }).empty());
}

TEST_CASE("a throwing run is reported after every thread has stopped") {
    for (const unsigned jobs : {1u, 2u, 8u}) {
        CAPTURE(jobs);
        std::atomic<int> started{0}, finished{0};
        bool reported = false;
        try {
            kinetra::run_parallel(200, jobs, [&](std::size_t i) {
                ++started;
                std::mt19937 work(static_cast<std::uint32_t>(i));
                for (int draw = 0; draw < 20000; ++draw)
                    (void)work();
                if (i == 5)
                    throw std::runtime_error("run 5 failed");
                ++finished;
            });
        } catch (const std::runtime_error &error) {
            reported = true;
            CHECK(std::string(error.what()) == "run 5 failed");
            // Every run that started had ended when the error left: none is still running.
            CHECK(finished.load() == started.load() - 1);
        }
        CHECK(reported);
        // Runs stop being taken once one fails: on one thread, none after it. On more, how many
        // others started meanwhile depends on the scheduler.
        if (jobs == 1)
            CHECK(started.load() == 6);
    }
}

TEST_CASE("of several throwing runs the first in order is reported, on every thread count") {
    for (const unsigned jobs : {1u, 3u, 16u})
        for (int attempt = 0; attempt < 20; ++attempt) {
            CAPTURE(jobs);
            CHECK_THROWS_WITH(
                kinetra::run_parallel(64, jobs,
                                      [](std::size_t i) {
                                          // The later failure comes sooner.
                                          std::mt19937 work(1);
                                          for (std::size_t d = 0; d < (i == 9 ? 200000u : 10u); ++d)
                                              (void)work();
                                          if (i == 9 || i == 12)
                                              throw std::runtime_error("run " + std::to_string(i));
                                      }),
                "run 9");
        }
}

TEST_CASE("an experiment's results come back in order when a run throws nothing, and zero jobs is rejected") {
    const auto runs = kinetra::experiment_runs(experiment);
    const auto names = kinetra::run_experiment(runs, 3, [](const ExperimentRun &run) {
        return experiment.variants[run.variant] + "/" + experiment.scenarios[run.scenario] + "/" +
               std::to_string(run.seed);
    });
    const std::vector<std::string> expected{"b/floor/5", "b/floor/3", "b/hall/5", "b/hall/3",
                                            "a/floor/5", "a/floor/3", "a/hall/5", "a/hall/3"};
    CHECK(names == expected);
    bool called = false;
    CHECK_THROWS_AS(kinetra::run_parallel(3, 0, [&](std::size_t) { called = true; }), std::invalid_argument);
    CHECK_FALSE(called);
    CHECK(kinetra::default_jobs() >= 1);
}
