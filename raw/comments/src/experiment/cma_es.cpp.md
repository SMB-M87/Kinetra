# Comments of src/experiment/cma_es.cpp

Raw material, not published: the comments removed from `src/experiment/cma_es.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
/// Above this condition number the covariance's smallest axis is lost in the rounding of its
````

Before: `constexpr double max_condition = 1e14;`

## Line 18

````cpp
/// largest, the tutorial's limit for a covariance worth adapting.
````

Before: `constexpr double max_condition = 1e14;`

## Line 20

````cpp
/// The widest spread, in cube sides, the strategy samples with. A spread of a few sides already
````

Before: `constexpr double max_spread = 1e100;`

## Line 21

````cpp
/// reflects into nearly uniform samples, so a larger one adds nothing; far below overflow, it
````

Before: `constexpr double max_spread = 1e100;`

## Line 22

````cpp
/// keeps a sample's product of spread, eigenvectors and draw finite.
````

Before: `constexpr double max_spread = 1e100;`

## Line 24

````cpp
/// Jacobi stops when the off-diagonal entries' squares sum below this share of the diagonal's,
````

Before: `constexpr double jacobi_off_diagonal_share = 1e-30;`

## Line 25

````cpp
/// a relative size of 1e-15: below the rounding of the diagonal itself.
````

Before: `constexpr double jacobi_off_diagonal_share = 1e-30;`

## Line 27

````cpp
/// Sweeps at most: cyclic Jacobi converges quadratically, in under ten sweeps for the sizes
````

Before: `constexpr int jacobi_max_sweeps = 64;`

## Line 28

````cpp
/// here, so the cap only bounds a covariance that has gone wrong.
````

Before: `constexpr int jacobi_max_sweeps = 64;`

## Line 39

````cpp
/// `value` folded back into [0, 1] at its faces, as light between two mirrors: 1.2 becomes
````

Before: `double reflect(double value) {`

## Line 40

````cpp
/// 0.8, -0.3 becomes 0.3 and 2.5 becomes 0.5. A value inside is returned unchanged.
````

Before: `double reflect(double value) {`

## Line 44

````cpp
// std::fmod is exact, so the fold is the same on every platform.
````

Before: `double folded = std::fmod(value, 2.0);`

## Line 70

````cpp
/// The tutorial's default population: 4 + floor(3 ln n).
````

Before: `std::size_t default_population(std::size_t dimension) {`

## Line 75

````cpp
/// The eigenvectors (columns of the row-major `vectors`) and eigenvalues of the symmetric n by
````

Before: `void jacobi_eigen(std::vector<double> matrix, std::size_t n, std::vector<double> &vectors,`

## Line 76

````cpp
/// n `matrix`, by cyclic Jacobi rotations (Golub and Van Loan, *Matrix Computations*, 8.5).
````

Before: `void jacobi_eigen(std::vector<double> matrix, std::size_t n, std::vector<double> &vectors,`

## Line 77

````cpp
/// Chosen over a QR method for its few lines and its accuracy on the small, positive definite
````

Before: `void jacobi_eigen(std::vector<double> matrix, std::size_t n, std::vector<double> &vectors,`

## Line 78

````cpp
/// matrices here; a pass in a fixed order of pairs keeps it deterministic.
````

Before: `void jacobi_eigen(std::vector<double> matrix, std::size_t n, std::vector<double> &vectors,`

## Line 101

````cpp
// The rotation that zeroes (p, q): t = tan(theta), the smaller root of
````

Before: `const double tau = (at(matrix, q, q) - at(matrix, p, p)) / (2.0 * apq);`

## Line 102

````cpp
// t^2 + 2 tau t - 1 = 0, so the angle stays below 45 degrees.
````

Before: `const double tau = (at(matrix, q, q) - at(matrix, p, p)) / (2.0 * apq);`

## Line 104

````cpp
// tau^2 would overflow; t is 1 / (2 tau) there
````

Before: `const double t = std::abs(tau) > huge_tau ? 0.5 / tau`

## Line 132

````cpp
// namespace
````

Before: `CmaEs::Strategy CmaEs::make_strategy(std::size_t dimension, std::size_t population) {`

## Line 135

````cpp
// Hansen's tutorial, table 1, with positive weights only.
````

Before: `Strategy strategy;`

## Line 160

````cpp
// E||N(0, I)||, the length a step path of random steps has.
````

Before: `strategy.expected_norm = std::sqrt(n) * (1.0 - 1.0 / (4.0 * n) + 1.0 / (21.0 * n * n));`

## Line 210

````cpp
// Equal values keep their order in the generation, so the ranking needs no tie rule.
````

Before: `std::vector<std::size_t> order(values.size());`

## Line 226

````cpp
// The tutorial's TolFun: the best values of the last 10 + ceil(30 n / lambda) generations
````

Before: `const std::size_t n = settings_.dimension, population = settings_.population;`

## Line 227

````cpp
// and every value of the current one. Its length lets a slow descent along a valley, whose
````

Before: `const std::size_t n = settings_.dimension, population = settings_.population;`

## Line 228

````cpp
// best improves only every few generations, still count as progress.
````

Before: `const std::size_t n = settings_.dimension, population = settings_.population;`

## Line 247

````cpp
// x = m + sigma B (D z) with z standard normal, then folded into the cube.
````

Before: `for (std::size_t i = 0; i < n; ++i)`

## Line 265

````cpp
// Cumulative step-size adaptation: longer than random steps grow sigma, shorter shrink it.
````

Before: `const Strategy &s = strategy_;`

## Line 272

````cpp
// The new mean recombines the better half; a weighted mean of points in the cube stays in
````

Before: `const std::size_t n = settings_.dimension;`

## Line 273

````cpp
// it, up to rounding, which the clamp removes.
````

Before: `const std::size_t n = settings_.dimension;`

## Line 288

````cpp
// The step path accumulates the mean's steps whitened by C^(-1/2) = B D^(-1) B^T, so its
````

Before: `const std::size_t n = settings_.dimension;`

## Line 289

````cpp
// length compares with that of random steps whatever the covariance.
````

Before: `const std::size_t n = settings_.dimension;`

## Line 312

````cpp
// h_sigma stalls the covariance path while the step path is long: a step size that is
````

Before: `const std::size_t n = settings_.dimension;`

## Line 313

````cpp
// still growing would otherwise stretch the covariance along the path too fast.
````

Before: `const std::size_t n = settings_.dimension;`

## Line 327

````cpp
// C = keep C + c1 p_c p_c^T + c_mu sum w_i y_i y_i^T, with y_i the better half's steps from
````

Before: `const std::size_t n = settings_.dimension;`

## Line 328

````cpp
// the old mean, the reflected points' steps, so the covariance learns where the samples were.
````

Before: `const std::size_t n = settings_.dimension;`

## Line 329

````cpp
// While h_sigma stalls the path, keep makes up for the variance the path did not add.
````

Before: `const std::size_t n = settings_.dimension;`

## Line 388

````cpp
// namespace kinetra
````
