# Comments of include/kinetra/simulation/detail/portable_math.h

Raw material, not published: the comments removed from `include/kinetra/simulation/detail/portable_math.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 6

````cpp
/// Natural logarithm and exponential computed from the four basic operations and exact
````

Before: `namespace kinetra::detail {`

## Line 7

````cpp
/// scalings only, so the same argument gives the same bits on every platform.
````

Before: `namespace kinetra::detail {`

## Line 8

````cpp
///
````

Before: `namespace kinetra::detail {`

## Line 9

````cpp
/// The C libraries' std::log and std::exp are not required to round correctly and differ
````

Before: `namespace kinetra::detail {`

## Line 10

````cpp
/// between them in the last bit, so a seeded result built on them can differ between Linux and
````

Before: `namespace kinetra::detail {`

## Line 11

````cpp
/// Windows. These functions use only addition, subtraction, multiplication and division, which
````

Before: `namespace kinetra::detail {`

## Line 12

````cpp
/// IEEE 754 rounds correctly, std::frexp and std::round, which are exact, and std::ldexp, which
````

Before: `namespace kinetra::detail {`

## Line 13

````cpp
/// is exact unless its result is subnormal and then rounds correctly. They stay bit for bit the
````

Before: `namespace kinetra::detail {`

## Line 14

````cpp
/// same where the compiler does not fuse a multiplication and an addition into one rounding: the
````

Before: `namespace kinetra::detail {`

## Line 15

````cpp
/// default on x86-64, whose baseline has no fused multiply-add; a build for a target that has
````

Before: `namespace kinetra::detail {`

## Line 16

````cpp
/// one, such as `-march=haswell`, needs `-ffp-contract=off`. Both lie within two units in the
````

Before: `namespace kinetra::detail {`

## Line 17

````cpp
/// last place of the C library's functions over the ranges their tests sweep: the logarithm
````

Before: `namespace kinetra::detail {`

## Line 18

````cpp
/// from 1e-300 to 1e300, the exponential from -700 to 700. Thread-safe: they keep no state.
````

Before: `namespace kinetra::detail {`

## Line 21

````cpp
/// ln 2 in two parts, as in fdlibm: `ln2_high` has its 21 low bits zero, so its product with any
````

Before: `inline constexpr double ln2_high = 6.93147180369123816490e-01;`

## Line 22

````cpp
/// exponent of a double is exact, and `ln2_low` carries the rest.
````

Before: `inline constexpr double ln2_high = 6.93147180369123816490e-01;`

## Line 26

````cpp
/// The natural logarithm of `value`: minus infinity for zero, NaN for a negative value or NaN,
````

Before: `[[nodiscard]] inline double portable_log(double value) {`

## Line 27

````cpp
/// and infinity for infinity.
````

Before: `[[nodiscard]] inline double portable_log(double value) {`

## Line 28

````cpp
///
````

Before: `[[nodiscard]] inline double portable_log(double value) {`

## Line 29

````cpp
/// As fdlibm's log, with Taylor coefficients: `value = (1 + f) * 2^e` with 1 + f in
````

Before: `[[nodiscard]] inline double portable_log(double value) {`

## Line 30

````cpp
/// [sqrt(1/2), sqrt(2)), so ln(value) = e ln 2 + ln(1 + f), and ln(1 + f) = 2 atanh(s) with
````

Before: `[[nodiscard]] inline double portable_log(double value) {`

## Line 31

````cpp
/// s = f / (2 + f), |s| < 0.172, which is f - s (f - R) for R = 2 s^2/3 + 2 s^4/5 + ... The
````

Before: `[[nodiscard]] inline double portable_log(double value) {`

## Line 32

````cpp
/// exact f carries the result and the series only its small correction; R's terms fall by
````

Before: `[[nodiscard]] inline double portable_log(double value) {`

## Line 33

````cpp
/// s^2 < 0.03 each, so twelve reach below the last bit of a double.
````

Before: `[[nodiscard]] inline double portable_log(double value) {`

## Line 44

````cpp
// in [1/2, 1), exactly
````

Before: `if (mantissa < sqrt_half) {`

## Line 49

````cpp
// exact, as mantissa lies within a factor 2 of 1
````

Before: `const double s = f / (2.0 + f);`

## Line 57

````cpp
// fdlibm's order: the small parts first, f and the exponent's exact share last.
````

Before: `return scale * ln2_high - ((half_f_squared - (s * (half_f_squared + series) + scale * ln2_low)) - f);`

## Line 61

````cpp
/// e to the power `value`: infinity above about 709.78, zero below about -745.13, and NaN for
````

Before: `[[nodiscard]] inline double portable_exp(double value) {`

## Line 62

````cpp
/// NaN.
````

Before: `[[nodiscard]] inline double portable_exp(double value) {`

## Line 63

````cpp
///
````

Before: `[[nodiscard]] inline double portable_exp(double value) {`

## Line 64

````cpp
/// `value = k ln 2 + r` with k the nearest integer to value / ln 2 and |r| <= ln 2 / 2, so
````

Before: `[[nodiscard]] inline double portable_exp(double value) {`

## Line 65

````cpp
/// e^value = 2^k e^r, and e^r by its Taylor series to the power 16, whose next term is below
````

Before: `[[nodiscard]] inline double portable_exp(double value) {`

## Line 66

````cpp
/// the last bit of a double.
````

Before: `[[nodiscard]] inline double portable_exp(double value) {`

## Line 68

````cpp
// ln of the largest double
````

Before: `constexpr double inverse_ln2 = 1.44269504088896338700;`

## Line 69

````cpp
// ln of half the smallest subnormal
````

Before: `constexpr double inverse_ln2 = 1.44269504088896338700;`

## Line 86

````cpp
// namespace kinetra::detail
````
