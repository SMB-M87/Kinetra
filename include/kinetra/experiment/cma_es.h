#pragma once

#include <cstddef>
#include <cstdint>
#include <deque>
#include <optional>
#include <random>
#include <span>
#include <vector>

/// CMA-ES, the covariance matrix adaptation evolution strategy, with an ask-and-tell interface:
/// a minimizer for a few to some tens of parameters that needs only the values of candidates,
/// no gradients, and tolerates noisy values, such as a lab's metric over a sample of seeds.
///
/// The parameters live in the unit cube [0, 1]^n; the caller scales each to its own range. The
/// strategy is the (mu/mu_w, lambda) variant of Hansen's tutorial (*The CMA Evolution Strategy:
/// A Tutorial*, 2016): weighted recombination of the better half, cumulative step-size
/// adaptation, and rank-one and rank-mu updates of the covariance, decomposed into eigenvectors
/// by Jacobi rotations every generation. A sample outside the cube is reflected back into it at
/// its faces, and the reflected point is both what the caller evaluates and what the update
/// learns from, so the mean, every candidate and the best stay inside the cube.
///
/// A result depends only on the settings and the values told: the strategy draws from its own
/// std::mt19937 through standard_normal() of random.h, uses only the basic operations, std::sqrt
/// and the portable logarithm and exponential of detail/portable_math.h, and ranks equal values
/// by their order in the generation. So a seed gives the same candidates to the last bit on
/// every platform under the floating-point flags portable_math.h names.
namespace kinetra {

/// Why a CmaEs stopped. After tell() the conditions are checked in this order and the first
/// that holds is the reason.
enum class CmaEsStop : std::uint8_t {
    /// The covariance has a condition number above 1e14, the step size or the covariance is
    /// no longer finite and positive, or the spread along the covariance's widest axis passed
    /// 1e100 cube sides: further generations would only add rounding or overflow.
    degenerate,
    /// The step size times the largest standard deviation of the covariance, the widest spread
    /// of the next generation along a parameter, fell below `step_tolerance`.
    step_size,
    /// The values of the last generations, the best of each of the last 10 + ceil(30 n /
    /// lambda) and every one of the latest, span less than `value_tolerance`: the candidates
    /// differ by less than the values can tell, as at a minimum reached to the values'
    /// rounding, and further generations would only drift.
    values,
    /// `max_generations` generations were told.
    generations,
    /// Another generation would take the evaluations past `max_evaluations`.
    evaluations,
};

/// The settings of one CmaEs.
struct CmaEsSettings {
    /// The number of parameters n. At least 1.
    std::size_t dimension = 1;
    /// The first mean, one value per parameter in [0, 1]; empty for the center of the cube.
    std::vector<double> initial_mean;
    /// The first step size sigma, in units of the cube's side: positive and at most 1e100. 0.3
    /// makes the first generation's spread about a third of each range, so from the center the
    /// first generations sample all of it, as a start whose optimum may lie anywhere needs.
    double initial_step = 0.3;
    /// Candidates per generation, lambda; 0 for the tutorial's default 4 + floor(3 ln n),
    /// otherwise at least 2. The better half, mu = floor(lambda / 2), forms the next mean.
    std::size_t population = 0;
    /// The seed of the strategy's own generator.
    std::uint32_t seed = 5489;
    /// Generations to tell at most; 0 for no limit.
    std::size_t max_generations = 0;
    /// Evaluations at most, counting every candidate told; 0 for no limit, otherwise at least
    /// the population. The strategy stops before a generation that would pass it.
    std::size_t max_evaluations = 0;
    /// The spread, in units of the cube's side, below which the strategy stops: finite and not
    /// negative, 0 to never stop on it. Well below the precision a lab's parameters need.
    double step_tolerance = 1e-12;
    /// The span of values, in the values' unit, below which the strategy stops: finite and not
    /// negative, 0 to never stop on it.
    double value_tolerance = 1e-12;
};

/// One minimization by CMA-ES in [0, 1]^n; see the namespace.
///
/// The caller loops: ask() for the generation's candidates, evaluate each, tell() their values
/// in the same order, lower is better; until stopped(). The candidates of a generation are
/// drawn when it starts, at construction and in tell(), candidate by candidate and parameter by
/// parameter, so ask() returns the same candidates until tell(). A failed candidate, such as one
/// that breaks a constraint, gets a value worse than every acceptable one, as a large finite
/// number, so it ranks last.
///
/// Throws std::invalid_argument from the constructor for settings out of range, and from tell()
/// for the wrong number of values or a nonfinite value, before changing anything; ask() and
/// tell() throw std::logic_error once stopped. A copy is independent and continues the same
/// sequence. Not thread-safe; evaluate the candidates on any threads, but call ask() and tell()
/// from one.
class CmaEs {
  public:
    explicit CmaEs(CmaEsSettings settings);

