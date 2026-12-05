#pragma once

#include <cmath>
#include <limits>

/// Natural logarithm and exponential computed from the four basic operations and exact
/// scalings only, so the same argument gives the same bits on every platform.
///
/// The C libraries' std::log and std::exp are not required to round correctly and differ
/// between them in the last bit, so a seeded result built on them can differ between Linux and
/// Windows. These functions use only addition, subtraction, multiplication and division, which
/// IEEE 754 rounds correctly, std::frexp and std::round, which are exact, and std::ldexp, which
/// is exact unless its result is subnormal and then rounds correctly. They stay bit for bit the
/// same where the compiler does not fuse a multiplication and an addition into one rounding: the
/// default on x86-64, whose baseline has no fused multiply-add; a build for a target that has
/// one, such as `-march=haswell`, needs `-ffp-contract=off`. Both lie within two units in the
/// last place of the C library's functions over the ranges their tests sweep: the logarithm
/// from 1e-300 to 1e300, the exponential from -700 to 700. Thread-safe: they keep no state.
namespace kinetra::detail {

/// ln 2 in two parts, as in fdlibm: `ln2_high` has its 21 low bits zero, so its product with any
/// exponent of a double is exact, and `ln2_low` carries the rest.
inline constexpr double ln2_high = 6.93147180369123816490e-01;
inline constexpr double ln2_low = 1.90821492927058770002e-10;

/// The natural logarithm of `value`: minus infinity for zero, NaN for a negative value or NaN,
/// and infinity for infinity.
///
/// As fdlibm's log, with Taylor coefficients: `value = (1 + f) * 2^e` with 1 + f in
/// [sqrt(1/2), sqrt(2)), so ln(value) = e ln 2 + ln(1 + f), and ln(1 + f) = 2 atanh(s) with
/// s = f / (2 + f), |s| < 0.172, which is f - s (f - R) for R = 2 s^2/3 + 2 s^4/5 + ... The
/// exact f carries the result and the series only its small correction; R's terms fall by
/// s^2 < 0.03 each, so twelve reach below the last bit of a double.
[[nodiscard]] inline double portable_log(double value) {
    if (value != value || value < 0.0)
        return std::numeric_limits<double>::quiet_NaN();
    if (value == 0.0)
        return -std::numeric_limits<double>::infinity();
    if (value == std::numeric_limits<double>::infinity())
        return value;
    constexpr double sqrt_half = 0.70710678118654752440;
    constexpr int series_terms = 12;
    int exponent = 0;
    double mantissa = std::frexp(value, &exponent); // in [1/2, 1), exactly
    if (mantissa < sqrt_half) {
        mantissa *= 2.0;
        --exponent;
    }
    const double f = mantissa - 1.0; // exact, as mantissa lies within a factor 2 of 1
    const double s = f / (2.0 + f);
    const double z = s * s;
    double series = 0.0;
    for (int term = series_terms; term >= 1; --term)
        series = (series + 2.0 / static_cast<double>(2 * term + 1)) * z;
    const double half_f_squared = 0.5 * f * f;
    const double scale = static_cast<double>(exponent);
    // fdlibm's order: the small parts first, f and the exponent's exact share last.
    return scale * ln2_high - ((half_f_squared - (s * (half_f_squared + series) + scale * ln2_low)) - f);
}

/// e to the power `value`: infinity above about 709.78, zero below about -745.13, and NaN for
/// NaN.
///
/// `value = k ln 2 + r` with k the nearest integer to value / ln 2 and |r| <= ln 2 / 2, so
/// e^value = 2^k e^r, and e^r by its Taylor series to the power 16, whose next term is below
/// the last bit of a double.
[[nodiscard]] inline double portable_exp(double value) {
    constexpr double overflow = 709.782712893383973096;   // ln of the largest double
    constexpr double underflow = -745.133219101941108420; // ln of half the smallest subnormal
    constexpr double inverse_ln2 = 1.44269504088896338700;
    constexpr int series_terms = 16;
    if (value != value)
        return value;
    if (value > overflow)
        return std::numeric_limits<double>::infinity();
    if (value < underflow)
        return 0.0;
    const double k = std::round(value * inverse_ln2);
    const double remainder = (value - k * ln2_high) - k * ln2_low;
    double series = 1.0;
    for (int term = series_terms; term >= 1; --term)
        series = 1.0 + remainder * series / static_cast<double>(term);
    return std::ldexp(series, static_cast<int>(k));
}

} // namespace kinetra::detail
