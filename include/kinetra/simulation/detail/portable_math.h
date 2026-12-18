#pragma once

#include <cmath>
#include <limits>

namespace kinetra::detail {

inline constexpr double ln2_high = 6.93147180369123816490e-01;
inline constexpr double ln2_low = 1.90821492927058770002e-10;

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
    double mantissa = std::frexp(value, &exponent);
    if (mantissa < sqrt_half) {
        mantissa *= 2.0;
        --exponent;
    }
    const double f = mantissa - 1.0;
    const double s = f / (2.0 + f);
    const double z = s * s;
    double series = 0.0;
    for (int term = series_terms; term >= 1; --term)
        series = (series + 2.0 / static_cast<double>(2 * term + 1)) * z;
    const double half_f_squared = 0.5 * f * f;
    const double scale = static_cast<double>(exponent);
    return scale * ln2_high - ((half_f_squared - (s * (half_f_squared + series) + scale * ln2_low)) - f);
}

[[nodiscard]] inline double portable_exp(double value) {
    constexpr double overflow = 709.782712893383973096;
    constexpr double underflow = -745.133219101941108420;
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

}
