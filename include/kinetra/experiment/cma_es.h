#pragma once

#include <cstddef>
#include <cstdint>
#include <deque>
#include <optional>
#include <random>
#include <span>
#include <vector>

namespace kinetra {

enum class CmaEsStop : std::uint8_t {
    degenerate,
    step_size,
    values,
    generations,
    evaluations,
};

struct CmaEsSettings {
    std::size_t dimension = 1;
    std::vector<double> initial_mean;
    double initial_step = 0.3;
    std::size_t population = 0;
    std::uint32_t seed = 5489;
    std::size_t max_generations = 0;
    std::size_t max_evaluations = 0;
    double step_tolerance = 1e-12;
    double value_tolerance = 1e-12;
};

class CmaEs {
  public:
    explicit CmaEs(CmaEsSettings settings);

    const CmaEsSettings &settings() const { return settings_; }

    const std::vector<std::vector<double>> &ask() const;

    void tell(std::span<const double> values);

    std::optional<CmaEsStop> stopped() const { return stop_; }

    std::span<const double> mean() const { return mean_; }
    double step_size() const { return sigma_; }
    std::size_t generation() const { return generation_; }
    std::size_t evaluations() const { return evaluations_; }
    std::span<const double> best() const { return best_; }
    std::optional<double> best_value() const { return best_value_; }

  private:
    struct Strategy {
        std::size_t parents{};
        std::vector<double> weights;
        double effective_parents{};
        double step_cumulation{}, step_damping{}, path_cumulation{};
        double rank_one_rate{}, rank_mu_rate{};
        double expected_norm{};
    };

    static Strategy make_strategy(std::size_t dimension, std::size_t population);
    void record_values(double lowest, double highest);
    void sample();
    void update(std::span<const std::size_t> order);
    std::vector<double> recombine(std::span<const std::size_t> order);
    double adapt_step_path(std::span<const double> mean_step);
    bool adapt_covariance_path(std::span<const double> mean_step, double path_length);
    void adapt_covariance(std::span<const std::size_t> order, std::span<const double> old_mean,
                          bool path_short);
    void decompose();
    std::optional<CmaEsStop> check_stop() const;

    CmaEsSettings settings_;
    Strategy strategy_;
    std::mt19937 random_;
    std::vector<double> mean_;
    double sigma_{};
    std::vector<double> covariance_;
    std::vector<double> eigenvectors_;
    std::vector<double> scales_;
    double condition_{1};
    std::vector<double> step_path_, covariance_path_;
    double step_path_decay_{1};
    std::deque<double> recent_lowest_;
    std::optional<double> value_range_;
    std::vector<std::vector<double>> candidates_;
    std::size_t generation_{}, evaluations_{};
    std::vector<double> best_;
    std::optional<double> best_value_;
    std::optional<CmaEsStop> stop_;
};

}
