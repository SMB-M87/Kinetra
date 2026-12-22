#pragma once

#include <kinetra/simulation/math.h>

#include <array>
#include <cmath>
#include <cstddef>

namespace kinetra {

struct Vec3 {
    float x{}, y{}, z{};
    constexpr Vec3() = default;
    constexpr Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    constexpr Vec3 operator+(Vec3 v) const { return {x + v.x, y + v.y, z + v.z}; }
    constexpr Vec3 operator-(Vec3 v) const { return {x - v.x, y - v.y, z - v.z}; }
    constexpr Vec3 operator-() const { return {-x, -y, -z}; }
    constexpr Vec3 operator*(float s) const { return {x * s, y * s, z * s}; }
    constexpr Vec3 operator/(float s) const { return {x / s, y / s, z / s}; }
    constexpr bool operator==(const Vec3 &) const = default;
};

constexpr float dot(Vec3 a, Vec3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
constexpr Vec3 cross(Vec3 a, Vec3 b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
inline float length(Vec3 v) {
    return std::sqrt(dot(v, v));
}
inline Vec3 normalized(Vec3 v) {
    const float n = length(v);
    return n > 0 ? v / n : Vec3{};
}
inline bool finite(Vec3 v) {
    return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
}
constexpr Vec3 lerp(Vec3 a, Vec3 b, float t) {
    return a + (b - a) * t;
}
constexpr Vec3 at_height(Vec2 point, float height) {
    return {point.x, point.y, height};
}

struct Vec4 {
    float x{}, y{}, z{}, w{};
    constexpr bool operator==(const Vec4 &) const = default;
};

struct Mat4 {
    std::array<float, 16> columns{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    static constexpr Mat4 from_rows(Vec4 x, Vec4 y, Vec4 z, Vec4 w) {
        return {{x.x, y.x, z.x, w.x, x.y, y.y, z.y, w.y, x.z, y.z, z.z, w.z, x.w, y.w, z.w, w.w}};
    }
    constexpr float at(std::size_t row, std::size_t column) const { return columns[column * 4 + row]; }
    constexpr Vec4 operator*(Vec4 v) const {
        const auto row = [&](std::size_t i) {
            return at(i, 0) * v.x + at(i, 1) * v.y + at(i, 2) * v.z + at(i, 3) * v.w;
        };
        return {row(0), row(1), row(2), row(3)};
    }
    constexpr bool operator==(const Mat4 &) const = default;
};

struct Ray3 {
    Vec3 origin, direction;
    constexpr Vec3 at(float distance) const { return origin + direction * distance; }
};

}
