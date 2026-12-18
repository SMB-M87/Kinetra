# Comments of include/kinetra/experiment/cma_es.h

Raw material, not published: the comments removed from `include/kinetra/experiment/cma_es.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// CMA-ES, the covariance matrix adaptation evolution strategy, with an ask-and-tell interface:
````

Before: `namespace kinetra {`

## Line 12

````cpp
/// a minimizer for a few to some tens of parameters that needs only the values of candidates,
````

Before: `namespace kinetra {`

## Line 13

````cpp
/// no gradients, and tolerates noisy values, such as a lab's metric over a sample of seeds.
````

Before: `namespace kinetra {`

## Line 14

````cpp
///
````

Before: `namespace kinetra {`

## Line 15

````cpp
/// The parameters live in the unit cube [0, 1]^n; the caller scales each to its own range. The
````

Before: `namespace kinetra {`

## Line 16

````cpp
/// strategy is the (mu/mu_w, lambda) variant of Hansen's tutorial (*The CMA Evolution Strategy:
````

Before: `namespace kinetra {`

## Line 17

````cpp
/// A Tutorial*, 2016): weighted recombination of the better half, cumulative step-size
````

Before: `namespace kinetra {`

## Line 18

````cpp
/// adaptation, and rank-one and rank-mu updates of the covariance, decomposed into eigenvectors
````

Before: `namespace kinetra {`

## Line 19

````cpp
/// by Jacobi rotations every generation. A sample outside the cube is reflected back into it at
````

Before: `namespace kinetra {`

## Line 20

````cpp
/// its faces, and the reflected point is both what the caller evaluates and what the update
````

Before: `namespace kinetra {`

## Line 21

````cpp
/// learns from, so the mean, every candidate and the best stay inside the cube.
````

Before: `namespace kinetra {`

## Line 22

````cpp
///
````

Before: `namespace kinetra {`

## Line 23

````cpp
/// A result depends only on the settings and the values told: the strategy draws from its own
````

Before: `namespace kinetra {`

## Line 24

````cpp
/// std::mt19937 through standard_normal() of random.h, uses only the basic operations, std::sqrt
````

Before: `namespace kinetra {`

## Line 25

````cpp
/// and the portable logarithm and exponential of detail/portable_math.h, and ranks equal values
````

Before: `namespace kinetra {`

## Line 26

````cpp
/// by their order in the generation. So a seed gives the same candidates to the last bit on
````

Before: `namespace kinetra {`

## Line 27

````cpp
/// every platform under the floating-point flags portable_math.h names.
````

Before: `namespace kinetra {`

## Line 30

````cpp
/// Why a CmaEs stopped. After tell() the conditions are checked in this order and the first
````

Before: `enum class CmaEsStop : std::uint8_t {`

## Line 31

````cpp
/// that holds is the reason.
````

Before: `enum class CmaEsStop : std::uint8_t {`

## Line 33

````cpp
/// The covariance has a condition number above 1e14, the step size or the covariance is
````

Before: `degenerate,`

## Line 34

````cpp
/// no longer finite and positive, or the spread along the covariance's widest axis passed
````

Before: `degenerate,`

## Line 35

````cpp
/// 1e100 cube sides: further generations would only add rounding or overflow.
````

Before: `degenerate,`

## Line 37

````cpp
/// The step size times the largest standard deviation of the covariance, the widest spread
````

Before: `step_size,`

## Line 38

````cpp
/// of the next generation along a parameter, fell below `step_tolerance`.
````

Before: `step_size,`

## Line 40

````cpp
/// The values of the last generations, the best of each of the last 10 + ceil(30 n /
````

Before: `values,`

## Line 41

````cpp
/// lambda) and every one of the latest, span less than `value_tolerance`: the candidates
````

Before: `values,`

## Line 42

````cpp
/// differ by less than the values can tell, as at a minimum reached to the values'
````

Before: `values,`

## Line 43

````cpp
/// rounding, and further generations would only drift.
````

Before: `values,`

## Line 45

````cpp
/// `max_generations` generations were told.
````

Before: `generations,`

## Line 47

````cpp
/// Another generation would take the evaluations past `max_evaluations`.
````

Before: `evaluations,`

## Line 51

````cpp
/// The settings of one CmaEs.
````

Before: `struct CmaEsSettings {`

## Line 53

````cpp
/// The number of parameters n. At least 1.
````

Before: `std::size_t dimension = 1;`

## Line 55

````cpp
/// The first mean, one value per parameter in [0, 1]; empty for the center of the cube.
````

Before: `std::vector<double> initial_mean;`

## Line 57

````cpp
/// The first step size sigma, in units of the cube's side: positive and at most 1e100. 0.3
````

Before: `double initial_step = 0.3;`

## Line 58

````cpp
/// makes the first generation's spread about a third of each range, so from the center the
````

Before: `double initial_step = 0.3;`

## Line 59

````cpp
/// first generations sample all of it, as a start whose optimum may lie anywhere needs.
````

Before: `double initial_step = 0.3;`

## Line 61

````cpp
/// Candidates per generation, lambda; 0 for the tutorial's default 4 + floor(3 ln n),
````

Before: `std::size_t population = 0;`

## Line 62

````cpp
/// otherwise at least 2. The better half, mu = floor(lambda / 2), forms the next mean.
````

Before: `std::size_t population = 0;`

## Line 64

````cpp
/// The seed of the strategy's own generator.
````

Before: `std::uint32_t seed = 5489;`

## Line 66

````cpp
/// Generations to tell at most; 0 for no limit.
````

Before: `std::size_t max_generations = 0;`

## Line 68

````cpp
/// Evaluations at most, counting every candidate told; 0 for no limit, otherwise at least
````

Before: `std::size_t max_evaluations = 0;`

## Line 69

````cpp
/// the population. The strategy stops before a generation that would pass it.
````

Before: `std::size_t max_evaluations = 0;`

## Line 71

````cpp
/// The spread, in units of the cube's side, below which the strategy stops: finite and not
````

Before: `double step_tolerance = 1e-12;`

## Line 72

````cpp
/// negative, 0 to never stop on it. Well below the precision a lab's parameters need.
````

Before: `double step_tolerance = 1e-12;`

## Line 74

````cpp
/// The span of values, in the values' unit, below which the strategy stops: finite and not
````

Before: `double value_tolerance = 1e-12;`

## Line 75

````cpp
/// negative, 0 to never stop on it.
````

Before: `double value_tolerance = 1e-12;`

## Line 79

````cpp
/// One minimization by CMA-ES in [0, 1]^n; see the namespace.
````

Before: `class CmaEs {`

## Line 80

````cpp
///
````

Before: `class CmaEs {`

## Line 81

````cpp
/// The caller loops: ask() for the generation's candidates, evaluate each, tell() their values
````

Before: `class CmaEs {`

## Line 82

````cpp
/// in the same order, lower is better; until stopped(). The candidates of a generation are
````

Before: `class CmaEs {`

## Line 83

````cpp
/// drawn when it starts, at construction and in tell(), candidate by candidate and parameter by
````

Before: `class CmaEs {`

## Line 84

````cpp
/// parameter, so ask() returns the same candidates until tell(). A failed candidate, such as one
````

Before: `class CmaEs {`

## Line 85

````cpp
/// that breaks a constraint, gets a value worse than every acceptable one, as a large finite
````

Before: `class CmaEs {`

## Line 86

````cpp
/// number, so it ranks last.
````

Before: `class CmaEs {`

## Line 87

````cpp
///
````

Before: `class CmaEs {`

## Line 88

````cpp
/// Throws std::invalid_argument from the constructor for settings out of range, and from tell()
````

Before: `class CmaEs {`

## Line 89

````cpp
/// for the wrong number of values or a nonfinite value, before changing anything; ask() and
````

Before: `class CmaEs {`

## Line 90

````cpp
/// tell() throw std::logic_error once stopped. A copy is independent and continues the same
````

Before: `class CmaEs {`

## Line 91

````cpp
/// sequence. Not thread-safe; evaluate the candidates on any threads, but call ask() and tell()
````

Before: `class CmaEs {`

## Line 92

````cpp
/// from one.
````

Before: `class CmaEs {`

## Line 97

````cpp
/// The settings, with `population` and `initial_mean` resolved to the values used.
````

Before: `const CmaEsSettings &settings() const { return settings_; }`

## Line 100

````cpp
/// The current generation's candidates: `settings().population` points of
````

Before: `const std::vector<std::vector<double>> &ask() const;`

## Line 101

````cpp
/// `settings().dimension` values, each in [0, 1]. Throws std::logic_error once stopped.
````

Before: `const std::vector<std::vector<double>> &ask() const;`

## Line 104

````cpp
/// Takes the value of every candidate of ask(), in its order, and moves to the next
````

Before: `void tell(std::span<const double> values);`

## Line 105

````cpp
/// generation, or stops. Throws std::invalid_argument for a count other than the population
````

Before: `void tell(std::span<const double> values);`

## Line 106

````cpp
/// or a nonfinite value, and std::logic_error once stopped, before changing anything.
````

Before: `void tell(std::span<const double> values);`

## Line 109

````cpp
/// Why the strategy stopped, or nothing while it runs.
````

Before: `std::optional<CmaEsStop> stopped() const { return stop_; }`

## Line 112

````cpp
/// The mean of the next generation's distribution, in [0, 1]^n: the strategy's estimate of
````

Before: `std::span<const double> mean() const { return mean_; }`

## Line 113

````cpp
/// the minimum, which needs no evaluation of its own.
````

Before: `std::span<const double> mean() const { return mean_; }`

## Line 115

````cpp
/// The step size sigma, in units of the cube's side.
````

Before: `double step_size() const { return sigma_; }`

## Line 117

````cpp
/// Generations told.
````

Before: `std::size_t generation() const { return generation_; }`

## Line 119

````cpp
/// Candidates told: the generations times the population.
````

Before: `std::size_t evaluations() const { return evaluations_; }`

## Line 121

````cpp
/// The candidate with the lowest value told so far, the earliest on ties; empty before the
````

Before: `std::span<const double> best() const { return best_; }`

## Line 122

````cpp
/// first tell().
````

Before: `std::span<const double> best() const { return best_; }`

## Line 124

````cpp
/// The lowest value told so far; nothing before the first tell().
````

Before: `std::optional<double> best_value() const { return best_value_; }`

## Line 128

````cpp
/// The constants of the strategy, set from n and lambda by the tutorial's formulas.
````

Before: `struct Strategy {`

## Line 141

````cpp
/// One generation's update from the candidates ranked by `order`, best first: the mean,
````

Before: `void update(std::span<const std::size_t> order);`

## Line 142

````cpp
/// the two evolution paths, the covariance and the step size, in the tutorial's order.
````

Before: `void update(std::span<const std::size_t> order);`

## Line 144

````cpp
/// Moves the mean to the better half's weighted mean; returns the step, divided by sigma.
````

Before: `std::vector<double> recombine(std::span<const std::size_t> order);`

## Line 146

````cpp
/// Updates the step path with the whitened mean step; returns the path's length.
````

Before: `double adapt_step_path(std::span<const double> mean_step);`

## Line 148

````cpp
/// Updates the covariance path; returns h_sigma, whether the step path was short enough.
````

Before: `bool adapt_covariance_path(std::span<const double> mean_step, double path_length);`

## Line 150

````cpp
/// The rank-one and rank-mu update of the covariance.
````

Before: `void adapt_covariance(std::span<const std::size_t> order, std::span<const double> old_mean,`

## Line 161

````cpp
/// The covariance C, row-major n by n.
````

Before: `std::vector<double> covariance_;`

## Line 163

````cpp
/// C = B diag(D^2) B^T: the eigenvectors in the columns of B, row-major, and the square
````

Before: `std::vector<double> eigenvectors_;`

## Line 164

````cpp
/// roots of the eigenvalues in D.
````

Before: `std::vector<double> eigenvectors_;`

## Line 167

````cpp
/// The condition number of C at its last decomposition.
````

Before: `double condition_{1};`

## Line 170

````cpp
/// (1 - c_sigma)^(2 g) after g generations, for the step path's start-up correction.
````

Before: `double step_path_decay_{1};`

## Line 172

````cpp
/// The lowest value of each of the last generations, oldest first, and the span of these
````

Before: `std::deque<double> recent_lowest_;`

## Line 173

````cpp
/// with the latest generation's values once the history is full.
````

Before: `std::deque<double> recent_lowest_;`

## Line 183

````cpp
// namespace kinetra
````
