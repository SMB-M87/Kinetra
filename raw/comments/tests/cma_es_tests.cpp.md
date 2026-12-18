# Comments of tests/cma_es_tests.cpp

Raw material, not published: the comments removed from `tests/cma_es_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for CMA-ES (include/kinetra/experiment/cma_es.h): convergence on the standard
````

Before: `#include <kinetra/experiment/cma_es.h>`

## Line 2

````cpp
// test functions within stated budgets, the bounds of the unit cube, the same candidates per
````

Before: `#include <kinetra/experiment/cma_es.h>`

## Line 3

````cpp
// seed, the stop conditions in their order, the ranking of equal values and invalid input.
````

Before: `#include <kinetra/experiment/cma_es.h>`

## Line 26

````cpp
/// The target of the convergence cases: a value within 1e-6 of the minimum, which is 0.
````

Before: `constexpr double target = 1e-6;`

## Line 28

````cpp
/// Seeds per dimension in the convergence cases.
````

Before: `constexpr unsigned seeds = 20;`

## Line 31

````cpp
/// The minimum of the sphere and the ellipsoid: off the start at the cube's center and
````

Before: `double optimum(std::size_t i, std::size_t n) {`

## Line 32

````cpp
/// different per parameter, from 0.2 to 0.8.
````

Before: `double optimum(std::size_t i, std::size_t n) {`

## Line 44

````cpp
/// The ellipsoid with axes scaled from 1 to 1000, a condition number of 10^6.
````

Before: `double ellipsoid(std::span<const double> x) {`

## Line 54

````cpp
/// Rosenbrock's function on [-2, 2]^n, mapped from the cube: its minimum 0 lies at x = 1, a
````

Before: `double rosenbrock(std::span<const double> unit) {`

## Line 55

````cpp
/// cube value of 0.75, at the end of a curved valley.
````

Before: `double rosenbrock(std::span<const double> unit) {`

## Line 65

````cpp
/// Runs `strategy` on `function` until it stops or its best value reaches `stop_below`.
````

Before: `void minimize(CmaEs &strategy, const Function &function, double stop_below = -infinity) {`

## Line 83

````cpp
/// Every seed in every dimension from 2 to 10 reaches the target within `budget_per_dimension`
````

Before: `void check_reaches_target(const Function &function, std::size_t budget_per_dimension) {`

## Line 84

````cpp
/// times n evaluations.
````

Before: `void check_reaches_target(const Function &function, std::size_t budget_per_dimension) {`

## Line 96

````cpp
/// The values of the first generation of `settings`, in order.
````

Before: `std::vector<std::vector<double>> first_generation(const CmaEsSettings &settings) {`

## Line 101

````cpp
// namespace
````

Before: `TEST_CASE("the sphere reaches 1e-6 within 200 n evaluations in 2 to 10 dimensions") {`

## Line 112

````cpp
// One run of CMA-ES follows Rosenbrock's valley to the global minimum on most seeds, and on
````

Before: `for (std::size_t n = 2; n <= 10; ++n) {`

## Line 113

````cpp
// a few settles in the local minimum near x_1 = -1, whose value is between 3.7 and 4 for
````

Before: `for (std::size_t n = 2; n <= 10; ++n) {`

## Line 114

````cpp
// n >= 4; a restart with another seed is the remedy, which is the caller's. So every seed
````

Before: `for (std::size_t n = 2; n <= 10; ++n) {`

## Line 115

````cpp
// either reaches the target within the budget or stops there on its values, and most reach.
````

Before: `for (std::size_t n = 2; n <= 10; ++n) {`

## Line 131

````cpp
// x_1 < 0
````

Before: `}`

## Line 139

````cpp
// A first step of 5 cube sides puts nearly every raw sample outside, and the minimum of
````

Before: `for (const double beyond : {-0.5, 1.5}) {`

## Line 140

````cpp
// each function lies outside the cube, past the face at 0 or at 1, where the strategy
````

Before: `for (const double beyond : {-0.5, 1.5}) {`

## Line 141

````cpp
// presses against the face.
````

Before: `for (const double beyond : {-0.5, 1.5}) {`

## Line 210

````cpp
// The strategy uses only the basic operations, std::sqrt and the portable logarithm and
````

Before: `const auto candidates = first_generation(settings(2, 5489));`

## Line 211

````cpp
// exponential, so these bits hold on every toolchain that does not fuse multiply-adds
````

Before: `const auto candidates = first_generation(settings(2, 5489));`

## Line 212

````cpp
// (portable_math.h); a build with -march=haswell and contraction on gives others.
````

Before: `const auto candidates = first_generation(settings(2, 5489));`

## Line 220

````cpp
// After 30 generations on a sphere with its minimum at (0.2, 0.5, 0.8): the mean and the
````

Before: `CmaEs strategy(settings(3, 5489));`

## Line 221

````cpp
// step size carry every update, the covariance's decomposition and the step-size rule.
````

Before: `CmaEs strategy(settings(3, 5489));`

## Line 253

````cpp
// With every value equal, the better half is the first half of the generation, so the new
````

Before: `CmaEs strategy(settings(2, 3));`

## Line 254

````cpp
// mean is the first half's weighted mean, with the tutorial's weights ln((lambda + 1) / 2)
````

Before: `CmaEs strategy(settings(2, 3));`

## Line 255

````cpp
// - ln i, normalized.
````

Before: `CmaEs strategy(settings(2, 3));`

## Line 286

````cpp
// population 7: 7 generations of 7 fit, an 8th not
````

Before: `CmaEs by_evaluations(budget);`

## Line 303

````cpp
// fails instead of running on if the stop is lost
````

Before: `CmaEs by_spread(spread);`

## Line 321

````cpp
// Only the first parameter matters, so its axis shrinks while the other drifts: the
````

Before: `CmaEsSettings endless = settings(2, 8);`

## Line 322

````cpp
// covariance's condition grows until the strategy stops on it.
````

Before: `CmaEsSettings endless = settings(2, 8);`

## Line 365

````cpp
// below one generation of 6
````

Before: `refused(bad);`