    /// The settings, with `population` and `initial_mean` resolved to the values used.
    const CmaEsSettings &settings() const { return settings_; }

    /// The current generation's candidates: `settings().population` points of
    /// `settings().dimension` values, each in [0, 1]. Throws std::logic_error once stopped.
    const std::vector<std::vector<double>> &ask() const;

    /// Takes the value of every candidate of ask(), in its order, and moves to the next
    /// generation, or stops. Throws std::invalid_argument for a count other than the population
    /// or a nonfinite value, and std::logic_error once stopped, before changing anything.
    void tell(std::span<const double> values);

    /// Why the strategy stopped, or nothing while it runs.
    std::optional<CmaEsStop> stopped() const { return stop_; }

    /// The mean of the next generation's distribution, in [0, 1]^n: the strategy's estimate of
    /// the minimum, which needs no evaluation of its own.
    std::span<const double> mean() const { return mean_; }
    /// The step size sigma, in units of the cube's side.
    double step_size() const { return sigma_; }
    /// Generations told.
    std::size_t generation() const { return generation_; }
    /// Candidates told: the generations times the population.
    std::size_t evaluations() const { return evaluations_; }
    /// The candidate with the lowest value told so far, the earliest on ties; empty before the
    /// first tell().
    std::span<const double> best() const { return best_; }
    /// The lowest value told so far; nothing before the first tell().
    std::optional<double> best_value() const { return best_value_; }

  private:
    /// The constants of the strategy, set from n and lambda by the tutorial's formulas.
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
    /// One generation's update from the candidates ranked by `order`, best first: the mean,
    /// the two evolution paths, the covariance and the step size, in the tutorial's order.
    void update(std::span<const std::size_t> order);
    /// Moves the mean to the better half's weighted mean; returns the step, divided by sigma.
    std::vector<double> recombine(std::span<const std::size_t> order);
    /// Updates the step path with the whitened mean step; returns the path's length.
    double adapt_step_path(std::span<const double> mean_step);
    /// Updates the covariance path; returns h_sigma, whether the step path was short enough.
    bool adapt_covariance_path(std::span<const double> mean_step, double path_length);
    /// The rank-one and rank-mu update of the covariance.
    void adapt_covariance(std::span<const std::size_t> order, std::span<const double> old_mean,
                          bool path_short);
    void decompose();
    std::optional<CmaEsStop> check_stop() const;

    CmaEsSettings settings_;
    Strategy strategy_;
    std::mt19937 random_;
    std::vector<double> mean_;
    double sigma_{};
    /// The covariance C, row-major n by n.
    std::vector<double> covariance_;
    /// C = B diag(D^2) B^T: the eigenvectors in the columns of B, row-major, and the square
    /// roots of the eigenvalues in D.
    std::vector<double> eigenvectors_;
    std::vector<double> scales_;
    /// The condition number of C at its last decomposition.
    double condition_{1};
    std::vector<double> step_path_, covariance_path_;
    /// (1 - c_sigma)^(2 g) after g generations, for the step path's start-up correction.
    double step_path_decay_{1};
    /// The lowest value of each of the last generations, oldest first, and the span of these
    /// with the latest generation's values once the history is full.
    std::deque<double> recent_lowest_;
    std::optional<double> value_range_;
    std::vector<std::vector<double>> candidates_;
    std::size_t generation_{}, evaluations_{};
    std::vector<double> best_;
    std::optional<double> best_value_;
    std::optional<CmaEsStop> stop_;
};

} // namespace kinetra
