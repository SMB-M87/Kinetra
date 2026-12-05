#include <kinetra/experiment/cma_es.h>

#include <kinetra/simulation/detail/portable_math.h>
#include <kinetra/simulation/random.h>

#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <string>
#include <utility>

namespace kinetra {
namespace {

/// Above this condition number the covariance's smallest axis is lost in the rounding of its
/// largest, the tutorial's limit for a covariance worth adapting.
constexpr double max_condition = 1e14;
/// The widest spread, in cube sides, the strategy samples with. A spread of a few sides already
/// reflects into nearly uniform samples, so a larger one adds nothing; far below overflow, it
/// keeps a sample's product of spread, eigenvectors and draw finite.
constexpr double max_spread = 1e100;
/// Jacobi stops when the off-diagonal entries' squares sum below this share of the diagonal's,
/// a relative size of 1e-15: below the rounding of the diagonal itself.
constexpr double jacobi_off_diagonal_share = 1e-30;
/// Sweeps at most: cyclic Jacobi converges quadratically, in under ten sweeps for the sizes
/// here, so the cap only bounds a covariance that has gone wrong.
constexpr int jacobi_max_sweeps = 64;

void reject(const std::string &message) {
    throw std::invalid_argument("CmaEs: " + message);
}

bool finite(double value) {
    return std::isfinite(value);
}

/// `value` folded back into [0, 1] at its faces, as light between two mirrors: 1.2 becomes
/// 0.8, -0.3 becomes 0.3 and 2.5 becomes 0.5. A value inside is returned unchanged.
double reflect(double value) {
    if (value >= 0.0 && value <= 1.0)
        return value;
    // std::fmod is exact, so the fold is the same on every platform.
    double folded = std::fmod(value, 2.0);
    if (folded < 0.0)
        folded += 2.0;
    return folded > 1.0 ? 2.0 - folded : folded;
}

void validate(const CmaEsSettings &settings) {
    if (settings.dimension == 0)
        reject("the dimension must be at least 1");
    if (!settings.initial_mean.empty() && settings.initial_mean.size() != settings.dimension)
        reject("the initial mean has " + std::to_string(settings.initial_mean.size()) +
               " values for dimension " + std::to_string(settings.dimension));
    for (const double value : settings.initial_mean)
        if (!finite(value) || value < 0.0 || value > 1.0)
            reject("every value of the initial mean must lie in [0, 1]");
    if (!finite(settings.initial_step) || settings.initial_step <= 0.0 || settings.initial_step > max_spread)
        reject("the initial step must be positive and at most 1e100");
    if (settings.population == 1)
        reject("the population must be 0 for the default or at least 2");
    if (!finite(settings.step_tolerance) || settings.step_tolerance < 0.0)
        reject("the step tolerance must be finite and not negative");
    if (!finite(settings.value_tolerance) || settings.value_tolerance < 0.0)
        reject("the value tolerance must be finite and not negative");
}

/// The tutorial's default population: 4 + floor(3 ln n).
std::size_t default_population(std::size_t dimension) {
    return 4 + static_cast<std::size_t>(3.0 * detail::portable_log(static_cast<double>(dimension)));
}

/// The eigenvectors (columns of the row-major `vectors`) and eigenvalues of the symmetric n by
/// n `matrix`, by cyclic Jacobi rotations (Golub and Van Loan, *Matrix Computations*, 8.5).
/// Chosen over a QR method for its few lines and its accuracy on the small, positive definite
/// matrices here; a pass in a fixed order of pairs keeps it deterministic.
void jacobi_eigen(std::vector<double> matrix, std::size_t n, std::vector<double> &vectors,
                  std::vector<double> &values) {
    vectors.assign(n * n, 0.0);
    for (std::size_t i = 0; i < n; ++i)
        vectors[i * n + i] = 1.0;
    const auto at = [n](std::vector<double> &m, std::size_t row, std::size_t column) -> double & {
        return m[row * n + column];
    };
    for (int sweep = 0; sweep < jacobi_max_sweeps; ++sweep) {
        double off_diagonal = 0.0, diagonal = 0.0;
        for (std::size_t p = 0; p < n; ++p) {
            diagonal += at(matrix, p, p) * at(matrix, p, p);
            for (std::size_t q = p + 1; q < n; ++q)
                off_diagonal += at(matrix, p, q) * at(matrix, p, q);
        }
        if (off_diagonal <= jacobi_off_diagonal_share * diagonal)
            break;
        for (std::size_t p = 0; p + 1 < n; ++p)
            for (std::size_t q = p + 1; q < n; ++q) {
                const double apq = at(matrix, p, q);
                if (apq == 0.0)
                    continue;
                // The rotation that zeroes (p, q): t = tan(theta), the smaller root of
                // t^2 + 2 tau t - 1 = 0, so the angle stays below 45 degrees.
                const double tau = (at(matrix, q, q) - at(matrix, p, p)) / (2.0 * apq);
                constexpr double huge_tau = 1e150; // tau^2 would overflow; t is 1 / (2 tau) there
                const double t = std::abs(tau) > huge_tau ? 0.5 / tau
                                                          : (tau >= 0.0 ? 1.0 : -1.0) /
                                                                (std::abs(tau) + std::sqrt(1.0 + tau * tau));
                const double c = 1.0 / std::sqrt(1.0 + t * t);
                const double s = t * c;
                for (std::size_t k = 0; k < n; ++k) {
                    const double kp = at(matrix, k, p), kq = at(matrix, k, q);
                    at(matrix, k, p) = c * kp - s * kq;
                    at(matrix, k, q) = s * kp + c * kq;
                }
                for (std::size_t k = 0; k < n; ++k) {
                    const double pk = at(matrix, p, k), qk = at(matrix, q, k);
                    at(matrix, p, k) = c * pk - s * qk;
                    at(matrix, q, k) = s * pk + c * qk;
                }
                for (std::size_t k = 0; k < n; ++k) {
                    const double kp = at(vectors, k, p), kq = at(vectors, k, q);
                    at(vectors, k, p) = c * kp - s * kq;
                    at(vectors, k, q) = s * kp + c * kq;
                }
            }
    }
    values.resize(n);
    for (std::size_t i = 0; i < n; ++i)
        values[i] = at(matrix, i, i);
}

} // namespace

CmaEs::Strategy CmaEs::make_strategy(std::size_t dimension, std::size_t population) {
    // Hansen's tutorial, table 1, with positive weights only.
    Strategy strategy;
    const double n = static_cast<double>(dimension);
    strategy.parents = population / 2;
    strategy.weights.resize(strategy.parents);
    const double log_middle = detail::portable_log((static_cast<double>(population) + 1.0) / 2.0);
    double sum = 0.0;
    for (std::size_t i = 0; i < strategy.parents; ++i) {
        strategy.weights[i] = log_middle - detail::portable_log(static_cast<double>(i + 1));
        sum += strategy.weights[i];
    }
    double squares = 0.0;
    for (double &weight : strategy.weights) {
        weight /= sum;
        squares += weight * weight;
    }
    const double mu_eff = 1.0 / squares;
    strategy.effective_parents = mu_eff;
    strategy.path_cumulation = (4.0 + mu_eff / n) / (n + 4.0 + 2.0 * mu_eff / n);
    strategy.step_cumulation = (mu_eff + 2.0) / (n + mu_eff + 5.0);
    strategy.rank_one_rate = 2.0 / ((n + 1.3) * (n + 1.3) + mu_eff);
    strategy.rank_mu_rate = std::min(1.0 - strategy.rank_one_rate,
                                     2.0 * (mu_eff - 2.0 + 1.0 / mu_eff) / ((n + 2.0) * (n + 2.0) + mu_eff));
    strategy.step_damping =
        1.0 + 2.0 * std::max(0.0, std::sqrt((mu_eff - 1.0) / (n + 1.0)) - 1.0) + strategy.step_cumulation;
    // E||N(0, I)||, the length a step path of random steps has.
    strategy.expected_norm = std::sqrt(n) * (1.0 - 1.0 / (4.0 * n) + 1.0 / (21.0 * n * n));
    return strategy;
}

CmaEs::CmaEs(CmaEsSettings settings) : settings_(std::move(settings)) {
    validate(settings_);
    const std::size_t n = settings_.dimension;
    if (settings_.population == 0)
        settings_.population = default_population(n);
    if (settings_.max_evaluations != 0 && settings_.max_evaluations < settings_.population)
        reject("the evaluation budget " + std::to_string(settings_.max_evaluations) +
               " is below one generation of " + std::to_string(settings_.population));
    if (settings_.initial_mean.empty())
        settings_.initial_mean.assign(n, 0.5);
    strategy_ = make_strategy(n, settings_.population);
    random_.seed(settings_.seed);
    mean_ = settings_.initial_mean;
    sigma_ = settings_.initial_step;
    covariance_.assign(n * n, 0.0);
    for (std::size_t i = 0; i < n; ++i)
        covariance_[i * n + i] = 1.0;
    eigenvectors_ = covariance_;
    scales_.assign(n, 1.0);
    step_path_.assign(n, 0.0);
    covariance_path_.assign(n, 0.0);
    sample();
}

const std::vector<std::vector<double>> &CmaEs::ask() const {
    if (stop_)
        throw std::logic_error("CmaEs: ask() after the strategy stopped");
    return candidates_;
}

void CmaEs::tell(std::span<const double> values) {
    if (stop_)
        throw std::logic_error("CmaEs: tell() after the strategy stopped");
    if (values.size() != candidates_.size())
        reject("tell() takes " + std::to_string(candidates_.size()) + " values, one per candidate, not " +
               std::to_string(values.size()));
    for (const double value : values)
        if (!finite(value))
            reject("every value told must be finite");

    for (std::size_t i = 0; i < values.size(); ++i)
        if (!best_value_ || values[i] < *best_value_) {
            best_value_ = values[i];
            best_ = candidates_[i];
        }
    // Equal values keep their order in the generation, so the ranking needs no tie rule.
    std::vector<std::size_t> order(values.size());
    std::iota(order.begin(), order.end(), std::size_t{0});
    std::stable_sort(order.begin(), order.end(),
                     [&values](std::size_t a, std::size_t b) { return values[a] < values[b]; });
    record_values(values[order.front()], values[order.back()]);
    update(order);
    ++generation_;
    evaluations_ += values.size();
    decompose();
    stop_ = check_stop();
    if (!stop_)
        sample();
}

void CmaEs::record_values(double lowest, double highest) {
    // The tutorial's TolFun: the best values of the last 10 + ceil(30 n / lambda) generations
    // and every value of the current one. Its length lets a slow descent along a valley, whose
    // best improves only every few generations, still count as progress.
    const std::size_t n = settings_.dimension, population = settings_.population;
    const std::size_t history = 10 + (30 * n + population - 1) / population;
    recent_lowest_.push_back(lowest);
    if (recent_lowest_.size() > history)
        recent_lowest_.pop_front();
    double low = lowest, high = highest;
    for (const double value : recent_lowest_) {
        low = std::min(low, value);
        high = std::max(high, value);
    }
    value_range_ = recent_lowest_.size() == history ? std::optional<double>(high - low) : std::nullopt;
}

void CmaEs::sample() {
    const std::size_t n = settings_.dimension;
    candidates_.assign(settings_.population, std::vector<double>(n));
    std::vector<double> scaled(n);
    for (std::vector<double> &candidate : candidates_) {
        // x = m + sigma B (D z) with z standard normal, then folded into the cube.
        for (std::size_t i = 0; i < n; ++i)
            scaled[i] = scales_[i] * standard_normal(random_);
        for (std::size_t row = 0; row < n; ++row) {
            double step = 0.0;
            for (std::size_t column = 0; column < n; ++column)
                step += eigenvectors_[row * n + column] * scaled[column];
            candidate[row] = reflect(mean_[row] + sigma_ * step);
        }
    }
}

void CmaEs::update(std::span<const std::size_t> order) {
    const std::vector<double> old_mean = mean_;
    const std::vector<double> mean_step = recombine(order);
    const double path_length = adapt_step_path(mean_step);
    const bool path_short = adapt_covariance_path(mean_step, path_length);
    adapt_covariance(order, old_mean, path_short);
    // Cumulative step-size adaptation: longer than random steps grow sigma, shorter shrink it.
    const Strategy &s = strategy_;
    sigma_ *=
        detail::portable_exp(s.step_cumulation / s.step_damping * (path_length / s.expected_norm - 1.0));
}

std::vector<double> CmaEs::recombine(std::span<const std::size_t> order) {
    // The new mean recombines the better half; a weighted mean of points in the cube stays in
    // it, up to rounding, which the clamp removes.
    const std::size_t n = settings_.dimension;
    std::vector<double> mean_step(n);
    for (std::size_t j = 0; j < n; ++j) {
        double value = 0.0;
        for (std::size_t i = 0; i < strategy_.parents; ++i)
            value += strategy_.weights[i] * candidates_[order[i]][j];
        const double mean = std::clamp(value, 0.0, 1.0);
        mean_step[j] = (mean - mean_[j]) / sigma_;
        mean_[j] = mean;
    }
    return mean_step;
}

double CmaEs::adapt_step_path(std::span<const double> mean_step) {
    // The step path accumulates the mean's steps whitened by C^(-1/2) = B D^(-1) B^T, so its
    // length compares with that of random steps whatever the covariance.
    const std::size_t n = settings_.dimension;
    const Strategy &s = strategy_;
    std::vector<double> rotated(n, 0.0), whitened(n, 0.0);
    for (std::size_t column = 0; column < n; ++column) {
        for (std::size_t row = 0; row < n; ++row)
            rotated[column] += eigenvectors_[row * n + column] * mean_step[row];
        rotated[column] /= scales_[column];
    }
    for (std::size_t row = 0; row < n; ++row)
        for (std::size_t column = 0; column < n; ++column)
            whitened[row] += eigenvectors_[row * n + column] * rotated[column];
    const double step_gain = std::sqrt(s.step_cumulation * (2.0 - s.step_cumulation) * s.effective_parents);
    double squared_length = 0.0;
    for (std::size_t j = 0; j < n; ++j) {
        step_path_[j] = (1.0 - s.step_cumulation) * step_path_[j] + step_gain * whitened[j];
        squared_length += step_path_[j] * step_path_[j];
    }
    step_path_decay_ *= (1.0 - s.step_cumulation) * (1.0 - s.step_cumulation);
    return std::sqrt(squared_length);
}

bool CmaEs::adapt_covariance_path(std::span<const double> mean_step, double path_length) {
    // h_sigma stalls the covariance path while the step path is long: a step size that is
    // still growing would otherwise stretch the covariance along the path too fast.
    const std::size_t n = settings_.dimension;
    const Strategy &s = strategy_;
    const double path_limit = (1.4 + 2.0 / (static_cast<double>(n) + 1.0)) * s.expected_norm;
    const bool path_short = path_length / std::sqrt(1.0 - step_path_decay_) < path_limit;
    const double path_gain =
        path_short ? std::sqrt(s.path_cumulation * (2.0 - s.path_cumulation) * s.effective_parents) : 0.0;
    for (std::size_t j = 0; j < n; ++j)
        covariance_path_[j] = (1.0 - s.path_cumulation) * covariance_path_[j] + path_gain * mean_step[j];
    return path_short;
}

void CmaEs::adapt_covariance(std::span<const std::size_t> order, std::span<const double> old_mean,
                             bool path_short) {
    // C = keep C + c1 p_c p_c^T + c_mu sum w_i y_i y_i^T, with y_i the better half's steps from
    // the old mean, the reflected points' steps, so the covariance learns where the samples were.
    // While h_sigma stalls the path, keep makes up for the variance the path did not add.
    const std::size_t n = settings_.dimension;
    const Strategy &s = strategy_;
    const double keep = 1.0 - s.rank_one_rate - s.rank_mu_rate +
                        (path_short ? 0.0 : s.rank_one_rate * s.path_cumulation * (2.0 - s.path_cumulation));
    std::vector<std::vector<double>> steps(s.parents, std::vector<double>(n));
    for (std::size_t i = 0; i < s.parents; ++i)
        for (std::size_t j = 0; j < n; ++j)
            steps[i][j] = (candidates_[order[i]][j] - old_mean[j]) / sigma_;
    for (std::size_t row = 0; row < n; ++row)
        for (std::size_t column = row; column < n; ++column) {
            double rank_mu = 0.0;
            for (std::size_t i = 0; i < s.parents; ++i)
                rank_mu += s.weights[i] * steps[i][row] * steps[i][column];
            const double value = keep * covariance_[row * n + column] +
                                 s.rank_one_rate * covariance_path_[row] * covariance_path_[column] +
                                 s.rank_mu_rate * rank_mu;
            covariance_[row * n + column] = value;
            covariance_[column * n + row] = value;
        }
}

void CmaEs::decompose() {
    const std::size_t n = settings_.dimension;
    std::vector<double> values;
    jacobi_eigen(covariance_, n, eigenvectors_, values);
    const auto [smallest, largest] = std::minmax_element(values.begin(), values.end());
    if (!finite(*largest) || !(*smallest > 0.0)) {
        condition_ = std::numeric_limits<double>::infinity();
        return;
    }
    condition_ = *largest / *smallest;
    for (std::size_t i = 0; i < n; ++i)
        scales_[i] = std::sqrt(values[i]);
}

std::optional<CmaEsStop> CmaEs::check_stop() const {
    const std::size_t n = settings_.dimension;
    if (!finite(sigma_) || !(sigma_ > 0.0) || !(condition_ <= max_condition))
        return CmaEsStop::degenerate;
    double largest_scale = 0.0;
    for (const double scale : scales_)
        largest_scale = std::max(largest_scale, scale);
    if (!(sigma_ * largest_scale <= max_spread))
        return CmaEsStop::degenerate;
    double widest = 0.0;
    for (std::size_t i = 0; i < n; ++i)
        widest = std::max(widest, covariance_[i * n + i]);
    if (sigma_ * std::sqrt(widest) < settings_.step_tolerance)
        return CmaEsStop::step_size;
    if (value_range_ && *value_range_ < settings_.value_tolerance)
        return CmaEsStop::values;
    if (settings_.max_generations != 0 && generation_ >= settings_.max_generations)
        return CmaEsStop::generations;
    if (settings_.max_evaluations != 0 && evaluations_ + settings_.population > settings_.max_evaluations)
        return CmaEsStop::evaluations;
    return std::nullopt;
}

} // namespace kinetra
